#include "uart.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830)
#define RCC_APB2ENR   (*(volatile uint32_t *)0x40023844)

#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR     (*(volatile uint32_t *)0x40020014)
#define GPIOA_AFRH    (*(volatile uint32_t *)0x40020024)

#define USART1_SR     (*(volatile uint32_t *)0x40011000)
#define USART1_DR     (*(volatile uint32_t *)0x40011004)
#define USART1_BRR    (*(volatile uint32_t *)0x40011008)
#define USART1_CR1    (*(volatile uint32_t *)0x4001100C)

void UART1_Init(void) {
    // Enable clocks (RCC) for GPIOA (bit 0) and USART1 (bit 4)
    RCC_AHB1ENR |= (1U << 0);
    RCC_APB2ENR |= (1U << 4);

    // Configure PA9 (bits 18-19) and PA10 (bits 20-21) in Alternate Function mode (0b10)
    GPIOA_MODER &= ~((3U << 18) | (3U << 20)); // Put both in 0
    GPIOA_MODER |=  ((2U << 18) | (2U << 20)); // Assign AF mode

    // Assign AF7 (0b0111) in AFRH for PA9 (bits 4-7) and PA10 (bits 8-11)
    GPIOA_AFRH &= ~((0xFU << 4) | (0xFU << 8)); // Clear bits
    GPIOA_AFRH |=  ((7U << 4)   | (7U << 8));   // Assign AF7 (USART1)

    // Configure baud rate to 115200 bps (16 MHz APB2 clock -> Mantissa = 8, Fraction = 11)
    USART1_BRR = (8U << 4) | (11U << 0);

    // Enable UART (UE: bit 13), Transmitter (TE: bit 3), and Receiver (RE: bit 2)
    USART1_CR1 |= (1U << 13) | (1U << 3) | (1U << 2);
}

// Receive a single byte from the ESP32
uint8_t UART1_Read(void) {
    // Wait until RXNE (bit 5) or ORE (bit 3) is set
    while (!(USART1_SR & ((1U << 5) | (1U << 3))));

    // Reading DR after reading SR automatically clears both RXNE and ORE flags
    return (uint8_t)(USART1_DR & 0xFF);
}

// Send a single byte to the ESP32
void UART1_Write(uint8_t data) {
    // Wait until TXE (bit 7) flag is set
    while (!(USART1_SR & (1U << 7)));
    USART1_DR = data;
}
