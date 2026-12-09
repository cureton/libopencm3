/** @defgroup i3c_file I3C peripheral API
 *
 * @ingroup peripheral_apis
 *
 * @brief <b>libopencm3 STM32H5xx I3C</b>
 *
 * Controller: configure with i3c_set_controller(), i3c_controller_set_timing()
 * and i3c_controller_set_target() while disabled, then i3c_enable(); the
 * blocking transfer functions each run one frame. Target: configure with
 * i3c_set_target(), i3c_target_set_timing(), i3c_target_set_characteristics()
 * and i3c_target_set_requests() while disabled, then i3c_enable(), and serve
 * the transfers from the events (@ref i3c_evr), typically in the event
 * interrupt.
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

#include <libopencm3/stm32/i3c.h>

/** Enable the I3C, which applies the configuration. */
void i3c_enable(uint32_t i3c)
{
	I3C_CFGR(i3c) |= I3C_CFGR_EN;
}

/** Disable the I3C; the configuration registers keep their values. */
void i3c_disable(uint32_t i3c)
{
	I3C_CFGR(i3c) &= ~I3C_CFGR_EN;
}

/** Take the controller role (while disabled). */
void i3c_set_controller(uint32_t i3c)
{
	I3C_CFGR(i3c) |= I3C_CFGR_CRINIT;
}

/** Take the target role (while disabled). */
void i3c_set_target(uint32_t i3c)
{
	I3C_CFGR(i3c) &= ~I3C_CFGR_CRINIT;
}

static uint32_t cycles(uint32_t ker_hz, uint32_t ns)
{
	return (uint32_t)(((uint64_t)ker_hz * ns + 999999999U) / 1000000000U);
}

/* AVAL: kernel clocks in 1 us, less one; 0 if it doesn't fit. */
static bool aval(uint32_t ker_hz, uint32_t *val)
{
	const uint32_t per_us = (ker_hz + 999999U) / 1000000U;

	if (per_us < 2 || per_us > 256) {
		return false;
	}
	*val = per_us - 1;
	return true;
}

/**
 * Set the controller bus timings (while disabled), as I3C_TIMINGR0 and
 * I3C_TIMINGR1:
 * - push-pull SCL at pp_hz, high and low halves of the period (at least
 *   32 ns each);
 * - open-drain SCL (addresses, ACKs) at od_hz, with the same high time and
 *   a low time of at least 200 ns; a lower od_hz gives SDA more time to rise
 *   through its pull-up;
 * - legacy I2C SCL at i2c_hz (40% high), or 0 for a pure I3C bus. The open-
 *   drain low time is shared with I2C: it is the longer of the two.
 * - bus free time: 1.3 us with I2C (0.5 us above 400 kHz), else 0.5 us.
 * @param i3c I3C base address
 * @param ker_hz kernel clock (rcc_get_i3c_clk_freq())
 * @param pp_hz push-pull SCL frequency, up to 12.5 MHz
 * @param od_hz open-drain SCL frequency
 * @param i2c_hz legacy I2C SCL frequency, or 0
 * @returns false (nothing set) if a timing doesn't fit its field
 */
