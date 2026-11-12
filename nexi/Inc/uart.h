/**
 ******************************************************************************
 * @file           : uart.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : USART2 driver and printf() retarget
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef UART_H
#define UART_H

#include <stdbool.h>
#include <stdint.h>

/* USART2 on the ST-Link virtual COM port. printf() is retargeted here. */
void uart_init(uint32_t baud);
void uart_putc(char c);
void uart_puts(const char *s);

/* Non-blocking: returns true and stores the byte if one was received. */
bool uart_getc(char *c);

#endif
