/**
 ******************************************************************************
 * @file           : gpio.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : GPIO configuration helpers (register level)
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef GPIO_H
#define GPIO_H

#include "stm32f4xx.h"
#include <stdbool.h>

typedef enum { GPIO_MODE_IN = 0, GPIO_MODE_OUT = 1, GPIO_MODE_AF = 2, GPIO_MODE_ANALOG = 3 } gpio_mode_t;
typedef enum { GPIO_PUSHPULL = 0, GPIO_OPENDRAIN = 1 } gpio_otype_t;
typedef enum { GPIO_NOPULL = 0, GPIO_PULLUP = 1, GPIO_PULLDOWN = 2 } gpio_pull_t;
typedef enum { GPIO_SPEED_LOW = 0, GPIO_SPEED_MED = 1, GPIO_SPEED_FAST = 2, GPIO_SPEED_HIGH = 3 } gpio_speed_t;

/* Enables the port clock and configures one pin. af is ignored unless mode == GPIO_MODE_AF. */
void gpio_config(GPIO_TypeDef *port, uint8_t pin, gpio_mode_t mode, gpio_otype_t otype,
                 gpio_pull_t pull, gpio_speed_t speed, uint8_t af);

/* Shorthand for a push-pull output, initial level low */
void gpio_output(GPIO_TypeDef *port, uint8_t pin);

static inline void gpio_write(GPIO_TypeDef *port, uint8_t pin, bool high)
{
    port->BSRR = high ? (1UL << pin) : (1UL << (pin + 16U));
}

static inline void gpio_toggle(GPIO_TypeDef *port, uint8_t pin)
{
    port->ODR ^= (1UL << pin);
}

static inline bool gpio_read(GPIO_TypeDef *port, uint8_t pin)
{
    return (port->IDR >> pin) & 1U;
}

#endif
