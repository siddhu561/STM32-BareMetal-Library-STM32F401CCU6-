# STM32 Bare-Metal Peripheral Drivers

[![Embedded C](https://img.shields.io/badge/Language-Embedded%20C-00599C?style=flat-square&logo=c&logoColor=white)](https://en.cppreference.com/w/c)
[![STM32](https://img.shields.io/badge/MCU-STM32F401CCU6-03234B?style=flat-square&logo=stmicroelectronics&logoColor=white)](https://www.st.com/)
[![CMSIS](https://img.shields.io/badge/Standard-CMSIS-2B5C8F?style=flat-square)](https://arm-software.github.io/CMSIS_5/)
[![IDE](https://img.shields.io/badge/IDE-STM32CubeIDE-0284C7?style=flat-square)](https://www.st.com/en/development-tools/stm32cubeide.html)

> **Learning by building. Understanding by debugging.**

A collection of register-level Embedded C drivers for the **STM32F401CCU6 (ARM Cortex-M4)**. I am building these while studying STM32 firmware development with FastBit Embedded Brain Academy. Each driver has its own source, header, and usage notes.

## Implemented drivers

| Driver | Current functionality | Files |
| --- | --- | --- |
| GPIO | Configure pins; read, write, toggle, and blink | [GPIO](Drivers/GPIO/Readme.md) |
| UART | Initialize USART, configure baud rate, transmit and receive; redirect `printf` to USART2 | [UART](Drivers/UART/Readme.md) |
| ADC | ADC1 channel setup and polling-based single or continuous conversions | [ADC](Drivers/ADC/Readme.md) |
| SysTick | Blocking millisecond delay using the Cortex-M SysTick timer | [SysTick](Drivers/Sysytem%20Tic%20Timer/Readme.md) |

The SysTick delay currently assumes a **16 MHz** processor clock. Check each driver's README and source before using it with a different clock setup or board. These are learning implementations under active development.

## Repository structure

```text
├── Drivers/
│   ├── GPIO/                  GPIO.c, GPIO.h, Readme.md
│   ├── UART/                  UART.c, UART.h, Readme.md
│   ├── ADC/                   ADC.c, ADC.h, Readme.md
│   └── Sysytem Tic Timer/     SYSTIC.c, SYSTIC.h, Readme.md
├── Refrence Docs/             STM32 datasheet, reference manual, Cortex-M4 guide
└── README.md
```

Directory and file spellings above match the current repository.

## Focus and tools

- Direct peripheral register configuration, CMSIS, and ARM Cortex-M architecture
- Embedded C and STM32CubeIDE
- Debugging with register inspection and bench measurements

More peripheral drivers and examples will be added as they are developed.
