#include <stdint.h>
#include "uart.h"

// Register addresses for STM32F411RE
#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000)
#define GPIOA_ODR     (*(volatile uint32_t *)0x40020014)

int main(void)
{
    UART1_Init();

    // Configure PA5 and PA6 as Outputs (0b01 on bits 10-11)
    GPIOA_MODER &= ~((3U << 10) | (3U << 12)); // pins to 0
    GPIOA_MODER |=  ((1U << 10) | (1U << 12)); // pins as outputs


    while (1) {
        uint8_t comand = UART1_Read();

        switch (comand) {
        	case 0: // STOP (Turn both LEDs OFF -> LOW)
        		GPIOA_ODR &= ~((1U << 6) | (1U << 5));
                break;

            case 1: // FORWARD (Turn both LEDs ON -> HIGH)
            case 2: // BACKWARD (Turn both LEDs ON -> HIGH)
                 GPIOA_ODR |= (1U << 6) | (1U << 5);
                 break;

            case 3: // LEFT (Right Motor PA7 ON, Left Motor PA6 OFF)
                 GPIOA_ODR &= ~(1U << 6); // Left OFF (LOW)
                 GPIOA_ODR |=  (1U << 5); // Right ON (HIGH)
                 break;

            case 4: // RIGHT (Left Motor PA6 ON, Right Motor PA7 OFF)
                 GPIOA_ODR |=  (1U << 6); // Left ON (HIGH)
                 GPIOA_ODR &= ~(1U << 5); // Right OFF (LOW)
                 break;

            default:
                 break;
        }
    }
}
