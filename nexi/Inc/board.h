/**
 ******************************************************************************
 * @file           : board.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : NEXI pin map and board-level constants (NUCLEO-F411RE)
 ******************************************************************************
 * @attention
 *
 * All peripheral assignments live here so wiring changes only touch one file.
 * Arduino header names (Dx/Ax) are given in comments for breadboard wiring.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef BOARD_H
#define BOARD_H

#include "stm32f4xx.h"

/* ---------------- Clocks ---------------- */
#define SYSCLK_HZ        100000000UL   /* HSI -> PLL -> 100 MHz              */
#define APB1_HZ          50000000UL    /* I2C1, SPI2, USART2, TIM2 bus       */
#define APB1_TIMER_HZ    100000000UL   /* APB1 prescaler != 1 -> timers x2   */
#define APB2_HZ          100000000UL

/* ---------------- Debug UART (ST-Link virtual COM port) ---------------- */
/* USART2: PA2 = TX, PA3 = RX (AF7) */
#define DEBUG_UART_BAUD  115200UL

/* ---------------- On-board ---------------- */
#define LED_PORT         GPIOA         /* LD2, green user LED (D13)          */
#define LED_PIN          5

/* ---------------- I2C1: VL53L0X + LSM6DSO (shared bus) ---------------- */
/* PB8 = SCL (D15), PB9 = SDA (D14), AF4, open-drain */
#define I2C_SPEED_HZ     100000UL      /* 100 kHz standard mode              */

/* ---------------- SPI2: ST7735R LCD ---------------- */
/* The LCD pins are defined in Inc/ST7735.h, which keeps the Lab 4 layout:
 * PB13 SCK, PB15 MOSI, PB12 CS, PB14 DC, PB1 RST, PB10 LITE (TIM2_CH3 PWM). */

/* ---------------- ADC1 ---------------- */
#define LDR_ADC_PORT     GPIOA         /* photoresistor divider (A0)         */
#define LDR_ADC_PIN      0
#define LDR_ADC_CH       0

/* ---------------- Scope test points (timing validation) ---------------- */
#define TP_TOF_PORT      GPIOC         /* toggles on every ToF sample        */
#define TP_TOF_PIN       8
#define TP_LCD_PORT      GPIOC         /* toggles on every LCD distance draw */
#define TP_LCD_PIN       9

/* ---------------- Motor: TB6612FNG (Sprint #2) ---------------- */
/* TIM3_CH1 PA6 = D12, TIM3_CH2 PA7 = D11, AF2. */
#define MOTOR_PWM_HZ          20000UL
#define MOTOR_PWMA_PIN        6
#define MOTOR_PWMB_PIN        7
/* PC0/PC1: CN7-38/CN7-36 (confirm solder bridges SB51/SB56). */
/* PC2/PC3: CN7-35/CN7-37; PC4: CN10-34. */
#define MOTOR_AIN1_PORT       GPIOC
#define MOTOR_AIN1_PIN        0
#define MOTOR_AIN2_PORT       GPIOC
#define MOTOR_AIN2_PIN        1
#define MOTOR_BIN1_PORT       GPIOC
#define MOTOR_BIN1_PIN        2
#define MOTOR_BIN2_PORT       GPIOC
#define MOTOR_BIN2_PIN        3
#define MOTOR_STBY_PORT       GPIOC
#define MOTOR_STBY_PIN        4
/* If a mirrored motor turns backward for a positive command, change 0 -> 1. */
#define MOTOR_LEFT_REVERSE    0   /* floor test 2026-12-03: 0/0 is correct */
#define MOTOR_RIGHT_REVERSE   0
/* Straight-line balance: PWM gain per wheel, in percent of the command.
 * The right motor is faster, so it is scaled down rather than pushing the
 * left past 100 % at high speed. Floor test 2026-12-03: left:right = 50:40
 * drives straight, so the right wheel runs at 80 %. Applies to every mode. */
#define MOTOR_LEFT_GAIN_PCT   100
#define MOTOR_RIGHT_GAIN_PCT  80

/* ---------------- ESP32 Feather UART (3.3 V, 8N1, AF8) ---------------- */
#define ESP_UART_BAUD         115200UL
#define ESP_UART_TX_PIN       6       /* PC6, CN10 pin 4 */
#define ESP_UART_RX_PIN       7       /* PC7, Arduino D9 */

/* ---------------- QRE1113 downward IR edge sensors (ADC1) ---------------- */
#define EDGE_LEFT_PORT        GPIOA    /* A2 */
#define EDGE_LEFT_PIN         4
#define EDGE_LEFT_CH          4
#define EDGE_RIGHT_PORT       GPIOB    /* A3 */
#define EDGE_RIGHT_PIN        0
#define EDGE_RIGHT_CH         8

/* ---------------- Reserved for later sprints ---------------- */
/* Servo (SG92R): TIM4_CH1 PB6, 50 Hz                                    */
/* Battery voltage divider: ADC1 IN1 (PA1)                               */
/* Buzzer: TIM1_CH1 PA8 (D7), not working yet                            */

#endif /* BOARD_H */
