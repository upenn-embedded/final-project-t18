/**
 ******************************************************************************
 * @file           : main.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : Main program body: NEXI application
 ******************************************************************************
 * @attention
 *
 *  SRS-01  VL53L0X polled at 20 Hz, distance shown on the LCD at 10 Hz
 *  SRS-02  LCD face changes within 200 ms on dark ambient light or >30 deg tilt
 *  SRS-05 Phone motion via ESP32/USART6, 500 ms command timeout
 *  HRS-01  bare-metal C, CMSIS register definitions only (no HAL)
 *  HRS-02  distance accuracy check: "log on" streams readings for the ruler test
 *  HRS-03  LSM6DSO shares I2C1 with the VL53L0X, tilt angle reported in 0.1 deg
 *  HRS-06  two QRE1113 IR sensors detect the table edge; motors brake
 *
 * Scope test points: PC8 toggles on every ToF sample, PC9 on every LCD
 * distance update. Serial console on the ST-Link VCP, 115200 8N1; type
 * "help" for commands.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "adc.h"
#include "board.h"
#include "clock.h"
#include "edge.h"
#include "esp_link.h"
#include "face.h"
#include "gpio.h"
#include "i2c.h"
#include "imu.h"
#include "motor.h"
#include "LCD_GFX.h"
#include "ST7735.h"
#include "uart.h"
#include "vl53l0x.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------ tuning */
#define TOF_PERIOD_MS       50U   /* 20 Hz                                  */
#define LCD_PERIOD_MS       100U  /* 10 Hz                                  */
#define SENSE_PERIOD_MS     20U   /* light + IMU sampled at 50 Hz           */
#define EDGE_PERIOD_MS      5U    /* IR edge sensors at 200 Hz              */
#define TOF_STALE_MS        500U  /* show "--" if no sample for this long   */
/* Set 1 only for lifted-wheel or VM-disconnected bench tests without ToF. */
#define MOTOR_BENCH_MODE     0
#define MOTOR_TIMEOUT_MS    3000U /* USB manual command timeout             */
#define WIRELESS_TIMEOUT_MS  500U /* ESP32 command timeout (SRS-05)          */
#define WIRELESS_DUTY_LOW_PCT   50  /* with the right-wheel gain: left 50 %, right 40 % */
#define WIRELESS_DUTY_HIGH_PCT  80
#define MOTOR_TOF_STALE_MS  150U  /* brake if ToF data is too old       */
#define AUTO_BRAKE_MS       100U
#define AUTO_BACKUP_MS      350U
#define AUTO_TURN_MS        500U
#define AUTO_RETRY_MS       300U  /* pause before turning again if still blocked */
#define AUTO_IMU_STALE_MS   150U
#define AUTO_DUTY_MAX        50  /* same 50 / 40 as manual low speed */

typedef enum { AUTO_CRUISE, AUTO_BRAKE, AUTO_BACKUP, AUTO_TURN, AUTO_WAIT } auto_phase_t;

#define TILT_ON_DECI        300   /* > 30.0 deg -> tilted                   */
#define TILT_OFF_DECI       250   /* < 25.0 deg -> level again              */
#define DARK_ON_PCT         50U   /* below 50 % of boot ambient -> dark     */
#define DARK_OFF_PCT        65U   /* above 65 % -> bright again             */

#define NEAR_ON_MM          150U
#define NEAR_OFF_MM         180U
#define MID_ON_MM           400U
#define MID_OFF_MM          450U

/* ------------------------------------------------------------ state */
typedef struct {
    bool tof_ok, imu_ok, imu_valid;
    vl53l0x_result_t tof;
    uint32_t tof_ms;          /* time of last ToF sample */
    uint16_t light, dark_on, dark_off;
    int16_t tilt_deci;
    bool dark, tilted;
    uint8_t zone;             /* 0 far, 1 mid, 2 near */
    face_t face;
    uint32_t event_ms;        /* when the input that changes the face was seen */
    bool log_tof, log_rate;
    uint32_t n_tof, n_lcd;    /* per-second counters for the RATE line */
    bool auto_mode;           /* true = autonomous exploration mode    */
    auto_phase_t auto_phase;
    uint32_t auto_phase_ms, imu_ms;
    bool auto_edge, auto_turn_left;
} app_t;

