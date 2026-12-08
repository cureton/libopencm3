/** @defgroup timer_file Timers
 *
 * @ingroup STM32H5xx
 *
 * @brief <b>libopencm3 STM32H5xx Timers</b>
 *
 * @version 1.0.0
 *
 * The H5 timers are covered by the common timer code; this adds the input
 * capture features that differ from the older timers.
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

/**@{*/

#include <libopencm3/stm32/timer.h>

/**
 * Set the edge(s) an input capture channel triggers on.
 *
 * @param timer_peripheral timer register base, @ref tim_reg_base
 * @param ic input capture channel (TIM_IC1 to TIM_IC4)
 * @param pol rising, falling or both edges
 */
void timer_ic_set_polarity(uint32_t timer_peripheral, enum tim_ic_id ic,
			   enum tim_ic_pol pol)
{
	/* CCxP is bit 4n+1 and CCxNP bit 4n+3 of CCER. */
	if (ic > TIM_IC4) {
		return;
	}

	const uint32_t p = TIM_CCER_CC1P << (4U * ic);
	const uint32_t np = TIM_CCER_CC1NP << (4U * ic);
	uint32_t ccer = TIM_CCER(timer_peripheral) & ~(p | np);

	if (pol == TIM_IC_FALLING) {
		ccer |= p;
	} else if (pol == TIM_IC_BOTH) {
		ccer |= p | np;
	}
	TIM_CCER(timer_peripheral) = ccer;
}

/**
 * Select what feeds an input capture channel (TIMx_TISEL).
 *
 * @param timer_peripheral timer register base, @ref tim_reg_base
 * @param ic input capture channel (TIM_IC1 to TIM_IC4)
 * @param sel TIM_IC_SEL_IN0 for the channel's pin, or an internal signal
 */
void timer_ic_input_selection(uint32_t timer_peripheral, enum tim_ic_id ic,
			      enum tim_ic_sel sel)
{
	if (ic > TIM_IC4) {
		return;
	}

	const uint32_t shift = TIM_TISEL_TI1SEL_SHIFT + 8U * ic;
	TIM_TISEL(timer_peripheral) =
		(TIM_TISEL(timer_peripheral) & ~(TIM_TISEL_TIxSEL_MASK << shift)) |
		(((uint32_t)sel & TIM_TISEL_TIxSEL_MASK) << shift);
}

/**@}*/
