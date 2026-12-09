/** @addtogroup rtc_file RTC peripheral API
 * @ingroup peripheral_apis
 *
 * @brief RTC with ICSR/SR/SCR status registers (STM32H5)
 *
 * The same API as the older RTC (rtc_common_l1f024), for the RTC whose
 * control register is at 0x18, whose status is split over ICSR, SR and SCR,
 * and whose backup registers are in the TAMP peripheral.
 *
 * Writes to the RTC need the backup domain write protection off
 * (pwr_disable_backup_domain_write_protect()) and the RTC registers unlocked
 * (rtc_unlock()).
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

#include <libopencm3/stm32/rtc.h>

static uint8_t _rtc_dec_to_bcd(uint8_t dec)
{
	return ((dec / 10) << 4) | (dec % 10);
}

/** @brief Set the RTC prescalers

ck_spre = RTC clock / ((async + 1) * (sync + 1)). Needs initialization mode.

@param[in] sync Synchronous prescaler, 0 to 0x7fff
@param[in] async Asynchronous prescaler, 0 to 0x7f
*/
void rtc_set_prescaler(uint32_t sync, uint32_t async)
{
	/* The two fields must be written separately (RM: "two separate write accesses") */
	RTC_PRER = (sync & RTC_PRER_PREDIV_S_MASK);
	RTC_PRER |= (async & RTC_PRER_PREDIV_A_MASK) << RTC_PRER_PREDIV_A_SHIFT;
}

/** @brief Wait for the calendar shadow registers to resynchronize

Clears RSF and waits for the hardware to set it again. Unlocks the RTC
registers to do so, and locks them again afterwards.
*/
void rtc_wait_for_synchro(void)
{
	rtc_unlock();
	RTC_ICSR &= ~RTC_ICSR_RSF;
	while (!(RTC_ICSR & RTC_ICSR_RSF));
	rtc_lock();
}

/** @brief Unlock the RTC registers (write the RTC_WPR key) */
void rtc_unlock(void)
{
	RTC_WPR = 0xca;
	RTC_WPR = 0x53;
}

/** @brief Lock the RTC registers */
void rtc_lock(void)
{
	RTC_WPR = 0xff;
}

/** @brief Set and start the wakeup timer

The wakeup flag (RTC_SR WUTF) is set every wkup_time + 1 cycles of the
selected clock.

@param[in] wkup_time Wakeup auto-reload value
@param[in] rtc_cr_wucksel Wakeup clock (@ref rtc_cr_wucksel)
*/
void rtc_set_wakeup_time(uint16_t wkup_time, uint8_t rtc_cr_wucksel)
{
	RTC_CR &= ~RTC_CR_WUTE;
	while (!(RTC_ICSR & RTC_ICSR_WUTWF));
	RTC_WUTR = wkup_time;
	RTC_CR &= ~(RTC_CR_WUCLKSEL_MASK << RTC_CR_WUCLKSEL_SHIFT);
	RTC_CR |= (rtc_cr_wucksel << RTC_CR_WUCLKSEL_SHIFT);
	RTC_CR |= RTC_CR_WUTE;
}

/** @brief Clear the wakeup timer flag */
void rtc_clear_wakeup_flag(void)
{
	RTC_SCR = RTC_SCR_CWUTF;
}

/** @brief Clear status flags

@param[in] flags Flags to clear (@ref rtc_scr_flags, or the matching @ref rtc_sr_flags)
*/
void rtc_clear_flags(uint32_t flags)
{
	RTC_SCR = flags;
}

/** @brief Request initialization mode (the calendar stops) */
void rtc_set_init_flag(void)
{
	RTC_ICSR |= RTC_ICSR_INIT;
}

/** @brief Leave initialization mode (the calendar restarts) */
void rtc_clear_init_flag(void)
{
	RTC_ICSR &= ~RTC_ICSR_INIT;
}

/** @brief Is initialization mode entered? */
bool rtc_init_flag_is_ready(void)
{
	return RTC_ICSR & RTC_ICSR_INITF;
}

/** @brief Wait for initialization mode */
void rtc_wait_for_init_ready(void)
{
	while (!rtc_init_flag_is_ready());
}

/** @brief Has the calendar been initialized since the backup domain reset? */
bool rtc_is_initialized(void)
{
	return RTC_ICSR & RTC_ICSR_INITS;
}

/** @brief Read the calendar directly, not through the shadow registers */
void rtc_enable_bypass_shadow_register(void)
{
	RTC_CR |= RTC_CR_BYPSHAD;
}

/** @brief Read the calendar through the shadow registers */
void rtc_disable_bypass_shadow_register(void)
{
	RTC_CR &= ~RTC_CR_BYPSHAD;
}

/** @brief Use the 24-hour format */
void rtc_set_am_format(void)
{
	RTC_CR &= ~RTC_CR_FMT;
}

/** @brief Use the 12-hour (AM/PM) format */
void rtc_set_pm_format(void)
{
	RTC_CR |= RTC_CR_FMT;
}

/*
 * In initialization mode, TR and DR read back through the shadow registers
 * still hold the values from before, not what was just written, so a
 * read-modify-write of one field would overwrite the others with stale
 * values. Read the counters directly (bypassing the shadow registers) for
 * the update.
 */
