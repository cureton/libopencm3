/** @addtogroup rcc_file RCC peripheral API
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 STM32H5xx Reset and Clock Control</b>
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

#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/pwr.h>
#include <libopencm3/stm32/flash.h>
#include <libopencm3/stm32/dbgmcu.h>

/* After reset: HSI / 2 = 32 MHz, no prescalers. */
uint32_t rcc_ahb_frequency = RCC_HSI_FREQUENCY / 2;
uint32_t rcc_apb1_frequency = RCC_HSI_FREQUENCY / 2;
uint32_t rcc_apb2_frequency = RCC_HSI_FREQUENCY / 2;
uint32_t rcc_apb3_frequency = RCC_HSI_FREQUENCY / 2;

/* HSE frequency from the last rcc_clock_setup_pll(), for kernel clocks. */
static uint32_t hse_hz;

const struct rcc_clock_config rcc_hsi_64mhz_250mhz = {
	/* HSI 64 MHz / 16 = 4 MHz * 125 = 500 MHz VCO / 2 = 250 MHz */
	.sysclock_source = RCC_PLL1,
	.hsi_div = RCC_CR_HSIDIV_DIV1,
	.pll1 = {
		.pll_source = RCC_PLLCFGR_PLLSRC_HSI,
		.divm = 16,
		.divn = 125,
		.divp = 2,
	},
	.hpre = RCC_CFGR2_HPRE_NODIV,
	.ppre1 = RCC_CFGR2_PPRE_NODIV,
	.ppre2 = RCC_CFGR2_PPRE_NODIV,
	.ppre3 = RCC_CFGR2_PPRE_NODIV,
	.voltage_scale = PWR_SCALE0,
	.flash_waitstates = 5,
	.flash_wrhighfreq = 2,
};

const struct rcc_clock_config rcc_hse_8mhz_250mhz = {
	/* HSE 8 MHz / 2 = 4 MHz * 125 = 500 MHz VCO / 2 = 250 MHz */
	.sysclock_source = RCC_PLL1,
	.hse_frequency = 8000000,
	.hsi_div = RCC_CR_HSIDIV_DIV2,
	.pll1 = {
		.pll_source = RCC_PLLCFGR_PLLSRC_HSE,
		.divm = 2,
		.divn = 125,
		.divp = 2,
	},
	.hpre = RCC_CFGR2_HPRE_NODIV,
	.ppre1 = RCC_CFGR2_PPRE_NODIV,
	.ppre2 = RCC_CFGR2_PPRE_NODIV,
	.ppre3 = RCC_CFGR2_PPRE_NODIV,
	.voltage_scale = PWR_SCALE0,
	.flash_waitstates = 5,
	.flash_wrhighfreq = 2,
};

void rcc_osc_on(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_PLL1:
		RCC_CR |= RCC_CR_PLL1ON;
		break;
	case RCC_PLL2:
		RCC_CR |= RCC_CR_PLL2ON;
		break;
	case RCC_PLL3:
		RCC_CR |= RCC_CR_PLL3ON;
		break;
	case RCC_HSE:
		RCC_CR |= RCC_CR_HSEON;
		break;
	case RCC_HSI:
		RCC_CR |= RCC_CR_HSION;
		break;
	case RCC_CSI:
		RCC_CR |= RCC_CR_CSION;
		break;
	case RCC_HSI48:
		RCC_CR |= RCC_CR_HSI48ON;
		break;
	case RCC_LSE:
		RCC_BDCR |= RCC_BDCR_LSEON;
		break;
	case RCC_LSI:
		RCC_BDCR |= RCC_BDCR_LSION;
		break;
	}
}

void rcc_osc_off(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_PLL1:
		RCC_CR &= ~RCC_CR_PLL1ON;
		break;
	case RCC_PLL2:
		RCC_CR &= ~RCC_CR_PLL2ON;
		break;
	case RCC_PLL3:
		RCC_CR &= ~RCC_CR_PLL3ON;
		break;
	case RCC_HSE:
		RCC_CR &= ~RCC_CR_HSEON;
		break;
	case RCC_HSI:
		RCC_CR &= ~RCC_CR_HSION;
		break;
	case RCC_CSI:
		RCC_CR &= ~RCC_CR_CSION;
		break;
	case RCC_HSI48:
		RCC_CR &= ~RCC_CR_HSI48ON;
		break;
	case RCC_LSE:
		RCC_BDCR &= ~RCC_BDCR_LSEON;
		break;
	case RCC_LSI:
		RCC_BDCR &= ~RCC_BDCR_LSION;
		break;
	}
}

