/*
 * uart.h
 *
 *  Created on: Nov 13, 2026
 *      Author: SauNegron15
 */

#ifndef UART_H_
#define UART_H_

#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830)
#define RCC_APB2ENR   (*(volatile uint32_t *)0x40023844)

#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR     (*(volatile uint32_t *)0x40020014)
#define GPIOA_AFRH    (*(volatile uint32_t *)0x40020024)

#define USART1_SR     (*(volatile uint32_t *)0x40011000)
#define USART1_DR     (*(volatile uint32_t *)0x40011004)
#define USART1_BRR    (*(volatile uint32_t *)0x40011008)
#define USART1_CR1    (*(volatile uint32_t *)0x4001100C)

void UART1_Init(void);
uint8_t UART1_Read(void);
void UART1_Write(uint8_t data);

#endif /* UART_H_ */





