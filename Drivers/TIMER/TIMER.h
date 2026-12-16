/*
 ******************************************************************************
 * @file    TIMER.h
 * @brief   General-purpose timer driver function declarations and definitions.
 *
 * @date    Dec 16, 2026
 * @author  Siddhu
 ******************************************************************************
 */

#ifndef INC_TIMER_H_
#define INC_TIMER_H_

/* Includes -----------------------------------------------------------------*/

#include "stm32f4xx.h"
#include <stdint.h>

/* Defines ------------------------------------------------------------------*/

/* APB1 peripheral clock enable bits (RCC->APB1ENR) */
#define TIM2_CLK_EN         (1U << 0)
#define TIM3_CLK_EN         (1U << 1)
#define TIM4_CLK_EN         (1U << 2)
#define TIM5_CLK_EN         (1U << 3)

/* APB2 peripheral clock enable bits (RCC->APB2ENR) */
#define TIM1_CLK_EN         (1U << 0)
#define TIM9_CLK_EN         (1U << 16)
#define TIM10_CLK_EN        (1U << 17)
#define TIM11_CLK_EN        (1U << 18)

#define TIM_16BIT_MAX_PSC   0xFFFFU
#define TIM_16BIT_MAX_ARR   0xFFFFU
#define TIM_32BIT_MAX_ARR   0xFFFFFFFFU

#define TIMx_ENABLE         (1U << 0)
#define TIMx_CMP_FLAG       (1U << 0)

/* Capture/Compare Channel 1 status flag (SR bit 1) */
#define TIMx_CC1IF_FLAG     (1U << 1)

/* Input capture edge selection options */
#define F_E                 0U
#define R_E                 1U
#define B_E                 2U

/* Function Prototypes ------------------------------------------------------*/

uint8_t GP_TIMER_Init(TIM_TypeDef *TIMx, uint32_t Prescaler, uint32_t Period);
uint8_t GP_TIMER_Start(TIM_TypeDef *TIMx);
uint8_t GP_TIMER_Stop(TIM_TypeDef *TIMx);
uint8_t GP_TIMER_Cmpt_Flag(TIM_TypeDef *TIMx);
uint8_t GP_TIMER_Clear_Cmpt_Flag(TIM_TypeDef *TIMx);

uint8_t TIMER_Output_Compare_Init(TIM_TypeDef *TIMx, uint8_t channel,
                                  uint32_t CCR);
uint8_t TIMER_Input_Cpature_Init(TIM_TypeDef *TIMx, uint8_t channel,
                                 uint8_t EG);
uint8_t TIMER_Read_Period(TIM_TypeDef *TIMx, volatile uint32_t *period);

#endif /* INC_TIMER_H_ */