bool rcc_is_osc_ready(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_PLL1:
		return RCC_CR & RCC_CR_PLL1RDY;
	case RCC_PLL2:
		return RCC_CR & RCC_CR_PLL2RDY;
	case RCC_PLL3:
		return RCC_CR & RCC_CR_PLL3RDY;
	case RCC_HSE:
		return RCC_CR & RCC_CR_HSERDY;
	case RCC_HSI:
		return RCC_CR & RCC_CR_HSIRDY;
	case RCC_CSI:
		return RCC_CR & RCC_CR_CSIRDY;
	case RCC_HSI48:
		return RCC_CR & RCC_CR_HSI48RDY;
	case RCC_LSE:
		return RCC_BDCR & RCC_BDCR_LSERDY;
	case RCC_LSI:
		return RCC_BDCR & RCC_BDCR_LSIRDY;
	}
	return false;
}

void rcc_wait_for_osc_ready(enum rcc_osc osc)
{
	while (!rcc_is_osc_ready(osc)) {
		continue;
	}
}

void rcc_css_enable(void)
{
	RCC_CR |= RCC_CR_HSECSSON;
}

void rcc_css_disable(void)
{
	/* HSECSSON can only be cleared by a reset. */
}

void rcc_set_hsi_div(uint32_t div)
{
	RCC_CR = (RCC_CR & ~(RCC_CR_HSIDIV_MASK << RCC_CR_HSIDIV_SHIFT)) |
		 ((div & RCC_CR_HSIDIV_MASK) << RCC_CR_HSIDIV_SHIFT);
	/* HSIDIVF goes high once the new divider is in effect. */
	while (!(RCC_CR & RCC_CR_HSIDIVF)) {
		continue;
	}
}

static uint32_t sw_value(enum rcc_osc osc)
{
	switch (osc) {
	case RCC_CSI:
		return RCC_CFGR1_SW_CSI;
	case RCC_HSE:
		return RCC_CFGR1_SW_HSE;
	case RCC_PLL1:
		return RCC_CFGR1_SW_PLL1;
	case RCC_HSI:
	default:
		return RCC_CFGR1_SW_HSI;
	}
}

void rcc_set_sysclk_source(enum rcc_osc osc)
{
	RCC_CFGR1 = (RCC_CFGR1 & ~(RCC_CFGR1_SW_MASK << RCC_CFGR1_SW_SHIFT)) |
		    (sw_value(osc) << RCC_CFGR1_SW_SHIFT);
}

uint32_t rcc_system_clock_source(void)
{
	return (RCC_CFGR1 >> RCC_CFGR1_SWS_SHIFT) & RCC_CFGR1_SWS_MASK;
}

void rcc_wait_for_sysclk_status(enum rcc_osc osc)
{
	while (rcc_system_clock_source() != sw_value(osc)) {
		continue;
	}
}

void rcc_set_hpre(uint32_t hpre)
{
	RCC_CFGR2 = (RCC_CFGR2 & ~(RCC_CFGR2_HPRE_MASK << RCC_CFGR2_HPRE_SHIFT)) |
		    ((hpre & RCC_CFGR2_HPRE_MASK) << RCC_CFGR2_HPRE_SHIFT);
}

static void set_ppre(uint32_t shift, uint32_t ppre)
{
	RCC_CFGR2 = (RCC_CFGR2 & ~(RCC_CFGR2_PPRE_MASK << shift)) |
		    ((ppre & RCC_CFGR2_PPRE_MASK) << shift);
}

void rcc_set_ppre1(uint32_t ppre)
{
	set_ppre(RCC_CFGR2_PPRE1_SHIFT, ppre);
}

void rcc_set_ppre2(uint32_t ppre)
{
	set_ppre(RCC_CFGR2_PPRE2_SHIFT, ppre);
}

void rcc_set_ppre3(uint32_t ppre)
{
	set_ppre(RCC_CFGR2_PPRE3_SHIFT, ppre);
}