bool i3c_controller_set_timing(uint32_t i3c, uint32_t ker_hz, uint32_t pp_hz,
			       uint32_t od_hz, uint32_t i2c_hz)
{
	uint32_t av;

	if (!pp_hz || !od_hz || !aval(ker_hz, &av)) {
		return false;
	}
	const uint32_t min32 = cycles(ker_hz, 32);
	const uint32_t pp = ker_hz / pp_hz;
	uint32_t h = pp / 2, l = pp - h;

	if (h < min32) {
		h = min32;
	}
	if (l < min32) {
		l = min32;
	}
	uint32_t l_od = ker_hz / od_hz > h ? ker_hz / od_hz - h : 0;

	if (l_od < cycles(ker_hz, 200)) {
		l_od = cycles(ker_hz, 200);
	}
	uint32_t h_i2c = h, t_free = 500;

	if (i2c_hz) {
		const uint32_t p = ker_hz / i2c_hz;

		h_i2c = p * 2 / 5;
		if (p - h_i2c > l_od) {
			l_od = p - h_i2c;
		}
		t_free = i2c_hz > 400000 ? 500 : 1300;
	}
	/* tCAS = tBUF = ((FREE + 1) * 2 - 0.5) kernel clocks */
	const uint32_t free = (cycles(ker_hz, t_free) + 2) / 2 - 1;

	if (h < 1 || l < 1 || h > 256 || l > 256 || l_od > 256 || h_i2c < 1 ||
	    h_i2c > 256 || free > I3C_TIMINGR1_FREE_MASK) {
		return false;
	}
	I3C_TIMINGR0(i3c) = ((h_i2c - 1) << I3C_TIMINGR0_SCLH_I2C_SHIFT) |
			    ((l_od - 1) << I3C_TIMINGR0_SCLL_OD_SHIFT) |
			    ((h - 1) << I3C_TIMINGR0_SCLH_I3C_SHIFT) |
			    ((l - 1) << I3C_TIMINGR0_SCLL_PP_SHIFT);
	I3C_TIMINGR1(i3c) = (free << I3C_TIMINGR1_FREE_SHIFT) |
			    (av << I3C_TIMINGR1_AVAL_SHIFT);
	return true;
}

/**
 * Set the target's 1 us time unit (I3C_TIMINGR1 AVAL, while disabled),
 * for the bus available and idle conditions before its requests.
 * @param i3c I3C base address
 * @param ker_hz kernel clock (rcc_get_i3c_clk_freq())
 * @returns false if the kernel clock is out of range (2 to 256 MHz)
 */
bool i3c_target_set_timing(uint32_t i3c, uint32_t ker_hz)
{
	uint32_t av;

	if (!aval(ker_hz, &av)) {
		return false;
	}
	I3C_TIMINGR1(i3c) = (I3C_TIMINGR1(i3c) & ~I3C_TIMINGR1_AVAL_MASK) | av;
	return true;
}

/** The events, I3C_EVR: @ref i3c_evr */
uint32_t i3c_get_events(uint32_t i3c)
{
	return I3C_EVR(i3c);
}

/**
 * Clear events: @ref i3c_evr; those without a clear bit clear themselves.
 * I3C_SER keeps the last error until the next one.
 */
void i3c_clear_events(uint32_t i3c, uint32_t events)
{
	I3C_CEVR(i3c) = events & I3C_CEVR_ALL;
}

/** Enable interrupts: I3C_IER_xxx */
void i3c_enable_interrupts(uint32_t i3c, uint32_t interrupts)
{
	I3C_IER(i3c) |= interrupts;
}

/** Disable interrupts: I3C_IER_xxx */
void i3c_disable_interrupts(uint32_t i3c, uint32_t interrupts)
{
	I3C_IER(i3c) &= ~interrupts;
}

/**
 * Set the controller's own dynamic address (while disabled).
 * @param i3c I3C base address
 * @param addr 7-bit dynamic address
 */
void i3c_set_own_dynamic_address(uint32_t i3c, uint8_t addr)
{
	I3C_DEVR0(i3c) = ((addr & I3C_DEVR0_DA_MASK) << I3C_DEVR0_DA_SHIFT) |
			 I3C_DEVR0_DAVAL;
}

/**
 * Record a target the controller accepts requests from: the IBIs and
 * controller-role requests of the 4 targets recorded are acknowledged
 * according to the flags, those of others are NACKed.
 * @param i3c I3C base address
 * @param x slot, 1 to 4
 * @param addr the target's dynamic address
 * @param flags I3C_DEVRX_IBIACK, I3C_DEVRX_IBIDEN (its IBIs carry a data
 *	byte, its BCR2), I3C_DEVRX_CRACK, I3C_DEVRX_SUSP
 */
