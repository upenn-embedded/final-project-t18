/**
 ******************************************************************************
 * @file           : vl53l0x.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : VL53L0X time-of-flight sensor driver
 ******************************************************************************
 * @attention
 *
 * The init sequence, tuning table and timing-budget math follow the minimal
 * register-level port of ST's VL53L0X API published by Pololu
 * (github.com/pololu/vl53l0x-arduino, MIT licence), rewritten in C for the
 * STM32 I2C driver in this project.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "vl53l0x.h"
#include "clock.h"
#include "i2c.h"

/* ------------------------------------------------------------ registers */
enum {
    SYSRANGE_START = 0x00,
    SYSTEM_SEQUENCE_CONFIG = 0x01,
    SYSTEM_INTERMEASUREMENT_PERIOD = 0x04,
    SYSTEM_INTERRUPT_CONFIG_GPIO = 0x0A,
    SYSTEM_INTERRUPT_CLEAR = 0x0B,
    RESULT_INTERRUPT_STATUS = 0x13,
    RESULT_RANGE_STATUS = 0x14,
    FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN_LIMIT = 0x44,
    MSRC_CONFIG_TIMEOUT_MACROP = 0x46,
    PRE_RANGE_CONFIG_VCSEL_PERIOD = 0x50,
    PRE_RANGE_CONFIG_TIMEOUT_MACROP_HI = 0x51,
    MSRC_CONFIG_CONTROL = 0x60,
    FINAL_RANGE_CONFIG_VCSEL_PERIOD = 0x70,
    FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI = 0x71,
    GPIO_HV_MUX_ACTIVE_HIGH = 0x84,
    VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV = 0x89,
    GLOBAL_CONFIG_SPAD_ENABLES_REF_0 = 0xB0,
    GLOBAL_CONFIG_REF_EN_START_SELECT = 0xB6,
    DYNAMIC_SPAD_NUM_REQUESTED_REF_SPAD = 0x4E,
    DYNAMIC_SPAD_REF_EN_START_OFFSET = 0x4F,
    IDENTIFICATION_MODEL_ID = 0xC0,
    OSC_CALIBRATE_VAL = 0xF8,
};

#define TIMEOUT_MS 100U

static uint8_t s_stop_variable;
static uint32_t s_budget_us;
static bool s_ok = true; /* sticky I2C error flag during multi-step sequences */

/* ------------------------------------------------------------ I2C helpers */
static void wr(uint8_t reg, uint8_t v)
{
    s_ok &= i2c_write_u8(VL53L0X_ADDR, reg, v);
}

static void wr16(uint8_t reg, uint16_t v)
{
    uint8_t b[2] = {(uint8_t)(v >> 8), (uint8_t)v};
    s_ok &= i2c_write(VL53L0X_ADDR, reg, b, 2);
}

static void wr32(uint8_t reg, uint32_t v)
{
    uint8_t b[4] = {(uint8_t)(v >> 24), (uint8_t)(v >> 16), (uint8_t)(v >> 8), (uint8_t)v};
    s_ok &= i2c_write(VL53L0X_ADDR, reg, b, 4);
}

static uint8_t rd(uint8_t reg)
{
    uint8_t v = 0;
    s_ok &= i2c_read_u8(VL53L0X_ADDR, reg, &v);
    return v;
}

static uint16_t rd16(uint8_t reg)
{
    uint8_t b[2] = {0, 0};
    s_ok &= i2c_read(VL53L0X_ADDR, reg, b, 2);
    return (uint16_t)((b[0] << 8) | b[1]);
}

typedef struct {
    uint8_t reg;
    uint8_t val;
} reg_pair_t;

static void wr_table(const reg_pair_t *t, unsigned n)
{
    for (unsigned i = 0; i < n; i++) {
        wr(t[i].reg, t[i].val);
    }
}

/* ------------------------------------------------------------ timing math */
typedef struct {
    bool tcc, msrc, dss, pre_range, final_range;
} seq_enables_t;

typedef struct {
    uint16_t pre_range_vcsel_pclks, final_range_vcsel_pclks;
    uint16_t msrc_dss_tcc_mclks, pre_range_mclks, final_range_mclks;
    uint32_t msrc_dss_tcc_us, pre_range_us, final_range_us;
} seq_timeouts_t;