static uint32_t pll_input_frequency(uint8_t source, uint32_t hse_frequency)
{
	switch (source) {
	case RCC_PLLCFGR_PLLSRC_HSI:
		return RCC_HSI_FREQUENCY >>
		       ((RCC_CR >> RCC_CR_HSIDIV_SHIFT) & RCC_CR_HSIDIV_MASK);
	case RCC_PLLCFGR_PLLSRC_CSI:
		return RCC_CSI_FREQUENCY;
	case RCC_PLLCFGR_PLLSRC_HSE:
		return hse_frequency;
	default:
		return 0;
	}
}

static enum rcc_osc pll_source_osc(uint8_t source)
{
	switch (source) {
	case RCC_PLLCFGR_PLLSRC_CSI:
		return RCC_CSI;
	case RCC_PLLCFGR_PLLSRC_HSE:
		return RCC_HSE;
	default:
		return RCC_HSI;
	}
}

static uint32_t pll_range(uint32_t ref_hz)
{
	if (ref_hz >= 8000000) {
		return RCC_PLLCFGR_PLLRGE_8_16MHZ;
	}
	if (ref_hz >= 4000000) {
		return RCC_PLLCFGR_PLLRGE_4_8MHZ;
	}
	if (ref_hz >= 2000000) {
		return RCC_PLLCFGR_PLLRGE_2_4MHZ;
	}
	return RCC_PLLCFGR_PLLRGE_1_2MHZ;
}

/* PLL P/Q/R register value: the divider minus one (an unused output gets 1). */
static uint32_t pll_div(uint8_t div)
{
	return ((div ? div : 1U) - 1U) & RCC_PLLDIVR_PLLPQR_MASK;
}

static void pll_setup(enum rcc_osc pll, const struct rcc_pll *config,
		      uint32_t hse_frequency)
{
	const unsigned n = pll - RCC_PLL1;
	uint32_t ref_hz = pll_input_frequency(config->pll_source, hse_frequency) /
			  config->divm;
	uint32_t cfgr;

	rcc_osc_off(pll);
	while (rcc_is_osc_ready(pll)) {
		continue;
	}

	cfgr = ((uint32_t)config->pll_source << RCC_PLLCFGR_PLLSRC_SHIFT) |
	       (pll_range(ref_hz) << RCC_PLLCFGR_PLLRGE_SHIFT) |
	       (((uint32_t)config->divm & RCC_PLLCFGR_PLLM_MASK) << RCC_PLLCFGR_PLLM_SHIFT);
	/* Medium VCO range for a 1-2 MHz input, wide range otherwise. */
	if (ref_hz < 2000000) {
		cfgr |= RCC_PLLCFGR_PLLVCOSEL;
	}
	if (config->divp) {
		cfgr |= RCC_PLLCFGR_PLLPEN;
	}
	if (config->divq) {
		cfgr |= RCC_PLLCFGR_PLLQEN;
	}
	if (config->divr) {
		cfgr |= RCC_PLLCFGR_PLLREN;
	}
	RCC_PLLCFGR(n) = cfgr;

	RCC_PLLDIVR(n) = (((uint32_t)config->divn - 1U) << RCC_PLLDIVR_PLLN_SHIFT) |
			 (pll_div(config->divp) << RCC_PLLDIVR_PLLP_SHIFT) |
			 (pll_div(config->divq) << RCC_PLLDIVR_PLLQ_SHIFT) |
			 (pll_div(config->divr) << RCC_PLLDIVR_PLLR_SHIFT);
	RCC_PLLFRACR(n) = 0;

	rcc_osc_on(pll);
	rcc_wait_for_osc_ready(pll);
}

static uint32_t sysclk_frequency(const struct rcc_clock_config *config)
{
	uint32_t hsi = RCC_HSI_FREQUENCY >> config->hsi_div;

	switch (config->sysclock_source) {
	case RCC_PLL1: {
		uint32_t ref = config->pll1.pll_source == RCC_PLLCFGR_PLLSRC_HSI ? hsi :
			       pll_input_frequency(config->pll1.pll_source,
						   config->hse_frequency);
		return ref / config->pll1.divm * config->pll1.divn /
		       config->pll1.divp;
	}
	case RCC_HSE:
		return config->hse_frequency;
	case RCC_CSI:
		return RCC_CSI_FREQUENCY;
	case RCC_HSI:
	default:
		return hsi;
	}
}

static uint32_t apb_frequency(uint32_t ahb, uint8_t ppre)
{
	return ppre < RCC_CFGR2_PPRE_DIV2 ? ahb : ahb >> (ppre - 3U);
}

