/** @defgroup lptimer_file LPTIM peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 STM32H5xx Low Power Timers</b>
 *
 * Functions for the H5 LPTIM features the older LPTIM doesn't have: the
 * second capture/compare channel, input capture, the repetition counter and
 * the input multiplexers. The common lptimer_* functions cover the rest;
 * see @ref lptimer_defines for which registers need the LPTIM enabled.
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

#include <libopencm3/stm32/lptimer.h>

#define CH_SHIFT(channel) \
	((channel) == LPTIM_CHANNEL2 ? LPTIM_CCMR1_CH2_SHIFT : 0U)

/**
 * Wait for a register write to complete, then clear its flag.
 * @param lptimer_peripheral LPTIM base address
 * @param flag LPTIM_ISR_ARROK, LPTIM_ISR_CMP1OK, LPTIM_ISR_CMP2OK,
 *	LPTIM_ISR_REPOK or LPTIM_ISR_DIEROK
 */
void lptimer_wait_write_done(uint32_t lptimer_peripheral, uint32_t flag)
{
	while (!(LPTIM_ISR(lptimer_peripheral) & flag));
	/* The clear bits are at the same positions as the flags. */
	LPTIM_ICR(lptimer_peripheral) = flag;
}

/**
 * Read the counter while it counts on a clock asynchronous to the bus
 * clock: read it until two reads agree (RM0492), up to 4 times, then give
 * the last read. A counter that changes between every two reads (a kernel
 * clock near the bus clock) can't be checked this way. Not usable with
 * LPTIM_CR_RSTARE, where reads reset the counter.
 * @param lptimer_peripheral LPTIM base address
 */
uint16_t lptimer_read_counter(uint32_t lptimer_peripheral)
{
	uint16_t a, b = LPTIM_CNT(lptimer_peripheral);

	for (int i = 0; i < 4; i++) {
		a = b;
		b = LPTIM_CNT(lptimer_peripheral);
		if (a == b) {
			break;
		}
	}
	return b;
}

/**
 * Set the repetition counter: an update event (LPTIM_ISR_UE) comes every
 * repetition + 1 counter periods. The LPTIM must be enabled; waits for the
 * write to complete.
 * @param lptimer_peripheral LPTIM base address
 * @param repetition 0 to 255
 */
void lptimer_set_repetition(uint32_t lptimer_peripheral, uint8_t repetition)
{
	LPTIM_RCR(lptimer_peripheral) = repetition;
	lptimer_wait_write_done(lptimer_peripheral, LPTIM_ISR_REPOK);
}

/**
 * Set a channel's compare value (LPTIM_CCR1 or LPTIM_CCR2). The LPTIM must
 * be enabled; wait for LPTIM_ISR_CMP1OK or LPTIM_ISR_CMP2OK before writing
 * the same channel again.
 * @param lptimer_peripheral LPTIM base address
 * @param channel channel
 * @param value compare value
 */
void lptimer_set_channel_compare(uint32_t lptimer_peripheral,
				 enum lptimer_channel channel, uint16_t value)
{
	if (channel == LPTIM_CHANNEL2) {
		LPTIM_CCR2(lptimer_peripheral) = value;
	} else {
		LPTIM_CCR1(lptimer_peripheral) = value;
	}
}

/**
 * Read a channel's captured counter value; this clears its CCxIF flag.
 * @param lptimer_peripheral LPTIM base address
 * @param channel channel
 */
uint16_t lptimer_get_capture(uint32_t lptimer_peripheral,
			     enum lptimer_channel channel)
{
	if (channel == LPTIM_CHANNEL2) {
		return LPTIM_CCR2(lptimer_peripheral);
	}
	return LPTIM_CCR1(lptimer_peripheral);
}

/**
 * Put a channel in PWM output mode. The channel must be disabled. With
 * active high polarity, the output is high while the counter is above the
 * compare value (up to LPTIM_ARR).
 * @param lptimer_peripheral LPTIM base address
 * @param channel channel
 * @param active_low invert the output
 */
void lptimer_oc_configure(uint32_t lptimer_peripheral,
			  enum lptimer_channel channel, bool active_low)
{
	const uint32_t shift = CH_SHIFT(channel);
	uint32_t reg32 = LPTIM_CCMR1(lptimer_peripheral);

	reg32 &= ~((LPTIM_CCMR1_CC1SEL |
		    (LPTIM_CCMR1_CC1P_MASK << LPTIM_CCMR1_CC1P_SHIFT)) << shift);
	if (active_low) {
		reg32 |= (1U << LPTIM_CCMR1_CC1P_SHIFT) << shift;
	}
	LPTIM_CCMR1(lptimer_peripheral) = reg32;
}

