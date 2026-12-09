/** @defgroup i3c_defines I3C Defines
 *
 * @ingroup STM32H5xx_defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx I3C</b>
 *
 * The I3C peripheral is a controller or a target on an I3C bus (MIPI I3C
 * SDR), and as controller also talks to legacy I2C targets.
 *
 * As controller, a frame is a list of messages (control words written to
 * I3C_CR), each followed by a repeated start except the last (MEND), which
 * ends with a stop. The blocking functions i3c_private_write(),
 * i3c_private_read(), i3c_i2c_write(), i3c_i2c_read(), i3c_ccc_broadcast(),
 * i3c_ccc_direct_write(), i3c_ccc_direct_read() and i3c_entdaa() each run
 * one frame by polling, and return the number of data bytes transferred,
 * or on a transfer error the negated I3C_SER value (test it against the
 * I3C_SER_xxx bits, e.g. -ret & I3C_SER_ANACK).
 *
 * The SCL pin is push-pull; SDA needs a pull-up for the open-drain phases
 * (addresses, ACKs), an external resistor or the GPIO pull-up with a long
 * enough open-drain low time.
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

#ifndef LIBOPENCM3_I3C_H
#define LIBOPENCM3_I3C_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <libopencm3/cm3/common.h>
#include <libopencm3/stm32/memorymap.h>

/**@{*/

/** @defgroup i3c_reg_base I3C register base addresses
@{*/
#define I3C1				I3C1_BASE
#define I3C2				I3C2_BASE
/**@}*/

/* --- I3C registers ------------------------------------------------------- */

#define I3C_CR(base)			MMIO32((base) + 0x00U)
#define I3C_CFGR(base)			MMIO32((base) + 0x04U)
#define I3C_RDR(base)			MMIO8((base) + 0x10U)
#define I3C_RDWR(base)			MMIO32((base) + 0x14U)
#define I3C_TDR(base)			MMIO8((base) + 0x18U)
#define I3C_TDWR(base)			MMIO32((base) + 0x1CU)
#define I3C_IBIDR(base)			MMIO32((base) + 0x20U)
#define I3C_TGTTDR(base)		MMIO32((base) + 0x24U)
#define I3C_SR(base)			MMIO32((base) + 0x30U)
#define I3C_SER(base)			MMIO32((base) + 0x34U)
#define I3C_RMR(base)			MMIO32((base) + 0x40U)
#define I3C_EVR(base)			MMIO32((base) + 0x50U)
#define I3C_IER(base)			MMIO32((base) + 0x54U)
#define I3C_CEVR(base)			MMIO32((base) + 0x58U)
#define I3C_DEVR0(base)			MMIO32((base) + 0x60U)
/** Characteristics of target x, x = 1 to 4 */
#define I3C_DEVRX(base, x)		MMIO32((base) + 0x60U + 4U * (x))
#define I3C_MAXRLR(base)		MMIO32((base) + 0x90U)
#define I3C_MAXWLR(base)		MMIO32((base) + 0x94U)
#define I3C_TIMINGR0(base)		MMIO32((base) + 0xA0U)
#define I3C_TIMINGR1(base)		MMIO32((base) + 0xA4U)
#define I3C_TIMINGR2(base)		MMIO32((base) + 0xA8U)
#define I3C_BCR(base)			MMIO32((base) + 0xC0U)
#define I3C_DCR(base)			MMIO32((base) + 0xC4U)
#define I3C_GETCAPR(base)		MMIO32((base) + 0xC8U)
#define I3C_CRCAPR(base)		MMIO32((base) + 0xCCU)
#define I3C_GETMXDSR(base)		MMIO32((base) + 0xD0U)
#define I3C_EPIDR(base)			MMIO32((base) + 0xD4U)

/* --- I3C_CR values ------------------------------------------------------- */