static uint32_t macro_period_ns(uint16_t vcsel_pclks)
{
    return ((2304UL * vcsel_pclks * 1655UL) + 500UL) / 1000UL;
}

static uint32_t mclks_to_us(uint16_t mclks, uint16_t vcsel_pclks)
{
    uint32_t p = macro_period_ns(vcsel_pclks);
    return ((mclks * p) + 500UL) / 1000UL;
}

static uint32_t us_to_mclks(uint32_t us, uint16_t vcsel_pclks)
{
    uint32_t p = macro_period_ns(vcsel_pclks);
    return ((us * 1000UL) + (p / 2UL)) / p;
}

static uint16_t decode_timeout(uint16_t reg)
{
    return (uint16_t)(((uint32_t)(reg & 0x00FFU) << ((reg & 0xFF00U) >> 8)) + 1U);
}

static uint16_t encode_timeout(uint32_t mclks)
{
    if (mclks == 0) {
        return 0;
    }
    uint32_t ls = mclks - 1U;
    uint16_t ms = 0;
    while ((ls & 0xFFFFFF00UL) > 0) {
        ls >>= 1;
        ms++;
    }
    return (uint16_t)((ms << 8) | (ls & 0xFFU));
}

static uint16_t decode_vcsel(uint8_t reg)
{
    return (uint16_t)((reg + 1U) << 1);
}

static void get_enables(seq_enables_t *e)
{
    uint8_t c = rd(SYSTEM_SEQUENCE_CONFIG);
    e->tcc = (c >> 4) & 1U;
    e->dss = (c >> 3) & 1U;
    e->msrc = (c >> 2) & 1U;
    e->pre_range = (c >> 6) & 1U;
    e->final_range = (c >> 7) & 1U;
}

static void get_timeouts(const seq_enables_t *e, seq_timeouts_t *t)
{
    t->pre_range_vcsel_pclks = decode_vcsel(rd(PRE_RANGE_CONFIG_VCSEL_PERIOD));
    t->msrc_dss_tcc_mclks = (uint16_t)(rd(MSRC_CONFIG_TIMEOUT_MACROP) + 1U);
    t->msrc_dss_tcc_us = mclks_to_us(t->msrc_dss_tcc_mclks, t->pre_range_vcsel_pclks);

    t->pre_range_mclks = decode_timeout(rd16(PRE_RANGE_CONFIG_TIMEOUT_MACROP_HI));
    t->pre_range_us = mclks_to_us(t->pre_range_mclks, t->pre_range_vcsel_pclks);

    t->final_range_vcsel_pclks = decode_vcsel(rd(FINAL_RANGE_CONFIG_VCSEL_PERIOD));
    t->final_range_mclks = decode_timeout(rd16(FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI));
    if (e->pre_range) {
        t->final_range_mclks -= t->pre_range_mclks;
    }
    t->final_range_us = mclks_to_us(t->final_range_mclks, t->final_range_vcsel_pclks);
}

/* Overheads in microseconds, from the ST API */
#define OVH_START 1910U
#define OVH_END 960U
#define OVH_MSRC 660U
#define OVH_TCC 590U
#define OVH_DSS 690U
#define OVH_PRE 660U
#define OVH_FINAL 550U

static uint32_t compute_budget(void)
{
    seq_enables_t e;
    seq_timeouts_t t;
    get_enables(&e);
    get_timeouts(&e, &t);

    uint32_t b = OVH_START + OVH_END;
    if (e.tcc) {
        b += t.msrc_dss_tcc_us + OVH_TCC;
    }
    if (e.dss) {
        b += 2U * (t.msrc_dss_tcc_us + OVH_DSS);
    } else if (e.msrc) {
        b += t.msrc_dss_tcc_us + OVH_MSRC;
    }
    if (e.pre_range) {
        b += t.pre_range_us + OVH_PRE;
    }
    if (e.final_range) {
        b += t.final_range_us + OVH_FINAL;
    }
    return b;
}

