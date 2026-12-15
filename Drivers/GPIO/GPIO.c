/*
 ******************************************************************************
 * @file    GPIO.c
 * @brief   GPIO driver implementation using STM32F4 registers.
 *
 * @date    Dec 3, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#include "GPIO.h"

/* GPIO Clock Enable Definitions --------------------------------------------*/

#define GPIOA_EN        (1U << 0)
#define GPIOB_EN        (1U << 1)
#define GPIOC_EN        (1U << 2)
#define GPIOD_EN        (1U << 3)
#define GPIOE_EN        (1U << 4)
#define GPIOH_EN        (1U << 7)

/* Function Definitions -----------------------------------------------------*/

/**
 * @brief  Initialize a GPIO pin mode.
 *
 * @param  port: GPIO port (GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOH).
 * @param  pin:  GPIO pin number (0-15).
 * @param  mode: Pin mode (GPIO_IN, GPIO_OUT, GPIO_AF, GPIO_AN).
 *
 * @retval 0U: Initialization successful.
 * @retval 1U: Invalid port, pin, or mode.
 */
uint8_t GPIO_Init(GPIO_TypeDef *port, uint8_t pin, uint8_t mode) {
	if ((port == NULL) || (pin > 15U) || (mode > GPIO_AN))
		return 1U;

	if (port == GPIOA)
		RCC->AHB1ENR |= GPIOA_EN;
	else if (port == GPIOB)
		RCC->AHB1ENR |= GPIOB_EN;
	else if (port == GPIOC)
		RCC->AHB1ENR |= GPIOC_EN;
	else if (port == GPIOD)
		RCC->AHB1ENR |= GPIOD_EN;
	else if (port == GPIOE)
		RCC->AHB1ENR |= GPIOE_EN;
	else if (port == GPIOH)
		RCC->AHB1ENR |= GPIOH_EN;
	else
		return 1U;

	port->MODER &= ~(3U << (pin * 2U));
	port->MODER |= ((uint32_t) mode << (pin * 2U));

	return 0U;
}

/**
 * @brief  Set or reset the output state of a GPIO pin.
 *
 * @param  port:  GPIO port (GPIOA, GPIOB, GPIOC, etc.).
 * @param  pin:   GPIO pin number (0-15).
 * @param  state: Output state (GPIO_HIGH or GPIO_LOW).
 *
 * @retval 0U: Write operation successful.
 * @retval 1U: Invalid port, pin, or state.
 */
uint8_t GPIO_Write(GPIO_TypeDef *port, uint8_t pin, uint8_t state) {
	if ((port == NULL) || (pin > 15U) || (state > GPIO_HIGH))
		return 1U;

	if (state == GPIO_HIGH)
		port->BSRR = (1U << pin);
	else
		port->BSRR = (1U << (pin + 16U));

	return 0U;
}

/**
 * @brief  Read the current logic level of a GPIO pin.
 *
 * @param  port: GPIO port (GPIOA, GPIOB, GPIOC, etc.).
 * @param  pin:  GPIO pin number (0-15).
 *
 * @retval 0U: GPIO pin is LOW or invalid input.
 * @retval 1U: GPIO pin is HIGH.
 */
uint8_t GPIO_Read(GPIO_TypeDef *port, uint8_t pin) {
	if ((port == NULL) || (pin > 15U))
		return 0U;

	return (uint8_t) ((port->IDR >> pin) & 1U);
}

/**
 * @brief  Toggle the current output state of a GPIO pin.
 *
 * @param  port: GPIO port (GPIOA, GPIOB, GPIOC, etc.).
 * @param  pin:  GPIO pin number (0-15).
 *
 * @retval 0U: Toggle operation successful.
 * @retval 1U: Invalid port or pin.
 */
uint8_t GPIO_Toggle(GPIO_TypeDef *port, uint8_t pin) {
	if ((port == NULL) || (pin > 15U))
		return 1U;

	port->ODR ^= (1U << pin);

	return 0U;
}

/**
 * @brief  Blink a GPIO pin by repeatedly toggling its output state.
 *
 * @param  port:  GPIO port (GPIOA, GPIOB, GPIOC, etc.).
 * @param  pin:   GPIO pin number (0-15).
 * @param  delay: Software delay multiplier used between toggles.
 * @param  count: Number of times the pin output is toggled.
 *
 * @retval 0U: Blink operation completed successfully.
 * @retval 1U: Invalid port or pin.
 */
uint8_t GPIO_Blink(GPIO_TypeDef *port, uint8_t pin, uint8_t delay,
		uint8_t count) {
	if ((port == NULL) || (pin > 15U))
		return 1U;

	for (uint8_t i = 0U; i < count; i++) {
		GPIO_Toggle(port, pin);

		for (volatile uint32_t j = 0U; j < (100000U * delay); j++)
			;
	}

	return 0U;
}

/**
 * @brief  Select alternate function (AF0..AF15) for a GPIO pin.
 *
 * @param  port: GPIO port (GPIOA, GPIOB, GPIOC, etc.).
 * @param  pin:  GPIO pin number (0-15).
 * @param  af:   Alternate function number (0-15).
 *
 * @retval 0U: Alternate function set successfully.
 * @retval 1U: Invalid port, pin, or af.
 */
uint8_t GPIO_SetAF(GPIO_TypeDef *port, uint8_t pin, uint8_t af) {
	if ((port == NULL) || (pin > 15U) || (af > 15U)) {
		return 1U;
	}

	if (pin < 8U) {
		port->AFR[0] &= ~(0xFU << (pin * 4U));
		port->AFR[0] |= ((uint32_t) af << (pin * 4U));
	} else {
		uint8_t shift = (uint8_t) ((pin - 8U) * 4U);
		port->AFR[1] &= ~(0xFU << shift);
		port->AFR[1] |= ((uint32_t) af << shift);
	}

	return 0U;
}

/**
 * @brief  Configure a GPIO pin as open-drain in OTYPER.
 *
 * @param  port: GPIO port (GPIOA, GPIOB, GPIOC, etc.).
 * @param  pin:  GPIO pin number (0-15).
 *
 * @retval 0U: Open-drain configured successfully.
 * @retval 1U: Invalid port or pin.
 */
uint8_t GPIO_Set_OD(GPIO_TypeDef *port, uint8_t pin) {
	if ((port == NULL) || (pin > 15U)) {
		return 1U;
	}

	port->OTYPER |= (1U << pin);

	return 0U;
}

/**
 * @brief  Configure pull-up or pull-down resistor for a GPIO pin in PUPDR.
 *
 * @param  port:  GPIO port (GPIOA, GPIOB, GPIOC, etc.).
 * @param  pin:   GPIO pin number (0-15).
 * @param  state: Resistor option (PU or PD).
 *
 * @retval 0U: Pull configuration updated successfully.
 * @retval 1U: Invalid port, pin, or state.
 */
uint8_t GPIO_Set_PUPD(GPIO_TypeDef *port, uint8_t pin, uint8_t state) {
	if ((port == NULL) || (pin > 15U) || ((state != PU) && (state != PD))) {
		return 1U;
	}

	port->PUPDR &= ~(3U << (pin * 2U));
	port->PUPDR |= ((uint32_t) state << (pin * 2U));

	return 0U;
}
