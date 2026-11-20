#include <stdint.h>
#include "uart2.h"

int main(void)
{
    UART1_Init();

    // Configure PA5 and PA6 as Outputs (0b01)
    GPIOA->MODER &= ~(GPIO_MODER_MODER5 | GPIO_MODER_MODER6); // pins to 0
    GPIOA->MODER |=  (GPIO_MODER_MODER5_0 | GPIO_MODER_MODER6_0); // pins as outputs


    while (1) {
        uint8_t comand = UART1_Read();

        switch (comand) {
        	case 0: // STOP (Turn both LEDs OFF -> LOW)
        		GPIOA->ODR &= ~(GPIO_ODR_OD6 | GPIO_ODR_OD5);
                break;

            case 1: // FORWARD (Turn both LEDs ON -> HIGH)
            case 2: // BACKWARD (Turn both LEDs ON -> HIGH)
                 GPIOA->ODR |= (GPIO_ODR_OD6 | GPIO_ODR_OD5);
                 break;

            case 3: // LEFT (Right Motor PA7 ON, Left Motor PA6 OFF)
                 GPIOA->ODR &= ~GPIO_ODR_OD6; // Left OFF (LOW)
                 GPIOA->ODR |=  GPIO_ODR_OD5; // Right ON (HIGH)
                 break;

            case 4: // RIGHT (Left Motor PA6 ON, Right Motor PA7 OFF)
                 GPIOA->ODR |=  GPIO_ODR_OD6; // Left ON (HIGH)
                 GPIOA->ODR &= ~GPIO_ODR_OD5; // Right OFF (LOW)
                 break;

            default:
                 break;
        }
    }
}