void i3c_controller_set_target(uint32_t i3c, unsigned x, uint8_t addr,
			       uint32_t flags)
{
	if (x < 1 || x > 4) {
		return;
	}
	I3C_DEVRX(i3c, x) = (flags & (I3C_DEVRX_SUSP | I3C_DEVRX_IBIDEN |
				      I3C_DEVRX_CRACK | I3C_DEVRX_IBIACK)) |
			    ((addr & I3C_DEVRX_DA_MASK) << I3C_DEVRX_DA_SHIFT);
}

/*
 * Run one frame of control words, writing tx and reading rx as the FIFOs
 * ask. Returns the bytes read (or written, with no rx), or -I3C_SER.
 */
static int frame(uint32_t i3c, const uint32_t *cw, unsigned ncw,
		 const uint8_t *tx, size_t txlen, uint8_t *rx, size_t rxlen)
{
	size_t txi = 0, rxi = 0;
	unsigned cwi = 1;

	I3C_CEVR(i3c) = I3C_CEVR_ALL;
	I3C_CR(i3c) = cw[0];
	for (;;) {
		const uint32_t evr = I3C_EVR(i3c);

		if (evr & I3C_EVR_RXFNEF) {
			const uint8_t b = I3C_RDR(i3c);

			if (rxi < rxlen) {
				rx[rxi++] = b;
			}
			continue;
		}
		if (evr & I3C_EVR_ERRF) {
			const uint32_t ser = I3C_SER(i3c);

			I3C_CEVR(i3c) = I3C_CEVR_CERRF;
			I3C_CFGR(i3c) |= I3C_CFGR_TXFLUSH | I3C_CFGR_RXFLUSH;
			return ser ? -(int)ser : -(int)I3C_SER_PERR;
		}
		if (evr & I3C_EVR_FCF) {
			I3C_CEVR(i3c) = I3C_CEVR_CFCF;
			break;
		}
		if (cwi < ncw && (evr & I3C_EVR_CFNFF)) {
			I3C_CR(i3c) = cw[cwi++];
		}
		if (txi < txlen && (evr & I3C_EVR_TXFNFF)) {
			I3C_TDR(i3c) = tx[txi++];
		}
	}
	return (int)(rxlen ? rxi : txi);
}

static uint32_t msg(uint32_t mtype, uint8_t addr, bool read, size_t len)
{
	return (mtype << I3C_CR_MTYPE_SHIFT) |
	       ((uint32_t)(addr & I3C_CR_ADD_MASK) << I3C_CR_ADD_SHIFT) |
	       (read ? I3C_CR_RNW : 0) | (len & I3C_CR_DCNT_MASK);
}

static uint32_t ccc_msg(uint8_t ccc, size_t len)
{
	return (I3C_CR_MTYPE_CCC << I3C_CR_MTYPE_SHIFT) |
	       ((uint32_t)ccc << I3C_CR_CCC_SHIFT) | (len & I3C_CR_DCNT_MASK);
}

/**
 * Private write to an I3C target.
 * @param i3c I3C base address
 * @param addr dynamic address
 * @param data bytes to write
 * @param len 1 to 65535
 * @returns bytes written, or -I3C_SER on an error (I3C_SER_ANACK when no
 *	target answers; with an arbitrable header, I3C_SER_PERR and
 *	I3C_SER_CODERR_CE2 when nothing answers at all)
 */
int i3c_private_write(uint32_t i3c, uint8_t addr, const uint8_t *data,
		      size_t len)
{
	const uint32_t cw = msg(I3C_CR_MTYPE_PRIVATE, addr, false, len) | I3C_CR_MEND;

	return frame(i3c, &cw, 1, data, len, NULL, 0);
}

/**
 * Private read from an I3C target, which may end it early.
 * @param i3c I3C base address
 * @param addr dynamic address
 * @param data buffer
 * @param len 1 to 65535
 * @returns bytes read, or -I3C_SER on an error
 */
