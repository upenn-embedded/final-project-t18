/**
 ******************************************************************************
 * @file           : adc.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : ADC1 single conversion driver (register level)
 ******************************************************************************
 * @attention
 *
 * ADCCLK = APB2 / 4 = 25 MHz (max 36 MHz). 84-cycle sample time for the
 * high-impedance photoresistor / battery dividers.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "adc.h"
#include "board.h"
#include "gpio.h"

void adc_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    (void)RCC->APB2ENR;

    ADC->CCR = (ADC->CCR & ~ADC_CCR_ADCPRE) | ADC_CCR_ADCPRE_0; /* PCLK2 / 4 */
    ADC1->CR1 = 0;          /* 12-bit, no scan */
    ADC1->CR2 = 0;          /* single conversion, right aligned */
    ADC1->SQR1 = 0;         /* 1 conversion in the regular sequence */

    /* 84 cycles (code 100b) on every channel 0..18 */
    ADC1->SMPR2 = 0x24924924U; /* channels 0..9  */
    ADC1->SMPR1 = 0x04924924U; /* channels 10..18 */

    ADC1->CR2 |= ADC_CR2_ADON;
}

void adc_enable_pin(GPIO_TypeDef *port, uint8_t pin)
{
    gpio_config(port, pin, GPIO_MODE_ANALOG, GPIO_PUSHPULL, GPIO_NOPULL, GPIO_SPEED_LOW, 0);
}

uint16_t adc_read(uint8_t channel)
{
    ADC1->SQR3 = channel & 0x1FU;
    ADC1->SR = 0;
    ADC1->CR2 |= ADC_CR2_SWSTART;
    while (!(ADC1->SR & ADC_SR_EOC)) {
    }
    return (uint16_t)ADC1->DR;
}

uint16_t adc_read_avg(uint8_t channel, uint8_t n)
{
    uint32_t sum = 0;
    if (n == 0) {
        n = 1;
    }
    for (uint8_t i = 0; i < n; i++) {
        sum += adc_read(channel);
    }
    return (uint16_t)(sum / n);
}
