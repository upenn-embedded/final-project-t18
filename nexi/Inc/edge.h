/**
 ******************************************************************************
 * @file           : edge.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : Two downward QTR-HD-01A IR sensors for table-edge detection
 ******************************************************************************
 * @attention
 *
 * The QTR-HD-01A analog output is low over a reflective surface and rises
 * toward 3.3 V when there is nothing below the sensor (table edge).
 * Use the "edge" console command to read the raw values over the table and
 * over the edge (HRS-06), then adjust the thresholds below.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef EDGE_H
#define EDGE_H

#include <stdbool.h>
#include <stdint.h>

#define EDGE_ON_ADC   3000U /* above this (of 4095) -> edge                 */
#define EDGE_OFF_ADC  2500U /* below this -> table again (hysteresis)       */

typedef struct {
    uint16_t left_adc, right_adc;
    bool left, right; /* true = no table below that sensor */
} edge_state_t;

void edge_init(void);

/* Reads both sensors. Returns true if either edge flag changed. */
bool edge_update(void);

const edge_state_t *edge_state(void);

static inline bool edge_any(const edge_state_t *e)
{
    return e->left || e->right;
}

#endif /* EDGE_H */
