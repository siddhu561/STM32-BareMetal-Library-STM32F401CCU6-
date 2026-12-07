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

/* ADC Clock Enable Definitions ---------------------------------------------*/

#define ADC1_CLOCK_EN       (1U << 8)
#define GPIOA_EN            (1U << 0)
#define GPIOB_EN            (1U << 1)
#define GPIOC_EN            (1U << 2)

/* ADC Register Bit Definitions ---------------------------------------------*/

#define GPIO_ANALOG_MODE    3U
#define ADC_SEQUENCE_LENGTH (0xFU << 20)
#define ADC_FIRST_CHANNEL   0x1FU
#define ADC_ENABLE          (1U << 0)
#define ADC_CONTINUOUS      (1U << 1)
#define ADC_SOFTWARE_START  (1U << 30)
#define ADC_END_CONVERSION  (1U << 1)

/* ADC Function Definitions -------------------------------------------------*/

static uint8_t adc_channel;

static void ADC_Enable(void) {
	if ((ADC1->CR2 & ADC_ENABLE) == 0U) {
		ADC1->CR2 |= ADC_ENABLE;

		/* Allow at least 3 us for ADC startup. */
		uint32_t cycles = (3U * SystemCoreClock + 999999U) / 1000000U;

		for (uint32_t i = 0U; i < cycles; i++)
			__NOP();
	}
}

/**
 * @brief  Configure an ADC1 channel and its analog input pin.
 *
 * @param  channel: ADC1 channel number (1-15, subject to package pinout).
 *
 * @retval 1U: Initialization successful.
 * @retval 0U: Invalid channel.
 */
uint8_t ADC_Init(uint8_t channel) {
	GPIO_TypeDef *port;
	uint32_t gpio_clock;
	uint32_t pin;

	if ((channel < 1U) || (channel > 15U))
		return 0;

	if (channel <= 7U) {
		port = GPIOA;
		gpio_clock = GPIOA_EN;
		pin = channel;
	} else if (channel <= 9U) {
		port = GPIOB;
		gpio_clock = GPIOB_EN;
		pin = channel - 8U;
	} else {
		port = GPIOC;
		gpio_clock = GPIOC_EN;
		pin = channel - 10U;
	}

	RCC->AHB1ENR |= gpio_clock;
	(void) RCC->AHB1ENR;

	port->PUPDR &= ~(3U << (pin * 2U));
	port->MODER |= GPIO_ANALOG_MODE << (pin * 2U);

	RCC->APB2ENR |= ADC1_CLOCK_EN;
	(void) RCC->APB2ENR;

	ADC1->CR2 &= ~(ADC_ENABLE | ADC_CONTINUOUS);
	ADC1->SQR1 &= ~ADC_SEQUENCE_LENGTH;
	ADC1->SQR3 = (ADC1->SQR3 & ~ADC_FIRST_CHANNEL) | channel;
	ADC1->SR = 0U;

	ADC_Enable();
	adc_channel = channel;

	return 1;
}

static uint8_t ADC_Start(uint8_t channel, uint32_t mode) {
	if ((channel == 0U) || (channel != adc_channel))
		return 0;

	/* Stop an active continuous run before changing the mode. */
	if ((ADC1->CR2 & ADC_CONTINUOUS) != 0U)
		ADC1->CR2 &= ~ADC_ENABLE;

	ADC1->CR2 = (ADC1->CR2 & ~ADC_CONTINUOUS) | mode;
	ADC1->SR = 0U;

	ADC_Enable();
	ADC1->CR2 |= ADC_SOFTWARE_START;

	return 1;
}

/**
 * @brief  Start one conversion on the initialized ADC1 channel.
 *
 * @param  channel: Channel selected by ADC_Init().
 *
 * @retval 1U: Conversion started.
 * @retval 0U: Channel has not been initialized.
 */
uint8_t ADC_Start_Conversion(uint8_t channel) {
	return ADC_Start(channel, 0U);
}

/**
 * @brief  Start continuous conversions on the initialized ADC1 channel.
 *
 * @param  channel: Channel selected by ADC_Init().
 *
 * @retval 1U: Continuous conversions started.
 * @retval 0U: Channel has not been initialized.
 */
uint8_t ADC_Start_Contionous_Conversion(uint8_t channel) {
	return ADC_Start(channel, ADC_CONTINUOUS);
}

/**
 * @brief  Stop conversion and power down ADC1.
 *
 * @param  channel: Channel selected by ADC_Init().
 *
 * @retval 1U: ADC1 stopped.
 * @retval 0U: Channel has not been initialized.
 */
uint8_t ADC_Stop_Conversion(uint8_t channel) {
	if ((channel == 0U) || (channel != adc_channel))
		return 0;

	ADC1->CR2 &= ~(ADC_ENABLE | ADC_CONTINUOUS);

	return 1;
}

/**
 * @brief  Wait for conversion completion and read the ADC1 result.
 *
 * @param  channel: Channel selected by ADC_Init().
 *
 * @retval ADC sample, or 0U if the channel is invalid or ADC1 is disabled.
 */
uint16_t ADC_Read(uint8_t channel) {
	if ((channel == 0U) || (channel != adc_channel)
			|| ((ADC1->CR2 & ADC_ENABLE) == 0U))
		return 0;

	while ((ADC1->SR & ADC_END_CONVERSION) == 0U)
		;

	return (uint16_t) ADC1->DR;
}
