/**
 ******************************************************************************
 * @file           : vl53l0x.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : VL53L0X time-of-flight sensor driver
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef VL53L0X_H
#define VL53L0X_H

#include <stdbool.h>
#include <stdint.h>

#define VL53L0X_ADDR         0x29U  /* 7-bit default address */

/* range_mm value used for "nothing ahead" (also the sensor's own marker). */
#define VL53L0X_OUT_OF_RANGE 8190U

/* Stray-echo filter. A real object closer than VL53L0X_NEAR_MM reflects
 * strongly, since signal falls off as 1/d^2. A closer reading with a weaker
 * signal is a stray echo from the table or chassis and counts as clear.
 * Measured 2026-12-03: stray echo 0-33 mm at ~84 (0.65 MCPS), hand at
 * 10 cm ~2900 (22.6 MCPS), wall at 40 cm ~140 (1.1 MCPS). */
#define VL53L0X_NEAR_MM          200U
#define VL53L0X_NEAR_MIN_SIGNAL  160U   /* 1.25 MCPS, 9.7 fixed point */

typedef struct {
    uint16_t range_mm;  /* mm; VL53L0X_OUT_OF_RANGE when clear */
    uint8_t  status;    /* raw device status, 11 = measurement complete */
    uint16_t signal;    /* return signal rate, MCPS in 9.7 fixed point */
    uint16_t ambient;   /* ambient light rate, MCPS in 9.7 fixed point */
    bool     valid;     /* safe to use: a real distance, or clear */
    bool     clear;     /* nothing ahead within sensor range */
} vl53l0x_result_t;

/* Full init: data init, static init, reference SPAD setup, tuning settings,
 * VHV + phase calibration. Returns false if the sensor does not respond. */
bool vl53l0x_init(void);

/* Measurement timing budget in microseconds (>= 20000). Default ~33 ms. */
bool vl53l0x_set_timing_budget(uint32_t budget_us);
uint32_t vl53l0x_get_timing_budget(void);

/* Continuous timed mode: one measurement every period_ms (0 = back-to-back). */
bool vl53l0x_start_continuous(uint32_t period_ms);
bool vl53l0x_stop_continuous(void);

/* Non-blocking: returns true and fills *out if a new sample is ready. */
bool vl53l0x_poll(vl53l0x_result_t *out);

#endif
