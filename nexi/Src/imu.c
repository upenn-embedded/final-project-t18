/**
 ******************************************************************************
 * @file           : imu.c
 * @author         : NEXI team (ESE5190 Team 18, 404 Not Found)
 * @brief          : LSM6DSO driver implementing the ESE5190 Lab 3 imu.h interface
 ******************************************************************************
 * @attention
 *
 * on the STM32 I2C1 bus shared with the VL53L0X.
 *
 * Lab 3 used the IMU at 0x6B with raw +/-2 g counts (+/-16384 per g, the
 * partg.c IMU_AXIS_SPAN). The same full-scale range is used here.
 *
 * Copyright (c) 2026 ESE5190 Team 18 (404 Not Found).
 *
 ******************************************************************************
 */

#include "imu.h"
#include "i2c.h"
#include <math.h>

#define REG_WHO_AM_I   0x0F
#define REG_CTRL1_XL   0x10
#define REG_CTRL2_G    0x11
#define REG_CTRL3_C    0x12
#define REG_STATUS     0x1E
#define REG_OUT_TEMP_L 0x20   /* TEMP(2) GYRO XYZ(6) ACC XYZ(6) are contiguous */
#define REG_OUTX_L_G   0x22
#define REG_OUTX_L_A   0x28
#define WHO_AM_I_VAL   0x6C

static uint8_t s_addr;

static int16_t read16(uint8_t reg)
{
    uint8_t b[2] = {0, 0};
    i2c_read(s_addr, reg, b, 2);
    return (int16_t)((b[1] << 8) | b[0]);
}

int IMU_init(uint8_t addr)
{
    uint8_t id = 0;
    s_addr = 0;
    if (!i2c_read_u8(addr, REG_WHO_AM_I, &id) || id != WHO_AM_I_VAL) {
        return -1;
    }
    /* CTRL3_C: BDU + IF_INC (burst reads) */
    if (!i2c_write_u8(addr, REG_CTRL3_C, 0x44)) {
        return -2;
    }
    /* Accelerometer 104 Hz, +/-2 g */
    if (!i2c_write_u8(addr, REG_CTRL1_XL, 0x40)) {
        return -3;
    }
    /* Gyroscope 104 Hz, 250 dps */
    if (!i2c_write_u8(addr, REG_CTRL2_G, 0x40)) {
        return -4;
    }
    s_addr = addr;
    return 0;
}

uint8_t IMU_address(void)
{
    return s_addr;
}

int IMU_getAll(IMU_Data_t *imu)
{
    uint8_t b[14];
    if (s_addr == 0 || !i2c_read(s_addr, REG_OUT_TEMP_L, b, sizeof b)) {
        return -1;
    }
    imu->temperature = (int16_t)((b[1] << 8) | b[0]);
    imu->gyro_x = (int16_t)((b[3] << 8) | b[2]);
    imu->gyro_y = (int16_t)((b[5] << 8) | b[4]);
    imu->gyro_z = (int16_t)((b[7] << 8) | b[6]);
    imu->acc_x = (int16_t)((b[9] << 8) | b[8]);
    imu->acc_y = (int16_t)((b[11] << 8) | b[10]);
    imu->acc_z = (int16_t)((b[13] << 8) | b[12]);
    return 0;
}

int16_t IMU_getAccX(void) { return read16(REG_OUTX_L_A); }
int16_t IMU_getAccY(void) { return read16(REG_OUTX_L_A + 2); }
int16_t IMU_getAccZ(void) { return read16(REG_OUTX_L_A + 4); }
int16_t IMU_getGyroX(void) { return read16(REG_OUTX_L_G); }
int16_t IMU_getGyroY(void) { return read16(REG_OUTX_L_G + 2); }
int16_t IMU_getGyroZ(void) { return read16(REG_OUTX_L_G + 4); }
int16_t IMU_getTemp(void) { return read16(REG_OUT_TEMP_L); }

int IMU_checkNewData(void)
{
    uint8_t st = 0;
    if (s_addr == 0 || !i2c_read_u8(s_addr, REG_STATUS, &st)) {
        return 0;
    }
    return st & 0x03; /* XLDA | GDA */
}

int16_t IMU_tiltDeciDeg(const IMU_Data_t *imu)
{
    float x = imu->acc_x, y = imu->acc_y, z = imu->acc_z;
    float deg = atan2f(sqrtf(x * x + y * y), z) * (180.0f / 3.14159265f);
    return (int16_t)(deg * 10.0f + 0.5f);
}
