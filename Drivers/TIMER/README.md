# General-purpose timer driver

TIM2–TIM5 counter and update-event polling driver. See [TIMER.h](TIMER.h) and [TIMER.c](TIMER.c).

![STM32 timer clock path](timer-clock-path.jpg)

## Clock and period

The diagram shows the clock path; on STM32F401, an APB prescaler greater than 1 **doubles the timer clock** relative to PCLK:

```text
HCLK      = SYSCLK / AHB_prescaler
PCLK1     = HCLK / APB1_prescaler
TIMx_CLK  = PCLK1                  (APB1_prescaler = 1)
          = 2 × PCLK1              (APB1_prescaler > 1)
Count_Hz  = TIMx_CLK / (PSC + 1)
Update_Hz = TIMx_CLK / ((PSC + 1) × (ARR + 1))
Period_s  = (PSC + 1) × (ARR + 1) / TIMx_CLK
```

`GP_TIMER_Init(TIMx, Prescaler, Period)` writes `PSC = Prescaler - 1` and `ARR = Period - 1`. Thus `Period_s = Prescaler × Period / TIMx_CLK`.

Example: with TIM2 clocked at 84 MHz, `GP_TIMER_Init(TIM2, 8400, 10000)` requests a 1-second update period. Call `GP_TIMER_Start(TIM2)`, then poll `GP_TIMER_Cmpt_Flag(TIM2)`; it returns 1 and clears the update flag when set. `GP_TIMER_Stop(TIM2)` stops the counter.