static app_t s;
static int16_t s_wireless_duty_pct = WIRELESS_DUTY_LOW_PCT;
typedef enum { MOTOR_IDLE, MOTOR_MANUAL, MOTOR_WIRELESS, MOTOR_AUTO } motor_source_t;

static volatile motor_source_t s_motor_source;
static volatile uint32_t s_motor_command_ms;
static volatile motor_source_t s_timeout_source;
static volatile uint32_t s_timeout_ms;

/* ------------------------------------------------------------ motor safety */
static const char *motor_block_reason(uint32_t now, bool starting, int16_t left, int16_t right)
{
#if MOTOR_BENCH_MODE
    (void)now;
    (void)starting;
    (void)left;
    (void)right;
    return NULL; /* ONLY for raised-wheel bench verification. */
#else
    /* Faults stop all autonomous motion; only bounded recovery may reverse. */
    if (s.auto_mode) {
        if (!s.imu_ok || !s.imu_valid) return "IMU invalid";
        if (now - s.imu_ms > AUTO_IMU_STALE_MS) return "IMU stale";
        if (s.tilted) return "tilted";
        if (!s.tof_ok || !s.tof.valid) return "ToF invalid";
        if ((now - s.tof_ms) > MOTOR_TOF_STALE_MS) return "ToF stale";
        bool reverse = left < 0 && right < 0;
        bool backup = s.auto_phase == AUTO_BACKUP && reverse &&
                      now - s.auto_phase_ms < AUTO_BACKUP_MS;
        if (reverse && !backup) return "backup limit";
        if (edge_any(edge_state()) && !backup) return "table edge";
        if (left + right > 0 && s.tof.range_mm <
            (starting ? NEAR_OFF_MM : NEAR_ON_MM)) return "obstacle too close";
        return NULL;
    }
    bool forward = (left + right) > 0;
    bool reverse = (left < 0) && (right < 0);
    if (s.tilted) return "tilted";
    /* The edge sensors sit at the front: only straight reverse moves away from the edge. */
    if (edge_any(edge_state()) && !reverse) return "table edge";
    /* The ToF only looks ahead, so backing up or spinning in place is allowed. */
    if (!forward) return NULL;
    if (!s.tof_ok || !s.tof.valid) return "ToF invalid";
    if ((now - s.tof_ms) > MOTOR_TOF_STALE_MS) return "ToF stale";
    /* Starting requires 18 cm clearance; while moving stop below 15 cm. */
    uint16_t limit = starting ? NEAR_OFF_MM : NEAR_ON_MM;
    if (s.tof.range_mm < limit) return "obstacle too close";
    return NULL;
#endif
}

/* The ISR can brake while I2C, LCD or console work occupies the main loop. */
void systick_app_tick(uint32_t now)
{
    motor_source_t source = s_motor_source;
    if (source == MOTOR_IDLE) return;
    uint32_t limit = source == MOTOR_AUTO ? 150U :
                     source == MOTOR_WIRELESS ? WIRELESS_TIMEOUT_MS : MOTOR_TIMEOUT_MS;
    bool recovery_expired = source == MOTOR_AUTO &&
        ((s.auto_phase == AUTO_BACKUP && now - s.auto_phase_ms >= AUTO_BACKUP_MS) ||
         (s.auto_phase == AUTO_TURN && now - s.auto_phase_ms >= AUTO_TURN_MS));
    if (recovery_expired || now - s_motor_command_ms >= limit) {
        motor_brake();
        s_motor_source = MOTOR_IDLE;
        s_timeout_ms = now;
        s_timeout_source = source;
    }
}

