/**
 ******************************************************************************
 * @file           : uart.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : USART2 driver and printf() retarget
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "uart.h"
#include "board.h"
#include "gpio.h"

void uart_init(uint32_t baud)
{
    gpio_config(GPIOA, 2, GPIO_MODE_AF, GPIO_PUSHPULL, GPIO_NOPULL, GPIO_SPEED_HIGH, 7); /* TX */
    gpio_config(GPIOA, 3, GPIO_MODE_AF, GPIO_PUSHPULL, GPIO_PULLUP, GPIO_SPEED_HIGH, 7); /* RX */

    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;
    (void)RCC->APB1ENR;

    USART2->CR1 = 0;
    /* Oversampling by 16: BRR = fck / baud (rounded) */
    USART2->BRR = (APB1_HZ + baud / 2U) / baud;
    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

void uart_putc(char c)
{
    while (!(USART2->SR & USART_SR_TXE)) {
    }
    USART2->DR = (uint8_t)c;
}

void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n') {
            uart_putc('\r');
        }
        uart_putc(*s++);
    }
}

bool uart_getc(char *c)
{
    if (USART2->SR & USART_SR_ORE) {
        (void)USART2->DR; /* clear overrun */
    }
    if (USART2->SR & USART_SR_RXNE) {
        *c = (char)USART2->DR;
        return true;
    }
    return false;
}

/* newlib hook used by printf/puts */
int _write(int fd, const char *buf, int len)
{
    (void)fd;
    for (int i = 0; i < len; i++) {
        if (buf[i] == '\n') {
            uart_putc('\r');
        }
        uart_putc(buf[i]);
    }
    return len;
}
