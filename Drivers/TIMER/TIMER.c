/*
 ******************************************************************************
 * @file    TIMER.c
 * @brief   General-purpose timer driver implementation.
 *
 * @date    Dec 16, 2026
 * @author  Siddhu
 ******************************************************************************
 */

/* Includes -----------------------------------------------------------------*/

#include "TIMER.h"

/* Function Definitions -----------------------------------------------------*/

/**
 * @brief  Initialize general-purpose timer clock, prescaler, and auto-reload.
 *
 * @param  TIMx:      Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 * @param  Prescaler: Timer prescaler value (1..65536).
 * @param  Period:    Auto-reload period value (1..65535).
 *
 * @retval 0U on success, 1U on invalid parameter.
 */
uint8_t GP_TIMER_Init(TIM_TypeDef *TIMx, uint32_t Prescaler, uint32_t Period) {
	/* Validate peripheral pointer and parameter ranges */
	if ((TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM10 && TIMx != TIM11 && TIMx != TIM9)
			|| (Prescaler == 0U) || (Prescaler > 65536U) || (Period == 0U)
			|| (Period > 65535U)) {
		return 1U;
	}

	/* Enable peripheral clock for the selected timer */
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
 *
 * @param  TIMx: Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 *
 * @retval 0U on success, 1U on invalid parameter.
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
 *
 * @param  TIMx: Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 *
 * @retval 0U on success, 1U on invalid parameter.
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
 *
 * @param  TIMx: Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 *
 * @retval 1U if flag was set (and now cleared), 0U if not set, or 1U on invalid timer.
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
 *
 * @param  TIMx: Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 *
 * @retval 0U on success, 1U on invalid parameter.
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

/**
 * @brief  Configure a timer channel in Output Compare toggle mode.
 *
 * @param  TIMx:    Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 * @param  channel: Timer channel (1..4, subject to timer channel count).
 * @param  CCR:     Compare register value to load.
 *
 * @retval 0U on success, 1U on invalid parameter.
 */
uint8_t TIMER_Output_Compare_Init(TIM_TypeDef *TIMx, uint8_t channel,
		uint32_t CCR) {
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

/**
 * @brief  Configure a timer channel for Input Capture on TIx with selected edge.
 *
 * @param  TIMx:    Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 * @param  channel: Timer channel (1..4, subject to timer channel count).
 * @param  EG:      Edge selection (R_E = rising, F_E = falling, B_E = both).
 *
 * @retval 0U on success, 1U on invalid parameter.
 */
uint8_t TIMER_Input_Cpature_Init(TIM_TypeDef *TIMx, uint8_t channel, uint8_t EG) {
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
	if (EG != R_E && EG != F_E && EG != B_E) {
		return 1U;
	}

	/* Configure input capture mapped on TIx (CCxS = 01) and select edge polarity in CCER */
	switch (channel) {
	case 1U:
		TIMx->CCER &= ~(1U << 0); /* Disable CC1E before changing CC1S/polarity */
		TIMx->CCMR1 &= ~(3U << 0);
		TIMx->CCMR1 |= (1U << 0);  /* CC1S = 01: IC1 mapped on TI1 */
		TIMx->CCER &= ~((1U << 1) | (1U << 3));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 1);               /* Falling edge (CC1P = 1) */
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 1) | (1U << 3)); /* Both edges (CC1P = 1, CC1NP = 1) */
		}
		TIMx->CCER |= (1U << 0);   /* CC1E */
		break;

	case 2U:
		TIMx->CCER &= ~(1U << 4);
		TIMx->CCMR1 &= ~(3U << 8);
		TIMx->CCMR1 |= (1U << 8);  /* CC2S = 01: IC2 mapped on TI2 */
		TIMx->CCER &= ~((1U << 5) | (1U << 7));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 5);
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 5) | (1U << 7));
		}
		TIMx->CCER |= (1U << 4);   /* CC2E */
		break;

	case 3U:
		TIMx->CCER &= ~(1U << 8);
		TIMx->CCMR2 &= ~(3U << 0);
		TIMx->CCMR2 |= (1U << 0);  /* CC3S = 01: IC3 mapped on TI3 */
		TIMx->CCER &= ~((1U << 9) | (1U << 11));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 9);
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 9) | (1U << 11));
		}
		TIMx->CCER |= (1U << 8);   /* CC3E */
		break;

	case 4U:
		TIMx->CCER &= ~(1U << 12);
		TIMx->CCMR2 &= ~(3U << 8);
		TIMx->CCMR2 |= (1U << 8);  /* CC4S = 01: IC4 mapped on TI4 */
		TIMx->CCER &= ~((1U << 13) | (1U << 15));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 13);
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 13) | (1U << 15));
		}
		TIMx->CCER |= (1U << 12);  /* CC4E */
		break;

	default:
		return 1U;
	}

	return 0U;
}

/**
 * @brief  Read elapsed timer ticks between consecutive Channel 1 captures.
 *
 * @param  TIMx:   Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 * @param  period: Pointer to store elapsed ticks when a full interval is ready.
 *
 * @retval 1U when a new period value is written to *period, 0U otherwise.
 */
uint8_t TIMER_Read_Period(TIM_TypeDef *TIMx, volatile uint32_t *period) {
	static uint32_t prev = 0U;
	static uint8_t seen_first = 0U;
	uint32_t now = 0U;

	if ((TIMx == NULL) || (period == NULL)) {
		return 0U;
	}
	if (TIMx != TIM2 && TIMx != TIM3 && TIMx != TIM4 && TIMx != TIM5
			&& TIMx != TIM1 && TIMx != TIM9 && TIMx != TIM10 && TIMx != TIM11) {
		return 0U;
	}
	if ((TIMx->SR & TIMx_CC1IF_FLAG) == 0U) {
		return 0U;
	}

	now = TIMx->CCR1;

	if (seen_first == 0U) {
		prev = now;
		seen_first = 1U;
		return 0U;
	}

	*period = (now >= prev) ? (now - prev)
			: (((uint32_t) TIMx->ARR + 1U - prev) + now);
	prev = now;

	return 1U;
}
