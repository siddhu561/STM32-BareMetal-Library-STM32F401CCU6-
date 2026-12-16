/*
 ******************************************************************************
 * @file    I2C.c
 * @brief   I2C polling driver implementation using STM32F4 registers.
 *
 * @date    Dec 15, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#include "I2C.h"

/**
 * @brief  Initialize I2C peripheral clock, reset state, timing, and enable.
 *
 * @param  I2Cx: Pointer to I2C peripheral (I2C1, I2C2, or I2C3).
 */
void I2C_Init(I2C_TypeDef *I2Cx) {
	volatile uint32_t dummy = 0U;

	if (I2Cx == I2C1) {
		RCC->APB1ENR |= DRV_I2C1_CLK_EN;
	} else if (I2Cx == I2C2) {
		RCC->APB1ENR |= DRV_I2C2_CLK_EN;
	} else if (I2Cx == I2C3) {
		RCC->APB1ENR |= DRV_I2C3_CLK_EN;
	} else {
		return;
	}

	/* Reset and release I2C peripheral */
	I2Cx->CR1 |= DRV_I2C_CR1_SWRST;
	I2Cx->CR1 &= ~DRV_I2C_CR1_SWRST;

	/* Configure peripheral clock (16 MHz), CCR (100 kHz), and TRISE */
	I2Cx->CR2 &= ~0x3FU;
	I2Cx->CR2 |= DRV_I2C_FREQ_16MHZ;
	I2Cx->CCR = DRV_I2C_CCR_100KHZ;
	I2Cx->TRISE = DRV_I2C_TRISE_100KHZ;

	/* Clear any stale status flags and enable I2C */
	dummy = I2Cx->SR1;
	dummy = I2Cx->SR2;
	(void) dummy;
	I2Cx->CR1 |= DRV_I2C_CR1_PE;
}

/**
 * @brief  Read a single byte from a slave register address.
 *
 * @param  I2Cx:  Pointer to I2C peripheral (I2C1, I2C2, or I2C3).
 * @param  M_Adr: Memory/register address inside the slave.
 * @param  S_Adr: 7-bit I2C slave address.
 * @param  data:  Pointer to store the received byte.
 */
void I2C_Read(I2C_TypeDef *I2Cx, uint8_t M_Adr, uint8_t S_Adr, uint8_t *data) {
	volatile uint32_t dummy = 0U;

	if ((I2Cx == NULL) || (data == NULL)) {
		return;
	}

	while ((I2Cx->SR2 & DRV_I2C_SR2_BUSY) != 0U) {
	}

	/* Start + Slave address (Write) + Register address */
	I2Cx->CR1 |= DRV_I2C_CR1_START;
	while ((I2Cx->SR1 & DRV_I2C_SR1_SB) == 0U) {
	}
	I2Cx->DR = (uint8_t) (S_Adr << 1);
	while ((I2Cx->SR1 & DRV_I2C_SR1_ADDR) == 0U) {
	}
	dummy = I2Cx->SR1;
	dummy = I2Cx->SR2;

	while ((I2Cx->SR1 & DRV_I2C_SR1_TXE) == 0U) {
	}
	I2Cx->DR = M_Adr;
	while ((I2Cx->SR1 & DRV_I2C_SR1_TXE) == 0U) {
	}

	/* Repeated Start + Slave address (Read) for 1-byte reception */
	I2Cx->CR1 |= DRV_I2C_CR1_START;
	while ((I2Cx->SR1 & DRV_I2C_SR1_SB) == 0U) {
	}
	I2Cx->DR = (uint8_t) ((S_Adr << 1) | 1U);
	while ((I2Cx->SR1 & DRV_I2C_SR1_ADDR) == 0U) {
	}

	/* Disable ACK before clearing ADDR, then generate STOP */
	I2Cx->CR1 &= ~DRV_I2C_CR1_ACK;
	dummy = I2Cx->SR1;
	dummy = I2Cx->SR2;
	(void) dummy;
	I2Cx->CR1 |= DRV_I2C_CR1_STOP;

	while ((I2Cx->SR1 & DRV_I2C_SR1_RXNE) == 0U) {
	}
	*data = (uint8_t) I2Cx->DR;
}

/**
 * @brief  Read multiple bytes sequentially starting from a slave register address.
 *
 * @param  I2Cx:  Pointer to I2C peripheral (I2C1, I2C2, or I2C3).
 * @param  M_Adr: Starting memory/register address inside the slave.
 * @param  S_Adr: 7-bit I2C slave address.
 * @param  data:  Pointer to buffer for received bytes.
 * @param  n:     Number of bytes to read.
 */
