/**
 ******************************************************************************
 * @file           : clock.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : System clock tree (100 MHz) and SysTick time base
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "clock.h"
#include "board.h"

static volatile uint32_t s_ms;

void clock_init(void)
{
    /* Power interface clock + voltage scale 1 (required for 100 MHz) */
    RCC->APB1ENR |= RCC_APB1ENR_PWREN;
    (void)RCC->APB1ENR;
    PWR->CR |= PWR_CR_VOS;

    /* HSI is on after reset; make sure it is ready */
    RCC->CR |= RCC_CR_HSION;
    while (!(RCC->CR & RCC_CR_HSIRDY)) {
    }

    /* PLL: VCO_in = 16 MHz / 16 = 1 MHz, VCO = 1 MHz * 400 = 400 MHz,
     * SYSCLK = 400 / 4 = 100 MHz, PLL48 = 400 / 9 = 44 MHz (USB unused) */
    RCC->CR &= ~RCC_CR_PLLON;
    while (RCC->CR & RCC_CR_PLLRDY) {
    }
    RCC->PLLCFGR = (16U << RCC_PLLCFGR_PLLM_Pos) |
                   (400U << RCC_PLLCFGR_PLLN_Pos) |
                   (1U << RCC_PLLCFGR_PLLP_Pos) |    /* 01 -> /4 */
                   RCC_PLLCFGR_PLLSRC_HSI |
                   (9U << RCC_PLLCFGR_PLLQ_Pos);
    RCC->CR |= RCC_CR_PLLON;
    while (!(RCC->CR & RCC_CR_PLLRDY)) {
    }

    /* Flash: 3 wait states @ 100 MHz / 3.3 V, enable caches + prefetch */
    FLASH->ACR = FLASH_ACR_LATENCY_3WS | FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN;
    while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_3WS) {
    }

    /* AHB /1, APB1 /2 (max 50 MHz), APB2 /1 */
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2)) |
                RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1;

    /* Switch SYSCLK to PLL */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW) | RCC_CFGR_SW_PLL;
    while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
    }

    SystemCoreClock = SYSCLK_HZ;
}

void systick_init(void)
{
    SysTick->LOAD = (SYSCLK_HZ / 1000U) - 1U;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
    NVIC_SetPriority(SysTick_IRQn, 0);
}

__WEAK void systick_app_tick(uint32_t now)
{
    (void)now;
}

void SysTick_Handler(void)
{
    s_ms++;
    systick_app_tick(s_ms);
}

uint32_t millis(void)
{
    return s_ms;
}

uint32_t micros(void)
{
    uint32_t ms, val;
    do {
        ms = s_ms;
        val = SysTick->VAL;
    } while (ms != s_ms);
    /* SysTick counts down from LOAD */
    return ms * 1000U + ((SysTick->LOAD - val) / (SYSCLK_HZ / 1000000U));
}

void delay_ms(uint32_t ms)
{
    uint32_t start = millis();
    while ((millis() - start) < ms) {
    }
}

void delay_us(uint32_t us)
{
    uint32_t start = micros();
    while ((micros() - start) < us) {
    }
}
