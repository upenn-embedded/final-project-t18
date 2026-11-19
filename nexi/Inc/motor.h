/**
 ******************************************************************************
 * @file           : motor.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : TB6612FNG dual DC motor driver (TIM3 PWM + GPIO)
 ******************************************************************************
 */
#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

/* Initialize with both motors stopped. Requires clock_init() first. */
void motor_init(void);

/* Signed percent (-100..100). Positive is nominal forward. 0 is short brake. */
void motor_drive(int16_t left_percent, int16_t right_percent);

/* Immediately request short brake on both channels (STBY remains HIGH). */
void motor_brake(void);

/* Disconnect H-bridges logically: high-impedance standby, not braking. */
void motor_standby(void);

/* Last requested commands, for UART diagnostics. */
int16_t motor_left_command(void);
int16_t motor_right_command(void);

#endif /* MOTOR_H */