void rcc_clock_setup_pll(const struct rcc_clock_config *config)
{
	const uint32_t ahb = sysclk_frequency(config) /
			     rcc_get_div_from_hpre(config->hpre);
	const uint32_t current_ws = FLASH_ACR & FLASH_ACR_LATENCY_MASK;

	/* Run from HSI while the tree is rebuilt. */
	rcc_osc_on(RCC_HSI);
	rcc_wait_for_osc_ready(RCC_HSI);
	rcc_set_sysclk_source(RCC_HSI);
	rcc_wait_for_sysclk_status(RCC_HSI);
	rcc_set_hsi_div(config->hsi_div);

	pwr_set_vos_scale(config->voltage_scale);

	if (config->hse_frequency) {
		rcc_osc_on(RCC_HSE);
		rcc_wait_for_osc_ready(RCC_HSE);
	}

	const struct rcc_pll *plls[] = { &config->pll1, &config->pll2, &config->pll3 };
	for (unsigned i = 0; i < 3; i++) {
		if (!plls[i]->divm) {
			continue;
		}
		enum rcc_osc src = pll_source_osc(plls[i]->pll_source);
		rcc_osc_on(src);
		rcc_wait_for_osc_ready(src);
		pll_setup(RCC_PLL1 + i, plls[i], config->hse_frequency);
	}

	/* More wait states before speeding up. */
	if (config->flash_waitstates > current_ws) {
		flash_set_ws(config->flash_waitstates);
		flash_set_wrhighfreq(config->flash_wrhighfreq);
	}

	rcc_set_hpre(config->hpre);
	rcc_set_ppre1(config->ppre1);
	rcc_set_ppre2(config->ppre2);
	rcc_set_ppre3(config->ppre3);

	rcc_set_sysclk_source(config->sysclock_source);
	rcc_wait_for_sysclk_status(config->sysclock_source);

	/* Fewer wait states after slowing down. */
	if (config->flash_waitstates < current_ws) {
		flash_set_ws(config->flash_waitstates);
		flash_set_wrhighfreq(config->flash_wrhighfreq);
	}

	hse_hz = config->hse_frequency;
	rcc_ahb_frequency = ahb;
	rcc_apb1_frequency = apb_frequency(ahb, config->ppre1);
	rcc_apb2_frequency = apb_frequency(ahb, config->ppre2);
	rcc_apb3_frequency = apb_frequency(ahb, config->ppre3);
}