int i3c_private_read(uint32_t i3c, uint8_t addr, uint8_t *data, size_t len)
{
	const uint32_t cw = msg(I3C_CR_MTYPE_PRIVATE, addr, true, len) | I3C_CR_MEND;

	return frame(i3c, &cw, 1, NULL, 0, data, len);
}

/**
 * Legacy I2C write. With no I3C target on the bus to acknowledge the
 * arbitrable header (0x7E) sent after a start, set I3C_CFGR_NOARBH, or the
 * frame fails with I3C_SER_CODERR_CE2.
 * @param i3c I3C base address
 * @param addr 7-bit static address
 * @param data bytes to write
 * @param len 1 to 65535
 * @returns bytes written, or -I3C_SER (I3C_SER_ANACK, I3C_SER_DNACK)
 */
int i3c_i2c_write(uint32_t i3c, uint8_t addr, const uint8_t *data, size_t len)
{
	const uint32_t cw = msg(I3C_CR_MTYPE_LEGACY_I2C, addr, false, len) | I3C_CR_MEND;

	return frame(i3c, &cw, 1, data, len, NULL, 0);
}

/**
 * Legacy I2C read (see i3c_i2c_write() for I3C_CFGR_NOARBH).
 * @param i3c I3C base address
 * @param addr 7-bit static address
 * @param data buffer
 * @param len 1 to 65535
 * @returns bytes read, or -I3C_SER
 */
int i3c_i2c_read(uint32_t i3c, uint8_t addr, uint8_t *data, size_t len)
{
	const uint32_t cw = msg(I3C_CR_MTYPE_LEGACY_I2C, addr, true, len) | I3C_CR_MEND;

	return frame(i3c, &cw, 1, NULL, 0, data, len);
}

/**
 * Broadcast CCC (other than ENTDAA): @ref i3c_ccc below 0x80.
 * @param i3c I3C base address
 * @param ccc command code
 * @param data defining byte(s) or data, if any
 * @param len number of bytes
 * @returns bytes written, or -I3C_SER
 */
int i3c_ccc_broadcast(uint32_t i3c, uint8_t ccc, const uint8_t *data,
		      size_t len)
{
	const uint32_t cw = ccc_msg(ccc, len) | I3C_CR_MEND;

	return frame(i3c, &cw, 1, data, len, NULL, 0);
}

/**
 * Direct CCC write to one target: @ref i3c_ccc from 0x80.
 * @param i3c I3C base address
 * @param ccc command code
 * @param addr dynamic address
 * @param data data bytes
 * @param len number of bytes
 * @returns bytes written, or -I3C_SER
 */
int i3c_ccc_direct_write(uint32_t i3c, uint8_t ccc, uint8_t addr,
			 const uint8_t *data, size_t len)
{
	const uint32_t cw[2] = {
		ccc_msg(ccc, 0),
		msg(I3C_CR_MTYPE_DIRECT, addr, false, len) | I3C_CR_MEND,
	};

	return frame(i3c, cw, 2, data, len, NULL, 0);
}

/**
 * Direct CCC read from one target (GETPID, GETBCR, ...).
 * @param i3c I3C base address
 * @param ccc command code
 * @param addr dynamic address
 * @param data buffer
 * @param len number of bytes expected
 * @returns bytes read, or -I3C_SER
 */
int i3c_ccc_direct_read(uint32_t i3c, uint8_t ccc, uint8_t addr,
			uint8_t *data, size_t len)
{
	const uint32_t cw[2] = {
		ccc_msg(ccc, 0),
		msg(I3C_CR_MTYPE_DIRECT, addr, true, len) | I3C_CR_MEND,
	};

	return frame(i3c, cw, 2, NULL, 0, data, len);
}