static motor_source_t stop_motor(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    motor_source_t previous = s_motor_source;
    motor_brake();
    s_motor_source = MOTOR_IDLE;
    __set_PRIMASK(primask);
    return previous;
}

static const char *drive_motor(int16_t left, int16_t right, motor_source_t source, uint32_t received_ms)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    uint32_t now = millis();
    const char *reason = source == MOTOR_WIRELESS && now - received_ms >= WIRELESS_TIMEOUT_MS
                       ? "stale command"
                       : motor_block_reason(now, source == MOTOR_MANUAL || s_motor_source == MOTOR_IDLE,
                                            left, right);
    if (reason == NULL) {
        if (s_motor_source == MOTOR_IDLE || left != motor_left_command() || right != motor_right_command()) {
            motor_drive(left, right);
        }
        s_motor_command_ms = received_ms;
        s_motor_source = source;
    } else {
        motor_brake();
        s_motor_source = MOTOR_IDLE;
    }
    __set_PRIMASK(primask);
    return reason;
}

static void motor_safety_tick(uint32_t now)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    motor_source_t timeout = s_timeout_source;
    uint32_t timeout_ms = s_timeout_ms;
    s_timeout_source = MOTOR_IDLE;
    __set_PRIMASK(primask);

    if (timeout != MOTOR_IDLE) {
        if (timeout == MOTOR_WIRELESS) esp_link_reply('T');
        printf("MOTOR,STOP,%s-command-timeout,t=%lu\n",
               timeout == MOTOR_AUTO ? "auto" : timeout == MOTOR_WIRELESS ? "wireless" : "manual",
               (unsigned long)timeout_ms);
    }

    if (s_motor_source != MOTOR_IDLE) {
        const char *reason = motor_block_reason(now, false, motor_left_command(), motor_right_command());
        if (reason != NULL) {
            motor_source_t stopped = stop_motor();
            if (stopped == MOTOR_WIRELESS) esp_link_reply('B');
            if (stopped != MOTOR_IDLE) {
                printf("MOTOR,STOP,safety=%s,t=%lu\n", reason, (unsigned long)now);
            }
        }
    }
}

static void wireless_poll(void)
{
    static const struct {
        const char *name;
        int8_t left_sign, right_sign;
    } motion[] = {
        [ESP_STOP]    = { "STOP",     0,  0 },
        [ESP_FORWARD] = { "FORWARD",  1,  1 },
        [ESP_REVERSE] = { "REVERSE", -1, -1 },
        [ESP_LEFT]    = { "LEFT",    -1,  1 },
        [ESP_RIGHT]   = { "RIGHT",    1, -1 },
    };
    esp_message_t message;
    if (!esp_link_take(&message)) return;

    esp_command_t command = message.command;
    switch (command) {
    case ESP_STOP:
    	s.auto_mode = false; //to not interfere automode
        stop_motor();
        esp_link_reply('S');
        break;
    case ESP_KEEPALIVE: {
        /* A refresh can extend an active drive but cannot start the motor. */
        uint32_t primask = __get_PRIMASK();
        __disable_irq();
        uint32_t now = millis();
        if (s_motor_source == MOTOR_WIRELESS &&
            now - s_motor_command_ms < WIRELESS_TIMEOUT_MS &&
            now - message.received_ms < WIRELESS_TIMEOUT_MS) {
            s_motor_command_ms = message.received_ms;
        }
        __set_PRIMASK(primask);
        return;
    }
    case ESP_SPEED_LOW:
    case ESP_SPEED_HIGH:
        s_wireless_duty_pct = command == ESP_SPEED_LOW ? WIRELESS_DUTY_LOW_PCT : WIRELESS_DUTY_HIGH_PCT;
        printf("WIRELESS,SPEED,pwm=%d,rx=%lu\n",
               s_wireless_duty_pct, (unsigned long)message.received_ms);
        return;
    case ESP_MODE_MANUAL: //Manual mode
        s.auto_mode = false;
        stop_motor();
        esp_link_reply('M');
        printf("WIRELESS,MODE,MANUAL,rx=%lu\n", (unsigned long)message.received_ms);
        return;
    case ESP_MODE_AUTO: //Auto mode
        s.auto_mode = true;
        s.auto_phase = AUTO_CRUISE;
        stop_motor();
        esp_link_reply('A');
        printf("WIRELESS,MODE,AUTO,rx=%lu\n", (unsigned long)message.received_ms);
        return;

    case ESP_FORWARD:
    case ESP_REVERSE:
    case ESP_LEFT:
    case ESP_RIGHT: {
    	if (s.auto_mode) {
    	            s.auto_mode = false;
    	            stop_motor();
    	            esp_link_reply('U'); /* Returns Blynk V6 switch to Manual */
    	        }
        int16_t left = motion[command].left_sign * s_wireless_duty_pct;
        int16_t right = motion[command].right_sign * s_wireless_duty_pct;
        const char *reason = drive_motor(left, right, MOTOR_WIRELESS, message.received_ms);
        if (reason != NULL) {
            esp_link_reply('B');
            printf("WIRELESS,BLOCKED,%s,%s,rx=%lu\n",
                   motion[command].name, reason, (unsigned long)message.received_ms);
            return;
        }
        esp_link_reply('A');
        break;
    }
    default:
        return;
    }
    printf("WIRELESS,RX,%s,rx=%lu\n", motion[command].name, (unsigned long)message.received_ms);
}

