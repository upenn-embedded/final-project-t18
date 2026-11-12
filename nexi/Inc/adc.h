/**
 ******************************************************************************
 * @file           : adc.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : ADC1 single conversion driver (register level)
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef ADC_H
#define ADC_H

#include "stm32f4xx.h"
#include <stdint.h>

/* ADC1, 12-bit, single software-triggered conversions. */
void adc_init(void);
/* Configures the GPIO as analog; call once per channel used. */
void adc_enable_pin(GPIO_TypeDef *port, uint8_t pin);
uint16_t adc_read(uint8_t channel);
/* Average of n conversions */
uint16_t adc_read_avg(uint8_t channel, uint8_t n);

#endif