/**
 * Dynamic address assignment (ENTDAA): targets without a dynamic address
 * take, in the order they win the arbitration on their provisioned IDs,
 * the addresses given. There must be an address for each such target.
 * @param i3c I3C base address
 * @param addrs dynamic addresses to assign
 * @param count number of addresses
 * @param ids the 8 bytes each target sends (48-bit provisioned ID, BCR,
 *	DCR), count entries, or NULL
 * @returns number of targets assigned, or -I3C_SER (I3C_SER_PERR and
 *	I3C_SER_CODERR_CE2 if nothing answers)
 */
int i3c_entdaa(uint32_t i3c, const uint8_t *addrs, unsigned count,
	       uint8_t (*ids)[8])
{
	const uint32_t cw = ccc_msg(I3C_CCC_ENTDAA, 0) | I3C_CR_MEND;
	size_t txi = 0, rxi = 0;

	I3C_CEVR(i3c) = I3C_CEVR_ALL;
	I3C_CR(i3c) = cw;
	for (;;) {
		const uint32_t evr = I3C_EVR(i3c);

		if (evr & I3C_EVR_RXFNEF) {
			const uint8_t b = I3C_RDR(i3c);

			if (ids && rxi / 8 < count) {
				ids[rxi / 8][rxi % 8] = b;
			}
			rxi++;
			continue;
		}
		if (evr & I3C_EVR_ERRF) {
			const uint32_t ser = I3C_SER(i3c);

			I3C_CEVR(i3c) = I3C_CEVR_CERRF;
			I3C_CFGR(i3c) |= I3C_CFGR_TXFLUSH | I3C_CFGR_RXFLUSH;
			return ser ? -(int)ser : -(int)I3C_SER_PERR;
		}
		if (evr & I3C_EVR_FCF) {
			I3C_CEVR(i3c) = I3C_CEVR_CFCF;
			break;
		}
		/* An address for each ID received. */
		if (txi < count && txi < (rxi + 7) / 8 && (evr & I3C_EVR_TXFNFF)) {
			I3C_TDR(i3c) = addrs[txi++];
		}
	}
	I3C_CFGR(i3c) |= I3C_CFGR_TXFLUSH;
	return (int)(I3C_SR(i3c) & I3C_SR_XDCNT_MASK);
}

/**
 * Take a received IBI, if any.
 * @param i3c I3C base address
 * @param addr the requesting target's dynamic address
 * @param payload its data bytes, first in the low byte
 * @returns the number of payload bytes, or -1 if no IBI was received
 */
int i3c_controller_get_ibi(uint32_t i3c, uint8_t *addr, uint32_t *payload)
{
	if (!(I3C_EVR(i3c) & I3C_EVR_IBIF)) {
		return -1;
	}
	const uint32_t rmr = I3C_RMR(i3c);

	*addr = (rmr >> I3C_RMR_RADD_SHIFT) & I3C_RMR_RADD_MASK;
	*payload = I3C_IBIDR(i3c);
	I3C_CEVR(i3c) = I3C_CEVR_CIBIF;
	return (int)(rmr & I3C_RMR_IBIRDCNT_MASK);
}

/**
 * Set what the target answers to ENTDAA, GETBCR, GETDCR and GETPID (while
 * disabled).
 * @param i3c I3C base address
 * @param bcr I3C_BCR_BCR6, I3C_BCR_BCR2, I3C_BCR_BCR0
 * @param dcr device characteristics code (MIPI)
 * @param epidr the configurable part of the provisioned ID: I3C_EPIDR_xxx
 */
void i3c_target_set_characteristics(uint32_t i3c, uint8_t bcr, uint8_t dcr,
				    uint32_t epidr)
{
	I3C_BCR(i3c) = bcr;
	I3C_DCR(i3c) = dcr;
	I3C_EPIDR(i3c) = epidr;
}