void I2C_Burst_Read(I2C_TypeDef *I2Cx, uint8_t M_Adr, uint8_t S_Adr,
		uint8_t *data, uint32_t n) {
	volatile uint32_t dummy = 0U;

	if ((I2Cx == NULL) || (data == NULL) || (n == 0U)) {
		return;
	}

	if (n == 1U) {
		I2C_Read(I2Cx, M_Adr, S_Adr, data);
		return;
	}

	while ((I2Cx->SR2 & DRV_I2C_SR2_BUSY) != 0U) {
	}

	/* Start + Slave address (Write) + Register address */
	I2Cx->CR1 |= DRV_I2C_CR1_START;
	while ((I2Cx->SR1 & DRV_I2C_SR1_SB) == 0U) {
	}
	I2Cx->DR = (uint8_t) (S_Adr << 1);
	while ((I2Cx->SR1 & DRV_I2C_SR1_ADDR) == 0U) {
	}
	dummy = I2Cx->SR1;
	dummy = I2Cx->SR2;

	while ((I2Cx->SR1 & DRV_I2C_SR1_TXE) == 0U) {
	}
	I2Cx->DR = M_Adr;
	while ((I2Cx->SR1 & DRV_I2C_SR1_TXE) == 0U) {
	}

	/* Repeated Start + Slave address (Read) */
	I2Cx->CR1 |= DRV_I2C_CR1_START;
	while ((I2Cx->SR1 & DRV_I2C_SR1_SB) == 0U) {
	}
	I2Cx->DR = (uint8_t) ((S_Adr << 1) | 1U);
	while ((I2Cx->SR1 & DRV_I2C_SR1_ADDR) == 0U) {
	}

	I2Cx->CR1 |= DRV_I2C_CR1_ACK;
	dummy = I2Cx->SR1;
	dummy = I2Cx->SR2;
	(void) dummy;

	while (n > 0U) {
		if (n == 1U) {
			/* Disable ACK and send STOP before reading the final byte */
			I2Cx->CR1 &= ~DRV_I2C_CR1_ACK;
			I2Cx->CR1 |= DRV_I2C_CR1_STOP;

			while ((I2Cx->SR1 & DRV_I2C_SR1_RXNE) == 0U) {
			}
			*data = (uint8_t) I2Cx->DR;
			data++;
			break;
		} else {
			while ((I2Cx->SR1 & DRV_I2C_SR1_RXNE) == 0U) {
			}
			*data = (uint8_t) I2Cx->DR;
			data++;
			n--;
		}
	}
}

/**
 * @brief  Write one or more bytes sequentially starting at a slave register address.
 *
 * @param  I2Cx:  Pointer to I2C peripheral (I2C1, I2C2, or I2C3).
 * @param  M_Adr: Starting memory/register address inside the slave.
 * @param  S_Adr: 7-bit I2C slave address.
 * @param  data:  Pointer to data bytes to transmit.
 * @param  n:     Number of bytes to write.
 */
void I2C_Burst_Write(I2C_TypeDef *I2Cx, uint8_t M_Adr, uint8_t S_Adr,
		uint8_t *data, uint32_t n) {
	volatile uint32_t dummy = 0U;

	if ((I2Cx == NULL) || (data == NULL) || (n == 0U)) {
		return;
	}

	while ((I2Cx->SR2 & DRV_I2C_SR2_BUSY) != 0U) {
	}

	/* Start + Slave address (Write) + Register address */
	I2Cx->CR1 |= DRV_I2C_CR1_START;
	while ((I2Cx->SR1 & DRV_I2C_SR1_SB) == 0U) {
	}
	I2Cx->DR = (uint8_t) (S_Adr << 1);
	while ((I2Cx->SR1 & DRV_I2C_SR1_ADDR) == 0U) {
	}
	dummy = I2Cx->SR1;
	dummy = I2Cx->SR2;
	(void) dummy;

	while ((I2Cx->SR1 & DRV_I2C_SR1_TXE) == 0U) {
	}
	I2Cx->DR = M_Adr;

	for (uint32_t i = 0U; i < n; i++) {
		while ((I2Cx->SR1 & DRV_I2C_SR1_TXE) == 0U) {
		}
		I2Cx->DR = *data++;
	}

	while ((I2Cx->SR1 & DRV_I2C_SR1_BTF) == 0U) {
	}
	I2Cx->CR1 |= DRV_I2C_CR1_STOP;
}

/**
 * @brief  Scan 7-bit I2C addresses (0x08..0x77) and store responding addresses.
 *
 * @param  I2Cx:        Pointer to I2C peripheral (I2C1, I2C2, or I2C3).
 * @param  found_addrs: Buffer to store found 7-bit addresses.
 * @param  max_addrs:   Size of found_addrs buffer.
 *
 * @retval Number of responding addresses found.
 */
uint8_t I2C_Scan(I2C_TypeDef *I2Cx, uint8_t *found_addrs, uint8_t max_addrs) {
	volatile uint32_t dummy = 0U;
	uint8_t count = 0U;

	if ((I2Cx == NULL) || (found_addrs == NULL) || (max_addrs == 0U)) {
		return 0U;
	}

	for (uint8_t addr = 0x08U; addr <= 0x77U && count < max_addrs; addr++) {
		I2Cx->CR1 |= DRV_I2C_CR1_START;
		while (!(I2Cx->SR1 & DRV_I2C_SR1_SB)) {
		}

		I2Cx->DR = (uint8_t) (addr << 1);
		while (!(I2Cx->SR1 & (DRV_I2C_SR1_ADDR | DRV_I2C_SR1_AF))) {
		}

		if (I2Cx->SR1 & DRV_I2C_SR1_ADDR) {
			dummy = I2Cx->SR1;
			dummy = I2Cx->SR2;
			(void) dummy;
			found_addrs[count++] = addr;
		} else {
			I2Cx->SR1 &= ~DRV_I2C_SR1_AF;
		}

		I2Cx->CR1 |= DRV_I2C_CR1_STOP;
		while (I2Cx->SR2 & DRV_I2C_SR2_BUSY) {
		}
	}

	return count;
}
