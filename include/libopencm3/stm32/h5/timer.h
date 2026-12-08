/** @defgroup timer_defines Timer Defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx Timers</b>
 *
 * @ingroup STM32H5xx_defines
 *
 * @version 1.0.0
 *
 * LGPL License Terms @ref lgpl_license
 */
/*
 * This file is part of the libopencm3 project.
 *
 * Copyright (C) 2026 David Cureton
 *
 * This library is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this library.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <libopencm3/stm32/common/timer_common_all.h>

/**@{*/

/*
 * The H5 timers have more registers after BDTR, and the DMA burst
 * registers moved to the end of the block.
 */
#undef TIM_DCR
#undef TIM_DMAR
/** DMA control register */
#define TIM_DCR(tim_base)		MMIO32((tim_base) + 0x3DCU)
/** DMA address for full transfer */
#define TIM_DMAR(tim_base)		MMIO32((tim_base) + 0x3E0U)

/** Capture/compare register 5 (TIM1, TIM8) */
#define TIM_CCR5(tim_base)		MMIO32((tim_base) + 0x48U)
/** Capture/compare register 6 (TIM1, TIM8) */
#define TIM_CCR6(tim_base)		MMIO32((tim_base) + 0x4CU)
/** Capture/compare mode register 3 (TIM1, TIM8) */
#define TIM_CCMR3(tim_base)		MMIO32((tim_base) + 0x50U)
/** Deadtime register 2 */
#define TIM_DTR2(tim_base)		MMIO32((tim_base) + 0x54U)
/** Encoder control register */
#define TIM_ECR(tim_base)		MMIO32((tim_base) + 0x58U)
/** Timer input selection register */
#define TIM_TISEL(tim_base)		MMIO32((tim_base) + 0x5CU)
/** Alternate function option register 1 */
#define TIM_AF1(tim_base)		MMIO32((tim_base) + 0x60U)
/** Alternate function option register 2 */
#define TIM_AF2(tim_base)		MMIO32((tim_base) + 0x64U)

/* --- TIMx_TISEL values --------------------------------------------------- */

#define TIM_TISEL_TI1SEL_SHIFT		0U
#define TIM_TISEL_TI2SEL_SHIFT		8U
#define TIM_TISEL_TI3SEL_SHIFT		16U
#define TIM_TISEL_TI4SEL_SHIFT		24U
#define TIM_TISEL_TIxSEL_MASK		0xFU

/** Input capture polarity */
enum tim_ic_pol {
	TIM_IC_RISING,
	TIM_IC_FALLING,
	TIM_IC_BOTH,
};

/**
 * Timer input selection (TIMx_TISEL). Input 0 is the channel's own pin;
 * the others are internal signals listed per timer in the reference manual.
 */
enum tim_ic_sel {
	TIM_IC_SEL_IN0,
	TIM_IC_SEL_IN1,
	TIM_IC_SEL_IN2,
	TIM_IC_SEL_IN3,
	TIM_IC_SEL_IN4,
	TIM_IC_SEL_IN5,
	TIM_IC_SEL_IN6,
	TIM_IC_SEL_IN7,
	TIM_IC_SEL_IN8,
	TIM_IC_SEL_IN9,
	TIM_IC_SEL_IN10,
	TIM_IC_SEL_IN11,
	TIM_IC_SEL_IN12,
	TIM_IC_SEL_IN13,
	TIM_IC_SEL_IN14,
	TIM_IC_SEL_IN15,
};

BEGIN_DECLS

void timer_ic_set_polarity(uint32_t timer_peripheral, enum tim_ic_id ic,
			   enum tim_ic_pol pol);
void timer_ic_input_selection(uint32_t timer_peripheral, enum tim_ic_id ic,
			      enum tim_ic_sel sel);

END_DECLS

/**@}*/
