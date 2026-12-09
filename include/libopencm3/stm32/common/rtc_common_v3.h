/** @addtogroup rtc_defines
 *
 * @brief <b>Defined Constants and Types for the STM32 RTC with ICSR/SR/SCR
 * status registers and TAMP backup registers (STM32H5; also the layout of the
 * STM32G0, G4, L5 and U5)</b>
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

/* THIS FILE SHOULD NOT BE INCLUDED DIRECTLY, BUT ONLY VIA RTC.H
The order of header inclusion is important. rtc.h includes the device
specific memorymap.h header before including this header file.*/

/** @cond */
#ifdef LIBOPENCM3_RTC_H
/** @endcond */
#pragma once

#include <stdbool.h>

/**@{*/

/** @defgroup rtc_registers RTC Registers
@{*/
/** Time register */
#define RTC_TR			MMIO32(RTC_BASE + 0x00U)
/** Date register */
#define RTC_DR			MMIO32(RTC_BASE + 0x04U)
/** Sub second register */
#define RTC_SSR			MMIO32(RTC_BASE + 0x08U)
/** Initialization control and status register */
#define RTC_ICSR		MMIO32(RTC_BASE + 0x0CU)
/** Prescaler register */
#define RTC_PRER		MMIO32(RTC_BASE + 0x10U)
/** Wakeup timer register */
#define RTC_WUTR		MMIO32(RTC_BASE + 0x14U)
/** Control register */
#define RTC_CR			MMIO32(RTC_BASE + 0x18U)
/** Privilege mode control register */
#define RTC_PRIVCFGR		MMIO32(RTC_BASE + 0x1CU)
/** Secure configuration register (parts with TrustZone) */
#define RTC_SECCFGR		MMIO32(RTC_BASE + 0x20U)
/** Write protection register */
#define RTC_WPR			MMIO32(RTC_BASE + 0x24U)
/** Calibration register */
#define RTC_CALR		MMIO32(RTC_BASE + 0x28U)
/** Shift control register */
#define RTC_SHIFTR		MMIO32(RTC_BASE + 0x2CU)
/** Timestamp time register */
#define RTC_TSTR		MMIO32(RTC_BASE + 0x30U)
/** Timestamp date register */
#define RTC_TSDR		MMIO32(RTC_BASE + 0x34U)
/** Timestamp sub second register */
#define RTC_TSSSR		MMIO32(RTC_BASE + 0x38U)
/** Alarm A register */
#define RTC_ALRMAR		MMIO32(RTC_BASE + 0x40U)
/** Alarm A sub second register */
#define RTC_ALRMASSR		MMIO32(RTC_BASE + 0x44U)
/** Alarm B register */
#define RTC_ALRMBR		MMIO32(RTC_BASE + 0x48U)
/** Alarm B sub second register */
#define RTC_ALRMBSSR		MMIO32(RTC_BASE + 0x4CU)
/** Status register */
#define RTC_SR			MMIO32(RTC_BASE + 0x50U)
/** Masked interrupt status register */
#define RTC_MISR		MMIO32(RTC_BASE + 0x54U)
/** Secure masked interrupt status register (parts with TrustZone) */
#define RTC_SMISR		MMIO32(RTC_BASE + 0x58U)
/** Status clear register */
#define RTC_SCR			MMIO32(RTC_BASE + 0x5CU)
/** Alarm A binary mode register */
#define RTC_ALRABINR		MMIO32(RTC_BASE + 0x70U)
/** Alarm B binary mode register */
#define RTC_ALRBBINR		MMIO32(RTC_BASE + 0x74U)

/** Backup registers, in the TAMP peripheral */
#define RTC_BKPXR(reg)		MMIO32(TAMP_BASE + 0x100U + (4U * (reg)))
/**@}*/

/* --- RTC_TR values ------------------------------------------------------- */
#define RTC_TR_PM		(1U << 22)
#define RTC_TR_HT_SHIFT		20
#define RTC_TR_HT_MASK		0x3U
#define RTC_TR_HU_SHIFT		16
#define RTC_TR_HU_MASK		0xfU
#define RTC_TR_MNT_SHIFT	12
#define RTC_TR_MNT_MASK		0x7U
#define RTC_TR_MNU_SHIFT	8
#define RTC_TR_MNU_MASK		0xfU
#define RTC_TR_ST_SHIFT		4
#define RTC_TR_ST_MASK		0x7U
#define RTC_TR_SU_SHIFT		0
#define RTC_TR_SU_MASK		0xfU

