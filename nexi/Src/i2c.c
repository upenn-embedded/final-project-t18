/**
 ******************************************************************************
 * @file           : i2c.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : I2C1 master driver, polling (register level)
 ******************************************************************************
 * @attention
 *
 * Read sequences follow RM0383 section 18.3.3 (1-byte, 2-byte and N>2-byte
 * cases) so the NACK/STOP is generated at the right moment.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "i2c.h"
#include "board.h"
#include "clock.h"
#include "gpio.h"

#define I2C_TIMEOUT_MS 5U

static uint32_t s_errors;

/* Wait until (SR1 & flag) != 0. Returns false on timeout or NACK. */
static bool wait_sr1(uint32_t flag)
{
    uint32_t start = millis();
    while (!(I2C1->SR1 & flag)) {
        if (I2C1->SR1 & I2C_SR1_AF) {
            I2C1->SR1 &= ~I2C_SR1_AF;
            return false;
        }
        if ((millis() - start) > I2C_TIMEOUT_MS) {
            return false;
        }
    }
    return true;
}

static void clear_addr(void)
{
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}

static void bus_reset(void)
{
    /* Software reset clears a stuck BUSY flag, then reprogram timing */
    I2C1->CR1 |= I2C_CR1_SWRST;
    I2C1->CR1 &= ~I2C_CR1_SWRST;

    const uint32_t freq_mhz = APB1_HZ / 1000000U;
    I2C1->CR2 = freq_mhz;
#if I2C_SPEED_HZ > 100000UL
    /* Fast mode, duty 2:1 -> Thigh + Tlow = 3 * CCR * Tpclk */
    I2C1->CCR = I2C_CCR_FS | (uint32_t)((APB1_HZ + 3U * I2C_SPEED_HZ - 1U) / (3U * I2C_SPEED_HZ));
    I2C1->TRISE = (freq_mhz * 300U) / 1000U + 1U; /* 300 ns max rise time */
#else
    /* Standard mode -> Thigh = Tlow = CCR * Tpclk */
    I2C1->CCR = (uint32_t)(APB1_HZ / (2U * I2C_SPEED_HZ));
    I2C1->TRISE = freq_mhz + 1U; /* 1000 ns max rise time */
#endif
    I2C1->CR1 = I2C_CR1_PE;
}

static bool fail(void)
{
    I2C1->CR1 |= I2C_CR1_STOP;
    I2C1->CR1 &= ~I2C_CR1_POS;
    s_errors++;
    /* If the bus is left busy, recover */
    uint32_t start = millis();
    while ((I2C1->SR2 & I2C_SR2_BUSY) && (millis() - start) <= I2C_TIMEOUT_MS) {
    }
    if (I2C1->SR2 & I2C_SR2_BUSY) {
        bus_reset();
    }
    return false;
}

void i2c_init(void)
{
    gpio_config(GPIOB, 8, GPIO_MODE_AF, GPIO_OPENDRAIN, GPIO_PULLUP, GPIO_SPEED_HIGH, 4); /* SCL */
    gpio_config(GPIOB, 9, GPIO_MODE_AF, GPIO_OPENDRAIN, GPIO_PULLUP, GPIO_SPEED_HIGH, 4); /* SDA */

    RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
    (void)RCC->APB1ENR;

    bus_reset();
}

/* START + address. Leaves ADDR set (not cleared) on success.
 * repeated = true for the repeated START inside a read: the bus is still
 * held by this transaction (BUSY = 1), so we must not wait for it to free. */
static bool start_addr(uint8_t addr, bool read, bool repeated)
{
    if (!repeated) {
        uint32_t start = millis();
        while (I2C1->SR2 & I2C_SR2_BUSY) {
            if ((millis() - start) > I2C_TIMEOUT_MS) {
                bus_reset();
                break;
            }
        }
    }

    I2C1->CR1 |= I2C_CR1_START;
    if (!wait_sr1(I2C_SR1_SB)) {
        return false;
    }
    I2C1->DR = (uint8_t)((addr << 1) | (read ? 1U : 0U));
    return wait_sr1(I2C_SR1_ADDR);
}

