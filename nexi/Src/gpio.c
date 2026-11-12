/**
 ******************************************************************************
 * @file           : gpio.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : GPIO configuration helpers (register level)
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "gpio.h"

static void gpio_clock_enable(GPIO_TypeDef *port)
{
    if (port == GPIOA) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    } else if (port == GPIOB) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    } else if (port == GPIOC) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    } else if (port == GPIOD) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
    } else if (port == GPIOH) {
        RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;
    }
    (void)RCC->AHB1ENR; /* short delay after enabling the clock */
}

void gpio_config(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode, gpio_otype_t otype,
                 gpio_pull_t pull, gpio_speed_t speed, uint8_t af)
{
    gpio_clock_enable(port);

    const uint32_t pos2 = pin * 2U;

    if (mode == GPIO_MODE_AF) {
        volatile uint32_t *afr = &port->AFR[pin >> 3];
        const uint32_t pos4 = (pin & 7U) * 4U;
        *afr = (*afr & ~(0xFUL << pos4)) | ((uint32_t)(af & 0xFU) << pos4);
    }

    port->OTYPER = (port->OTYPER & ~(1UL << pin)) | ((uint32_t)otype << pin);
    port->OSPEEDR = (port->OSPEEDR & ~(3UL << pos2)) | ((uint32_t)speed << pos2);
    port->PUPDR = (port->PUPDR & ~(3UL << pos2)) | ((uint32_t)pull << pos2);
    port->MODER = (port->MODER & ~(3UL << pos2)) | ((uint32_t)mode << pos2);
}

void gpio_output(GPIO_TypeDef *port, uint8_t pin)
{
    gpio_config(port, pin, GPIO_MODE_OUT, GPIO_PUSHPULL, GPIO_NOPULL, GPIO_SPEED_MED, 0);
    gpio_write(port, pin, false);
}
