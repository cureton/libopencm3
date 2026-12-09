/** @defgroup lptimer_defines LPTIM Defines
 *
 * @ingroup STM32H5xx_defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx Low Power Timers</b>
 *
 * The H5 LPTIM adds to the older LPTIM: two capture/compare channels
 * (LPTIM_CCR1 is the old LPTIM_CMP), a repetition counter, input
 * multiplexers (LPTIM_CFGR2) and DMA requests. Differences that matter for
 * the common functions:
 *
 * - LPTIM_CFGR (lptimer_set_prescaler(), lptimer_enable_trigger(), ...)
 *   must be written while the LPTIM is disabled; LPTIM_ARR, LPTIM_CCRx and
 *   LPTIM_RCR (lptimer_set_period(), lptimer_set_compare(), ...) while it
 *   is enabled. These writes, and LPTIM_DIER's (lptimer_enable_irq()),
 *   complete some kernel clock cycles later, signalled by a flag (ARROK,
 *   CMP1OK, CMP2OK, REPOK, DIEROK); wait for it with
 *   lptimer_wait_write_done() before writing the same register again.
 * - STM32H503 errata (ES0561): writing an LPTIM_DIER bit clears its flag
 *   in LPTIM_ISR; PLL2P doesn't clock the LPTIMs; to stop an LPTIM before
 *   Stop mode, reset it through the RCC rather than clearing ENABLE.
 * - The output polarity is LPTIM_CCMR1_CC1P, set with
 *   lptimer_oc_configure(): the LPTIM_CFGR_WAVPOL bit is reserved, so
 *   lptimer_set_waveform_polarity_high/low() do nothing. A channel's output
 *   reaches its pin and the other LPTIM only after lptimer_enable_channel().
 * - When the kernel clock is not the bus clock, read the counter with
 *   lptimer_read_counter().
 *
 * The input multiplexer values are the STM32H503 connections (RM0492);
 * other H5 parts connect different signals. On the STM32H503 tested,
 * LPTIM2's HSI/1024, CSI/128 and HSI/8 capture inputs gave no edges, nor
 * did HSI/1024 and CSI/128 to TIM2/TIM3.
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

#ifndef LIBOPENCM3_LPTIMER_H
#define LIBOPENCM3_LPTIMER_H

#include <stdbool.h>
#include <libopencm3/stm32/common/lptimer_common_all.h>

/**@{*/

/** @defgroup lptim_reg_base Low Power Timer register base addresses
@{*/
#define LPTIM1				LPTIM1_BASE
#define LPTIM2				LPTIM2_BASE
/** LPTIM3 to LPTIM6 are not on the STM32H503. */
#define LPTIM3				LPTIM3_BASE
#define LPTIM4				LPTIM4_BASE
#define LPTIM5				LPTIM5_BASE
#define LPTIM6				LPTIM6_BASE
/**@}*/

/* --- Registers added on H5 ----------------------------------------------- */

/** Interrupt and DMA enable register: LPTIM_IER on older parts */
#define LPTIM_DIER(tim_base)		MMIO32((tim_base) + 0x08)
/** Capture/compare register 1: LPTIM_CMP on older parts */
#define LPTIM_CCR1(tim_base)		MMIO32((tim_base) + 0x14)
#define LPTIM_CFGR2(tim_base)		MMIO32((tim_base) + 0x24)
#define LPTIM_RCR(tim_base)		MMIO32((tim_base) + 0x28)
#define LPTIM_CCMR1(tim_base)		MMIO32((tim_base) + 0x2C)
#define LPTIM_CCR2(tim_base)		MMIO32((tim_base) + 0x34)

/* --- LPTIM_ISR values added on H5 ---------------------------------------- */

/** Capture/compare 1 interrupt: LPTIM_ISR_CMPM on older parts */
#define LPTIM_ISR_CC1IF			(1U << 0)
/** LPTIM_CCR1 write done: LPTIM_ISR_CMPOK on older parts */
#define LPTIM_ISR_CMP1OK		(1U << 3)
#define LPTIM_ISR_UE			(1U << 7)
#define LPTIM_ISR_REPOK			(1U << 8)
#define LPTIM_ISR_CC2IF			(1U << 9)
#define LPTIM_ISR_CC1OF			(1U << 12)
#define LPTIM_ISR_CC2OF			(1U << 13)
#define LPTIM_ISR_CMP2OK		(1U << 19)
#define LPTIM_ISR_DIEROK		(1U << 24)

/* --- LPTIM_ICR values added on H5 ---------------------------------------- */