/* Where a peripheral's kernel clock selection field lives. */
static bool clksel_field(uintptr_t periph, volatile uint32_t **reg,
			 uint32_t *shift, uint32_t *mask)
{
	static const struct {
		uintptr_t base;
		volatile uint32_t *reg;
		uint8_t shift;
		uint8_t mask;
	} fields[] = {
		{ USART1_BASE, &RCC_CCIPR1, RCC_CCIPR1_USART1SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ USART2_BASE, &RCC_CCIPR1, RCC_CCIPR1_USART2SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ USART3_BASE, &RCC_CCIPR1, RCC_CCIPR1_USART3SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ UART4_BASE, &RCC_CCIPR1, RCC_CCIPR1_UART4SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ UART5_BASE, &RCC_CCIPR1, RCC_CCIPR1_UART5SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ USART6_BASE, &RCC_CCIPR1, RCC_CCIPR1_USART6SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ UART7_BASE, &RCC_CCIPR1, RCC_CCIPR1_UART7SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ UART8_BASE, &RCC_CCIPR1, RCC_CCIPR1_UART8SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ UART9_BASE, &RCC_CCIPR1, RCC_CCIPR1_UART9SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ USART10_BASE, &RCC_CCIPR1, RCC_CCIPR1_USART10SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ USART11_BASE, &RCC_CCIPR2, RCC_CCIPR2_USART11SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ UART12_BASE, &RCC_CCIPR2, RCC_CCIPR2_UART12SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ LPUART1_BASE, &RCC_CCIPR3, RCC_CCIPR3_LPUART1SEL_SHIFT, RCC_CCIPR_USARTSEL_MASK },
		{ I2C1_BASE, &RCC_CCIPR4, RCC_CCIPR4_I2C1SEL_SHIFT, RCC_CCIPR4_I2CSEL_MASK },
		{ I2C2_BASE, &RCC_CCIPR4, RCC_CCIPR4_I2C2SEL_SHIFT, RCC_CCIPR4_I2CSEL_MASK },
		{ I2C3_BASE, &RCC_CCIPR4, RCC_CCIPR4_I2C3SEL_SHIFT, RCC_CCIPR4_I2CSEL_MASK },
		{ I2C4_BASE, &RCC_CCIPR4, RCC_CCIPR4_I2C4SEL_SHIFT, RCC_CCIPR4_I2CSEL_MASK },
		{ SPI1_BASE, &RCC_CCIPR3, RCC_CCIPR3_SPI1SEL_SHIFT, RCC_CCIPR3_SPISEL_MASK },
		{ SPI2_BASE, &RCC_CCIPR3, RCC_CCIPR3_SPI2SEL_SHIFT, RCC_CCIPR3_SPISEL_MASK },
		{ SPI3_BASE, &RCC_CCIPR3, RCC_CCIPR3_SPI3SEL_SHIFT, RCC_CCIPR3_SPISEL_MASK },
		{ SPI4_BASE, &RCC_CCIPR3, RCC_CCIPR3_SPI4SEL_SHIFT, RCC_CCIPR3_SPISEL_MASK },
		{ SPI5_BASE, &RCC_CCIPR3, RCC_CCIPR3_SPI5SEL_SHIFT, RCC_CCIPR3_SPISEL_MASK },
		{ SPI6_BASE, &RCC_CCIPR3, RCC_CCIPR3_SPI6SEL_SHIFT, RCC_CCIPR3_SPISEL_MASK },
		{ ADC1_BASE, &RCC_CCIPR5, RCC_CCIPR5_ADCDACSEL_SHIFT, RCC_CCIPR5_ADCDACSEL_MASK },
		{ ADC2_BASE, &RCC_CCIPR5, RCC_CCIPR5_ADCDACSEL_SHIFT, RCC_CCIPR5_ADCDACSEL_MASK },
		{ DAC1_BASE, &RCC_CCIPR5, RCC_CCIPR5_DAC1SEL_SHIFT, RCC_CCIPR5_DAC1SEL_MASK },
		{ I3C1_BASE, &RCC_CCIPR4, RCC_CCIPR4_I3C1SEL_SHIFT, RCC_CCIPR4_I3CSEL_MASK },
		{ I3C2_BASE, &RCC_CCIPR4, RCC_CCIPR4_I3C2SEL_SHIFT, RCC_CCIPR4_I3CSEL_MASK },
		{ LPTIM1_BASE, &RCC_CCIPR2, RCC_CCIPR2_LPTIM1SEL_SHIFT, RCC_CCIPR2_LPTIMSEL_MASK },
		{ LPTIM2_BASE, &RCC_CCIPR2, RCC_CCIPR2_LPTIM2SEL_SHIFT, RCC_CCIPR2_LPTIMSEL_MASK },
		{ LPTIM3_BASE, &RCC_CCIPR2, RCC_CCIPR2_LPTIM3SEL_SHIFT, RCC_CCIPR2_LPTIMSEL_MASK },
		{ LPTIM4_BASE, &RCC_CCIPR2, RCC_CCIPR2_LPTIM4SEL_SHIFT, RCC_CCIPR2_LPTIMSEL_MASK },
		{ LPTIM5_BASE, &RCC_CCIPR2, RCC_CCIPR2_LPTIM5SEL_SHIFT, RCC_CCIPR2_LPTIMSEL_MASK },
		{ LPTIM6_BASE, &RCC_CCIPR2, RCC_CCIPR2_LPTIM6SEL_SHIFT, RCC_CCIPR2_LPTIMSEL_MASK },
	};

	for (unsigned i = 0; i < sizeof(fields) / sizeof(fields[0]); i++) {
		if (fields[i].base == periph) {
			*reg = fields[i].reg;
			*shift = fields[i].shift;
			*mask = fields[i].mask;
			return true;
		}
	}
	return false;
}

/* The selected source for a peripheral, or -1 if it has no selection. */
static int clksel(uintptr_t periph)
{
	volatile uint32_t *reg;
	uint32_t shift, mask;

	if (!clksel_field(periph, &reg, &shift, &mask)) {
		return -1;
	}
	return (*reg >> shift) & mask;
}

void rcc_set_peripheral_clk_sel(uintptr_t periph, uint32_t sel)
{
	volatile uint32_t *reg;
	uint32_t shift, mask;

	if (clksel_field(periph, &reg, &shift, &mask)) {
		*reg = (*reg & ~(mask << shift)) | ((sel & mask) << shift);
	}
}

