# STM32 ADC Driver

A basic STM32F4 ADC1 driver developed using bare-metal register-level programming in Embedded C. It selects one input channel and supports single or continuous conversions using polling.

## What is ADC?

An ADC (Analog-to-Digital Converter) converts an analog input voltage into a digital value. With the default 12-bit resolution, ADC1 returns values from 0 to 4095.

## Registers Used

| Register | Function |
|---|---|
| `RCC->AHB1ENR` | Enables the GPIO port clock |
| `RCC->APB2ENR` | Enables the ADC1 clock |
| `GPIOx->MODER` | Sets the input pin to analog mode |
| `GPIOx->PUPDR` | Disables the internal pull-up and pull-down on the input pin |
| `ADC1->SQR1` | Sets the regular sequence length to one conversion |
| `ADC1->SQR3` | Selects the channel for the first conversion |
| `ADC1->CR2` | Powers ADC1 on or off, selects continuous mode, and starts a conversion |
| `ADC1->SR` | Holds the end-of-conversion flag |
| `ADC1->DR` | Holds the conversion result |

## Function Prototypes

```c
uint8_t ADC_Init(uint8_t channel);

uint8_t ADC_Start_Conversion(uint8_t channel);

uint8_t ADC_Start_Contionous_Conversion(uint8_t channel);

uint8_t ADC_Stop_Conversion(uint8_t channel);

uint16_t ADC_Read(uint8_t channel);
```

The initialization, start, and stop functions return `1U` on success and `0U` on error. Pass the channel selected by `ADC_Init()` to each subsequent call. `ADC_Read()` waits for conversion to finish, so call it after starting a conversion. A reading of zero is a valid sample.

## ADC1 Channels

| Channels | GPIO pins | STM32F401CCU6 |
|---|---|---|
| 1–7 | PA1–PA7 | Available |
| 8–9 | PB0–PB1 | Available |
| 10–15 | PC0–PC5 | Use only on packages that expose these pins |

## Usage in main.c

```c
#include "ADC.h"

static volatile uint16_t adc_value;

int main(void)
{
    const uint8_t channel = 1U; /* PA1 */

    ADC_Init(channel);

    while (1)
    {
        ADC_Start_Conversion(channel);
        adc_value = ADC_Read(channel);
    }
}
```

For continuous sampling, call `ADC_Start_Contionous_Conversion()` once and call `ADC_Read()` for each sample. Call `ADC_Stop_Conversion()` to stop ADC1.

The example assumes the default clock setup. If your application changes the system clock, keep `SystemCoreClock` current and set the ADC prescaler so the ADC clock stays within the datasheet limit.

## Author

**Siddhu**

*STM32 Bare-Metal Driver Development*