//AUTO MODE
static void auto_drive_tick(uint32_t now)
{
    if (!s.auto_mode) return;
    now = millis();

    int16_t duty = s_wireless_duty_pct;
    if (duty > AUTO_DUTY_MAX) duty = AUTO_DUTY_MAX;
    /* Fault recovery requires a fresh, level sample from both I2C sensors. */
    if (!s.imu_ok || !s.imu_valid || now - s.imu_ms > AUTO_IMU_STALE_MS ||
        s.tilted || !s.tof_ok || !s.tof.valid ||
        now - s.tof_ms > MOTOR_TOF_STALE_MS) {
        stop_motor();
        s.auto_phase = AUTO_WAIT;
        s.auto_phase_ms = now; /* retry delay starts once the fault clears */
        return;
    }

    const edge_state_t *edge = edge_state();
    bool at_edge = edge_any(edge);
    /* An edge takes priority over an obstacle turn, without extending backup. */
    if ((s.auto_phase == AUTO_CRUISE && (at_edge || s.tof.range_mm < NEAR_ON_MM)) ||
        (s.auto_phase == AUTO_TURN && at_edge) ||
        (s.auto_phase == AUTO_BRAKE && at_edge && !s.auto_edge)) {
        stop_motor();
        s.auto_edge = at_edge;
        s.auto_turn_left = at_edge && edge->right && !edge->left;
        s.auto_phase = AUTO_BRAKE;
        s.auto_phase_ms = now;
        return;
    }

    switch (s.auto_phase) {
    case AUTO_CRUISE:
        drive_motor(duty, duty, MOTOR_AUTO, now);
        break;
    case AUTO_BRAKE:
        stop_motor();
        if (now - s.auto_phase_ms >= AUTO_BRAKE_MS) {
            s.auto_phase = AUTO_BACKUP;
            s.auto_phase_ms = now;
        }
        break;
    case AUTO_BACKUP:
        if (now - s.auto_phase_ms < AUTO_BACKUP_MS) {
            drive_motor(-duty, -duty, MOTOR_AUTO, now);
        } else {
            stop_motor();
            /* Never spin while either front sensor is still over an edge. */
            s.auto_phase = at_edge ? AUTO_WAIT : AUTO_TURN;
            s.auto_phase_ms = now;
        }
        break;
    case AUTO_TURN:
        if (now - s.auto_phase_ms < AUTO_TURN_MS) {
            /* Same sign convention as Blynk LEFT (-, +) and RIGHT (+, -). */
            int16_t turn = s.auto_turn_left ? -duty : duty;
            drive_motor(turn, -turn, MOTOR_AUTO, now);
        } else {
            stop_motor();
            s.auto_phase = AUTO_WAIT;
            s.auto_phase_ms = now;
        }
        break;
    case AUTO_WAIT:
        stop_motor();
        if (at_edge) break; /* stay stopped until a person moves the robot */
        if (s.tof.range_mm >= NEAR_OFF_MM) {
            s.auto_phase = AUTO_CRUISE;
        } else if (now - s.auto_phase_ms >= AUTO_RETRY_MS) {
            /* Obstacle still ahead: turn again in place. No extra backup,
             * because there are no rear sensors. */
            s.auto_edge = false;
            s.auto_turn_left = false;
            s.auto_phase = AUTO_TURN;
            s.auto_phase_ms = now;
        }
        break;
    }
}

