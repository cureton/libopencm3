/** @defgroup adc_defines ADC Defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx Analog to Digital
 * Converter</b>
 *
 * @ingroup STM32H5xx_defines
 *
 * @version 1.0.0
 *
 * The H5's ADC1 and ADC2 use the common v2 ADC code. Before use, leave deep
 * power down, enable the regulator and wait for it (adc_disable_deeppwd(),
 * adc_enable_regulator(), at least 20 us), calibrate, then power on. The ADC
 * clock must not exceed 75 MHz: select it with adc_set_clk_source() and
 * adc_set_clk_prescale(), and the asynchronous kernel clock with
 * rcc_set_peripheral_clk_sel().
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

#ifndef LIBOPENCM3_ADC_H
#define LIBOPENCM3_ADC_H

#include <libopencm3/stm32/common/adc_common_v2.h>
#include <libopencm3/stm32/common/adc_common_v2_multi.h>

/** @defgroup adc_reg_base ADC register base addresses
 * @ingroup adc_defines
 *
 *@{*/
#define ADC1				ADC1_BASE
/** Not on the STM32H503. */
#define ADC2				ADC2_BASE
/**@}*/

/** @defgroup adc_channel ADC Channel Numbers
 * @ingroup adc_defines
 *
 *@{*/
/** Temperature sensor, on ADC1. */
#define ADC_CHANNEL_TEMP		16
/** Internal voltage reference, on ADC1. */
#define ADC_CHANNEL_VREF		17
/** VBAT / 4 on the STM32H503, on ADC1. */
#define ADC_CHANNEL_VBAT_H503		2
/** VDDCORE on the STM32H503, on ADC1; also set ADC_OR_OP1. */
#define ADC_CHANNEL_VDDCORE_H503	6
/** VBAT / 4 on parts with ADC2, on ADC2. */
#define ADC2_CHANNEL_VBAT		16
/** VDDCORE on parts with ADC2, on ADC2; also set ADC_OR_OP0 of ADC2. */
#define ADC2_CHANNEL_VDDCORE		17
/**@}*/

/* Option register (ADCx_OR) */
#define ADC_OR(adc)			MMIO32((adc) + 0xc8U)

/* --- ADC_CR values ------------------------------------------------------- */

/* DEEPPWD: Deep power down */
#define ADC_CR_DEEPPWD			(1U << 29)

/* ADVREGEN: Voltage regulator enable */
#define ADC_CR_ADVREGEN			(1U << 28)

/* --- ADC_CFGR1 values ---------------------------------------------------- */

/* ALIGN: Data alignment */
#define ADC_CFGR1_ALIGN			(1U << 15)

/* EXTSEL[4:0]: External trigger selection for regular group */
#define ADC_CFGR1_EXTSEL_SHIFT		5
#define ADC_CFGR1_EXTSEL_MASK		(0x1fU << ADC_CFGR1_EXTSEL_SHIFT)
#define ADC_CFGR1_EXTSEL_VAL(x)		((uint32_t)(x) << ADC_CFGR1_EXTSEL_SHIFT)

/** @defgroup adc_cfgr1_extsel ADC regular group external trigger
 * Not every trigger source exists on every part.
 * @ingroup adc_defines
 *
 *@{*/
#define ADC_CFGR1_EXTSEL_TIM1_CC1	ADC_CFGR1_EXTSEL_VAL(0)
#define ADC_CFGR1_EXTSEL_TIM1_CC2	ADC_CFGR1_EXTSEL_VAL(1)
#define ADC_CFGR1_EXTSEL_TIM1_CC3	ADC_CFGR1_EXTSEL_VAL(2)
#define ADC_CFGR1_EXTSEL_TIM2_CC2	ADC_CFGR1_EXTSEL_VAL(3)
#define ADC_CFGR1_EXTSEL_TIM3_TRGO	ADC_CFGR1_EXTSEL_VAL(4)
#define ADC_CFGR1_EXTSEL_TIM4_CC4	ADC_CFGR1_EXTSEL_VAL(5)
#define ADC_CFGR1_EXTSEL_EXTI11		ADC_CFGR1_EXTSEL_VAL(6)
#define ADC_CFGR1_EXTSEL_TIM8_TRGO	ADC_CFGR1_EXTSEL_VAL(7)
#define ADC_CFGR1_EXTSEL_TIM8_TRGO2	ADC_CFGR1_EXTSEL_VAL(8)
#define ADC_CFGR1_EXTSEL_TIM1_TRGO	ADC_CFGR1_EXTSEL_VAL(9)
#define ADC_CFGR1_EXTSEL_TIM1_TRGO2	ADC_CFGR1_EXTSEL_VAL(10)
#define ADC_CFGR1_EXTSEL_TIM2_TRGO	ADC_CFGR1_EXTSEL_VAL(11)
#define ADC_CFGR1_EXTSEL_TIM4_TRGO	ADC_CFGR1_EXTSEL_VAL(12)
#define ADC_CFGR1_EXTSEL_TIM6_TRGO	ADC_CFGR1_EXTSEL_VAL(13)
#define ADC_CFGR1_EXTSEL_TIM15_TRGO	ADC_CFGR1_EXTSEL_VAL(14)
#define ADC_CFGR1_EXTSEL_TIM3_CC4	ADC_CFGR1_EXTSEL_VAL(15)
#define ADC_CFGR1_EXTSEL_EXTI15		ADC_CFGR1_EXTSEL_VAL(16)
#define ADC_CFGR1_EXTSEL_TIM7_TRGO	ADC_CFGR1_EXTSEL_VAL(17)
#define ADC_CFGR1_EXTSEL_LPTIM1_CH1	ADC_CFGR1_EXTSEL_VAL(18)
#define ADC_CFGR1_EXTSEL_LPTIM2_CH1	ADC_CFGR1_EXTSEL_VAL(19)
/**@}*/