#define LPTIM_ICR_CC1CF			(1U << 0)
#define LPTIM_ICR_CMP1OKCF		(1U << 3)
#define LPTIM_ICR_UECF			(1U << 7)
#define LPTIM_ICR_REPOKCF		(1U << 8)
#define LPTIM_ICR_CC2CF			(1U << 9)
#define LPTIM_ICR_CC1OCF		(1U << 12)
#define LPTIM_ICR_CC2OCF		(1U << 13)
#define LPTIM_ICR_CMP2OKCF		(1U << 19)
#define LPTIM_ICR_DIEROKCF		(1U << 24)

/* --- LPTIM_DIER values --------------------------------------------------- */

#define LPTIM_DIER_CC1IE		(1U << 0)
#define LPTIM_DIER_ARRMIE		(1U << 1)
#define LPTIM_DIER_EXTTRIGIE		(1U << 2)
#define LPTIM_DIER_CMP1OKIE		(1U << 3)
#define LPTIM_DIER_ARROKIE		(1U << 4)
#define LPTIM_DIER_UPIE			(1U << 5)
#define LPTIM_DIER_DOWNIE		(1U << 6)
#define LPTIM_DIER_UEIE			(1U << 7)
#define LPTIM_DIER_REPOKIE		(1U << 8)
#define LPTIM_DIER_CC2IE		(1U << 9)
#define LPTIM_DIER_CC1OIE		(1U << 12)
#define LPTIM_DIER_CC2OIE		(1U << 13)
#define LPTIM_DIER_CC1DE		(1U << 16)
#define LPTIM_DIER_CMP2OKIE		(1U << 19)
#define LPTIM_DIER_UEDE			(1U << 23)
#define LPTIM_DIER_CC2DE		(1U << 25)

/* --- LPTIM_CFGR and LPTIM_CR values added on H5 -------------------------- */

#define LPTIM_CFGR_TRIGSEL_EXT_TRIG5	(5U << LPTIM_CFGR_TRIGSEL_SHIFT)

/** Reset the counter (asynchronously, hardware clears the bit) */
#define LPTIM_CR_COUNTRST		(1U << 3)
/** Reset the counter on each read of LPTIM_CNT */
#define LPTIM_CR_RSTARE			(1U << 4)

/* --- LPTIM_CFGR2 values -------------------------------------------------- */

#define LPTIM_CFGR2_IN1SEL_SHIFT	0
#define LPTIM_CFGR2_IN1SEL_MASK		0x3U
/** @defgroup lptim_cfgr2_in1sel Input 1 source (STM32H503)
@{*/
#define LPTIM_CFGR2_IN1SEL_GPIO		0x0U
#define LPTIM_CFGR2_IN1SEL_COMP1	0x1U
/** LPTIM1: LPTIM2 channel 1 output; LPTIM2: LPTIM1 channel 2 output */
#define LPTIM_CFGR2_IN1SEL_LPTIM	0x2U
/**@}*/

#define LPTIM_CFGR2_IN2SEL_SHIFT	4
#define LPTIM_CFGR2_IN2SEL_MASK		0x3U
/** @defgroup lptim_cfgr2_in2sel Input 2 source (STM32H503)
@{*/
#define LPTIM_CFGR2_IN2SEL_GPIO		0x0U
/**@}*/

#define LPTIM_CFGR2_IC1SEL_SHIFT	16
#define LPTIM_CFGR2_IC1SEL_MASK		0x3U
/** @defgroup lptim_cfgr2_ic1sel Input capture 1 source (STM32H503)
@{*/
#define LPTIM_CFGR2_IC1SEL_GPIO		0x0U
#define LPTIM_CFGR2_IC1SEL_COMP1	0x1U
#define LPTIM_CFGR2_IC1SEL_EVENTOUT	0x2U
/** LPTIM1: MCO1; LPTIM2: MCO2 */
#define LPTIM_CFGR2_IC1SEL_MCO		0x3U
/**@}*/

#define LPTIM_CFGR2_IC2SEL_SHIFT	20
#define LPTIM_CFGR2_IC2SEL_MASK		0x3U
/** @defgroup lptim_cfgr2_ic2sel Input capture 2 source (STM32H503)
@{*/
#define LPTIM_CFGR2_IC2SEL_GPIO		0x0U
#define LPTIM_CFGR2_IC2SEL_LPTIM1_LSI	0x1U
#define LPTIM_CFGR2_IC2SEL_LPTIM1_LSE	0x2U
#define LPTIM_CFGR2_IC2SEL_LPTIM1_HSE_1MHZ	0x3U
#define LPTIM_CFGR2_IC2SEL_LPTIM2_HSI_DIV1024	0x1U
#define LPTIM_CFGR2_IC2SEL_LPTIM2_CSI_DIV128	0x2U
#define LPTIM_CFGR2_IC2SEL_LPTIM2_HSI_DIV8	0x3U
/**@}*/