/**
 * Allow the target's requests (while disabled); the controller can change
 * them later with ENEC/DISEC. A target with hot-join enabled takes part in
 * ENTDAA only after its hot-join request (i3c_target_send_hot_join()), so
 * leave I3C_DEVR0_HJEN clear for a target the controller assigns without
 * one.
 * @param i3c I3C base address
 * @param devr0_bits I3C_DEVR0_IBIEN, I3C_DEVR0_CREN, I3C_DEVR0_HJEN
 */
void i3c_target_set_requests(uint32_t i3c, uint32_t devr0_bits)
{
	const uint32_t req = I3C_DEVR0_IBIEN | I3C_DEVR0_CREN | I3C_DEVR0_HJEN;

	I3C_DEVR0(i3c) = (I3C_DEVR0(i3c) & ~req) | (devr0_bits & req);
}

/**
 * Set the target's maximum read and write lengths and IBI payload size
 * (while disabled); the controller can change the lengths with SETMRL/SETMWL.
 * @param i3c I3C base address
 * @param mrl maximum read length
 * @param mwl maximum write length
 * @param ibi_payload IBI payload bytes, 0 to 4 (at least 1 with I3C_BCR_BCR2)
 */
void i3c_target_set_max_lengths(uint32_t i3c, uint16_t mrl, uint16_t mwl,
				uint8_t ibi_payload)
{
	I3C_MAXRLR(i3c) = ((uint32_t)(ibi_payload & I3C_MAXRLR_IBIP_MASK) <<
			   I3C_MAXRLR_IBIP_SHIFT) | mrl;
	I3C_MAXWLR(i3c) = mwl;
}

/**
 * The target's dynamic address.
 * @param i3c I3C base address
 * @param addr the address, if assigned
 * @returns whether the target has a dynamic address
 */
bool i3c_target_get_dynamic_address(uint32_t i3c, uint8_t *addr)
{
	const uint32_t devr0 = I3C_DEVR0(i3c);

	*addr = (devr0 >> I3C_DEVR0_DA_SHIFT) & I3C_DEVR0_DA_MASK;
	return devr0 & I3C_DEVR0_DAVAL;
}

/**
 * Prepare the target for a private read of count bytes: the TX-FIFO then
 * asks (TXFNFF) for the bytes, to be written with i3c_send_data(). After a
 * read ended early by the controller (I3C_SR XDCNT < count), flush the
 * TX-FIFO (I3C_CFGR_TXFLUSH).
 * @param i3c I3C base address
 * @param count bytes
 */
void i3c_target_prepare_read(uint32_t i3c, uint16_t count)
{
	I3C_TGTTDR(i3c) = I3C_TGTTDR_PRELOAD | count;
}

/**
 * Request an in-band interrupt, once the target has a dynamic address and
 * IBIs are enabled (I3C_DEVR0_IBIEN). IBIENDF follows when it's done.
 * @param i3c I3C base address
 * @param payload data bytes, first (the mandatory data byte) in the low byte
 * @param len payload bytes, up to the IBI payload size set, 0 without
 *	I3C_BCR_BCR2
 */
void i3c_target_send_ibi(uint32_t i3c, uint32_t payload, uint8_t len)
{
	I3C_IBIDR(i3c) = payload;
	I3C_CR(i3c) = (I3C_CR_MTYPE_IBI << I3C_CR_MTYPE_SHIFT) | len;
}

/** Request a hot-join (target without a dynamic address, I3C_DEVR0_HJEN). */
void i3c_target_send_hot_join(uint32_t i3c)
{
	I3C_CR(i3c) = I3C_CR_MTYPE_HOT_JOIN << I3C_CR_MTYPE_SHIFT;
}

/** Write a byte to the TX-FIFO (when TXFNFF). */
void i3c_send_data(uint32_t i3c, uint8_t data)
{
	I3C_TDR(i3c) = data;
}

/** Read a byte from the RX-FIFO (when RXFNEF). */
uint8_t i3c_get_data(uint32_t i3c)
{
	return I3C_RDR(i3c);
}

/**@}*/