/**
 * Put a channel in input capture mode. The channel must be disabled.
 * @param lptimer_peripheral LPTIM base address
 * @param channel channel
 * @param edge @ref lptim_ccmr1_ccxp
 * @param prescaler @ref lptim_ccmr1_icxpsc
 * @param filter @ref lptim_ccmr1_icxf (needs an internal kernel clock)
 */
void lptimer_ic_configure(uint32_t lptimer_peripheral,
			  enum lptimer_channel channel, uint32_t edge,
			  uint32_t prescaler, uint32_t filter)
{
	const uint32_t shift = CH_SHIFT(channel);
	uint32_t reg32 = LPTIM_CCMR1(lptimer_peripheral);

	reg32 &= ~((LPTIM_CCMR1_CC1SEL |
		    (LPTIM_CCMR1_CC1P_MASK << LPTIM_CCMR1_CC1P_SHIFT) |
		    (LPTIM_CCMR1_IC1PSC_MASK << LPTIM_CCMR1_IC1PSC_SHIFT) |
		    (LPTIM_CCMR1_IC1F_MASK << LPTIM_CCMR1_IC1F_SHIFT)) << shift);
	reg32 |= (LPTIM_CCMR1_CC1SEL |
		  ((edge & LPTIM_CCMR1_CC1P_MASK) << LPTIM_CCMR1_CC1P_SHIFT) |
		  ((prescaler & LPTIM_CCMR1_IC1PSC_MASK) << LPTIM_CCMR1_IC1PSC_SHIFT) |
		  ((filter & LPTIM_CCMR1_IC1F_MASK) << LPTIM_CCMR1_IC1F_SHIFT)) << shift;
	LPTIM_CCMR1(lptimer_peripheral) = reg32;
}

/**
 * Enable a channel: its PWM output, or its capture. After a write to
 * LPTIM_CCMR1, the next one must wait 3 * prescaler kernel clock cycles.
 * @param lptimer_peripheral LPTIM base address
 * @param channel channel
 */
void lptimer_enable_channel(uint32_t lptimer_peripheral,
			    enum lptimer_channel channel)
{
	LPTIM_CCMR1(lptimer_peripheral) |= LPTIM_CCMR1_CC1E << CH_SHIFT(channel);
}

/**
 * Disable a channel.
 * @param lptimer_peripheral LPTIM base address
 * @param channel channel
 */
void lptimer_disable_channel(uint32_t lptimer_peripheral,
			     enum lptimer_channel channel)
{
	LPTIM_CCMR1(lptimer_peripheral) &= ~(LPTIM_CCMR1_CC1E << CH_SHIFT(channel));
}

static void set_cfgr2_field(uint32_t lptimer_peripheral, uint32_t shift,
			    uint32_t value)
{
	LPTIM_CFGR2(lptimer_peripheral) =
		(LPTIM_CFGR2(lptimer_peripheral) & ~(0x3U << shift)) |
		((value & 0x3U) << shift);
}

/**
 * Select the input 1 signal: the external clock, encoder or count input.
 * @param lptimer_peripheral LPTIM base address
 * @param source @ref lptim_cfgr2_in1sel
 */
void lptimer_set_input1_source(uint32_t lptimer_peripheral, uint32_t source)
{
	set_cfgr2_field(lptimer_peripheral, LPTIM_CFGR2_IN1SEL_SHIFT, source);
}

/**
 * Select the input 2 signal (encoder mode).
 * @param lptimer_peripheral LPTIM base address
 * @param source @ref lptim_cfgr2_in2sel
 */
void lptimer_set_input2_source(uint32_t lptimer_peripheral, uint32_t source)
{
	set_cfgr2_field(lptimer_peripheral, LPTIM_CFGR2_IN2SEL_SHIFT, source);
}

/**
 * Select a channel's input capture signal.
 * @param lptimer_peripheral LPTIM base address
 * @param channel channel
 * @param source @ref lptim_cfgr2_ic1sel or @ref lptim_cfgr2_ic2sel
 */
void lptimer_set_ic_source(uint32_t lptimer_peripheral,
			   enum lptimer_channel channel, uint32_t source)
{
	set_cfgr2_field(lptimer_peripheral, channel == LPTIM_CHANNEL2 ?
			LPTIM_CFGR2_IC2SEL_SHIFT : LPTIM_CFGR2_IC1SEL_SHIFT, source);
}

/**@}*/