/*
 * An output of a PLL (0 = PLL1), from the registers: div_shift picks the
 * P, Q or R divider and enable its output enable bit. 0 when not running.
 */
static uint32_t pll_output_frequency(unsigned n, uint32_t div_shift,
				     uint32_t enable)
{
	const uint32_t cfgr = RCC_PLLCFGR(n);
	const uint32_t divr = RCC_PLLDIVR(n);
	const uint32_t m = (cfgr >> RCC_PLLCFGR_PLLM_SHIFT) & RCC_PLLCFGR_PLLM_MASK;

	if (!(cfgr & enable) || !m) {
		return 0;
	}
	const uint64_t vco =
		(uint64_t)pll_input_frequency((cfgr >> RCC_PLLCFGR_PLLSRC_SHIFT) &
					      RCC_PLLCFGR_PLLSRC_MASK, hse_hz) *
		(((divr >> RCC_PLLDIVR_PLLN_SHIFT) & RCC_PLLDIVR_PLLN_MASK) + 1U) / m;
	return vco / (((divr >> div_shift) & RCC_PLLDIVR_PLLPQR_MASK) + 1U);
}

static uint32_t pll_p_frequency(unsigned n)
{
	return pll_output_frequency(n, RCC_PLLDIVR_PLLP_SHIFT, RCC_PLLCFGR_PLLPEN);
}

static uint32_t pll_q_frequency(unsigned n)
{
	return pll_output_frequency(n, RCC_PLLDIVR_PLLQ_SHIFT, RCC_PLLCFGR_PLLQEN);
}

static uint32_t pll_r_frequency(unsigned n)
{
	return pll_output_frequency(n, RCC_PLLDIVR_PLLR_SHIFT, RCC_PLLCFGR_PLLREN);
}

static uint32_t hsi_ker_frequency(void)
{
	return RCC_HSI_FREQUENCY >> ((RCC_CR >> RCC_CR_HSIDIV_SHIFT) & RCC_CR_HSIDIV_MASK);
}

/* The STM32H503 has no PLL3; its kernel clock muxes use PLL2 instead. */
static bool has_pll3(void)
{
	return (DBGMCU_IDCODE & DBGMCU_IDCODE_DEV_ID_MASK) != 0x474U;
}

uint32_t rcc_get_usart_clk_freq(uintptr_t usart)
{
	switch (clksel(usart)) {
	case RCC_CCIPR_USARTSEL_PCLK:
		if (usart == USART1_BASE) {
			return rcc_apb2_frequency;
		}
		if (usart == LPUART1_BASE) {
			return rcc_apb3_frequency;
		}
		return rcc_apb1_frequency;
	case RCC_CCIPR_USARTSEL_PLL2Q:
		return pll_q_frequency(1);
	case RCC_CCIPR_USARTSEL_PLL3Q:
		return pll_q_frequency(2);
	case RCC_CCIPR_USARTSEL_HSI:
		return hsi_ker_frequency();
	case RCC_CCIPR_USARTSEL_CSI:
		return RCC_CSI_FREQUENCY;
	case RCC_CCIPR_USARTSEL_LSE:
		return RCC_LSE_FREQUENCY;
	default:
		return 0;
	}
}

uint32_t rcc_get_timer_clk_freq(uintptr_t timer)
{
	uint32_t shift;

	switch (timer) {
	case TIM1_BASE:
	case TIM8_BASE:
	case TIM15_BASE:
	case TIM16_BASE:
	case TIM17_BASE:
		shift = RCC_CFGR2_PPRE2_SHIFT;
		break;
	case TIM2_BASE:
	case TIM3_BASE:
	case TIM4_BASE:
	case TIM5_BASE:
	case TIM6_BASE:
	case TIM7_BASE:
	case TIM12_BASE:
	case TIM13_BASE:
	case TIM14_BASE:
		shift = RCC_CFGR2_PPRE1_SHIFT;
		break;
	default:
		return 0;
	}

	const uint32_t ppre = (RCC_CFGR2 >> shift) & RCC_CFGR2_PPRE_MASK;
	const uint32_t div = ppre < RCC_CFGR2_PPRE_DIV2 ? 1U : 1U << (ppre - 3U);

	/*
	 * The timers run at the AHB clock while the APB divider is at most 2
	 * (TIMPRE clear) or 4 (TIMPRE set), and at 2 or 4 times the APB clock
	 * beyond that.
	 */
	if (RCC_CFGR1 & RCC_CFGR1_TIMPRE) {
		return div <= 4 ? rcc_ahb_frequency : 4 * (rcc_ahb_frequency / div);
	}
	return div <= 2 ? rcc_ahb_frequency : 2 * (rcc_ahb_frequency / div);
}