bool vl53l0x_set_timing_budget(uint32_t budget_us)
{
    if (budget_us < 20000U) {
        return false;
    }
    s_ok = true;

    seq_enables_t e;
    seq_timeouts_t t;
    get_enables(&e);
    get_timeouts(&e, &t);

    uint32_t used = OVH_START + OVH_END;
    if (e.tcc) {
        used += t.msrc_dss_tcc_us + OVH_TCC;
    }
    if (e.dss) {
        used += 2U * (t.msrc_dss_tcc_us + OVH_DSS);
    } else if (e.msrc) {
        used += t.msrc_dss_tcc_us + OVH_MSRC;
    }
    if (e.pre_range) {
        used += t.pre_range_us + OVH_PRE;
    }
    if (e.final_range) {
        used += OVH_FINAL;
        if (used > budget_us) {
            return false;
        }
        uint32_t final_mclks = us_to_mclks(budget_us - used, t.final_range_vcsel_pclks);
        if (e.pre_range) {
            final_mclks += t.pre_range_mclks;
        }
        wr16(FINAL_RANGE_CONFIG_TIMEOUT_MACROP_HI, encode_timeout(final_mclks));
        s_budget_us = budget_us;
    }
    return s_ok;
}

uint32_t vl53l0x_get_timing_budget(void)
{
    return s_budget_us;
}

/* ------------------------------------------------------------ init steps */
static bool get_spad_info(uint8_t *count, bool *is_aperture)
{
    wr(0x80, 0x01);
    wr(0xFF, 0x01);
    wr(0x00, 0x00);
    wr(0xFF, 0x06);
    wr(0x83, rd(0x83) | 0x04);
    wr(0xFF, 0x07);
    wr(0x81, 0x01);
    wr(0x80, 0x01);
    wr(0x94, 0x6B);
    wr(0x83, 0x00);

    uint32_t start = millis();
    while (rd(0x83) == 0x00) {
        if (!s_ok || (millis() - start) > TIMEOUT_MS) {
            return false;
        }
    }
    wr(0x83, 0x01);
    uint8_t tmp = rd(0x92);
    *count = tmp & 0x7F;
    *is_aperture = (tmp >> 7) & 0x01;

    wr(0x81, 0x00);
    wr(0xFF, 0x06);
    wr(0x83, rd(0x83) & ~0x04);
    wr(0xFF, 0x01);
    wr(0x00, 0x01);
    wr(0xFF, 0x00);
    wr(0x80, 0x00);
    return s_ok;
}

static bool single_ref_calibration(uint8_t vhv_init_byte)
{
    wr(SYSRANGE_START, 0x01 | vhv_init_byte);
    uint32_t start = millis();
    while ((rd(RESULT_INTERRUPT_STATUS) & 0x07) == 0) {
        if (!s_ok || (millis() - start) > TIMEOUT_MS) {
            return false;
        }
    }
    wr(SYSTEM_INTERRUPT_CLEAR, 0x01);
    wr(SYSRANGE_START, 0x00);
    return s_ok;
}

/* ST "DefaultTuningSettings" (vl53l0x_tuning.h) */
static const reg_pair_t k_tuning[] = {
    {0xFF, 0x01}, {0x00, 0x00}, {0xFF, 0x00}, {0x09, 0x00}, {0x10, 0x00}, {0x11, 0x00},
    {0x24, 0x01}, {0x25, 0xFF}, {0x75, 0x00}, {0xFF, 0x01}, {0x4E, 0x2C}, {0x48, 0x00},
    {0x30, 0x20}, {0xFF, 0x00}, {0x30, 0x09}, {0x54, 0x00}, {0x31, 0x04}, {0x32, 0x03},
    {0x40, 0x83}, {0x46, 0x25}, {0x60, 0x00}, {0x27, 0x00}, {0x50, 0x06}, {0x51, 0x00},
    {0x52, 0x96}, {0x56, 0x08}, {0x57, 0x30}, {0x61, 0x00}, {0x62, 0x00}, {0x64, 0x00},
    {0x65, 0x00}, {0x66, 0xA0}, {0xFF, 0x01}, {0x22, 0x32}, {0x47, 0x14}, {0x49, 0xFF},
    {0x4A, 0x00}, {0xFF, 0x00}, {0x7A, 0x0A}, {0x7B, 0x00}, {0x78, 0x21}, {0xFF, 0x01},
    {0x23, 0x34}, {0x42, 0x00}, {0x44, 0xFF}, {0x45, 0x26}, {0x46, 0x05}, {0x40, 0x40},
    {0x0E, 0x06}, {0x20, 0x1A}, {0x43, 0x40}, {0xFF, 0x00}, {0x34, 0x03}, {0x35, 0x44},
    {0xFF, 0x01}, {0x31, 0x04}, {0x4B, 0x09}, {0x4C, 0x05}, {0x4D, 0x04}, {0xFF, 0x00},
    {0x44, 0x00}, {0x45, 0x20}, {0x47, 0x08}, {0x48, 0x28}, {0x67, 0x00}, {0x70, 0x04},
    {0x71, 0x01}, {0x72, 0xFE}, {0x76, 0x00}, {0x77, 0x00}, {0xFF, 0x01}, {0x0D, 0x01},
    {0xFF, 0x00}, {0x80, 0x01}, {0x01, 0xF8}, {0xFF, 0x01}, {0x8E, 0x01}, {0x00, 0x01},
    {0xFF, 0x00}, {0x80, 0x00},
};

