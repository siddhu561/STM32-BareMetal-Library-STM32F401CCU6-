/*
 *  MPU6050.c
 *
 *  Brief: Implementation of initialization, single-byte read/write, and raw
 *         accelerometer, temperature, and gyroscope reads over I2C3.
 *
 *  Created on: Dec 16, 2026
 *      Author: Siddhu
 */

#include "MPU6050.h"

static float Gyro_Offset_X = 0.0f;
static float Gyro_Offset_Y = 0.0f;
static float Gyro_Offset_Z = 0.0f;

void MPU_Write(uint8_t mem_addr, uint8_t value) {

    volatile uint32_t temp = 0U;

    while (I2C3->SR2 & I2C3_SR2_BUSY) {
    }

    I2C3->CR1 |= I2C3_CR1_START;

    while (!(I2C3->SR1 & I2C3_SR1_SB)) {
    }

    I2C3->DR = (uint8_t)(MPU6050_ADDRESS & ~1U);

    while (!(I2C3->SR1 & I2C3_SR1_ADDR)) {
    }

    temp = I2C3->SR1;
    temp = I2C3->SR2;
    (void)temp;

    while (!(I2C3->SR1 & I2C3_SR1_TXE)) {
    }

    I2C3->DR = mem_addr;

    while (!(I2C3->SR1 & I2C3_SR1_BTF)) {
    }

    I2C3->DR = value;

    while (!(I2C3->SR1 & I2C3_SR1_BTF)) {
    }

    I2C3->CR1 |= I2C3_CR1_STOP;
}

void MPU_Init(void) {

    RCC->AHB1ENR |= (GPIOA_EN | GPIOB_EN);

    /* PA8 configuration */
    GPIOA->MODER &= ~(3U << 16);
    GPIOA->MODER |= GPIOA_MODER_AF8;

    GPIOA->AFR[1] &= ~(0xFU << 0);
    GPIOA->AFR[1] |= GPIOA_AFRH_AF4_PIN8;

    GPIOA->OTYPER |= GPIOA_OTYPER_OD8;

    GPIOA->PUPDR &= ~(3U << 16);
    GPIOA->PUPDR |= GPIOA_PUPDR_PU8;

    /* PB4 configuration */
    GPIOB->MODER &= ~(3U << 8);
    GPIOB->MODER |= GPIOB_MODER_AF4;

    GPIOB->AFR[0] &= ~(0xFU << 16);
    GPIOB->AFR[0] |= GPIOB_AFRL_AF9_PIN4;

    GPIOB->OTYPER |= GPIOB_OTYPER_OD4;

    GPIOB->PUPDR &= ~(3U << 8);
    GPIOB->PUPDR |= GPIOB_PUPDR_PU4;

    RCC->APB1ENR |= I2C3_CLK_EN;

    I2C3->CR1 &= ~I2C3_CR1_EN;

    I2C3->CR2 &= ~I2C3_CR2_FREQ_MASK;
    I2C3->CR2 |= I2C3_PERIF_FREQ_MHZ;

    I2C3->CCR = I2C3_SCL_TIMING;
    I2C3->TRISE = I2C3_MAX_TRISE_TIM;

    I2C3->CR1 |= I2C3_CR1_EN;

    MPU_Write(PWR_MGMT_1, 0x00U);
    MPU_Write(GYRO_CONFIG, 0x00U);
    MPU_Write(ACCEL_CONFIG, 0x00U);
}

uint8_t MPU_Read(uint8_t mem_addr) {

    volatile uint32_t temp = 0U;
    uint8_t data = 0U;

    while (I2C3->SR2 & I2C3_SR2_BUSY) {
    }

    /* Send register address */
    I2C3->CR1 |= I2C3_CR1_START;

    while (!(I2C3->SR1 & I2C3_SR1_SB)) {
    }

    I2C3->DR = (uint8_t)(MPU6050_ADDRESS & ~1U);

    while (!(I2C3->SR1 & I2C3_SR1_ADDR)) {
    }

    temp = I2C3->SR1;
    temp = I2C3->SR2;
    (void)temp;

    while (!(I2C3->SR1 & I2C3_SR1_TXE)) {
    }

    I2C3->DR = mem_addr;

    while (!(I2C3->SR1 & I2C3_SR1_BTF)) {
    }

    /* Repeated start for read */
    I2C3->CR1 |= I2C3_CR1_START;

    while (!(I2C3->SR1 & I2C3_SR1_SB)) {
    }

    I2C3->DR = (uint8_t)(MPU6050_ADDRESS | 1U);

    while (!(I2C3->SR1 & I2C3_SR1_ADDR)) {
    }

    /* One-byte read: clear ACK before clearing ADDR */
    I2C3->CR1 &= ~I2C3_CR1_ACK;

    temp = I2C3->SR1;
    temp = I2C3->SR2;
    (void)temp;

    I2C3->CR1 |= I2C3_CR1_STOP;

    while (!(I2C3->SR1 & I2C3_SR1_RXNE)) {
    }

    data = (uint8_t)I2C3->DR;

    /* Re-enable ACK for the next receive operation */
    I2C3->CR1 |= I2C3_CR1_ACK;

    return data;
}

