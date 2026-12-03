/**
 ******************************************************************************
 * @file           : motor.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : Register-level TB6612FNG motor control on STM32F411RE
 *
 * PA6 = TIM3_CH1 AF2 -> PWMA; PA7 = TIM3_CH2 AF2 -> PWMB.
 * PC0/PC1 = AIN1/AIN2; PC2/PC3 = BIN1/BIN2; PC4 = STBY.
 * TIM3 input = APB1_TIMER_HZ = 100 MHz (board.h).
 * With PSC=0 and ARR=4999, PWM frequency is 20 kHz.
 *
 * The motor supply VM must be supplied externally. Never power a DC
 * motor directly from a microcontroller pin or the Nucleo 3V3 rail.
 ******************************************************************************
 */
#include "motor.h"
#include "board.h"
#include "gpio.h"

#if (APB1_TIMER_HZ % MOTOR_PWM_HZ) != 0
#error "Motor PWM frequency is not an integer division of TIM3 input clock"
#endif

#define MOTOR_PWM_TICKS (APB1_TIMER_HZ / MOTOR_PWM_HZ)

static int16_t s_left_cmd;
static int16_t s_right_cmd;
static bool s_motor_ready;

static int16_t clamp_percent(int16_t val)
{
    if (val > 100) return 100;
    if (val < -100) return -100;
    return val;
}

/* Compare value for a signed command, scaled by the wheel's balance gain. */
static uint32_t duty_ticks(int16_t percent, uint32_t gain_pct)
{
    int32_t magnitude = percent;
    if (magnitude < 0) magnitude = -magnitude;
    return (MOTOR_PWM_TICKS * (uint32_t)magnitude * gain_pct) / (100U * 100U);
}

static void set_direction(uint8_t pin1, uint8_t pin2, int16_t percent)
{
    if (percent > 0) {
        gpio_write(GPIOC, pin1, true);
        gpio_write(GPIOC, pin2, false);
    } else if (percent < 0) {
        gpio_write(GPIOC, pin1, false);
        gpio_write(GPIOC, pin2, true);
    } else {
        /* IN1 = IN2 = HIGH selects TB6612 short-brake. */
        gpio_write(GPIOC, pin1, true);
        gpio_write(GPIOC, pin2, true);
    }
}

void motor_init(void)
{
    /* Keep the bridge in standby while all signals are configured. */
    gpio_output(MOTOR_STBY_PORT, MOTOR_STBY_PIN);
    gpio_output(MOTOR_AIN1_PORT, MOTOR_AIN1_PIN);
    gpio_output(MOTOR_AIN2_PORT, MOTOR_AIN2_PIN);
    gpio_output(MOTOR_BIN1_PORT, MOTOR_BIN1_PIN);
    gpio_output(MOTOR_BIN2_PORT, MOTOR_BIN2_PIN);

    /* PA6 and PA7 both use AF2 for TIM3. */
    gpio_config(GPIOA, MOTOR_PWMA_PIN, GPIO_MODE_AF, GPIO_PUSHPULL,
                GPIO_NOPULL, GPIO_SPEED_MED, 2);
    gpio_config(GPIOA, MOTOR_PWMB_PIN, GPIO_MODE_AF, GPIO_PUSHPULL,
                GPIO_NOPULL, GPIO_SPEED_MED, 2);

    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    (void)RCC->APB1ENR;

    TIM3->CR1 = 0;
    TIM3->CCER = 0;
    TIM3->PSC = 0;
    TIM3->ARR = MOTOR_PWM_TICKS - 1U;
    TIM3->CCR1 = 0;
    TIM3->CCR2 = 0;
    TIM3->CCMR1 =
        (6U << TIM_CCMR1_OC1M_Pos) | TIM_CCMR1_OC1PE |
        (6U << TIM_CCMR1_OC2M_Pos) | TIM_CCMR1_OC2PE;
    TIM3->CCER = TIM_CCER_CC1E | TIM_CCER_CC2E;
    TIM3->EGR = TIM_EGR_UG;
    TIM3->CR1 = TIM_CR1_ARPE | TIM_CR1_CEN;

    s_left_cmd = 0;
    s_right_cmd = 0;
    s_motor_ready = true;

    /* Hold short brake, not motion, after initialization. */
    motor_brake();
}

void motor_drive(int16_t left_percent, int16_t right_percent)
{
    if (!s_motor_ready) return;

    left_percent = clamp_percent(left_percent);
    right_percent = clamp_percent(right_percent);

    /* On reversal, apply the zero duty to the active compare registers
     * before switching direction. CCR writes alone only update preloads. */
    if ((int32_t)s_left_cmd * left_percent < 0 || (int32_t)s_right_cmd * right_percent < 0) {
        TIM3->CCR1 = 0;
        TIM3->CCR2 = 0;
        TIM3->EGR = TIM_EGR_UG;
    }

    int16_t a = MOTOR_LEFT_REVERSE ? -left_percent : left_percent;
    int16_t b = MOTOR_RIGHT_REVERSE ? -right_percent : right_percent;

    set_direction(MOTOR_AIN1_PIN, MOTOR_AIN2_PIN, a);
    set_direction(MOTOR_BIN1_PIN, MOTOR_BIN2_PIN, b);

    TIM3->CCR1 = duty_ticks(a, MOTOR_LEFT_GAIN_PCT);
    TIM3->CCR2 = duty_ticks(b, MOTOR_RIGHT_GAIN_PCT);
    gpio_write(MOTOR_STBY_PORT, MOTOR_STBY_PIN, true);

    s_left_cmd = left_percent;
    s_right_cmd = right_percent;
}

void motor_brake(void)
{
    if (!s_motor_ready) return;

    /* Writing both direction inputs high selects short-brake on TB6612. */
    TIM3->CCR1 = 0;
    TIM3->CCR2 = 0;
    set_direction(MOTOR_AIN1_PIN, MOTOR_AIN2_PIN, 0);
    set_direction(MOTOR_BIN1_PIN, MOTOR_BIN2_PIN, 0);
    gpio_write(MOTOR_STBY_PORT, MOTOR_STBY_PIN, true);
    s_left_cmd = 0;
    s_right_cmd = 0;
}

void motor_standby(void)
{
    if (!s_motor_ready) return;
    gpio_write(MOTOR_STBY_PORT, MOTOR_STBY_PIN, false);
    TIM3->CCR1 = 0;
    TIM3->CCR2 = 0;
    s_left_cmd = 0;
    s_right_cmd = 0;
}

int16_t motor_left_command(void) { return s_left_cmd; }
int16_t motor_right_command(void) { return s_right_cmd; }