bool vl53l0x_init(void)
{
    s_ok = true;

    if (rd(IDENTIFICATION_MODEL_ID) != 0xEE || !s_ok) {
        return false;
    }

    /* ---- DataInit ---- */
    /* Breakout boards run the sensor I/O at 2.8 V */
    wr(VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV, rd(VHV_CONFIG_PAD_SCL_SDA__EXTSUP_HV) | 0x01);

    /* I2C standard mode */
    wr(0x88, 0x00);
    wr(0x80, 0x01);
    wr(0xFF, 0x01);
    wr(0x00, 0x00);
    s_stop_variable = rd(0x91);
    wr(0x00, 0x01);
    wr(0xFF, 0x00);
    wr(0x80, 0x00);

    /* Disable SIGNAL_RATE_MSRC and SIGNAL_RATE_PRE_RANGE limit checks */
    wr(MSRC_CONFIG_CONTROL, rd(MSRC_CONFIG_CONTROL) | 0x12);

    /* Final range signal rate limit 0.25 MCPS (Q9.7) */
    wr16(FINAL_RANGE_CONFIG_MIN_COUNT_RATE_RTN_LIMIT, (uint16_t)(0.25f * (1 << 7)));
    wr(SYSTEM_SEQUENCE_CONFIG, 0xFF);

    /* ---- StaticInit: reference SPADs ---- */
    uint8_t spad_count;
    bool is_aperture;
    if (!get_spad_info(&spad_count, &is_aperture)) {
        return false;
    }

    uint8_t map[6];
    s_ok &= i2c_read(VL53L0X_ADDR, GLOBAL_CONFIG_SPAD_ENABLES_REF_0, map, sizeof map);

    wr(0xFF, 0x01);
    wr(DYNAMIC_SPAD_REF_EN_START_OFFSET, 0x00);
    wr(DYNAMIC_SPAD_NUM_REQUESTED_REF_SPAD, 0x2C);
    wr(0xFF, 0x00);
    wr(GLOBAL_CONFIG_REF_EN_START_SELECT, 0xB4);

    uint8_t first = is_aperture ? 12 : 0;
    uint8_t enabled = 0;
    for (uint8_t i = 0; i < 48; i++) {
        if (i < first || enabled == spad_count) {
            map[i / 8] &= (uint8_t)~(1U << (i % 8));
        } else if ((map[i / 8] >> (i % 8)) & 0x1U) {
            enabled++;
        }
    }
    s_ok &= i2c_write(VL53L0X_ADDR, GLOBAL_CONFIG_SPAD_ENABLES_REF_0, map, sizeof map);

    /* ---- Tuning settings ---- */
    wr_table(k_tuning, sizeof k_tuning / sizeof k_tuning[0]);

    /* Interrupt: new sample ready, active low */
    wr(SYSTEM_INTERRUPT_CONFIG_GPIO, 0x04);
    wr(GPIO_HV_MUX_ACTIVE_HIGH, rd(GPIO_HV_MUX_ACTIVE_HIGH) & ~0x10);
    wr(SYSTEM_INTERRUPT_CLEAR, 0x01);

    s_budget_us = compute_budget();

    /* Disable MSRC and TCC by default */
    wr(SYSTEM_SEQUENCE_CONFIG, 0xE8);
    /* Recalculate timing budget for the new sequence */
    if (!vl53l0x_set_timing_budget(s_budget_us)) {
        return false;
    }

    /* ---- Reference calibration ---- */
    wr(SYSTEM_SEQUENCE_CONFIG, 0x01);
    if (!single_ref_calibration(0x40)) { /* VHV */
        return false;
    }
    wr(SYSTEM_SEQUENCE_CONFIG, 0x02);
    if (!single_ref_calibration(0x00)) { /* phase */
        return false;
    }
    wr(SYSTEM_SEQUENCE_CONFIG, 0xE8);

    return s_ok;
}

