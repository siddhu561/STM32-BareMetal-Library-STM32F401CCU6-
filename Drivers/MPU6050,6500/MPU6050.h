/*
 *  MPU6050.h
 *
 *  Brief: Register definitions, data types, and function prototypes
 *         for the MPU-6050 driver over I2C3 (PA8 = SCL, PB4 = SDA).
 *
 *  Created on: Dec 16, 2026
 *      Author: Siddhu
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include <stdint.h>
#include "I2C.h"
#include "GPIO.h"
#include "math.h"

/* Device address and registers */
#define MPU6050_SLAVE_ADDR_7B       ( 0x68U )
#define MPU6050_ADDRESS             ( MPU6050_SLAVE_ADDR_7B << 1 )

#define WHO_AM_I                    ( 0x75U )
#define PWR_MGMT_1                  ( 0x6BU )
#define GYRO_CONFIG                 ( 0x1BU )
#define ACCEL_CONFIG                ( 0x1CU )

#define ACCEL_SENS_2G               ( 16384.0f )

/* Accelerometer registers */
#define MPU_REG_ACCEL_XOUT_H        ( 0x3BU )
#define MPU_REG_ACCEL_XOUT_L        ( 0x3CU )
#define MPU_REG_ACCEL_YOUT_H        ( 0x3DU )
#define MPU_REG_ACCEL_YOUT_L        ( 0x3EU )
#define MPU_REG_ACCEL_ZOUT_H        ( 0x3FU )
#define MPU_REG_ACCEL_ZOUT_L        ( 0x40U )

/* Temperature registers */
#define MPU_REG_TEMP_OUT_H          ( 0x41U )
#define MPU_REG_TEMP_OUT_L          ( 0x42U )

/* Gyroscope registers */
#define MPU_REG_GYRO_XOUT_H         ( 0x43U )
#define MPU_REG_GYRO_XOUT_L         ( 0x44U )
#define MPU_REG_GYRO_YOUT_H         ( 0x45U )
#define MPU_REG_GYRO_YOUT_L         ( 0x46U )
#define MPU_REG_GYRO_ZOUT_H         ( 0x47U )
#define MPU_REG_GYRO_ZOUT_L         ( 0x48U )

/* RCC clock bits */
#define GPIOA_EN                    ( 1U << 0 )
#define GPIOB_EN                    ( 1U << 1 )
#define I2C3_CLK_EN                 ( 1U << 23 )

/* GPIO configuration bits */
#define GPIOA_MODER_AF8             ( 2U << 16 )
#define GPIOB_MODER_AF4             ( 2U << 8 )

#define GPIOA_AFRH_AF4_PIN8         ( 4U << 0 )
#define GPIOB_AFRL_AF9_PIN4         ( 9U << 16 )

#define GPIOA_OTYPER_OD8            ( 1U << 8 )
#define GPIOB_OTYPER_OD4            ( 1U << 4 )

#define GPIOA_PUPDR_PU8             ( 1U << 16 )
#define GPIOB_PUPDR_PU4             ( 1U << 8 )

/* I2C3 control bits */
#define I2C3_CR1_EN                 ( 1U << 0 )
#define I2C3_CR1_START              ( 1U << 8 )
#define I2C3_CR1_STOP               ( 1U << 9 )
#define I2C3_CR1_ACK                ( 1U << 10 )

#define I2C3_CR2_FREQ_MASK          ( 0x3FU )
#define I2C3_PERIF_FREQ_MHZ         ( 16U )
#define I2C3_SCL_TIMING             ( 80U )
#define I2C3_MAX_TRISE_TIM          ( 17U )

/* I2C3 status bits */
#define I2C3_SR1_SB                 ( 1U << 0 )
#define I2C3_SR1_ADDR               ( 1U << 1 )
#define I2C3_SR1_BTF                ( 1U << 2 )
#define I2C3_SR1_RXNE               ( 1U << 6 )
#define I2C3_SR1_TXE                ( 1U << 7 )
#define I2C3_SR2_BUSY               ( 1U << 1 )

#define RAD_TO_DEG                  ( 57.2957795f )
#define GYRO_SENS_250DPS    		( 131.0f )

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} MPU_Raw;

typedef struct {
    float Roll;
    float Pitch;
} MPU_OUT;




MPU_OUT MPU_Angle_Gyro(float dt);

void MPU_Write(uint8_t mem_addr, uint8_t value);
void MPU_Init(void);
uint8_t MPU_Read(uint8_t mem_addr);

MPU_Raw MPU_Accel_Read(void);
int16_t MPU_Temp_Read(void);
MPU_Raw MPU_Gyro_Read(void);

float rad_to_deg(float rad);
MPU_OUT MPU_Angle_Accel(void);
void MPU_Gyro_Calibrate(void);

#endif /* INC_MPU6050_H_ */