bool i2c_write(uint8_t addr, uint8_t reg, const uint8_t *data, size_t len)
{
    if (!start_addr(addr, false, false)) {
        return fail();
    }
    clear_addr();

    I2C1->DR = reg;
    for (size_t i = 0; i < len; i++) {
        if (!wait_sr1(I2C_SR1_TXE)) {
            return fail();
        }
        I2C1->DR = data[i];
    }
    if (!wait_sr1(I2C_SR1_BTF)) {
        return fail();
    }
    I2C1->CR1 |= I2C_CR1_STOP;
    return true;
}

bool i2c_read(uint8_t addr, uint8_t reg, uint8_t *data, size_t len)
{
    if (len == 0) {
        return true;
    }

    /* Write phase: register address */
    if (!start_addr(addr, false, false)) {
        return fail();
    }
    clear_addr();
    I2C1->DR = reg;
    if (!wait_sr1(I2C_SR1_BTF)) {
        return fail();
    }

    /* Repeated START, read phase */
    if (!start_addr(addr, true, true)) {
        return fail();
    }

    if (len == 1) {
        I2C1->CR1 &= ~I2C_CR1_ACK;
        __disable_irq();
        clear_addr();
        I2C1->CR1 |= I2C_CR1_STOP;
        __enable_irq();
        if (!wait_sr1(I2C_SR1_RXNE)) {
            return fail();
        }
        data[0] = (uint8_t)I2C1->DR;
    } else if (len == 2) {
        I2C1->CR1 |= I2C_CR1_POS;
        I2C1->CR1 &= ~I2C_CR1_ACK;
        clear_addr();
        if (!wait_sr1(I2C_SR1_BTF)) {
            return fail();
        }
        __disable_irq();
        I2C1->CR1 |= I2C_CR1_STOP;
        data[0] = (uint8_t)I2C1->DR;
        __enable_irq();
        data[1] = (uint8_t)I2C1->DR;
        I2C1->CR1 &= ~I2C_CR1_POS;
    } else {
        I2C1->CR1 |= I2C_CR1_ACK;
        clear_addr();
        size_t i = 0;
        while ((len - i) > 3U) {
            if (!wait_sr1(I2C_SR1_RXNE)) {
                return fail();
            }
            data[i++] = (uint8_t)I2C1->DR;
        }
        /* 3 bytes left: N-2 in DR, N-1 in shift register */
        if (!wait_sr1(I2C_SR1_BTF)) {
            return fail();
        }
        I2C1->CR1 &= ~I2C_CR1_ACK;
        data[i++] = (uint8_t)I2C1->DR;
        if (!wait_sr1(I2C_SR1_BTF)) {
            return fail();
        }
        __disable_irq();
        I2C1->CR1 |= I2C_CR1_STOP;
        data[i++] = (uint8_t)I2C1->DR;
        __enable_irq();
        if (!wait_sr1(I2C_SR1_RXNE)) {
            return fail();
        }
        data[i] = (uint8_t)I2C1->DR;
    }

    I2C1->CR1 |= I2C_CR1_ACK;
    return true;
}

bool i2c_write_u8(uint8_t addr, uint8_t reg, uint8_t value)
{
    return i2c_write(addr, reg, &value, 1);
}

bool i2c_read_u8(uint8_t addr, uint8_t reg, uint8_t *value)
{
    return i2c_read(addr, reg, value, 1);
}

bool i2c_probe(uint8_t addr)
{
    bool ok = start_addr(addr, false, false);
    if (ok) {
        clear_addr();
    }
    I2C1->CR1 |= I2C_CR1_STOP;
    return ok;
}

uint32_t i2c_error_count(void)
{
    return s_errors;
}
