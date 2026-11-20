/**
 ******************************************************************************
 * @file           : uart2.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : UART serial communication between STM32 and ESP32
 ******************************************************************************
 * @attention
 *
 * Header file for function declarations for STM32 and ESP32 UART communication
 *
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef UART2_H_
#define UART2_H_

#include <stdint.h>
#include "stm32f4xx.h"

void UART1_Init(void);
uint8_t UART1_Read(void);
void UART1_Write(uint8_t data);

#endif /* UART_H_ */
