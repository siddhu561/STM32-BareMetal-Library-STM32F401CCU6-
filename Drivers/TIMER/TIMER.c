/**
 * @brief  Initialize timer channel in output compare toggle mode.
 * @param  TIMx: Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 * @param  channel: Output compare channel (1..4; 1..2 for TIM9, 1 for TIM10/TIM11).
 * @param  CCR: Compare register preload value.
 * @retval 0 on success, 1 on invalid parameter.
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
 * @brief  Initialize timer channel in input capture mode on TIx.
 * @param  TIMx: Pointer to timer peripheral (TIM1, TIM2..TIM5, TIM9..TIM11).
 * @param  channel: Input capture channel (1..4; 1..2 for TIM9, 1 for TIM10/TIM11).
 * @param  EG: Active edge selection (R_E, F_E, or B_E).
 * @retval 0 on success, 1 on invalid parameter.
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
		TIMx->CCMR1 |= (1U << 0); /* CC1S = 01: IC1 mapped on TI1 */
		TIMx->CCER &= ~((1U << 1) | (1U << 3));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 1); /* Falling edge (CC1P = 1) */
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 1) | (1U << 3)); /* Both edges (CC1P = 1, CC1NP = 1) */
		}
		TIMx->CCER |= (1U << 0); /* CC1E */
		break;

	case 2U:
		TIMx->CCER &= ~(1U << 4);
		TIMx->CCMR1 &= ~(3U << 8);
		TIMx->CCMR1 |= (1U << 8); /* CC2S = 01: IC2 mapped on TI2 */
		TIMx->CCER &= ~((1U << 5) | (1U << 7));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 5);
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 5) | (1U << 7));
		}
		TIMx->CCER |= (1U << 4); /* CC2E */
		break;

	case 3U:
		TIMx->CCER &= ~(1U << 8);
		TIMx->CCMR2 &= ~(3U << 0);
		TIMx->CCMR2 |= (1U << 0); /* CC3S = 01: IC3 mapped on TI3 */
		TIMx->CCER &= ~((1U << 9) | (1U << 11));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 9);
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 9) | (1U << 11));
		}
		TIMx->CCER |= (1U << 8); /* CC3E */
		break;

	case 4U:
		TIMx->CCER &= ~(1U << 12);
		TIMx->CCMR2 &= ~(3U << 8);
		TIMx->CCMR2 |= (1U << 8); /* CC4S = 01: IC4 mapped on TI4 */
		TIMx->CCER &= ~((1U << 13) | (1U << 15));
		if (EG == F_E) {
			TIMx->CCER |= (1U << 13);
		} else if (EG == B_E) {
			TIMx->CCER |= ((1U << 13) | (1U << 15));
		}
		TIMx->CCER |= (1U << 12); /* CC4E */
		break;

	default:
		return 1U;
	}

	return 0U;
}

/**
 * @brief  Compute elapsed timer ticks between two Channel 1 input capture events.
 * @param  TIMx: Pointer to timer peripheral.
 * @param  period: Pointer to store measured period in timer ticks.
 * @retval 1 when a new period is computed, 0 if no new capture or only the first edge was seen.
 */
static uint8_t TIMER_Read_Period(TIM_TypeDef *TIMx, volatile uint32_t *period) {
	static uint32_t prev = 0U;
	static uint8_t seen_first = 0U;
	uint32_t now = 0U;

	if ((TIMx->SR & TIM3_CC1IF) == 0U) {
		return 0U;
	}

	now = TIMx->CCR1; /* Reading CCR1 clears CC1IF */

	if (seen_first == 0U) {
		prev = now;
		seen_first = 1U;
		return 0U;
	}

	*period =
			(now >= prev) ?
					(now - prev) : (((uint32_t) TIMx->ARR + 1U - prev) + now);
	prev = now;
	return 1U;
}