MPU_Raw MPU_Accel_Read(void) {

    MPU_Raw accel;

    uint8_t ax_h = MPU_Read(MPU_REG_ACCEL_XOUT_H);
    uint8_t ax_l = MPU_Read(MPU_REG_ACCEL_XOUT_L);
    uint8_t ay_h = MPU_Read(MPU_REG_ACCEL_YOUT_H);
    uint8_t ay_l = MPU_Read(MPU_REG_ACCEL_YOUT_L);
    uint8_t az_h = MPU_Read(MPU_REG_ACCEL_ZOUT_H);
    uint8_t az_l = MPU_Read(MPU_REG_ACCEL_ZOUT_L);

    accel.x = (int16_t)(((uint16_t)ax_h << 8) | ax_l);
    accel.y = (int16_t)(((uint16_t)ay_h << 8) | ay_l);
    accel.z = (int16_t)(((uint16_t)az_h << 8) | az_l);

    return accel;
}

int16_t MPU_Temp_Read(void) {

    uint8_t t_h = MPU_Read(MPU_REG_TEMP_OUT_H);
    uint8_t t_l = MPU_Read(MPU_REG_TEMP_OUT_L);

    return (int16_t)(((uint16_t)t_h << 8) | t_l);
}

MPU_Raw MPU_Gyro_Read(void) {

    MPU_Raw gyro;

    uint8_t gx_h = MPU_Read(MPU_REG_GYRO_XOUT_H);
    uint8_t gx_l = MPU_Read(MPU_REG_GYRO_XOUT_L);
    uint8_t gy_h = MPU_Read(MPU_REG_GYRO_YOUT_H);
    uint8_t gy_l = MPU_Read(MPU_REG_GYRO_YOUT_L);
    uint8_t gz_h = MPU_Read(MPU_REG_GYRO_ZOUT_H);
    uint8_t gz_l = MPU_Read(MPU_REG_GYRO_ZOUT_L);

    gyro.x = (int16_t)(((uint16_t)gx_h << 8) | gx_l);
    gyro.y = (int16_t)(((uint16_t)gy_h << 8) | gy_l);
    gyro.z = (int16_t)(((uint16_t)gz_h << 8) | gz_l);

    return gyro;
}

float rad_to_deg(float rad) {

    return rad * RAD_TO_DEG;
}

MPU_OUT MPU_Angle_Accel(void) {

    MPU_Raw Accel_Raw = MPU_Accel_Read();
    MPU_OUT Accel_Angle = { 0 };

    float ax_g = (float)Accel_Raw.x / ACCEL_SENS_2G;
    float ay_g = (float)Accel_Raw.y / ACCEL_SENS_2G;
    float az_g = (float)Accel_Raw.z / ACCEL_SENS_2G;

    Accel_Angle.Roll = rad_to_deg(atan2f(ay_g, az_g));
    Accel_Angle.Pitch = rad_to_deg(
        atan2f(-ax_g, sqrtf((ay_g * ay_g) + (az_g * az_g)))
    );

    return Accel_Angle;
}

MPU_OUT MPU_Angle_Gyro(float dt) {



    MPU_Raw Gyro_Raw = MPU_Gyro_Read();

    static MPU_OUT Gyro_Angle = { 0 };

    float gx_dps = (Gyro_Raw.x - Gyro_Offset_X) / GYRO_SENS_250DPS;
    float gy_dps = (Gyro_Raw.y - Gyro_Offset_Y) / GYRO_SENS_250DPS;

    Gyro_Angle.Roll  += gx_dps * dt;
    Gyro_Angle.Pitch += gy_dps * dt;

    return Gyro_Angle;
}

void MPU_Gyro_Calibrate(void) {

    MPU_Raw Gyro_Raw;

    for (uint16_t i = 0; i < 1000; i++) {

        Gyro_Raw = MPU_Gyro_Read();

        Gyro_Offset_X += Gyro_Raw.x;
        Gyro_Offset_Y += Gyro_Raw.y;
        Gyro_Offset_Z += Gyro_Raw.z;
    }

    Gyro_Offset_X /= 1000.0f;
    Gyro_Offset_Y /= 1000.0f;
    Gyro_Offset_Z /= 1000.0f;
}
