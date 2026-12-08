/*
 ******************************************************************************
 * @file    ADC.c
 * @brief   ADC driver implementation using STM32F4 registers.
 *
 * @date    Dec 7, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#include "ADC.h"
#include "GPIO.h"

/* Function Definitions -----------------------------------------------------*/

/**
 * @brief  Initialize an ADC channel and configure its corresponding GPIO pin.
 *
 * @param  channel: ADC channel number (0-15).
 *
 * @retval 0U: Initialization successful.
 * @retval 1U: Invalid channel.
 */
uint8_t ADC_Init(uint8_t channel) {
	if (channel > 15 || channel < 0) {
		return 1; // Invalid channel
	} else if (channel == 1) {
		GPIO_Init(GPIOA, 1, GPIO_AN);
	} else if (channel == 2) {
		GPIO_Init(GPIOA, 2, GPIO_AN);
	} else if (channel == 3) {
		GPIO_Init(GPIOA, 3, GPIO_AN);
	} else if (channel == 4) {
		GPIO_Init(GPIOA, 4, GPIO_AN);
	} else if (channel == 5) {
		GPIO_Init(GPIOA, 5, GPIO_AN);
	} else if (channel == 6) {
		GPIO_Init(GPIOA, 6, GPIO_AN);
	} else if (channel == 7) {
		GPIO_Init(GPIOA, 7, GPIO_AN);
	} else if (channel == 8) {
		GPIO_Init(GPIOB, 0, GPIO_AN);
	} else if (channel == 9) {
		GPIO_Init(GPIOB, 1, GPIO_AN);
	} else if (channel == 10) {
		GPIO_Init(GPIOC, 0, GPIO_AN);
	} else if (channel == 11) {
		GPIO_Init(GPIOC, 1, GPIO_AN);
	} else if (channel == 12) {
		GPIO_Init(GPIOC, 2, GPIO_AN);
	} else if (channel == 13) {
		GPIO_Init(GPIOC, 3, GPIO_AN);
	} else if (channel == 14) {
		GPIO_Init(GPIOC, 4, GPIO_AN);
	} else if (channel == 15) {
		GPIO_Init(GPIOC, 5, GPIO_AN);
	}

	RCC->APB2ENR |= (1U << 8);

	ADC1->SQR3 |= (channel << 0);

	ADC1->SQR1 = 0x00000000;

	ADC1->CR2 |= (1U << 0);

	return 0 ;
}

/**
 * @brief  Start a single ADC conversion on the specified channel.
 *
 * @param  channel: ADC channel number (0-15).
 *
 * @retval 0U: Conversion started successfully.
 * @retval 1U: Invalid channel.
 */
uint8_t ADC_Start_Conversion(uint8_t channel) {

	if (channel > 15 || channel < 0) {
		return 1;
	}

	ADC1->CR2 |= (1U << 30);
	return 0;
}

/**
 * @brief  Start continuous ADC conversion on the specified channel.
 *
 * @param  channel: ADC channel number (0-15).
 *
 * @retval 0U: Continuous conversion started successfully.
 * @retval 1U: Invalid channel.
 */
uint8_t ADC_Start_Contionous_Conversion(uint8_t channel) {

	if (channel > 15 || channel < 0) {
		return 1;
	}
	ADC1->CR2 |= (1U << 1);

	ADC1->CR2 |= (1U << 30);

	return 0;
}

/**
 * @brief  Stop ADC conversion and power down the ADC peripheral.
 *
 * @param  channel: ADC channel number (0-15).
 *
 * @retval 0U: Conversion stopped successfully.
 * @retval 1U: Invalid channel.
 */
uint8_t ADC_Stop_Conversion(uint8_t channel) {

	if (channel > 15 || channel < 0) {
		return 1;
	}

	ADC1->CR2 &= ~(1U << 0);
	return 0;
}

/**
 * @brief  Wait for conversion completion and read the ADC data register.
 *
 * @param  channel: ADC channel number (0-15).
 *
 * @retval 0U: Invalid channel.
 * @retval uint16_t: Converted 12-bit ADC sample value.
 */
uint16_t ADC_Read(uint8_t channel) {

	if (channel > 15 || channel < 0) {
		return 0;
	}

	while(!(ADC1->SR & (1U << 1)));

	return (uint16_t)(ADC1->DR);
}
