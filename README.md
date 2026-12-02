# STM32 Peripheral Drivers & Embedded C

[![Embedded C](https://img.shields.io/badge/Language-Embedded%20C-00599C?style=flat-square&logo=c&logoColor=white)](https://en.cppreference.com/w/c)
[![STM32](https://img.shields.io/badge/MCU-STM32%20(ARM%20Cortex--M)-03234B?style=flat-square&logo=stmicroelectronics&logoColor=white)](https://www.st.com/)
[![CMSIS](https://img.shields.io/badge/Standard-CMSIS-2B5C8F?style=flat-square)](https://arm-software.github.io/CMSIS_5/)
[![IDE](https://img.shields.io/badge/IDE-STM32CubeIDE-0284C7?style=flat-square)](https://www.st.com/en/development-tools/stm32cubeide.html)

> **Learning by building. Understanding by debugging.**

A hands-on firmware repository documenting my progression through **STM32 embedded systems development** with **FastBit Embedded Brain Academy**. The focus here is on **ARM Cortex-M architecture**, **CMSIS**, and **direct register-level programming**—writing clean, modular peripheral drivers from scratch rather than relying solely on high-level abstractions.

---

## Core Focus Areas

* **Register-Level Mastery:** Reading reference manuals, bit-field manipulation, and configuring peripheral registers directly.
* **ARM Cortex-M & CMSIS:** Understanding bus matrices, NVIC interrupt handling, memory maps, and CMSIS headers.
* **Reusable Driver Architecture:** Separating hardware-specific driver layers from application test logic.
* **Hardware Debugging:** Verifying signals, timing, and peripheral states using logic analyzers, oscilloscopes, and debugger views.

---

## Syllabus & Modules Covered

| Module / Peripheral | Key Concepts & Drivers | Status |
| :--- | :--- | :---: |
| **GPIO** | Port clock gating, modes, output types, pull-up/pull-down, LED blinking, button input | In Progress |
| **RCC** | System clock sources (HSI/HSE/PLL), prescalers, bus clock configuration (`AHB`, `APB1`, `APB2`) | Planned |
| **EXTI** | Edge detection, interrupt lines, NVIC priority & ISR handling | Planned |
| **Serial Protocols** | **USART** (UART framing, TX/RX), **SPI** (clock polarity/phase, transfers), **I2C** (addressing, read/write sequences) | Planned |
| **Timers, PWM & ADC** | General-purpose/basic timers, PWM generation, analog-to-digital conversion & sampling | Planned |
| **DMA & Advanced** | Direct Memory Access transfers and advanced peripheral integration | Planned |

---

## Tech Stack & Tools

* **Language:** Embedded C
* **Target Family:** STM32 (ARM Cortex-M)
* **Software & Standards:** CMSIS, STM32CubeIDE
* **Verification:** Hardware debugging, register inspection, and bench testing

---

## Repository Structure

```text
├── drivers/          # Custom register-level peripheral driver headers and sources
├── examples/         # Bare-metal test applications and peripheral bring-up demos
├── docs/             # Notes, register summaries, and debugging observations
└── README.md
```

---

*Continuously updated as I build, debug, and move through each module.*