static bool parse_motor_percent(const char *text, int16_t *out)
{
    char *end;
    long value = strtol(text, &end, 10);
    if (end == text || *end != '\0' || value < -100 || value > 100) return false;
    *out = (int16_t)value;
    return true;
}

static void cmd_motor(int argc, char *argv[])
{
    if (argc == 2 && !strcmp(argv[1], "stop")) {
        stop_motor();
        puts("MOTOR,STOP,manual");
    } else if (argc == 2 && !strcmp(argv[1], "stat")) {
        printf("MOTOR,STAT,left=%d,right=%d,active=%u,bench=%u,ToF=%u mm,valid=%u,t=%lu\n",
               motor_left_command(), motor_right_command(), (unsigned)(s_motor_source != MOTOR_IDLE),
               (unsigned)MOTOR_BENCH_MODE, s.tof.range_mm, (unsigned)s.tof.valid,
               (unsigned long)millis());
    } else if (argc == 3) {
        int16_t left, right;
        if (!parse_motor_percent(argv[1], &left) || !parse_motor_percent(argv[2], &right)) {
            puts("motor usage: motor <-100..100> <-100..100>");
            return;
        }
        if (left == 0 && right == 0) {
            stop_motor();
            puts("MOTOR,STOP,zero-speed");
            return;
        }
        uint32_t now = millis();
        const char *reason = drive_motor(left, right, MOTOR_MANUAL, now);
        if (reason != NULL) {
            printf("MOTOR,BLOCKED,%s\n", reason);
            return;
        }
        printf("MOTOR,DRIVE,L=%d,R=%d,timeout=%lu ms\n", left, right,
               (unsigned long)MOTOR_TIMEOUT_MS);
    } else {
        puts("motor commands: motor <left%> <right%> | motor stop | motor stat");
    }
}

/* ------------------------------------------------------------ console */
static void cmd_help(void)
{
    puts("commands:\n"
         "  help            this text\n"
         "  stat            print sensor state\n"
         "  log on|off      stream every ToF sample (TOF,<ms>,<mm>,<status>)\n"
         "  rate on|off     print periodic RATE lines\n"
         "  scan            I2C bus scan\n"
         "  face <0-4>      force a face for a test (normal/happy/surprised/sleepy/dizzy)\n"
         "  motor L R       signed PWM percent (-100..100), expires after 3 s\n"
         "  motor stop      short-brake both motors\n"
         "  motor stat      print motor and ToF status\n"
         "  edge            print IR edge sensor ADC values and state");
}

static void cmd_edge(void)
{
    const edge_state_t *e = edge_state();
    printf("EDGE,t=%lu,left=%u%s,right=%u%s,on>%u,off<%u\n", (unsigned long)millis(), e->left_adc,
           e->left ? " EDGE" : "", e->right_adc, e->right ? " EDGE" : "", EDGE_ON_ADC, EDGE_OFF_ADC);
}

