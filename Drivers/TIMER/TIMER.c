/*
 ******************************************************************************
 * @file    TIMER.c
 * @brief   General-purpose timer driver implementation.
 *
 * @date    Dec 8, 2026
 * @author  Siddhu
 ******************************************************************************
 */

/* Includes -----------------------------------------------------------------*/

#include "TIMER.h"

/* Function Definitions -----------------------------------------------------*/

/**
 * @brief  Initialize general-purpose timer clock, prescaler, and auto-reload.
 * @param  TIMx: Pointer to timer peripheral (TIM2..TIM5).
 * @param  Prescaler: Timer prescaler value (1..65536).
 * @param  Period: Auto-reload period value (1..65535).
 * @retval 0 on success, 1 on invalid parameter.
 */
uint8_t GP_TIMER_Init(TIM_TypeDef *TIMx, uint32_t Prescaler, uint32_t Period) {
	/* Validate peripheral pointer and parameter ranges */
	if ((TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM10 && TIMx != TIM11 && TIMx != TIM9)
			|| (Prescaler == 0U) || (Prescaler > 65536U) || (Period == 0U)
			|| (Period > 65535U)) {
		return 1U;
	}

	/* Enable peripheral clock on APB1 for the selected timer */
	if (TIMx == TIM2) {
		RCC->APB1ENR |= TIM2_CLK_EN;
	} else if (TIMx == TIM3) {
		RCC->APB1ENR |= TIM3_CLK_EN;
	} else if (TIMx == TIM4) {
		RCC->APB1ENR |= TIM4_CLK_EN;
	} else if (TIMx == TIM5) {
		RCC->APB1ENR |= TIM5_CLK_EN;
	} else if (TIMx == TIM1) {
		if (Period > TIM_16BIT_MAX_ARR)
			return 1U;
		RCC->APB2ENR |= TIM1_CLK_EN;
	} else if (TIMx == TIM10) {
		if (Period > TIM_16BIT_MAX_ARR)
			return 1U;
		RCC->APB2ENR |= TIM10_CLK_EN;
	} else if (TIMx == TIM11) {
		if (Period > TIM_16BIT_MAX_ARR)
			return 1U;
		RCC->APB2ENR |= TIM11_CLK_EN;
	} else if (TIMx == TIM9) {
		if (Period > TIM_16BIT_MAX_ARR)
			return 1U;
		RCC->APB2ENR |= TIM9_CLK_EN;
	}

	/* Reset counter and load prescaler and period registers */
	TIMx->CNT = 0U;
	TIMx->PSC = (uint16_t) (Prescaler - 1U);
	TIMx->ARR = (uint16_t) (Period - 1U);

	return 0U;
}

/**
 * @brief  Start the general-purpose timer counter.
 * @param  TIMx: Pointer to timer peripheral (TIM2..TIM5).
 * @retval 0 on success, 1 on invalid parameter.
 */
uint8_t GP_TIMER_Start(TIM_TypeDef *TIMx) {
	/* Validate peripheral pointer */
	if (TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM9 && TIMx != TIM10 && TIMx != TIM11) {
		return 1U;
	}

	/* Enable timer counter in CR1 */
	TIMx->CR1 |= TIMx_ENABLE;

	return 0U;
}

/**
 * @brief  Stop the general-purpose timer counter.
 * @param  TIMx: Pointer to timer peripheral (TIM2..TIM5).
 * @retval 0 on success, 1 on invalid parameter.
 */
uint8_t GP_TIMER_Stop(TIM_TypeDef *TIMx) {
	/* Validate peripheral pointer */
	if (TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM9 && TIMx != TIM10 && TIMx != TIM11) {
		return 1U;
	}

	/* Disable timer counter in CR1 */
	TIMx->CR1 &= ~TIMx_ENABLE;

	return 0U;
}

/**
 * @brief  Check and clear the timer status flag.
 * @param  TIMx: Pointer to timer peripheral (TIM2..TIM5).
 * @retval 1 if flag was set (and now cleared), 0 if not set, or 1 on invalid timer.
 */
uint8_t GP_TIMER_Cmpt_Flag(TIM_TypeDef *TIMx) {
	/* Validate peripheral pointer */
	if (TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM9 && TIMx != TIM10 && TIMx != TIM11) {
		return 1U;
	}

	/* Check if flag is set; if so, clear it and return 1 */
	if ((TIMx->SR & TIMx_CMP_FLAG) == 0U) {
		return 0U;
	} else {
		GP_TIMER_Clear_Cmpt_Flag(TIMx);
		return 1U;
	}
}

/**
 * @brief  Clear the timer status flag.
 * @param  TIMx: Pointer to timer peripheral (TIM2..TIM5).
 * @retval 0 on success, 1 on invalid parameter.
 */
uint8_t GP_TIMER_Clear_Cmpt_Flag(TIM_TypeDef *TIMx) {
	/* Validate peripheral pointer */
	if (TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM9 && TIMx != TIM10 && TIMx != TIM11) {
		return 1U;
	}

	/* Clear flag bit in status register */
	TIMx->SR &= ~TIMx_CMP_FLAG;

	return 0U;
}

uint8_t TIMER_Toggle_Init(TIM_TypeDef *TIMx, uint8_t channel, uint32_t CCR) {
	if (TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM9 && TIMx != TIM10 && TIMx != TIM11) {
		return 1U;
	}
	if (channel < 1U || channel > 4U) {
		return 1U;
	}
	if ((TIMx == TIM10 || TIMx == TIM11) && channel != 1U) {
		return 1U;
	}
	if (TIMx == TIM9 && channel > 2U) {
		return 1U;
	}

	/* Toggle on match: OCxM = 011 (bits [6:4] for ch1/ch3, [14:12] for ch2/ch4) */
	switch (channel) {
	case 1U:
		TIMx->CCMR1 &= ~(7U << 4);
		TIMx->CCMR1 |= (3U << 4);
		TIMx->CCR1 = CCR;
		TIMx->CCER |= (1U << 0); /* CC1E */
		if (TIMx == TIM1) {
			TIMx->CCER |= (1U << 2); /* CC1NE for CH1N pins such as PB13 */
		}
		break;

	case 2U:
		TIMx->CCMR1 &= ~(7U << 12);
		TIMx->CCMR1 |= (3U << 12);
		TIMx->CCR2 = CCR;
		TIMx->CCER |= (1U << 4); /* CC2E */
		if (TIMx == TIM1) {
			TIMx->CCER |= (1U << 6); /* CC2NE */
		}
		break;

	case 3U:
		TIMx->CCMR2 &= ~(7U << 4);
		TIMx->CCMR2 |= (3U << 4);
		TIMx->CCR3 = CCR;
		TIMx->CCER |= (1U << 8); /* CC3E */
		if (TIMx == TIM1) {
			TIMx->CCER |= (1U << 10); /* CC3NE */
		}
		break;

	case 4U:
		TIMx->CCMR2 &= ~(7U << 12);
		TIMx->CCMR2 |= (3U << 12);
		TIMx->CCR4 = CCR;
		TIMx->CCER |= (1U << 12); /* CC4E */
		break;

	default:
		return 1U;
	}

	if (TIMx == TIM1) {
		TIMx->BDTR |= (1U << 15); /* MOE: Main output enable */
	}

	return 0U;
}