/** Last message of the frame: end with a stop, not a repeated start */
#define I3C_CR_MEND			(1U << 31)
#define I3C_CR_MTYPE_SHIFT		27
#define I3C_CR_MTYPE_MASK		0xFU
/** @defgroup i3c_cr_mtype Message type
@{*/
/** Controller: stop SCL until the next control word (SCL recovery) */
#define I3C_CR_MTYPE_SCL_STOP		0x0U
/** Controller: header message (with I3C_CFGR_EXITPTRN, HDR exit) */
#define I3C_CR_MTYPE_HEADER		0x1U
/** Controller: private read/write to a dynamic address */
#define I3C_CR_MTYPE_PRIVATE		0x2U
/** Controller: second part of a direct CCC */
#define I3C_CR_MTYPE_DIRECT		0x3U
/** Controller: legacy I2C read/write to a static address */
#define I3C_CR_MTYPE_LEGACY_I2C		0x4U
/** Controller: broadcast CCC, or first part of a direct CCC */
#define I3C_CR_MTYPE_CCC		0x6U
/** Target: hot-join request */
#define I3C_CR_MTYPE_HOT_JOIN		0x8U
/** Target: controller-role request */
#define I3C_CR_MTYPE_CONTROLLER_ROLE	0x9U
/** Target: in-band interrupt request */
#define I3C_CR_MTYPE_IBI		0xAU
/**@}*/
#define I3C_CR_ADD_SHIFT		17
#define I3C_CR_ADD_MASK			0x7FU
#define I3C_CR_RNW			(1U << 16)
#define I3C_CR_CCC_SHIFT		16
#define I3C_CR_CCC_MASK			0xFFU
#define I3C_CR_DCNT_SHIFT		0
#define I3C_CR_DCNT_MASK		0xFFFFU

/* --- I3C_CFGR values ----------------------------------------------------- */

#define I3C_CFGR_TSFSET			(1U << 30)
#define I3C_CFGR_CFLUSH			(1U << 21)
#define I3C_CFGR_CDMAEN			(1U << 20)
#define I3C_CFGR_TMODE			(1U << 19)
#define I3C_CFGR_SMODE			(1U << 18)
#define I3C_CFGR_SFLUSH			(1U << 17)
#define I3C_CFGR_SDMAEN			(1U << 16)
#define I3C_CFGR_TXTHRES		(1U << 14)
#define I3C_CFGR_TXFLUSH		(1U << 13)
#define I3C_CFGR_TXDMAEN		(1U << 12)
#define I3C_CFGR_RXTHRES		(1U << 10)
#define I3C_CFGR_RXFLUSH		(1U << 9)
#define I3C_CFGR_RXDMAEN		(1U << 8)
#define I3C_CFGR_HJACK			(1U << 7)
#define I3C_CFGR_HKSDAEN		(1U << 5)
#define I3C_CFGR_EXITPTRN		(1U << 4)
#define I3C_CFGR_RSTPTRN		(1U << 3)
#define I3C_CFGR_NOARBH			(1U << 2)
/** Controller role (target role when clear) */
#define I3C_CFGR_CRINIT			(1U << 1)
#define I3C_CFGR_EN			(1U << 0)

/* --- I3C_TGTTDR values --------------------------------------------------- */

#define I3C_TGTTDR_PRELOAD		(1U << 16)
#define I3C_TGTTDR_TGTTDCNT_MASK	0xFFFFU

/* --- I3C_SR values ------------------------------------------------------- */

#define I3C_SR_MID_SHIFT		24
#define I3C_SR_MID_MASK			0xFFU
/** Read message */
#define I3C_SR_DIR			(1U << 18)
/** Private read ended early by the target */
#define I3C_SR_ABT			(1U << 17)
#define I3C_SR_XDCNT_MASK		0xFFFFU

/* --- I3C_SER values ------------------------------------------------------ */

