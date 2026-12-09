/** @defgroup dac_defines DAC Defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx DAC</b>
 *
 * @ingroup STM32H5xx_defines
 *
 * @version 1.0.0
 *
 * The H5's DAC1 uses the common v2 DAC code, with the H5's own trigger
 * sources. With HCLK above 160 MHz (or 80 MHz), set
 * dac_set_high_frequency_mode(DAC1, DAC_MCR_HFSEL_AHB160) (or _AHB80)
 * before enabling a channel.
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

#ifndef LIBOPENCM3_DAC_H
#define LIBOPENCM3_DAC_H

#include <libopencm3/stm32/common/dac_common_v2.h>

/**@{*/

/** @defgroup dac_reg_base DAC register base addresses
@{*/
#define DAC1				DAC1_BASE
/**@}*/

/*
 * The common header's trigger sources are the STM32G4's; the H5 numbers
 * them differently.
 */
#undef DAC_CR_TSEL2_SW
#undef DAC_CR_TSEL2_T8
#undef DAC_CR_TSEL2_T7
#undef DAC_CR_TSEL2_T15
#undef DAC_CR_TSEL2_T2
#undef DAC_CR_TSEL2_T4
#undef DAC_CR_TSEL2_E9
#undef DAC_CR_TSEL2_T6
#undef DAC_CR_TSEL2_T3
#undef DAC_CR_TSEL2_HRR1
#undef DAC_CR_TSEL2_HRR2
#undef DAC_CR_TSEL2_HRR3
#undef DAC_CR_TSEL2_HRR4
#undef DAC_CR_TSEL2_HRR5
#undef DAC_CR_TSEL2_HRR6
#undef DAC_CR_TSEL2_HR2
#undef DAC_CR_TSEL1_CK
#undef DAC_CR_TSEL1_T8
#undef DAC_CR_TSEL1_T7
#undef DAC_CR_TSEL1_T15
#undef DAC_CR_TSEL1_T2
#undef DAC_CR_TSEL1_T4
#undef DAC_CR_TSEL1_E9
#undef DAC_CR_TSEL1_T6
#undef DAC_CR_TSEL1_T3
#undef DAC_CR_TSEL1_HRR1
#undef DAC_CR_TSEL1_HRR2
#undef DAC_CR_TSEL1_HRR3
#undef DAC_CR_TSEL1_HRR4
#undef DAC_CR_TSEL1_HRR5
#undef DAC_CR_TSEL1_HRR6
#undef DAC_CR_TSEL1_HR3

/** @defgroup dac_trig1_sel DAC Channel 1 Trigger Source Selection
@ingroup dac_defines

Only used with TEN1 set (dac_trigger_enable()). Not every source exists on
every part.
@{*/
/** Software trigger (dac_software_trigger()) */
#define DAC_CR_TSEL1_SW		(0x0U << DAC_CR_TSEL1_SHIFT)
/** TIM1 TRGO */
#define DAC_CR_TSEL1_T1		(0x1U << DAC_CR_TSEL1_SHIFT)
/** TIM2 TRGO */
#define DAC_CR_TSEL1_T2		(0x2U << DAC_CR_TSEL1_SHIFT)
/** TIM3 TRGO (STM32H503) */
#define DAC_CR_TSEL1_T3		(0x3U << DAC_CR_TSEL1_SHIFT)
/** TIM4 TRGO (parts other than the STM32H503) */
#define DAC_CR_TSEL1_T4		(0x3U << DAC_CR_TSEL1_SHIFT)
/** TIM5 TRGO */
#define DAC_CR_TSEL1_T5		(0x4U << DAC_CR_TSEL1_SHIFT)
/** TIM6 TRGO */
#define DAC_CR_TSEL1_T6		(0x5U << DAC_CR_TSEL1_SHIFT)
/** TIM7 TRGO */
#define DAC_CR_TSEL1_T7		(0x6U << DAC_CR_TSEL1_SHIFT)
/** TIM8 TRGO */
#define DAC_CR_TSEL1_T8		(0x7U << DAC_CR_TSEL1_SHIFT)
/** TIM15 TRGO */
#define DAC_CR_TSEL1_T15		(0x8U << DAC_CR_TSEL1_SHIFT)
/** LPTIM1 CH1 */
#define DAC_CR_TSEL1_LP1		(0xBU << DAC_CR_TSEL1_SHIFT)
/** LPTIM2 CH1 */
#define DAC_CR_TSEL1_LP2		(0xCU << DAC_CR_TSEL1_SHIFT)
/** EXTI line 9 */
#define DAC_CR_TSEL1_E9		(0xDU << DAC_CR_TSEL1_SHIFT)
/**@}*/

/** @defgroup dac_trig2_sel DAC Channel 2 Trigger Source Selection
@ingroup dac_defines

Only used with TEN2 set (dac_trigger_enable()). Not every source exists on
every part.
@{*/
/** Software trigger (dac_software_trigger()) */
#define DAC_CR_TSEL2_SW		(0x0U << DAC_CR_TSEL2_SHIFT)
/** TIM1 TRGO */
#define DAC_CR_TSEL2_T1		(0x1U << DAC_CR_TSEL2_SHIFT)
/** TIM2 TRGO */
#define DAC_CR_TSEL2_T2		(0x2U << DAC_CR_TSEL2_SHIFT)
/** TIM3 TRGO (STM32H503) */
#define DAC_CR_TSEL2_T3		(0x3U << DAC_CR_TSEL2_SHIFT)
/** TIM4 TRGO (parts other than the STM32H503) */
#define DAC_CR_TSEL2_T4		(0x3U << DAC_CR_TSEL2_SHIFT)
/** TIM5 TRGO */
#define DAC_CR_TSEL2_T5		(0x4U << DAC_CR_TSEL2_SHIFT)
/** TIM6 TRGO */
#define DAC_CR_TSEL2_T6		(0x5U << DAC_CR_TSEL2_SHIFT)
/** TIM7 TRGO */
#define DAC_CR_TSEL2_T7		(0x6U << DAC_CR_TSEL2_SHIFT)
/** TIM8 TRGO */
#define DAC_CR_TSEL2_T8		(0x7U << DAC_CR_TSEL2_SHIFT)
/** TIM15 TRGO */
#define DAC_CR_TSEL2_T15		(0x8U << DAC_CR_TSEL2_SHIFT)
/** LPTIM1 CH1 */
#define DAC_CR_TSEL2_LP1		(0xBU << DAC_CR_TSEL2_SHIFT)
/** LPTIM2 CH1 */
#define DAC_CR_TSEL2_LP2		(0xCU << DAC_CR_TSEL2_SHIFT)
/** EXTI line 9 */
#define DAC_CR_TSEL2_E9		(0xDU << DAC_CR_TSEL2_SHIFT)
/**@}*/

/**@}*/

#endif
