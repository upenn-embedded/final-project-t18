/**
 ******************************************************************************
 * @file           : i2c.h
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : I2C1 master driver, polling (register level)
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#ifndef I2C_H
#define I2C_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* I2C1 master on PB8 (SCL) / PB9 (SDA). All calls are blocking with a timeout.
 * Addresses are 7-bit. Functions return true on success. */
void i2c_init(void);

bool i2c_write(uint8_t addr, uint8_t reg, const uint8_t *data, size_t len);
bool i2c_read(uint8_t addr, uint8_t reg, uint8_t *data, size_t len);

bool i2c_write_u8(uint8_t addr, uint8_t reg, uint8_t value);
bool i2c_read_u8(uint8_t addr, uint8_t reg, uint8_t *value);

/* Returns true if a device ACKs its address. */
bool i2c_probe(uint8_t addr);

/* Number of failed transactions since boot (bus health indicator). */
uint32_t i2c_error_count(void);

#endif