/* --- ADC_CFGR2 values ---------------------------------------------------- */

#define ADC_CFGR2_LFTRIG		(1U << 29)
#define ADC_CFGR2_SMPTRIG		(1U << 27)
#define ADC_CFGR2_BULB			(1U << 26)
#define ADC_CFGR2_SWTRIG		(1U << 25)
#define ADC_CFGR2_GCOMP			(1U << 16)
#define ADC_CFGR2_ROVSM			(1U << 10)
#define ADC_CFGR2_TROVS			(1U << 9)
/* OVSS[3:0]: Oversampling right shift, 0 to 8 bits */
#define ADC_CFGR2_OVSS_SHIFT		5
#define ADC_CFGR2_OVSS_MASK		(0xfU << ADC_CFGR2_OVSS_SHIFT)
/* OVSR[2:0]: Oversampling ratio, 2 << OVSR */
#define ADC_CFGR2_OVSR_SHIFT		2
#define ADC_CFGR2_OVSR_MASK		(0x7U << ADC_CFGR2_OVSR_SHIFT)
#define ADC_CFGR2_JOVSE			(1U << 1)
#define ADC_CFGR2_ROVSE			(1U << 0)

/* --- ADC_SMPRx values ---------------------------------------------------- */

/* SMPPLUS: 3.5 instead of 2.5 ADC clock cycles for ADC_SMPR_SMP_2DOT5CYC */
#define ADC_SMPR1_SMPPLUS		(1U << 31)

/** @defgroup adc_sample ADC Sample Time Selection values
 * @ingroup adc_defines
 *
 *@{*/
#define ADC_SMPR_SMP_2DOT5CYC		0x0
#define ADC_SMPR_SMP_6DOT5CYC		0x1
#define ADC_SMPR_SMP_12DOT5CYC		0x2
#define ADC_SMPR_SMP_24DOT5CYC		0x3
#define ADC_SMPR_SMP_47DOT5CYC		0x4
#define ADC_SMPR_SMP_92DOT5CYC		0x5
#define ADC_SMPR_SMP_247DOT5CYC		0x6
#define ADC_SMPR_SMP_640DOT5CYC		0x7
/**@}*/

/* --- ADC_CCR values ------------------------------------------------------ */

/* PRESC[3:0]: Prescaler of the asynchronous (kernel) clock */
#define ADC_CCR_PRESC_SHIFT		18
#define ADC_CCR_PRESC_MASK		0xfU
/** @defgroup adc_ccr_presc ADC asynchronous clock prescaler
 * @ingroup adc_defines
 *
 *@{*/
#define ADC_CCR_PRESC_NODIV		0x0U
#define ADC_CCR_PRESC_DIV2		0x1U
#define ADC_CCR_PRESC_DIV4		0x2U
#define ADC_CCR_PRESC_DIV6		0x3U
#define ADC_CCR_PRESC_DIV8		0x4U
#define ADC_CCR_PRESC_DIV10		0x5U
#define ADC_CCR_PRESC_DIV12		0x6U
#define ADC_CCR_PRESC_DIV16		0x7U
#define ADC_CCR_PRESC_DIV32		0x8U
#define ADC_CCR_PRESC_DIV64		0x9U
#define ADC_CCR_PRESC_DIV128		0xaU
#define ADC_CCR_PRESC_DIV256		0xbU
/**@}*/

/* CKMODE[1:0]: ADC clock mode */
#define ADC_CCR_CKMODE_SHIFT		16
#define ADC_CCR_CKMODE_MASK		(0x3U << ADC_CCR_CKMODE_SHIFT)
/** @defgroup adc_ccr_ckmode ADC clock source
 * @ingroup adc_defines
 *
 *@{*/
/** The ADC kernel clock from the RCC, divided by ADC_CCR_PRESC. */
#define ADC_CCR_CKMODE_CKX		(0x0U << ADC_CCR_CKMODE_SHIFT)
#define ADC_CCR_CKMODE_DIV1		(0x1U << ADC_CCR_CKMODE_SHIFT)
#define ADC_CCR_CKMODE_DIV2		(0x2U << ADC_CCR_CKMODE_SHIFT)
#define ADC_CCR_CKMODE_DIV4		(0x3U << ADC_CCR_CKMODE_SHIFT)
/**@}*/

/* --- ADC_OR values ------------------------------------------------------- */

/** STM32H503: connect channel 0 to its GPIO (PA0). With ADC2: ADC2's VDDCORE
 * channel on ADC2, the ADC2 channel 0 switch on ADC1. */
#define ADC_OR_OP0			(1U << 0)
/** STM32H503: connect channel 6 to VDDCORE. */
#define ADC_OR_OP1			(1U << 1)

BEGIN_DECLS

void adc_enable_deeppwd(uint32_t adc);
void adc_disable_deeppwd(uint32_t adc);
void adc_set_clk_source(uint32_t adc, uint32_t source);
void adc_set_clk_prescale(uint32_t adc, uint32_t prescale);
void adc_enable_external_trigger_regular(uint32_t adc, uint32_t trigger,
					 uint32_t polarity);
void adc_disable_external_trigger_regular(uint32_t adc);
void adc_enable_vbat_sensor(void);
void adc_disable_vbat_sensor(void);
void adc_enable_oversampling(uint32_t adc, uint8_t ratio_log2, uint8_t shift);
void adc_disable_oversampling(uint32_t adc);

END_DECLS

#endif