#define I3C_SER_DERR			(1U << 10)
#define I3C_SER_DNACK			(1U << 9)
#define I3C_SER_ANACK			(1U << 8)
#define I3C_SER_COVR			(1U << 7)
#define I3C_SER_DOVR			(1U << 6)
#define I3C_SER_STALL			(1U << 5)
#define I3C_SER_PERR			(1U << 4)
#define I3C_SER_CODERR_MASK		0xFU
/** @defgroup i3c_ser_coderr Protocol error code (with I3C_SER_PERR)
@{*/
#define I3C_SER_CODERR_CE0		0x0U
#define I3C_SER_CODERR_CE1		0x1U
/** No acknowledge of the broadcast address 0x7E */
#define I3C_SER_CODERR_CE2		0x2U
#define I3C_SER_CODERR_CE3		0x3U
#define I3C_SER_CODERR_TE0		0x8U
#define I3C_SER_CODERR_TE1		0x9U
#define I3C_SER_CODERR_TE2		0xAU
#define I3C_SER_CODERR_TE3		0xBU
#define I3C_SER_CODERR_TE4		0xCU
#define I3C_SER_CODERR_TE5		0xDU
#define I3C_SER_CODERR_TE6		0xEU
/**@}*/

/* --- I3C_RMR values ------------------------------------------------------ */

#define I3C_RMR_RADD_SHIFT		17
#define I3C_RMR_RADD_MASK		0x7FU
#define I3C_RMR_RCODE_SHIFT		8
#define I3C_RMR_RCODE_MASK		0xFFU
#define I3C_RMR_IBIRDCNT_MASK		0x7U

/* --- I3C_EVR, I3C_IER and I3C_CEVR values -------------------------------- */

/** @defgroup i3c_evr Events (I3C_EVR); the IE and CxxF bits are at the same
 * positions in I3C_IER and I3C_CEVR, where they exist.
@{*/
#define I3C_EVR_CFEF			(1U << 0)
#define I3C_EVR_TXFEF			(1U << 1)
#define I3C_EVR_CFNFF			(1U << 2)
#define I3C_EVR_SFNEF			(1U << 3)
#define I3C_EVR_TXFNFF			(1U << 4)
#define I3C_EVR_RXFNEF			(1U << 5)
#define I3C_EVR_TXLASTF			(1U << 6)
#define I3C_EVR_RXLASTF			(1U << 7)
#define I3C_EVR_FCF			(1U << 9)
#define I3C_EVR_RXTGTENDF		(1U << 10)
#define I3C_EVR_ERRF			(1U << 11)
#define I3C_EVR_IBIF			(1U << 15)
#define I3C_EVR_IBIENDF			(1U << 16)
#define I3C_EVR_CRF			(1U << 17)
#define I3C_EVR_CRUPDF			(1U << 18)
#define I3C_EVR_HJF			(1U << 19)
#define I3C_EVR_WKPF			(1U << 21)
#define I3C_EVR_GETF			(1U << 22)
#define I3C_EVR_STAF			(1U << 23)
#define I3C_EVR_DAUPDF			(1U << 24)
#define I3C_EVR_MWLUPDF			(1U << 25)
#define I3C_EVR_MRLUPDF			(1U << 26)
#define I3C_EVR_RSTF			(1U << 27)
#define I3C_EVR_ASUPDF			(1U << 28)
#define I3C_EVR_INTUPDF			(1U << 29)
#define I3C_EVR_DEFF			(1U << 30)
#define I3C_EVR_GRPF			(1U << 31)
/**@}*/

