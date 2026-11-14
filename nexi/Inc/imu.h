/**
 ******************************************************************************
 * @file           : imu.h
 * @author         : James Steeman, modified by Praise Ndlovu (ESE5190 Lab 3)
 * @brief          : IMU interface, supported IMU: LSM6DSO
 ******************************************************************************
 * @attention
 *
 *  Supported IMU(s): LSM6DSO
 *
 * Author: James Steeman
 * Modified By: Praise Ndlovu
 * Created on February 22, 2025, 2:20 AM
 * Updated Oct. 1, 2025
 *
 * NEXI: copied from ESE5190 Lab 3 (imu/imu.h). The interface is unchanged.
 * In Lab 3 the implementation came as a prebuilt AVR library (lib_i2c_imu.a);
 * imu.c now implements it on the STM32 over I2C1. The NEXI tilt helper is at
 * the end of this file.
 *
 ******************************************************************************
 */

#ifndef IMU_H
#define IMU_H

#include <stdint.h>

typedef struct
{
    int16_t acc_x;
    int16_t acc_y;
    int16_t acc_z;

    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;

    int16_t temperature;

} IMU_Data_t;

int IMU_init(uint8_t addr);

/*
 * Reads temperature, gyro, and accelerometer data
 * into the supplied IMU_Data_t structure.
 *
 * Returns 0 on success.
 */
int IMU_getAll(IMU_Data_t *imu);

/*
 * Reads temperature, gyroscope, and accelerometer data
 * from the IMU and stores the raw sensor values in the
 * supplied IMU_Data_t structure.
 *
 * Parameters:
 *   imu - Pointer to an IMU_Data_t structure where the
 *         sensor data will be stored.
 *
 * Returns:
 *   0 on success.
 *   Non-zero value if the I2C transaction fails.
 */
int IMU_getAll(IMU_Data_t *imu);


/*
 * Reads the raw X-axis accelerometer value.
 *
 * Returns:
 *   Signed 16-bit raw accelerometer X-axis measurement.
 */
int16_t IMU_getAccX(void);


/*
 * Reads the raw Y-axis accelerometer value.
 *
 * Returns:
 *   Signed 16-bit raw accelerometer Y-axis measurement.
 */
int16_t IMU_getAccY(void);


/*
 * Reads the raw Z-axis accelerometer value.
 *
 * Returns:
 *   Signed 16-bit raw accelerometer Z-axis measurement.
 */
int16_t IMU_getAccZ(void);


/*
 * Reads the raw X-axis gyroscope value.
 *
 * Returns:
 *   Signed 16-bit raw gyroscope X-axis measurement.
 */
int16_t IMU_getGyroX(void);


/*
 * Reads the raw Y-axis gyroscope value.
 *
 * Returns:
 *   Signed 16-bit raw gyroscope Y-axis measurement.
 */
int16_t IMU_getGyroY(void);


/*
 * Reads the raw Z-axis gyroscope value.
 *
 * Returns:
 *   Signed 16-bit raw gyroscope Z-axis measurement.
 */
int16_t IMU_getGyroZ(void);


/*
 * Reads the raw temperature sensor value.
 *
 * Returns:
 *   Signed 16-bit raw temperature measurement.
 */
int16_t IMU_getTemp(void);


/*
 * Checks whether new accelerometer or gyroscope data
 * is available from the IMU.
 *
 * Returns:
 *   Non-zero if new sensor data is available.
 *   0 if no new data is available.
 */
int IMU_checkNewData(void);

/* ---- NEXI addition ---- */
/* Angle between the board Z axis and gravity, in tenths of a degree
 * (0 = flat, 900 = on its side, 1800 = upside down). */
int16_t IMU_tiltDeciDeg(const IMU_Data_t *imu);

/* 7-bit address passed to a successful IMU_init(), 0 if none. */
uint8_t IMU_address(void);

#endif /* IMU_H */
