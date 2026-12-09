/** @addtogroup adc_file ADC peripheral API
 * @ingroup peripheral_apis
 *
 * STM32H5 specific parts of the ADC API; the rest is the common v2 ADC code.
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

#include <libopencm3/stm32/adc.h>

/**@{*/

/**
 * Enable the ADC voltage regulator. Leave deep power down first, and wait
 * the regulator start-up time (20 us) before calibrating or enabling the ADC.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 */
void adc_enable_regulator(uint32_t adc)
{
	ADC_CR(adc) |= ADC_CR_ADVREGEN;
}

/**
 * Disable the ADC voltage regulator.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 */
void adc_disable_regulator(uint32_t adc)
{
	ADC_CR(adc) &= ~ADC_CR_ADVREGEN;
}

/**
 * Put the ADC in deep power down, its state after reset. The calibration is
 * lost.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 */
void adc_enable_deeppwd(uint32_t adc)
{
	ADC_CR(adc) |= ADC_CR_DEEPPWD;
}

/**
 * Take the ADC out of deep power down.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 */
void adc_disable_deeppwd(uint32_t adc)
{
	ADC_CR(adc) &= ~ADC_CR_DEEPPWD;
}

/**
 * Select the ADC clock, shared by all ADCs: the asynchronous kernel clock
 * from the RCC, or HCLK divided by 1, 2 or 4. Only while all ADCs are
 * disabled.
 * @param[in] adc ADC1
 * @param[in] source @ref adc_ccr_ckmode
 */
void adc_set_clk_source(uint32_t adc, uint32_t source)
{
	ADC_CCR(adc) = (ADC_CCR(adc) & ~ADC_CCR_CKMODE_MASK) | source;
}

/**
 * Set the prescaler of the asynchronous ADC clock, shared by all ADCs. Only
 * while all ADCs are disabled.
 * @param[in] adc ADC1
 * @param[in] prescale @ref adc_ccr_presc
 */
void adc_set_clk_prescale(uint32_t adc, uint32_t prescale)
{
	ADC_CCR(adc) = (ADC_CCR(adc) & ~(ADC_CCR_PRESC_MASK << ADC_CCR_PRESC_SHIFT)) |
		       ((prescale & ADC_CCR_PRESC_MASK) << ADC_CCR_PRESC_SHIFT);
}

/**
 * Start regular conversions on an external trigger. The conversions still
 * need adc_start_conversion_regular() to arm them.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 * @param[in] trigger @ref adc_cfgr1_extsel
 * @param[in] polarity ADC_CFGR1_EXTEN_RISING_EDGE, _FALLING_EDGE or
 *	_BOTH_EDGES
 */
void adc_enable_external_trigger_regular(uint32_t adc, uint32_t trigger,
					 uint32_t polarity)
{
	ADC_CFGR1(adc) = (ADC_CFGR1(adc) & ~(ADC_CFGR1_EXTSEL_MASK | ADC_CFGR1_EXTEN_MASK)) |
			 trigger | polarity;
}

/**
 * Start regular conversions from software only.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 */
void adc_disable_external_trigger_regular(uint32_t adc)
{
	ADC_CFGR1(adc) &= ~ADC_CFGR1_EXTEN_MASK;
}

/**
 * Connect VBAT / 4 to its ADC channel (@ref adc_channel).
 */
void adc_enable_vbat_sensor(void)
{
	ADC_CCR(ADC1) |= ADC_CCR_VBATEN;
}

/**
 * Disconnect VBAT from the ADC, to stop it draining the battery.
 */
void adc_disable_vbat_sensor(void)
{
	ADC_CCR(ADC1) &= ~ADC_CCR_VBATEN;
}

/**
 * Oversample regular conversions: accumulate 2^ratio_log2 conversions and
 * shift the sum right. Only while no conversion is ongoing.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 * @param[in] ratio_log2 1 (2x) to 8 (256x)
 * @param[in] shift right shift of the sum, 0 to 8 bits
 */
void adc_enable_oversampling(uint32_t adc, uint8_t ratio_log2, uint8_t shift)
{
	if (ratio_log2 < 1 || ratio_log2 > 8 || shift > 8) {
		return;
	}
	ADC_CFGR2(adc) = (ADC_CFGR2(adc) & ~(ADC_CFGR2_OVSR_MASK | ADC_CFGR2_OVSS_MASK)) |
			 ((uint32_t)(ratio_log2 - 1) << ADC_CFGR2_OVSR_SHIFT) |
			 ((uint32_t)shift << ADC_CFGR2_OVSS_SHIFT) | ADC_CFGR2_ROVSE;
}

/**
 * Stop oversampling regular conversions.
 * @param[in] adc ADC block register address base @ref adc_reg_base
 */
void adc_disable_oversampling(uint32_t adc)
{
	ADC_CFGR2(adc) &= ~ADC_CFGR2_ROVSE;
}

/**@}*/