#define I3C_IER_CFNFIE			(1U << 2)
#define I3C_IER_SFNEIE			(1U << 3)
#define I3C_IER_TXFNFIE			(1U << 4)
#define I3C_IER_RXFNEIE			(1U << 5)
#define I3C_IER_FCIE			(1U << 9)
#define I3C_IER_RXTGTENDIE		(1U << 10)
#define I3C_IER_ERRIE			(1U << 11)
#define I3C_IER_IBIIE			(1U << 15)
#define I3C_IER_IBIENDIE		(1U << 16)
#define I3C_IER_CRIE			(1U << 17)
#define I3C_IER_CRUPDIE			(1U << 18)
#define I3C_IER_HJIE			(1U << 19)
#define I3C_IER_WKPIE			(1U << 21)
#define I3C_IER_GETIE			(1U << 22)
#define I3C_IER_STAIE			(1U << 23)
#define I3C_IER_DAUPDIE			(1U << 24)
#define I3C_IER_MWLUPDIE		(1U << 25)
#define I3C_IER_MRLUPDIE		(1U << 26)
#define I3C_IER_RSTIE			(1U << 27)
#define I3C_IER_ASUPDIE			(1U << 28)
#define I3C_IER_INTUPDIE		(1U << 29)
#define I3C_IER_DEFIE			(1U << 30)
#define I3C_IER_GRPIE			(1U << 31)

#define I3C_CEVR_CFCF			(1U << 9)
#define I3C_CEVR_CRXTGTENDF		(1U << 10)
#define I3C_CEVR_CERRF			(1U << 11)
#define I3C_CEVR_CIBIF			(1U << 15)
#define I3C_CEVR_CIBIENDF		(1U << 16)
#define I3C_CEVR_CCRF			(1U << 17)
#define I3C_CEVR_CCRUPDF		(1U << 18)
#define I3C_CEVR_CHJF			(1U << 19)
#define I3C_CEVR_CWKPF			(1U << 21)
#define I3C_CEVR_CGETF			(1U << 22)
#define I3C_CEVR_CSTAF			(1U << 23)
#define I3C_CEVR_CDAUPDF		(1U << 24)
#define I3C_CEVR_CMWLUPDF		(1U << 25)
#define I3C_CEVR_CMRLUPDF		(1U << 26)
#define I3C_CEVR_CRSTF			(1U << 27)
#define I3C_CEVR_CASUPDF		(1U << 28)
#define I3C_CEVR_CINTUPDF		(1U << 29)
#define I3C_CEVR_CDEFF			(1U << 30)
#define I3C_CEVR_CGRPF			(1U << 31)
/** All the clearable events */
#define I3C_CEVR_ALL			0xFFEF8600U

/* --- I3C_DEVR0 values ---------------------------------------------------- */

#define I3C_DEVR0_RSTVAL		(1U << 24)
#define I3C_DEVR0_RSTACT_SHIFT		22
#define I3C_DEVR0_RSTACT_MASK		0x3U
#define I3C_DEVR0_AS_SHIFT		20
#define I3C_DEVR0_AS_MASK		0x3U
#define I3C_DEVR0_HJEN			(1U << 19)
#define I3C_DEVR0_CREN			(1U << 17)
#define I3C_DEVR0_IBIEN			(1U << 16)
#define I3C_DEVR0_DA_SHIFT		1
#define I3C_DEVR0_DA_MASK		0x7FU
#define I3C_DEVR0_DAVAL			(1U << 0)

/* --- I3C_DEVRx values ---------------------------------------------------- */

#define I3C_DEVRX_DIS			(1U << 31)
#define I3C_DEVRX_SUSP			(1U << 19)
#define I3C_DEVRX_IBIDEN		(1U << 18)
#define I3C_DEVRX_CRACK			(1U << 17)
#define I3C_DEVRX_IBIACK		(1U << 16)
#define I3C_DEVRX_DA_SHIFT		1
#define I3C_DEVRX_DA_MASK		0x7FU

/* --- I3C_MAXRLR and I3C_MAXWLR values ------------------------------------ */

#define I3C_MAXRLR_IBIP_SHIFT		16
#define I3C_MAXRLR_IBIP_MASK		0x7U
#define I3C_MAXRLR_MRL_MASK		0xFFFFU
#define I3C_MAXWLR_MWL_MASK		0xFFFFU

/* --- I3C_TIMINGRx values ------------------------------------------------- */