static void cmd_scan(void)
{
    printf("I2C scan:");
    for (uint8_t a = 0x08; a < 0x78; a++) {
        if (i2c_probe(a)) {
            printf(" 0x%02X", a);
        }
    }
    printf("  (errors so far %lu)\n", (unsigned long)i2c_error_count());
}

static void cmd_stat(void)
{
    printf("STAT,t=%lu,tof=%u mm st=%u valid=%d,light=%u (dark<%u),dark=%d,tilt=%d.%d deg,tilted=%d,face=%s\n",
           (unsigned long)millis(), s.tof.range_mm, s.tof.status, s.tof.valid, s.light, s.dark_on, s.dark,
           s.tilt_deci / 10, abs(s.tilt_deci % 10), s.tilted, face_name(s.face));
}

static void handle_line(char *line)
{
    char *argv[4] = {0};
    int argc = 0;
    for (char *tok = strtok(line, " \t"); tok && argc < 4; tok = strtok(NULL, " \t")) {
        argv[argc++] = tok;
    }
    if (argc == 0) {
        return;
    }

    if (!strcmp(argv[0], "help")) {
        cmd_help();
    } else if (!strcmp(argv[0], "stat")) {
        cmd_stat();
    } else if (!strcmp(argv[0], "scan")) {
        cmd_scan();
    } else if (!strcmp(argv[0], "log") && argc == 2) {
        s.log_tof = !strcmp(argv[1], "on");
        printf("ToF logging %s\n", s.log_tof ? "on" : "off");
    } else if (!strcmp(argv[0], "rate") && argc == 2) {
        s.log_rate = !strcmp(argv[1], "on");
        printf("RATE logging %s\n", s.log_rate ? "on" : "off");
    } else if (!strcmp(argv[0], "motor")) {
        cmd_motor(argc, argv);
    } else if (!strcmp(argv[0], "edge")) {
        cmd_edge();
    } else if (!strcmp(argv[0], "face") && argc == 2) {
        int f = atoi(argv[1]);
        if (f >= 0 && f < FACE_COUNT) {
            face_draw((face_t)f);
            printf("forced face %s (auto update resumes on next input change)\n", face_name((face_t)f));
        }
    } else {
        printf("unknown command '%s', type help\n", argv[0]);
    }
}

static void console_poll(void)
{
    static char buf[48];
    static uint8_t len;
    char c;
    while (uart_getc(&c)) {
        if (c == '\r' || c == '\n') {
            uart_puts("\n");
            buf[len] = '\0';
            handle_line(buf);
            len = 0;
        } else if ((c == '\b' || c == 0x7F) && len > 0) {
            len--;
            uart_puts("\b \b");
        } else if (len < sizeof buf - 1 && c >= ' ') {
            buf[len++] = c;
            uart_putc(c); /* echo */
        }
    }
}

/* ------------------------------------------------------------ behaviour */
static face_t choose_face(void)
{
    if (s.tilted) {
        return FACE_DIZZY;
    }
    if (s.dark) {
        return FACE_SLEEPY;
    }
    if (s.zone == 2) {
        return FACE_SURPRISED;
    }
    if (s.zone == 1) {
        return FACE_HAPPY;
    }
    return FACE_NORMAL;
}

static void update_zone(void)
{
    uint16_t mm = s.tof.valid ? s.tof.range_mm : 0xFFFF;
    uint8_t z = s.zone;
    if (mm < NEAR_ON_MM) {
        z = 2;
    } else if (mm < MID_ON_MM) {
        z = (s.zone == 2 && mm < NEAR_OFF_MM) ? 2 : 1;
    } else {
        z = (s.zone == 1 && mm < MID_OFF_MM) ? 1 : 0;
    }
    if (z != s.zone) {
        s.zone = z;
        s.event_ms = millis();
    }
}

