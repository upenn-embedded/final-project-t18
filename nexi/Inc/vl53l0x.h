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

#define VL53L0X_ADDR        0x29U   /* 7-bit default address */
#define VL53L0X_OUT_OF_RANGE 8190U  /* reading reported when nothing is in range */

typedef struct {
    uint16_t range_mm;
    uint8_t status;   /* device range status, 11 = valid measurement */
    bool valid;       /* status == 11 and range_mm < VL53L0X_OUT_OF_RANGE */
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