#define I3C_TIMINGR0_SCLH_I2C_SHIFT	24
#define I3C_TIMINGR0_SCLL_OD_SHIFT	16
#define I3C_TIMINGR0_SCLH_I3C_SHIFT	8
#define I3C_TIMINGR0_SCLL_PP_SHIFT	0
#define I3C_TIMINGR0_SCLX_MASK		0xFFU

#define I3C_TIMINGR1_SDA_HD		(1U << 28)
#define I3C_TIMINGR1_FREE_SHIFT		16
#define I3C_TIMINGR1_FREE_MASK		0x7FU
#define I3C_TIMINGR1_ASNCR_SHIFT	8
#define I3C_TIMINGR1_ASNCR_MASK		0x3U
#define I3C_TIMINGR1_AVAL_SHIFT		0
#define I3C_TIMINGR1_AVAL_MASK		0xFFU

#define I3C_TIMINGR2_STALL_SHIFT	8
#define I3C_TIMINGR2_STALL_MASK		0xFFU
#define I3C_TIMINGR2_STALLA		(1U << 3)
#define I3C_TIMINGR2_STALLC		(1U << 2)
#define I3C_TIMINGR2_STALLD		(1U << 1)
#define I3C_TIMINGR2_STALLT		(1U << 0)

/* --- I3C_BCR, I3C_GETCAPR, I3C_CRCAPR, I3C_GETMXDSR, I3C_EPIDR ----------- */

/** Controller capable */
#define I3C_BCR_BCR6			(1U << 6)
/** IBI payload: a mandatory data byte follows an IBI */
#define I3C_BCR_BCR2			(1U << 2)
/** Max data speed limitation (answer GETMXDS) */
#define I3C_BCR_BCR0			(1U << 0)

#define I3C_GETCAPR_CAPPEND		(1U << 14)
#define I3C_CRCAPR_CAPGRP		(1U << 9)
#define I3C_CRCAPR_CAPDHOFF		(1U << 3)

#define I3C_GETMXDSR_TSCO		(1U << 24)
#define I3C_GETMXDSR_RDTURN_SHIFT	16
#define I3C_GETMXDSR_RDTURN_MASK	0xFFU
#define I3C_GETMXDSR_FMT_SHIFT		8
#define I3C_GETMXDSR_FMT_MASK		0x3U
#define I3C_GETMXDSR_HOFFAS_SHIFT	0
#define I3C_GETMXDSR_HOFFAS_MASK	0x3U

#define I3C_EPIDR_MIPIMID_SHIFT		17
#define I3C_EPIDR_MIPIMID_MASK		0x7FFFU
/** Provisioned ID type: random value (set) or vendor-fixed (clear) */
#define I3C_EPIDR_IDTSEL		(1U << 16)
#define I3C_EPIDR_MIPIID_SHIFT		12
#define I3C_EPIDR_MIPIID_MASK		0xFU

/* --- Common command codes (CCC) ------------------------------------------ */

/** @defgroup i3c_ccc Common command codes: broadcast below 0x80, direct above
@{*/
#define I3C_CCC_ENEC_BC			0x00U
#define I3C_CCC_DISEC_BC		0x01U
#define I3C_CCC_RSTDAA_BC		0x06U
#define I3C_CCC_ENTDAA			0x07U
#define I3C_CCC_DEFTGTS			0x08U
#define I3C_CCC_SETMWL_BC		0x09U
#define I3C_CCC_SETMRL_BC		0x0AU
#define I3C_CCC_RSTACT_BC		0x2AU
#define I3C_CCC_DEFGRPA			0x2BU
#define I3C_CCC_ENEC			0x80U
#define I3C_CCC_DISEC			0x81U
#define I3C_CCC_SETDASA			0x87U
#define I3C_CCC_SETNEWDA		0x88U
#define I3C_CCC_SETMWL			0x89U
#define I3C_CCC_SETMRL			0x8AU
#define I3C_CCC_GETMWL			0x8BU
#define I3C_CCC_GETMRL			0x8CU
#define I3C_CCC_GETPID			0x8DU
#define I3C_CCC_GETBCR			0x8EU
#define I3C_CCC_GETDCR			0x8FU
#define I3C_CCC_GETSTATUS		0x90U
#define I3C_CCC_GETACCCR		0x91U
#define I3C_CCC_GETMXDS			0x94U
#define I3C_CCC_GETCAPS			0x95U
#define I3C_CCC_RSTACT			0x9AU
/**@}*/