static void sense(void)
{
    uint32_t now = millis();

    /* Ambient light (higher ADC = brighter with LDR on the 3V3 side) */
    s.light = adc_read_avg(LDR_ADC_CH, 4);
    bool dark = s.dark ? (s.light < s.dark_off) : (s.light < s.dark_on);
    if (dark != s.dark) {
        s.dark = dark;
        s.event_ms = now;
        printf("EVT,%lu,light,%s,adc=%u\n", (unsigned long)now, dark ? "dark" : "bright", s.light);
    }

    /* Tilt */
    IMU_Data_t imu;
    s.imu_valid = s.imu_ok && IMU_getAll(&imu) == 0;
    if (s.imu_valid) {
        s.imu_ms = now;
        s.tilt_deci = IMU_tiltDeciDeg(&imu);
        bool tilted = s.tilted ? (s.tilt_deci > TILT_OFF_DECI) : (s.tilt_deci > TILT_ON_DECI);
        if (tilted != s.tilted) {
            s.tilted = tilted;
            s.event_ms = now;
            printf("EVT,%lu,tilt,%s,deg=%d.%d\n", (unsigned long)now, tilted ? "on" : "off", s.tilt_deci / 10,
                   abs(s.tilt_deci % 10));
        }
    }
}

static void calibrate_light(void)
{
    uint32_t sum = 0;
    for (int i = 0; i < 16; i++) {
        sum += adc_read_avg(LDR_ADC_CH, 4);
        delay_ms(20);
    }
    uint16_t base = (uint16_t)(sum / 16U);
    s.dark_on = (uint16_t)((base * DARK_ON_PCT) / 100U);
    s.dark_off = (uint16_t)((base * DARK_OFF_PCT) / 100U);
    printf("light baseline adc=%u -> dark below %u, bright above %u\n", base, s.dark_on, s.dark_off);
}

static void splash(void)
{
    LCD_setScreen(BLACK);
    LCD_drawStringScaled(44, 20, "NEXI", CYAN, BLACK, 4);
    LCD_drawStringScaled(34, 64, s.tof_ok ? "ToF  OK" : "ToF  FAIL", s.tof_ok ? GREEN : RED, BLACK, 2);
    LCD_drawStringScaled(34, 84, s.imu_ok ? "IMU  OK" : "IMU  FAIL", s.imu_ok ? GREEN : RED, BLACK, 2);
    LCD_drawStringScaled(26, 110, "calibrating light", GRAY, BLACK, 1);
}