bool vl53l0x_start_continuous(uint32_t period_ms)
{
    s_ok = true;
    wr(0x80, 0x01);
    wr(0xFF, 0x01);
    wr(0x00, 0x00);
    wr(0x91, s_stop_variable);
    wr(0x00, 0x01);
    wr(0xFF, 0x00);
    wr(0x80, 0x00);

    if (period_ms != 0) {
        uint16_t osc = rd16(OSC_CALIBRATE_VAL);
        if (osc != 0) {
            period_ms *= osc;
        }
        wr32(SYSTEM_INTERMEASUREMENT_PERIOD, period_ms);
        wr(SYSRANGE_START, 0x04); /* timed mode */
    } else {
        wr(SYSRANGE_START, 0x02); /* back-to-back mode */
    }
    return s_ok;
}

bool vl53l0x_stop_continuous(void)
{
    s_ok = true;
    wr(SYSRANGE_START, 0x01);
    wr(0xFF, 0x01);
    wr(0x00, 0x00);
    wr(0x91, 0x00);
    wr(0x00, 0x01);
    wr(0xFF, 0x00);
    return s_ok;
}

/* Device range status codes (RESULT_RANGE_STATUS bits 6:3). 1-3 are laser
 * (VCSEL) or VHV hardware faults; 11 is a completed measurement. The rest
 * mean the sensor saw nothing it could range (no target, weak signal,
 * phase or sigma check failed). */
#define STATUS_HW_FAULT_FIRST  1U
#define STATUS_HW_FAULT_LAST   3U
#define STATUS_RANGE_COMPLETE  11U

static bool is_hardware_fault(uint8_t status)
{
    return status >= STATUS_HW_FAULT_FIRST && status <= STATUS_HW_FAULT_LAST;
}

/* True when the reading means "nothing ahead" rather than an obstacle. */
static bool sees_nothing(const vl53l0x_result_t *r)
{
    if (r->status != STATUS_RANGE_COMPLETE) {
        return true;                            /* no usable return at all */
    }
    if (r->range_mm >= VL53L0X_OUT_OF_RANGE) {
        return true;                            /* "out of range" marker */
    }
    /* A real close object reflects strongly; a weak close echo is stray
     * light from the table or chassis (it shows up as 0-30 mm). */
    return r->range_mm < VL53L0X_NEAR_MM && r->signal < VL53L0X_NEAR_MIN_SIGNAL;
}

bool vl53l0x_poll(vl53l0x_result_t *out)
{
    uint8_t irq = 0;
    if (!i2c_read_u8(VL53L0X_ADDR, RESULT_INTERRUPT_STATUS, &irq) || (irq & 0x07) == 0) {
        return false;
    }

    /* RESULT_RANGE_STATUS block: [0] status, [6..7] signal rate,
     * [8..9] ambient rate, [10..11] range in mm. */
    uint8_t buf[12];
    if (!i2c_read(VL53L0X_ADDR, RESULT_RANGE_STATUS, buf, sizeof buf)) {
        return false;
    }
    i2c_write_u8(VL53L0X_ADDR, SYSTEM_INTERRUPT_CLEAR, 0x01);

    out->status   = (buf[0] >> 3) & 0x0F;
    out->signal   = (uint16_t)((buf[6] << 8) | buf[7]);
    out->ambient  = (uint16_t)((buf[8] << 8) | buf[9]);
    out->range_mm = (uint16_t)((buf[10] << 8) | buf[11]);

    if (is_hardware_fault(out->status)) {
        out->clear = false;
        out->valid = false;
    } else if (sees_nothing(out)) {
        /* Report an open path as a valid, very far reading so every
         * "obstacle too close" check passes without special cases. */
        out->clear = true;
        out->valid = true;
        out->range_mm = VL53L0X_OUT_OF_RANGE;
    } else {
        out->clear = false;
        out->valid = true;
    }
    return true;
}
