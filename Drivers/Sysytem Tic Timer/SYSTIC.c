/*
 ******************************************************************************
 * @file    SYSTICK.c
 * @brief   SysTick driver implementation.
 *
 * @date    Dec 8, 2026
 * @author  Siddhu
 ******************************************************************************
 */

/* Includes -----------------------------------------------------------------*/

#include "SYSTICK.h"

/* Function Definitions -----------------------------------------------------*/

/**
 * @brief  Blocking millisecond delay using SysTick timer.
 * @param  delay: Delay duration in milliseconds.
 * @retval None
 */
void Delay_ms(uint32_t delay)
{
    /* Reload with number of clocks per millisecond */
    SysTick->LOAD = SYSTICK_LOAD_VAL;

    /* Clear current value register */
    SysTick->VAL = 0;

    /* Select processor clock as SysTick clock source */
    SysTick->CTRL |= SYSTICK_INTERNAL_CLK_SELECT;

    /* Enable SysTick counter */
    SysTick->CTRL |= SYSTICK_CTRL_ENABLE;

    /* Wait until COUNTFLAG is set for each requested millisecond */
    for (int i = 0; i < delay; i++)
    {
        while ((SysTick->CTRL & (1U << 16)) == 0);
    }
}