/* --- RTC_DR values ------------------------------------------------------- */
#define RTC_DR_YT_SHIFT		20
#define RTC_DR_YT_MASK		0xfU
#define RTC_DR_YU_SHIFT		16
#define RTC_DR_YU_MASK		0xfU
#define RTC_DR_WDU_SHIFT	13
#define RTC_DR_WDU_MASK		0x7U
#define RTC_DR_MT_SHIFT		12
#define RTC_DR_MT_MASK		0x1U
#define RTC_DR_MU_SHIFT		8
#define RTC_DR_MU_MASK		0xfU
#define RTC_DR_DT_SHIFT		4
#define RTC_DR_DT_MASK		0x3U
#define RTC_DR_DU_SHIFT		0
#define RTC_DR_DU_MASK		0xfU

/* --- RTC_SSR values ------------------------------------------------------ */
#define RTC_SSR_SS_MASK		0xffffU

/* --- RTC_ICSR values ----------------------------------------------------- */
#define RTC_ICSR_RECALPF	(1U << 16)
#define RTC_ICSR_BCDU_SHIFT	10
#define RTC_ICSR_BCDU_MASK	0x7U
#define RTC_ICSR_BIN_SHIFT	8
#define RTC_ICSR_BIN_MASK	0x3U
/** @defgroup rtc_icsr_bin RTC binary mode
@{*/
#define RTC_ICSR_BIN_BCD	0x0U
#define RTC_ICSR_BIN_BINARY	0x1U
#define RTC_ICSR_BIN_MIXED	0x2U
/**@}*/
#define RTC_ICSR_INIT		(1U << 7)
#define RTC_ICSR_INITF		(1U << 6)
#define RTC_ICSR_RSF		(1U << 5)
#define RTC_ICSR_INITS		(1U << 4)
#define RTC_ICSR_SHPF		(1U << 3)
#define RTC_ICSR_WUTWF		(1U << 2)
#define RTC_ICSR_ALRBWF		(1U << 1)
#define RTC_ICSR_ALRAWF		(1U << 0)

/* --- RTC_PRER values ----------------------------------------------------- */
#define RTC_PRER_PREDIV_A_SHIFT	16
#define RTC_PRER_PREDIV_A_MASK	0x7fU
#define RTC_PRER_PREDIV_S_SHIFT	0
#define RTC_PRER_PREDIV_S_MASK	0x7fffU

/* --- RTC_WUTR values ----------------------------------------------------- */
#define RTC_WUTR_WUTOCLR_SHIFT	16
#define RTC_WUTR_WUTOCLR_MASK	0xffffU
#define RTC_WUTR_WUT_SHIFT	0
#define RTC_WUTR_WUT_MASK	0xffffU

/* --- RTC_CR values ------------------------------------------------------- */
#define RTC_CR_OUT2EN		(1U << 31)
#define RTC_CR_ALRBFCLR		(1U << 28)
#define RTC_CR_ALRAFCLR		(1U << 27)
#define RTC_CR_TAMPOE		(1U << 26)
#define RTC_CR_TAMPTS		(1U << 25)
#define RTC_CR_ITSE		(1U << 24)
#define RTC_CR_COE		(1U << 23)
#define RTC_CR_OSEL_SHIFT	21
#define RTC_CR_OSEL_MASK	0x3U
/** @defgroup rtc_cr_osel RTC output selection
@{*/
#define RTC_CR_OSEL_DISABLED	0x0U
#define RTC_CR_OSEL_ALARMA	0x1U
#define RTC_CR_OSEL_ALARMB	0x2U
#define RTC_CR_OSEL_WAKEUP	0x3U
/**@}*/
#define RTC_CR_POL		(1U << 20)
#define RTC_CR_COSEL		(1U << 19)
#define RTC_CR_BKP		(1U << 18)
#define RTC_CR_SUB1H		(1U << 17)
#define RTC_CR_ADD1H		(1U << 16)
#define RTC_CR_TSIE		(1U << 15)
#define RTC_CR_WUTIE		(1U << 14)
#define RTC_CR_ALRBIE		(1U << 13)
#define RTC_CR_ALRAIE		(1U << 12)
#define RTC_CR_TSE		(1U << 11)
#define RTC_CR_WUTE		(1U << 10)
#define RTC_CR_ALRBE		(1U << 9)
#define RTC_CR_ALRAE		(1U << 8)
#define RTC_CR_SSRUIE		(1U << 7)
#define RTC_CR_FMT		(1U << 6)
#define RTC_CR_BYPSHAD		(1U << 5)
#define RTC_CR_REFCKON		(1U << 4)
#define RTC_CR_TSEDGE		(1U << 3)
#define RTC_CR_WUCLKSEL_SHIFT	0
#define RTC_CR_WUCLKSEL_MASK	0x7U
/** @defgroup rtc_cr_wucksel RTC wakeup clock selection
@{*/
#define RTC_CR_WUCLKSEL_RTC_DIV16	0x0U
#define RTC_CR_WUCLKSEL_RTC_DIV8	0x1U
#define RTC_CR_WUCLKSEL_RTC_DIV4	0x2U
#define RTC_CR_WUCLKSEL_RTC_DIV2	0x3U
/** ck_spre (usually 1 Hz) */
#define RTC_CR_WUCLKSEL_SPRE		0x4U
/** ck_spre, with 2^16 added to the wakeup count */
#define RTC_CR_WUCLKSEL_SPRE_216	0x6U
/**@}*/

