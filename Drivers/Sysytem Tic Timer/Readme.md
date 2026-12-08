# SysTick Driver (STM32F4)

A lightweight bare-metal SysTick delay driver for STM32F4 microcontrollers using CMSIS peripheral definitions.

## Files

* `SYSTICK.h` — Header guard, includes, SysTick configuration macros (`SYSTICK_LOAD_VAL`, `SYSTICK_CTRL_ENABLE`, `SYSTICK_INTERNAL_CLK_SELECT`, `SYSTICK_CTRL_COUNTFLAG`), and `Delay_ms` prototype.
* `SYSTICK.c` — Implementation of the blocking millisecond delay function `Delay_ms(uint32_t delay)`.

## How It Works

`Delay_ms(uint32_t delay)` configures the ARM Cortex-M SysTick timer for a 1 ms tick and polls the `COUNTFLAG` bit (`1U << 16`) in `SysTick->CTRL` for each requested millisecond:

1. Loads `SYSTICK_LOAD_VAL` (`16000U`, corresponding to 1 ms at a 16 MHz clock) into `SysTick->LOAD`.
2. Clears `SysTick->VAL` to `0`.
3. Selects the internal processor clock (`SYSTICK_INTERNAL_CLK_SELECT`) and enables the counter (`SYSTICK_CTRL_ENABLE`).
4. Loops `delay` times, waiting on `(SysTick->CTRL & (1U << 16)) == 0` until each 1 ms interval completes.

## Configuration & Notes

* **Clock frequency:** `16000U` assumes a **16 MHz** clock driving SysTick. Update `SYSTICK_LOAD_VAL` if your system or SysTick clock runs at a different frequency.
* **Blocking behaviour:** `Delay_ms` busy-waits in a `while` loop until the delay finishes.
* **Author:** Siddhu (Created: Dec 8, 2026)