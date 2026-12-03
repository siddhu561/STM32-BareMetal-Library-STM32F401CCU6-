# STM32 GPIO Driver

A basic STM32F4 GPIO driver developed using bare-metal register-level programming in Embedded C.

## What is GPIO?

GPIO (General Purpose Input/Output) allows a microcontroller to interact with external hardware by configuring pins as digital inputs or outputs.

## Registers Used

| Register | Function |
|---|---|
| `RCC->AHB1ENR` | Enables the GPIO peripheral clock |
| `GPIOx->MODER` | Configures pin mode (Input/Output) |
| `GPIOx->IDR` | Reads the input pin state |
| `GPIOx->ODR` | Reads or modifies the output state |
| `GPIOx->BSRR` | Sets or resets output pins atomically |

## Function Prototypes

```c
uint8_t GPIO_Init(GPIO_TypeDef *port, uint8_t pin, uint8_t mode);

uint8_t GPIO_Write(GPIO_TypeDef *port, uint8_t pin, uint8_t state);

uint8_t GPIO_Read(GPIO_TypeDef *port, uint8_t pin);

uint8_t GPIO_Toggle(GPIO_TypeDef *port, uint8_t pin);

uint8_t GPIO_Blink(GPIO_TypeDef *port, uint8_t pin,
                   uint8_t delay, uint8_t count);
```

## Configuration Macros

```c
#define GPIO_HIGH    1U
#define GPIO_LOW     0U

#define GPIO_IN      0U
#define GPIO_OUT     1U
```

## Author

**Siddhu**

*STM32 Bare-Metal Driver Development*