/* --- RTC_PRIVCFGR values ------------------------------------------------- */
#define RTC_PRIVCFGR_PRIV	(1U << 15)
#define RTC_PRIVCFGR_INITPRIV	(1U << 14)
#define RTC_PRIVCFGR_CALPRIV	(1U << 13)
#define RTC_PRIVCFGR_TSPRIV	(1U << 3)
#define RTC_PRIVCFGR_WUTPRIV	(1U << 2)
#define RTC_PRIVCFGR_ALRBPRIV	(1U << 1)
#define RTC_PRIVCFGR_ALRAPRIV	(1U << 0)

/* --- RTC_CALR values ----------------------------------------------------- */
#define RTC_CALR_CALP		(1U << 15)
#define RTC_CALR_CALW8		(1U << 14)
#define RTC_CALR_CALW16		(1U << 13)
#define RTC_CALR_LPCAL		(1U << 12)
#define RTC_CALR_CALM_SHIFT	0
#define RTC_CALR_CALM_MASK	0x1ffU

/* --- RTC_SHIFTR values --------------------------------------------------- */
#define RTC_SHIFTR_ADD1S	(1U << 31)
#define RTC_SHIFTR_SUBFS_SHIFT	0
#define RTC_SHIFTR_SUBFS_MASK	0x7fffU

/* --- RTC_TSTR values (as RTC_TR) ----------------------------------------- */
#define RTC_TSTR_PM		(1U << 22)
#define RTC_TSTR_HT_SHIFT	20
#define RTC_TSTR_HT_MASK	0x3U
#define RTC_TSTR_HU_SHIFT	16
#define RTC_TSTR_HU_MASK	0xfU
#define RTC_TSTR_MNT_SHIFT	12
#define RTC_TSTR_MNT_MASK	0x7U
#define RTC_TSTR_MNU_SHIFT	8
#define RTC_TSTR_MNU_MASK	0xfU
#define RTC_TSTR_ST_SHIFT	4
#define RTC_TSTR_ST_MASK	0x7U
#define RTC_TSTR_SU_SHIFT	0
#define RTC_TSTR_SU_MASK	0xfU

/* --- RTC_TSDR values ----------------------------------------------------- */
#define RTC_TSDR_WDU_SHIFT	13
#define RTC_TSDR_WDU_MASK	0x7U
#define RTC_TSDR_MT		(1U << 12)
#define RTC_TSDR_MU_SHIFT	8
#define RTC_TSDR_MU_MASK	0xfU
#define RTC_TSDR_DT_SHIFT	4
#define RTC_TSDR_DT_MASK	0x3U
#define RTC_TSDR_DU_SHIFT	0
#define RTC_TSDR_DU_MASK	0xfU

