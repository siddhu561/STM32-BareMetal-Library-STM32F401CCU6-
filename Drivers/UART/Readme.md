
# STM32 UART Driver

A basic STM32F4 UART driver developed using bare-metal register-level programming in Embedded C.

## What is UART?

UART (Universal Asynchronous Receiver/Transmitter) is a serial communication protocol that allows a microcontroller to transmit and receive data serially using TX and RX pins.

## Registers Used

| **Register**   | **Function** |
| -------------- | ------------ |
| `RCC->APB1ENR` | Enables USART2 peripheral clock |
| `RCC->APB2ENR` | Enables USART1 and USART6 peripheral clocks |
| `GPIOx->AFR`   | Configures GPIO pins for UART Alternate Function |
| `USARTx->BRR`  | Configures the baud rate |
| `USARTx->CR1`  | Enables UART, transmitter and receiver |
| `USARTx->SR`   | Checks transmission and reception status |
| `USARTx->DR`   | Holds transmitted and received data |

## Function Prototypes

uint8_t UART_Init(USART_TypeDef *uartx, GPIO_TypeDef *GPIOx, uint8_t Rx_Pin, uint8_t Tx_Pin, uint32_t clk, uint32_t Baud);

uint8_t UART_Set_Baud(USART_TypeDef *uartx, uint32_t Baud, uint32_t clk);

uint8_t UART_Transsmit(USART_TypeDef *uartx, char msg[]);

uint8_t UART_Receive(USART_TypeDef *uartx, char *data);

uint8_t UART_Receive_String(USART_TypeDef *uartx, char msg[], uint16_t size);

## printf Redirection to UART

The `printf()` function is redirected to USART2 using the `__io_putchar()` function, allowing formatted text to be transmitted through UART.

### Implementation in UART.c

```c
int __io_putchar(int ch) {
    UART_Transsmit(USART2, (char *) &ch);
    return ch;
}
```

### Usage in main.c

```c
#include "UART.h"
#include <stdio.h>

int main(void) {

    UART_Init(USART2, GPIOA, 3, 2, 16000000U, 115200U);

    printf("UART Initialized\r\n");
    printf("Hello STM32\r\n");

    while (1) {

    }
}
```

The example assumes a 16 MHz USART2 peripheral clock and the appropriate C library `printf` retargeting configuration.

### Working

1. `printf()` passes characters to `__io_putchar()` through the configured C library retargeting mechanism.
2. `__io_putchar()` forwards characters to `UART_Transsmit()`.
3. `UART_Transsmit()` writes data to the USART2 data register.
4. The characters are transmitted through the USART2 TX pin (PA2).

## Configuration Macros

#define USART1_EN    (1U << 4)
#define USART2_EN    (1U << 17)
#define USART6_EN    (1U << 5)

#define UART_UE      (1U << 13)
#define UART_TE      (1U << 3)
#define UART_RE      (1U << 2)

#define UART_TXE     (1U << 7)
#define UART_RXNE    (1U << 5)
#define UART_TC      (1U << 6)

## Author

**Siddhu**

*STM32 Bare-Metal Driver Development*
