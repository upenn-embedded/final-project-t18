/**
 ******************************************************************************
 * @file           : system_stm32f4xx.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : CMSIS system file: SystemInit (FPU enable)
 ******************************************************************************
 * @attention
 *
 * Called from the startup code before main(). Only enables the FPU; the
 * clock tree is configured later by clock_init() so it stays readable.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "stm32f4xx.h"

uint32_t SystemCoreClock = 16000000UL; /* HSI after reset */

const uint8_t AHBPrescTable[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 6, 7, 8, 9};
const uint8_t APBPrescTable[8] = {0, 0, 0, 0, 1, 2, 3, 4};

void SystemInit(void)
{
    /* Full access to CP10/CP11 (single-precision FPU) */
    SCB->CPACR |= (3UL << 20) | (3UL << 22);
    __DSB();
    __ISB();
}

void SystemCoreClockUpdate(void)
{
    /* Not needed: clock_init() writes SystemCoreClock directly. */
}
