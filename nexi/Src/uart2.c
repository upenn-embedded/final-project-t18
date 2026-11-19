/**
 ******************************************************************************
 * @file           : uart2.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : UART serial communication between STM32 and ESP32
 ******************************************************************************
 * @attention
 *
 * Source file with all the functions and content for UART communication between
 * both MCUs.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */
#include "uart2.h"

void UART1_Init(void) {
    // Enable clocks (RCC) for GPIOA and USART1
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    // Configure PA9 and PA10 in Alternate Function mode (0b10)
    GPIOA->MODER &= ~(GPIO_MODER_MODER9 | GPIO_MODER_MODER10); // Put both in 0
    GPIOA->MODER |=  (GPIO_MODER_MODER9_1 | GPIO_MODER_MODER10_1); // Assign AF mode

    // Assign AF7 (0b0111) in AFRH (AFR[1]) for PA9 and PA10
    GPIOA->AFR[1] &= ~(GPIO_AFRH_AFSEL9 | GPIO_AFRH_AFSEL10); // Clear bits
    GPIOA->AFR[1] |=  ((7U << GPIO_AFRH_AFSEL9_Pos) | (7U << GPIO_AFRH_AFSEL10_Pos)); // Assign AF7 (USART1)

    // Configure baud rate to 115200 bps (16 MHz APB2 clock -> Mantissa = 8, Fraction = 11)
    USART1->BRR = (8U << USART_BRR_DIV_Mantissa_Pos) | (11U << USART_BRR_DIV_Fraction_Pos);

    // Enable UART (UE), Transmitter (TE), and Receiver (RE)
    USART1->CR1 |= USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

// Receive a single byte from the ESP32
uint8_t UART1_Read(void) {
    // Wait until RXNE or ORE is set
    while (!(USART1->SR & (USART_SR_RXNE | USART_SR_ORE)));

    // Reading DR after reading SR automatically clears both RXNE and ORE flags
    return (uint8_t)(USART1->DR & USART_DR_DR);
}

// Send a single byte to the ESP32
void UART1_Write(uint8_t data) {
    // Wait until TXE flag is set
    while (!(USART1->SR & USART_SR_TXE));
    USART1->DR = data;
}