/* --- RTC_ALRMAR and RTC_ALRMBR values ------------------------------------ */
#define RTC_ALRMXR_MSK4		(1U << 31)
#define RTC_ALRMXR_WDSEL	(1U << 30)
#define RTC_ALRMXR_DT_SHIFT	28
#define RTC_ALRMXR_DT_MASK	0x3U
#define RTC_ALRMXR_DU_SHIFT	24
#define RTC_ALRMXR_DU_MASK	0xfU
#define RTC_ALRMXR_MSK3		(1U << 23)
#define RTC_ALRMXR_PM		(1U << 22)
#define RTC_ALRMXR_HT_SHIFT	20
#define RTC_ALRMXR_HT_MASK	0x3U
#define RTC_ALRMXR_HU_SHIFT	16
#define RTC_ALRMXR_HU_MASK	0xfU
#define RTC_ALRMXR_MSK2		(1U << 15)
#define RTC_ALRMXR_MNT_SHIFT	12
#define RTC_ALRMXR_MNT_MASK	0x7U
#define RTC_ALRMXR_MNU_SHIFT	8
#define RTC_ALRMXR_MNU_MASK	0xfU
#define RTC_ALRMXR_MSK1		(1U << 7)
#define RTC_ALRMXR_ST_SHIFT	4
#define RTC_ALRMXR_ST_MASK	0x7U
#define RTC_ALRMXR_SU_SHIFT	0
#define RTC_ALRMXR_SU_MASK	0xfU

/* --- RTC_ALRMASSR and RTC_ALRMBSSR values -------------------------------- */
#define RTC_ALRMXSSR_SSCLR		(1U << 31)
#define RTC_ALRMXSSR_MASKSS_SHIFT	24
#define RTC_ALRMXSSR_MASKSS_MASK	0x3fU
#define RTC_ALRMXSSR_SS_SHIFT		0
#define RTC_ALRMXSSR_SS_MASK		0x7fffU

/* --- RTC_SR and RTC_MISR values ------------------------------------------ */
/** @defgroup rtc_sr_flags RTC status flags (RTC_SR, RTC_MISR)
@{*/
#define RTC_SR_SSRUF		(1U << 6)
#define RTC_SR_ITSF		(1U << 5)
#define RTC_SR_TSOVF		(1U << 4)
#define RTC_SR_TSF		(1U << 3)
#define RTC_SR_WUTF		(1U << 2)
#define RTC_SR_ALRBF		(1U << 1)
#define RTC_SR_ALRAF		(1U << 0)
/**@}*/

/* --- RTC_SCR values ------------------------------------------------------ */
/** @defgroup rtc_scr_flags RTC status clear bits (the same positions as RTC_SR)
@{*/
#define RTC_SCR_CSSRUF		(1U << 6)
#define RTC_SCR_CITSF		(1U << 5)
#define RTC_SCR_CTSOVF		(1U << 4)
#define RTC_SCR_CTSF		(1U << 3)
#define RTC_SCR_CWUTF		(1U << 2)
#define RTC_SCR_CALRBF		(1U << 1)
#define RTC_SCR_CALRAF		(1U << 0)
/**@}*/

/* --- Function prototypes ------------------------------------------------- */

enum rtc_weekday {
	RTC_DR_WDU_MON = 0x01,
	RTC_DR_WDU_TUE,
	RTC_DR_WDU_WED,
	RTC_DR_WDU_THU,
	RTC_DR_WDU_FRI,
	RTC_DR_WDU_SAT,
	RTC_DR_WDU_SUN,
};

BEGIN_DECLS

void rtc_set_prescaler(uint32_t sync, uint32_t async);
void rtc_wait_for_synchro(void);
void rtc_lock(void);
void rtc_unlock(void);
void rtc_set_wakeup_time(uint16_t wkup_time, uint8_t rtc_cr_wucksel);
void rtc_clear_wakeup_flag(void);
void rtc_clear_flags(uint32_t flags);
void rtc_set_init_flag(void);
void rtc_clear_init_flag(void);
bool rtc_init_flag_is_ready(void);
void rtc_wait_for_init_ready(void);
bool rtc_is_initialized(void);
void rtc_enable_bypass_shadow_register(void);
void rtc_disable_bypass_shadow_register(void);
void rtc_set_am_format(void);
void rtc_set_pm_format(void);
void rtc_calendar_set_year(uint8_t year);
void rtc_calendar_set_weekday(enum rtc_weekday rtc_dr_wdu);
void rtc_calendar_set_month(uint8_t month);
void rtc_calendar_set_day(uint8_t day);
void rtc_calendar_set_date(uint8_t year, uint8_t month, uint8_t day, enum rtc_weekday rtc_dr_wdu);
void rtc_time_set_hour(uint8_t hour, bool use_am_notation);
void rtc_time_set_minute(uint8_t minute);
void rtc_time_set_second(uint8_t second);
void rtc_time_set_time(uint8_t hour, uint8_t minute, uint8_t second, bool use_am_notation);

END_DECLS

/**@}*/

/** @cond */
#else
#warning "rtc_common_v3.h should not be included explicitly, only via rtc.h"
#endif
/** @endcond */
