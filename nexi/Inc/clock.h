/**
 ******************************************************************************
 * @file           : clock.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : System clock tree (100 MHz) and SysTick time base
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef CLOCK_H
#define CLOCK_H

#include <stdint.h>

/* HSI 16 MHz -> PLL -> SYSCLK 100 MHz, AHB 100 MHz, APB1 50 MHz, APB2 100 MHz */
void clock_init(void);

/* SysTick 1 kHz time base */
void systick_init(void);
/* Application hook called in the SysTick interrupt. Keep it non-blocking. */
void systick_app_tick(uint32_t now);
uint32_t millis(void);
uint32_t micros(void);
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);

#endif
