# STM32 I2C Driver

A basic STM32F4 I2C driver developed using bare-metal register-level programming in Embedded C. The current implementation focuses on peripheral initialization in Standard Mode (100 kHz).

## What is I2C?

I2C (Inter-Integrated Circuit) is a synchronous serial communication protocol that uses two open-drain lines: SDA (data) and SCL (clock). Multiple addressed devices can share the same bus using pull-up resistors.

## Registers Used

| Register | Function |
|---|---|
| `RCC->APB1ENR` | Enables the I2C peripheral clock |
| `I2Cx->CR1` | Resets and enables the I2C peripheral |
| `I2Cx->CR2` | Configures the APB1 peripheral clock frequency in MHz |
| `I2Cx->CCR` | Configures the SCL clock divider |
| `I2Cx->TRISE` | Configures the maximum SCL rise time |

## Function Prototypes

Current declaration in [I2C.h](I2C.h):

```c
void I2C_Init(I2C_TypeDef);
```

The intended interface is `void I2C_Init(I2C_TypeDef *I2Cx);`, since CMSIS peripheral instances are pointers. The declaration and implementation require correction before use.

## Clock Configuration

For Standard Mode with a 16 MHz APB1 peripheral clock:

```text
CR2.FREQ = PCLK1 / 1000000 = 16
CCR      = PCLK1 / (2 × SCL frequency)
         = 16000000 / (2 × 100000) = 80
TRISE    = PCLK1 / 1000000 + 1 = 17
```

## Configuration Macros

```c
#define SRESET      (1U << 15)
#define SD_TRISE    17
```

## Notes

- GPIO pins must be configured separately in alternate-function open-drain mode with suitable pull-up resistors.
- Initialization is under development: the peripheral pointer type, `I2cx` typo, return statement in the void function, and APB1 clock-enable bit positions (21, 22 and 23 for I2C1, I2C2 and I2C3) need correction in [I2C.c](I2C.c).
- START, STOP, address handling, transmission and reception functions are not yet implemented.

## Author

**Siddhu**

*STM32 Bare-Metal Driver Development*