/* --- LPTIM_CCMR1 values -------------------------------------------------- */

/** Channel 2 fields are the channel 1 fields shifted by this */
#define LPTIM_CCMR1_CH2_SHIFT		16

#define LPTIM_CCMR1_CC1SEL		(1U << 0)
#define LPTIM_CCMR1_CC1E		(1U << 1)
#define LPTIM_CCMR1_CC1P_SHIFT		2
#define LPTIM_CCMR1_CC1P_MASK		0x3U
#define LPTIM_CCMR1_IC1PSC_SHIFT	8
#define LPTIM_CCMR1_IC1PSC_MASK		0x3U
#define LPTIM_CCMR1_IC1F_SHIFT		12
#define LPTIM_CCMR1_IC1F_MASK		0x3U
#define LPTIM_CCMR1_CC2SEL		(1U << 16)
#define LPTIM_CCMR1_CC2E		(1U << 17)
#define LPTIM_CCMR1_CC2P_SHIFT		18
#define LPTIM_CCMR1_CC2P_MASK		0x3U
#define LPTIM_CCMR1_IC2PSC_SHIFT	24
#define LPTIM_CCMR1_IC2PSC_MASK		0x3U
#define LPTIM_CCMR1_IC2F_SHIFT		28
#define LPTIM_CCMR1_IC2F_MASK		0x3U

/** @defgroup lptim_ccmr1_ccxp Input capture edge (CCxP in capture mode)
@{*/
#define LPTIM_CCMR1_CCXP_RISING		0x0U
#define LPTIM_CCMR1_CCXP_FALLING	0x1U
#define LPTIM_CCMR1_CCXP_BOTH		0x3U
/**@}*/

/** @defgroup lptim_ccmr1_icxpsc Input capture prescaler
@{*/
#define LPTIM_CCMR1_ICXPSC_DIV1		0x0U
#define LPTIM_CCMR1_ICXPSC_DIV2		0x1U
#define LPTIM_CCMR1_ICXPSC_DIV4		0x2U
#define LPTIM_CCMR1_ICXPSC_DIV8		0x3U
/**@}*/

/** @defgroup lptim_ccmr1_icxf Input capture filter: samples that must agree
@{*/
#define LPTIM_CCMR1_ICXF_NONE		0x0U
#define LPTIM_CCMR1_ICXF_2		0x1U
#define LPTIM_CCMR1_ICXF_4		0x2U
#define LPTIM_CCMR1_ICXF_8		0x3U
/**@}*/

/** LPTIM capture/compare channel */
enum lptimer_channel {
	LPTIM_CHANNEL1,
	LPTIM_CHANNEL2,
};

/**@}*/

BEGIN_DECLS

void lptimer_wait_write_done(uint32_t lptimer_peripheral, uint32_t flag);
uint16_t lptimer_read_counter(uint32_t lptimer_peripheral);
void lptimer_set_repetition(uint32_t lptimer_peripheral, uint8_t repetition);
void lptimer_set_channel_compare(uint32_t lptimer_peripheral,
				 enum lptimer_channel channel, uint16_t value);
uint16_t lptimer_get_capture(uint32_t lptimer_peripheral,
			     enum lptimer_channel channel);
void lptimer_oc_configure(uint32_t lptimer_peripheral,
			  enum lptimer_channel channel, bool active_low);
void lptimer_ic_configure(uint32_t lptimer_peripheral,
			  enum lptimer_channel channel, uint32_t edge,
			  uint32_t prescaler, uint32_t filter);
void lptimer_enable_channel(uint32_t lptimer_peripheral,
			    enum lptimer_channel channel);
void lptimer_disable_channel(uint32_t lptimer_peripheral,
			     enum lptimer_channel channel);
void lptimer_set_input1_source(uint32_t lptimer_peripheral, uint32_t source);
void lptimer_set_input2_source(uint32_t lptimer_peripheral, uint32_t source);
void lptimer_set_ic_source(uint32_t lptimer_peripheral,
			   enum lptimer_channel channel, uint32_t source);

END_DECLS

#endif