/** ENEC/DISEC defining byte: target interrupt requests (IBI) */
#define I3C_CCC_EVENT_INT		(1U << 0)
/** ENEC/DISEC defining byte: controller-role requests */
#define I3C_CCC_EVENT_CR		(1U << 1)
/** ENEC/DISEC defining byte: hot-join */
#define I3C_CCC_EVENT_HJ		(1U << 3)

/**@}*/

BEGIN_DECLS

void i3c_enable(uint32_t i3c);
void i3c_disable(uint32_t i3c);
void i3c_set_controller(uint32_t i3c);
void i3c_set_target(uint32_t i3c);
bool i3c_controller_set_timing(uint32_t i3c, uint32_t ker_hz, uint32_t pp_hz,
			       uint32_t od_hz, uint32_t i2c_hz);
bool i3c_target_set_timing(uint32_t i3c, uint32_t ker_hz);

uint32_t i3c_get_events(uint32_t i3c);
void i3c_clear_events(uint32_t i3c, uint32_t events);
void i3c_enable_interrupts(uint32_t i3c, uint32_t interrupts);
void i3c_disable_interrupts(uint32_t i3c, uint32_t interrupts);

void i3c_set_own_dynamic_address(uint32_t i3c, uint8_t addr);
void i3c_controller_set_target(uint32_t i3c, unsigned x, uint8_t addr,
			       uint32_t flags);
int i3c_private_write(uint32_t i3c, uint8_t addr, const uint8_t *data,
		      size_t len);
int i3c_private_read(uint32_t i3c, uint8_t addr, uint8_t *data, size_t len);
int i3c_i2c_write(uint32_t i3c, uint8_t addr, const uint8_t *data, size_t len);
int i3c_i2c_read(uint32_t i3c, uint8_t addr, uint8_t *data, size_t len);
int i3c_ccc_broadcast(uint32_t i3c, uint8_t ccc, const uint8_t *data,
		      size_t len);
int i3c_ccc_direct_write(uint32_t i3c, uint8_t ccc, uint8_t addr,
			 const uint8_t *data, size_t len);
int i3c_ccc_direct_read(uint32_t i3c, uint8_t ccc, uint8_t addr,
			uint8_t *data, size_t len);
int i3c_entdaa(uint32_t i3c, const uint8_t *addrs, unsigned count,
	       uint8_t (*ids)[8]);
int i3c_controller_get_ibi(uint32_t i3c, uint8_t *addr, uint32_t *payload);

void i3c_target_set_characteristics(uint32_t i3c, uint8_t bcr, uint8_t dcr,
				    uint32_t epidr);
void i3c_target_set_requests(uint32_t i3c, uint32_t devr0_bits);
void i3c_target_set_max_lengths(uint32_t i3c, uint16_t mrl, uint16_t mwl,
				uint8_t ibi_payload);
bool i3c_target_get_dynamic_address(uint32_t i3c, uint8_t *addr);
void i3c_target_prepare_read(uint32_t i3c, uint16_t count);
void i3c_target_send_ibi(uint32_t i3c, uint32_t payload, uint8_t len);
void i3c_target_send_hot_join(uint32_t i3c);
void i3c_send_data(uint32_t i3c, uint8_t data);
uint8_t i3c_get_data(uint32_t i3c);

END_DECLS

#endif