static void _rtc_update(volatile uint32_t *reg, uint32_t mask, uint32_t value)
{
	const bool bypass = RTC_CR & RTC_CR_BYPSHAD;

	if (!bypass) {
		RTC_CR |= RTC_CR_BYPSHAD;
	}
	*reg = (*reg & ~mask) | value;
	if (!bypass) {
		RTC_CR &= ~RTC_CR_BYPSHAD;
	}
}

static uint32_t _rtc_date_value(uint8_t year, uint8_t month, uint8_t day)
{
	const uint8_t y = _rtc_dec_to_bcd(year);
	const uint8_t m = _rtc_dec_to_bcd(month);
	const uint8_t d = _rtc_dec_to_bcd(day);

	return ((uint32_t)y << RTC_DR_YU_SHIFT) | ((uint32_t)m << RTC_DR_MU_SHIFT) |
	       ((uint32_t)d << RTC_DR_DU_SHIFT);
}

static uint32_t _rtc_time_value(uint8_t hour, uint8_t minute, uint8_t second,
				bool use_am_notation)
{
	const uint8_t h = _rtc_dec_to_bcd(hour), m = _rtc_dec_to_bcd(minute),
		      s = _rtc_dec_to_bcd(second);

	return (use_am_notation ? 0 : RTC_TR_PM) | ((uint32_t)h << RTC_TR_HU_SHIFT) |
	       ((uint32_t)m << RTC_TR_MNU_SHIFT) | ((uint32_t)s << RTC_TR_SU_SHIFT);
}

/** @brief Set the year (00 to 99). Needs initialization mode. */
void rtc_calendar_set_year(uint8_t year)
{
	_rtc_update(&RTC_DR, RTC_DR_YT_MASK << RTC_DR_YT_SHIFT | RTC_DR_YU_MASK << RTC_DR_YU_SHIFT,
		    _rtc_date_value(year, 0, 0));
}

/** @brief Set the weekday. Needs initialization mode. */
void rtc_calendar_set_weekday(enum rtc_weekday rtc_dr_wdu)
{
	_rtc_update(&RTC_DR, RTC_DR_WDU_MASK << RTC_DR_WDU_SHIFT,
		    (uint32_t)rtc_dr_wdu << RTC_DR_WDU_SHIFT);
}

/** @brief Set the month (1 to 12). Needs initialization mode. */
void rtc_calendar_set_month(uint8_t month)
{
	_rtc_update(&RTC_DR, RTC_DR_MT_MASK << RTC_DR_MT_SHIFT | RTC_DR_MU_MASK << RTC_DR_MU_SHIFT,
		    _rtc_date_value(0, month, 0));
}

/** @brief Set the day of the month (1 to 31). Needs initialization mode. */
void rtc_calendar_set_day(uint8_t day)
{
	_rtc_update(&RTC_DR, RTC_DR_DT_MASK << RTC_DR_DT_SHIFT | RTC_DR_DU_MASK << RTC_DR_DU_SHIFT,
		    _rtc_date_value(0, 0, day));
}

/** @brief Set the date in one write. Needs initialization mode.

@param[in] year Year, 00 to 99 (21 for 2021)
@param[in] month Month, 1 to 12
@param[in] day Day of the month, 1 to 31
@param[in] rtc_dr_wdu Weekday
*/
void rtc_calendar_set_date(uint8_t year, uint8_t month, uint8_t day, enum rtc_weekday rtc_dr_wdu)
{
	RTC_DR = _rtc_date_value(year, month, day) | ((uint32_t)rtc_dr_wdu << RTC_DR_WDU_SHIFT);
}

/** @brief Set the hour. Needs initialization mode.

@param[in] hour Hour: 0 to 23 in 24-hour format, 1 to 12 in 12-hour format
@param[in] use_am_notation true for 24-hour time or AM, false for PM
*/
void rtc_time_set_hour(uint8_t hour, bool use_am_notation)
{
	_rtc_update(&RTC_TR,
		    RTC_TR_PM | RTC_TR_HT_MASK << RTC_TR_HT_SHIFT |
		    RTC_TR_HU_MASK << RTC_TR_HU_SHIFT,
		    _rtc_time_value(hour, 0, 0, use_am_notation));
}

/** @brief Set the minute (0 to 59). Needs initialization mode. */
void rtc_time_set_minute(uint8_t minute)
{
	_rtc_update(&RTC_TR,
		    RTC_TR_MNT_MASK << RTC_TR_MNT_SHIFT | RTC_TR_MNU_MASK << RTC_TR_MNU_SHIFT,
		    _rtc_time_value(0, minute, 0, true));
}

/** @brief Set the second (0 to 59). Needs initialization mode. */
void rtc_time_set_second(uint8_t second)
{
	_rtc_update(&RTC_TR, RTC_TR_ST_MASK << RTC_TR_ST_SHIFT | RTC_TR_SU_MASK << RTC_TR_SU_SHIFT,
		    _rtc_time_value(0, 0, second, true));
}

/** @brief Set the time in one write. Needs initialization mode.

@param[in] hour Hour: 0 to 23 in 24-hour format, 1 to 12 in 12-hour format
@param[in] minute Minute
@param[in] second Second
@param[in] use_am_notation true for 24-hour time or AM, false for PM
*/
void rtc_time_set_time(uint8_t hour, uint8_t minute, uint8_t second, bool use_am_notation)
{
	RTC_TR = _rtc_time_value(hour, minute, second, use_am_notation);
}

/**@}*/
