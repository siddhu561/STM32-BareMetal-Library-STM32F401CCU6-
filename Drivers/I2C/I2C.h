/*
 ******************************************************************************
 * @file    I2C.h
 * @brief   I2C driver function declarations and register bit definitions.
 *
 * @date    Dec 15, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#ifndef INC_I2C_H_
#define INC_I2C_H_

/* Includes -----------------------------------------------------------------*/

#include "stm32f4xx.h"
#include <stdint.h>

/* Defines ------------------------------------------------------------------*/

/* RCC APB1 clock enable bits for I2C peripherals */
#define DRV_I2C1_CLK_EN         (1U << 21)
#define DRV_I2C2_CLK_EN         (1U << 22)
#define DRV_I2C3_CLK_EN         (1U << 23)

/* Driver I2C CR1 bit masks */
#define DRV_I2C_CR1_PE          (1U << 0)
#define DRV_I2C_CR1_START       (1U << 8)
#define DRV_I2C_CR1_STOP        (1U << 9)
#define DRV_I2C_CR1_ACK         (1U << 10)
#define DRV_I2C_CR1_SWRST       (1U << 15)

/* Driver I2C SR1 bit masks */
#define DRV_I2C_SR1_SB          (1U << 0)
#define DRV_I2C_SR1_ADDR        (1U << 1)
#define DRV_I2C_SR1_BTF         (1U << 2)
#define DRV_I2C_SR1_RXNE        (1U << 6)
#define DRV_I2C_SR1_TXE         (1U << 7)
#define DRV_I2C_SR1_AF          (1U << 10)

/* Driver I2C SR2 bit masks */
#define DRV_I2C_SR2_BUSY        (1U << 1)

/* Default 16 MHz APB1 / 100 kHz standard-mode timing */
#define DRV_I2C_FREQ_16MHZ      16U
#define DRV_I2C_CCR_100KHZ      80U
#define DRV_I2C_TRISE_100KHZ    17U

/* Function Prototypes ------------------------------------------------------*/

void I2C_Init(I2C_TypeDef *I2Cx);
void I2C_Read(I2C_TypeDef *I2Cx, uint8_t M_Adr, uint8_t S_Adr, uint8_t *data);
void I2C_Burst_Read(I2C_TypeDef *I2Cx, uint8_t M_Adr, uint8_t S_Adr,
		uint8_t *data, uint32_t n);
void I2C_Burst_Write(I2C_TypeDef *I2Cx, uint8_t M_Adr, uint8_t S_Adr,
		uint8_t *data, uint32_t n);
uint8_t I2C_Scan(I2C_TypeDef *I2Cx, uint8_t *found_addrs, uint8_t max_addrs);

#endif /* INC_I2C_H_ */
