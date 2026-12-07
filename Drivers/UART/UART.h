
/*
 ******************************************************************************
 * @file    UART.h
 * @brief   UART driver function declarations and definitions.
 *
 * @date    Dec 4, 2026
 * @author  Siddhu
 ******************************************************************************
 */

/* Includes -----------------------------------------------------------------*/

#ifndef INC_UART_H_
#define INC_UART_H_

#include "stm32f4xx.h"
#include "GPIO.h"
#include <stdint.h>

/* UART Function Prototypes -------------------------------------------------*/

uint8_t UART_Init(USART_TypeDef *uartx, GPIO_TypeDef *GPIOx,
                  uint8_t Rx_Pin, uint8_t Tx_Pin,
                  uint32_t clk, uint32_t Baud);

uint8_t UART_Set_Baud(USART_TypeDef *uartx, uint32_t Baud, uint32_t clk);

uint8_t UART_Transsmit(USART_TypeDef *uartx, char msg[]);

uint8_t UART_Receive(USART_TypeDef *uartx, char *data);

uint8_t UART_Receive_String(USART_TypeDef *uartx, char msg[], uint16_t size);

int __io_putchar(int ch);

#endif /* INC_UART_H_ */
