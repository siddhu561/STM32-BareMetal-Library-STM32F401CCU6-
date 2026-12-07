
/*
 ******************************************************************************
 * @file    UART.c
 * @brief   UART driver implementation using STM32F4 registers.
 *
 * @date    Dec 4, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#include "UART.h"

/* UART Clock Enable Definitions -------------------------------------------*/

#define USART1_EN          (1U << 4)
#define USART2_EN          (1U << 17)
#define USART6_EN          (1U << 5)

/* UART Register Bit Definitions -------------------------------------------*/

#define UART_UE            (1U << 13)
#define UART_TE            (1U << 3)
#define UART_RE            (1U << 2)

#define UART_TXE           (1U << 7)
#define UART_RXNE          (1U << 5)
#define UART_TC            (1U << 6)

/* UART Function Definitions -----------------------------------------------*/

/**
 * @brief  Configure the UART baud rate.
 *
 * @param  uartx: UART peripheral (USART1, USART2, USART6).
 * @param  Baud:  Required baud rate.
 * @param  clk:   Peripheral clock frequency.
 *
 * @retval 0U: Baud rate configured successfully.
 * @retval 1U: Invalid input.
 */

uint8_t UART_Set_Baud(USART_TypeDef *uartx, uint32_t Baud, uint32_t clk) {

	if ((uartx == NULL) || (Baud == 0U) || (clk == 0U))
		return 1U;

	uartx->BRR = (clk + (Baud / 2U)) / Baud;

	return 0U;

}

/**
 * @brief  Initialize UART peripheral and configure RX and TX pins.
 *
 * @param  uartx:  UART peripheral (USART1, USART2, USART6).
 * @param  GPIOx:  GPIO port used for RX and TX.
 * @param  Rx_Pin: GPIO pin number for UART reception.
 * @param  Tx_Pin: GPIO pin number for UART transmission.
 * @param  clk:    Peripheral clock frequency.
 * @param  Baud:   Required baud rate.
 *
 * @retval 0U: UART initialization successful.
 * @retval 1U: Invalid peripheral, port, pin, or configuration.
 */

uint8_t UART_Init(USART_TypeDef *uartx, GPIO_TypeDef *GPIOx, uint8_t Rx_Pin,
		uint8_t Tx_Pin, uint32_t clk, uint32_t Baud) {

	if ((uartx == NULL) || (GPIOx == NULL) || (Rx_Pin > 15U)
			|| (Tx_Pin > 15U) || (Rx_Pin == Tx_Pin))
		return 1U;

	if ((uartx != USART1) && (uartx != USART2) && (uartx != USART6))
		return 1U;

	if (GPIO_Init(GPIOx, Rx_Pin, GPIO_AF))
		return 1U;

	if (GPIO_Init(GPIOx, Tx_Pin, GPIO_AF))
		return 1U;

	if (uartx == USART1) {
		RCC->APB2ENR |= USART1_EN;
	}

	else if (uartx == USART2) {
		RCC->APB1ENR |= USART2_EN;
	}

	else if (uartx == USART6) {
		RCC->APB2ENR |= USART6_EN;
	}

	GPIOx->AFR[Rx_Pin / 8U] &= ~(0xFU << ((Rx_Pin % 8U) * 4U));
	GPIOx->AFR[Rx_Pin / 8U] |= (7U << ((Rx_Pin % 8U) * 4U));

	GPIOx->AFR[Tx_Pin / 8U] &= ~(0xFU << ((Tx_Pin % 8U) * 4U));
	GPIOx->AFR[Tx_Pin / 8U] |= (7U << ((Tx_Pin % 8U) * 4U));

	uartx->CR1 = 0U;

	if (UART_Set_Baud(uartx, Baud, clk))
		return 1U;

	uartx->CR1 |= UART_TE;
	uartx->CR1 |= UART_RE;

	uartx->CR1 |= UART_UE;

	return 0U;

}

/**
 * @brief  Transmit a string through UART using polling.
 *
 * @param  uartx: UART peripheral (USART1, USART2, USART6).
 * @param  msg:   Pointer to the string to be transmitted.
 *
 * @retval 0U: Transmission successful.
 * @retval 1U: Invalid input.
 */

uint8_t UART_Transsmit(USART_TypeDef *uartx, char msg[]) {

	if ((uartx == NULL) || (msg == NULL))
		return 1U;

	while (*msg != '\0') {

		while (!(uartx->SR & UART_TXE))
			;

		uartx->DR = (uint8_t) *msg;

		msg++;

	}

	while (!(uartx->SR & UART_TC))
		;

	return 0U;

}

/**
 * @brief  Receive one character through UART using polling.
 *
 * @param  uartx: UART peripheral (USART1, USART2, USART6).
 * @param  data:  Pointer to store the received character.
 *
 * @retval 0U: Reception successful.
 * @retval 1U: Invalid input.
 */

uint8_t UART_Receive(USART_TypeDef *uartx, char *data) {

	if ((uartx == NULL) || (data == NULL))
		return 1U;

	while (!(uartx->SR & UART_RXNE))
		;

	*data = (char) uartx->DR;

	return 0U;

}

/**
 * @brief  Receive a string through UART using polling.
 *
 * @param  uartx: UART peripheral (USART1, USART2, USART6).
 * @param  msg:   Buffer to store the received string.
 * @param  size:  Maximum buffer size.
 *
 * @retval 0U: Reception successful.
 * @retval 1U: Invalid input.
 */

uint8_t UART_Receive_String(USART_TypeDef *uartx, char msg[], uint16_t size) {

	if ((uartx == NULL) || (msg == NULL) || (size < 2U))
		return 1U;

	uint16_t i = 0U;

	while (i < (size - 1U)) {

		while (!(uartx->SR & UART_RXNE))
			;

		msg[i] = (char) uartx->DR;

		if ((msg[i] == '\n') || (msg[i] == '\r'))
			break;

		i++;

	}

	msg[i] = '\0';

	return 0U;

}

int __io_putchar(int ch) {
	UART_Transsmit(USART2, (char *) &ch);
	return ch;
}