uint32_t rcc_get_i2c_clk_freq(uintptr_t i2c)
{
	switch (clksel(i2c)) {
	case RCC_CCIPR4_I2CSEL_PCLK:
		if (i2c == I2C3_BASE || i2c == I2C4_BASE) {
			return rcc_apb3_frequency;
		}
		return rcc_apb1_frequency;
	case RCC_CCIPR4_I2CSEL_PLL3R:
		return pll_r_frequency(has_pll3() ? 2 : 1);
	case RCC_CCIPR4_I2CSEL_HSI:
		return hsi_ker_frequency();
	case RCC_CCIPR4_I2CSEL_CSI:
		return RCC_CSI_FREQUENCY;
	default:
		return 0;
	}
}

void rcc_set_per_clksel(uint32_t sel)
{
	RCC_CCIPR5 = (RCC_CCIPR5 & ~(RCC_CCIPR5_CKPERSEL_MASK << RCC_CCIPR5_CKPERSEL_SHIFT)) |
		     ((sel & RCC_CCIPR5_CKPERSEL_MASK) << RCC_CCIPR5_CKPERSEL_SHIFT);
}

static uint32_t per_ck_frequency(void)
{
	switch ((RCC_CCIPR5 >> RCC_CCIPR5_CKPERSEL_SHIFT) & RCC_CCIPR5_CKPERSEL_MASK) {
	case RCC_CCIPR5_CKPERSEL_HSI:
		return hsi_ker_frequency();
	case RCC_CCIPR5_CKPERSEL_CSI:
		return RCC_CSI_FREQUENCY;
	case RCC_CCIPR5_CKPERSEL_HSE:
		return hse_hz;
	default:
		return 0;
	}
}

uint32_t rcc_get_spi_clk_freq(uintptr_t spi)
{
	const int sel = clksel(spi);

	if (spi == SPI1_BASE || spi == SPI2_BASE || spi == SPI3_BASE) {
		switch (sel) {
		case RCC_CCIPR3_SPI123SEL_PLL1Q:
			return pll_q_frequency(0);
		case RCC_CCIPR3_SPI123SEL_PLL2P:
			return pll_p_frequency(1);
		case RCC_CCIPR3_SPI123SEL_PLL3P:
			return has_pll3() ? pll_p_frequency(2) : 0;
		case RCC_CCIPR3_SPI123SEL_PER:
			return per_ck_frequency();
		default:
			/* AUDIOCLK comes from a pin of unknown frequency. */
			return 0;
		}
	}

	switch (sel) {
	case RCC_CCIPR3_SPI456SEL_PCLK:
		return spi == SPI5_BASE ? rcc_apb3_frequency : rcc_apb2_frequency;
	case RCC_CCIPR3_SPI456SEL_PLL2Q:
		return pll_q_frequency(1);
	case RCC_CCIPR3_SPI456SEL_PLL3Q:
		return pll_q_frequency(2);
	case RCC_CCIPR3_SPI456SEL_HSI:
		return hsi_ker_frequency();
	case RCC_CCIPR3_SPI456SEL_CSI:
		return RCC_CSI_FREQUENCY;
	case RCC_CCIPR3_SPI456SEL_HSE:
		return hse_hz;
	default:
		return 0;
	}
}

uint32_t rcc_get_i3c_clk_freq(uintptr_t i3c)
{
	switch (clksel(i3c)) {
	case RCC_CCIPR4_I3CSEL_PCLK:
		return i3c == I3C2_BASE ? rcc_apb3_frequency : rcc_apb1_frequency;
	case RCC_CCIPR4_I3CSEL_PLL_R:
		return pll_r_frequency(has_pll3() ? 2 : 1);
	case RCC_CCIPR4_I3CSEL_HSI:
		return hsi_ker_frequency();
	default:
		return 0;
	}
}

