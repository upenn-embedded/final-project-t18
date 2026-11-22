/**
 ******************************************************************************
 * @file           : edge.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : Two downward QTR-HD-01A IR sensors for table-edge detection
 ******************************************************************************
 * @attention
 *
 * Left sensor: PA4 = ADC1_IN4 (A2). Right sensor: PB0 = ADC1_IN8 (A3).
 * Requires adc_init() first.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "edge.h"
#include "adc.h"
#include "board.h"

static edge_state_t s_edge;

void edge_init(void)
{
    adc_enable_pin(EDGE_LEFT_PORT, EDGE_LEFT_PIN);
    adc_enable_pin(EDGE_RIGHT_PORT, EDGE_RIGHT_PIN);
    edge_update();
}

static bool threshold(bool was_edge, uint16_t adc)
{
    return was_edge ? (adc > EDGE_OFF_ADC) : (adc > EDGE_ON_ADC);
}

bool edge_update(void)
{
    bool old_left = s_edge.left, old_right = s_edge.right;

    s_edge.left_adc = adc_read_avg(EDGE_LEFT_CH, 2);
    s_edge.right_adc = adc_read_avg(EDGE_RIGHT_CH, 2);
    s_edge.left = threshold(s_edge.left, s_edge.left_adc);
    s_edge.right = threshold(s_edge.right, s_edge.right_adc);

    return s_edge.left != old_left || s_edge.right != old_right;
}

const edge_state_t *edge_state(void)
{
    return &s_edge;
}