/* ------------------------------------------------------------ main */
int main(void)
{
    clock_init();
    systick_init();
    uart_init(DEBUG_UART_BAUD);

    gpio_output(LED_PORT, LED_PIN);
    gpio_output(TP_TOF_PORT, TP_TOF_PIN);
    gpio_output(TP_LCD_PORT, TP_LCD_PIN);
    motor_init(); /* TIM3 + TB6612; safe short-brake at startup */

    printf("\n\nNEXI firmware, SYSCLK %lu MHz\n", (unsigned long)(SystemCoreClock / 1000000U));

    printf("Motor: TIM3 20 kHz PWM PA6/PA7, bench mode=%u (wheels raised if 1)\n",
           (unsigned)MOTOR_BENCH_MODE);

    i2c_init();
    adc_init();
    adc_enable_pin(LDR_ADC_PORT, LDR_ADC_PIN);
    edge_init();
    lcd_init();
    LCD_rotate(3); /* Landscape, turned 180 degrees from rotation 1. */

    s.tof_ok = vl53l0x_init();
    if (s.tof_ok) {
        s.tof_ok = vl53l0x_start_continuous(TOF_PERIOD_MS);
    }
    printf("VL53L0X: %s, timing budget %lu us\n", s.tof_ok ? "ok" : "NOT FOUND",
           (unsigned long)vl53l0x_get_timing_budget());

    /* Lab 3 used 0x6B; fall back to 0x6A if SDO is pulled low on this board */
    s.imu_ok = (IMU_init(0x6B) == 0) || (IMU_init(0x6A) == 0);
    printf("LSM6DSO: %s (addr 0x%02X)\n", s.imu_ok ? "ok" : "NOT FOUND", IMU_address());

    splash();
    calibrate_light();
    delay_ms(400);

    s.face = choose_face();
    face_draw(s.face);
    status_draw_static();
    status_draw_distance(0, false);
    cmd_help();

    esp_link_init();
    printf("Wireless UART: USART6 PC6/PC7, %lu baud, %lu ms timeout\n",
           (unsigned long)ESP_UART_BAUD, (unsigned long)WIRELESS_TIMEOUT_MS);

    cmd_edge();

    uint32_t t_sense = 0, t_lcd = 0, t_led = 0, t_edge = 0, t_rate = millis();

    for (;;) {
        uint32_t now = millis();
        motor_safety_tick(now);

        /* ---- IR edge sensors at 200 Hz: brake as soon as an edge appears ---- */
        if (now - t_edge >= EDGE_PERIOD_MS) {
            t_edge = now;
            if (edge_update()) {
                const edge_state_t *e = edge_state();
                motor_safety_tick(millis());
                printf("EVT,%lu,edge,left=%u,right=%u,adc=%u/%u\n", (unsigned long)now, e->left, e->right,
                       e->left_adc, e->right_adc);
            }
        }

        /* ---- ToF: sensor runs in timed mode, we just collect samples ---- */
        vl53l0x_result_t r;
        if (s.tof_ok && vl53l0x_poll(&r)) {
            gpio_toggle(TP_TOF_PORT, TP_TOF_PIN);
            s.tof = r;
            s.tof_ms = now;
            s.n_tof++;
            update_zone();
            /* Emergency brake as soon as a new sample indicates a hazard. */
            motor_safety_tick(millis());
            if (s.log_tof) {
                printf("TOF,%lu,%u,%u,sig=%u,amb=%u,clear=%u\n", (unsigned long)now, r.range_mm,
                       r.status, r.signal, r.ambient, (unsigned)r.clear);
            }
        }

        /* ---- light + IMU at 50 Hz ---- */
        if (now - t_sense >= SENSE_PERIOD_MS) {
            t_sense = now;
            sense();
            motor_safety_tick(millis());
        }

        wireless_poll();
        auto_drive_tick(now);


        /* ---- face: redraw only when the chosen expression changes ---- */
        face_t f = choose_face();
        if (f != s.face) {
            s.face = f;
            face_draw(f);
            uint32_t done = millis();
            printf("FACE,%lu,%s,latency=%lu ms\n", (unsigned long)done, face_name(f),
                   (unsigned long)(done - s.event_ms));
        }

        /* ---- distance on the LCD at 10 Hz ---- */
        if (now - t_lcd >= LCD_PERIOD_MS) {
            t_lcd = now;
            bool fresh = s.tof_ok && (now - s.tof_ms) < TOF_STALE_MS;
            status_draw_distance(s.tof.range_mm, fresh && s.tof.valid);
            gpio_toggle(TP_LCD_PORT, TP_LCD_PIN);
            s.n_lcd++;
        }

        /* ---- once per second: measured update rates (SRS-01 evidence) ---- */
        if (now - t_rate >= 1000U) {
            if (s.log_rate && !s.log_tof) {
                printf("RATE,%lu,tof=%lu Hz,lcd=%lu Hz,dist=%u mm,light=%u,tilt=%d.%d\n", (unsigned long)now,
                       (unsigned long)s.n_tof, (unsigned long)s.n_lcd, s.tof.range_mm, s.light, s.tilt_deci / 10,
                       abs(s.tilt_deci % 10));
            }
            s.n_tof = 0;
            s.n_lcd = 0;
            t_rate += 1000U;
        }

        /* ---- heartbeat ---- */
        if (now - t_led >= 500U) {
            t_led = now;
            gpio_toggle(LED_PORT, LED_PIN);
        }

        console_poll();
    }
}
