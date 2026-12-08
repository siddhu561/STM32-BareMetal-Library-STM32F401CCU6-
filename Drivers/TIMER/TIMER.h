/*
 ******************************************************************************
 * @file    TIMER.h
 * @brief   General-purpose timer driver function declarations and definitions.
 *
 * @date    Dec 8, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

/* Includes -----------------------------------------------------------------*/

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* Defines ------------------------------------------------------------------*/

#define TIM2_CLK_EN     (1U << 0)
#define TIM3_CLK_EN     (1U << 1)
#define TIM4_CLK_EN     (1U << 2)
#define TIM5_CLK_EN     (1U << 3)

#define TIMx_ENABLE     (1U << 0)
#define TIMx_CMP_FLAG   (1U << 0)

/* Function Prototypes ------------------------------------------------------*/

uint8_t GP_TIMER_Init(TIM_TypeDef *TIMx, uint32_t Prescaler, uint32_t Period);
uint8_t GP_TIMER_Start(TIM_TypeDef *TIMx);
uint8_t GP_TIMER_Stop(TIM_TypeDef *TIMx);
uint8_t GP_TIMER_Cmpt_Flag(TIM_TypeDef *TIMx);
uint8_t GP_TIMER_Clear_Cmpt_Flag(TIM_TypeDef *TIMx);

#endif /* INC_TIMER_H_ */