uint32_t rcc_get_lptimer_clk_freq(uintptr_t lptim)
{
	switch (clksel(lptim)) {
	case RCC_CCIPR2_LPTIMSEL_PCLK:
		return lptim == LPTIM2_BASE ? rcc_apb1_frequency : rcc_apb3_frequency;
	case RCC_CCIPR2_LPTIMSEL_PLL2P:
		/* Erratum ES0561 2.2.9: PLL2P doesn't reach the H503's LPTIMs. */
		return has_pll3() ? pll_p_frequency(1) : 0;
	case RCC_CCIPR2_LPTIMSEL_PLL3R:
		return has_pll3() ? pll_r_frequency(2) : 0;
	case RCC_CCIPR2_LPTIMSEL_LSE:
		return RCC_LSE_FREQUENCY;
	case RCC_CCIPR2_LPTIMSEL_LSI:
		return RCC_LSI_FREQUENCY;
	case RCC_CCIPR2_LPTIMSEL_PER:
		return per_ck_frequency();
	default:
		return 0;
	}
}

uint32_t rcc_get_adc_clk_freq(uintptr_t adc)
{
	const uint32_t hpre = (RCC_CFGR2 >> RCC_CFGR2_HPRE_SHIFT) & RCC_CFGR2_HPRE_MASK;

	switch (clksel(adc)) {
	case RCC_CCIPR5_ADCDACSEL_HCLK:
		return rcc_ahb_frequency;
	case RCC_CCIPR5_ADCDACSEL_SYSCLK:
		return rcc_ahb_frequency * rcc_get_div_from_hpre(hpre);
	case RCC_CCIPR5_ADCDACSEL_PLL2R:
		return pll_r_frequency(1);
	case RCC_CCIPR5_ADCDACSEL_HSE:
		return hse_hz;
	case RCC_CCIPR5_ADCDACSEL_HSI:
		return hsi_ker_frequency();
	case RCC_CCIPR5_ADCDACSEL_CSI:
		return RCC_CSI_FREQUENCY;
	default:
		return 0;
	}
}

void rcc_set_usb_clksel(uint32_t sel)
{
	RCC_CCIPR4 = (RCC_CCIPR4 & ~(RCC_CCIPR4_USBSEL_MASK << RCC_CCIPR4_USBSEL_SHIFT)) |
		     ((sel & RCC_CCIPR4_USBSEL_MASK) << RCC_CCIPR4_USBSEL_SHIFT);
}

void rcc_clock_setup_hsi48(void)
{
	rcc_osc_on(RCC_HSI48);
	rcc_wait_for_osc_ready(RCC_HSI48);
	rcc_set_usb_clksel(RCC_CCIPR4_USBSEL_HSI48);
}

void rcc_set_rtc_clock_source(enum rcc_osc clk)
{
	uint32_t sel;

	switch (clk) {
	case RCC_LSE:
		sel = RCC_BDCR_RTCSEL_LSE;
		break;
	case RCC_LSI:
		sel = RCC_BDCR_RTCSEL_LSI;
		break;
	case RCC_HSE:
		sel = RCC_BDCR_RTCSEL_HSE;
		break;
	default:
		sel = RCC_BDCR_RTCSEL_NONE;
		break;
	}
	RCC_BDCR = (RCC_BDCR & ~(RCC_BDCR_RTCSEL_MASK << RCC_BDCR_RTCSEL_SHIFT)) |
		   (sel << RCC_BDCR_RTCSEL_SHIFT);
}

void rcc_set_lse_drive(uint32_t drive)
{
	RCC_BDCR = (RCC_BDCR & ~(RCC_BDCR_LSEDRV_MASK << RCC_BDCR_LSEDRV_SHIFT)) |
		   ((drive & RCC_BDCR_LSEDRV_MASK) << RCC_BDCR_LSEDRV_SHIFT);
}

void rcc_enable_rtc_clock(void)
{
	RCC_BDCR |= RCC_BDCR_RTCEN;
}

void rcc_disable_rtc_clock(void)
{
	RCC_BDCR &= ~RCC_BDCR_RTCEN;
}

void rcc_set_rtc_hse_divider(uint8_t div)
{
	RCC_CFGR1 = (RCC_CFGR1 & ~(RCC_CFGR1_RTCPRE_MASK << RCC_CFGR1_RTCPRE_SHIFT)) |
		    ((uint32_t)(div & RCC_CFGR1_RTCPRE_MASK) << RCC_CFGR1_RTCPRE_SHIFT);
}

void rcc_backupdomain_reset(void)
{
	RCC_BDCR |= RCC_BDCR_VSWRST;
	RCC_BDCR &= ~RCC_BDCR_VSWRST;
}

/**@}*/
