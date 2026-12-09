/** @addtogroup dma_defines
 *
 * @brief <b>Defined Constants and Types for the STM32 GPDMA controller
 * (STM32U5, STM32H5)</b>
 *
 * LGPL License Terms @ref lgpl_license
 */

/*
 * This file is part of the libopencm3 project.
 *
 * Copyright (C) 2025 Rachel Mant <git@dragonmux.network>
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

/* THIS FILE SHOULD NOT BE INCLUDED DIRECTLY, BUT ONLY VIA DMA.H
The order of header inclusion is important. dma.h includes the device
specific memorymap.h header before including this header file.*/

/** @cond */
#ifdef LIBOPENCM3_DMA_H
/** @endcond */
#pragma once

#include <stdbool.h>

/**@{*/
/* --- Convenience macros -------------------------------------------------- */

/* DMA channel numbers (for API parameters) */
/** @defgroup gpdma_ch_number DMA Channel Number
@ingroup dma_defines

@{*/
#define DMA_CHANNEL0  0U
#define DMA_CHANNEL1  1U
#define DMA_CHANNEL2  2U
#define DMA_CHANNEL3  3U
#define DMA_CHANNEL4  4U
#define DMA_CHANNEL5  5U
#define DMA_CHANNEL6  6U
#define DMA_CHANNEL7  7U
/**@}*/

#define DMA_CHANNEL(periph, n) ((periph) + 0x50U + (0x80U * (uintptr_t)(n)))

/* --- DMA controller registers -------------------------------------------- */

/* --- DMA channel registers ----------------------------------------------- */

/* DMA Channel x Linked-list Base Address Register (DMA_CxLBAR) */
#define DMA_CLBAR(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x00U)

/* DMA Channel x Flag Clear Register (DMA_CxFCR) */
#define DMA_CFCR(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x0cU)

/* DMA Channel x Status Register (DMA_CxSR) */
#define DMA_CSR(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x10U)

/* DMA Channel x Control Register (DMA_CxCR) */
#define DMA_CCR(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x14U)

/* DMA Channel x Transfer Register 1 (DMA_CxTR1) */
#define DMA_CTR1(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x40U)

/* DMA Channel x Transfer Register 2 (DMA_CxTR2) */
#define DMA_CTR2(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x44U)

/* DMA Channel x Block Register 1 (DMA_CxBR1) */
#define DMA_CBR1(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x48U)

/* DMA Channel x Source Address Register (DMA_CxSAR) */
#define DMA_CSAR(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x4cU)

/* DMA Channel x Destination Address Register (DMA_CxDAR) */
#define DMA_CDAR(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x50U)

/* DMA Channel x Transfer Register 3 (DMA_CxTR3) */
#define DMA_CTR3(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x54U)

/* DMA Channel x Linked-List address Register (DMA_CxLLR) */
#define DMA_CLLR(periph, n) MMIO32(DMA_CHANNEL((periph), (n)) + 0x7cU)

/* --- DMA_CxSR values ----------------------------------------------------- */

/** Idle Flag */
#define DMA_CxSR_IDLEF (1U << 0U)
/** Transfer Complete Interrupt Flag */
#define DMA_CxSR_TCIF (1U << 8U)
/** Half Transfer Interrupt Flag */
#define DMA_CxSR_HTIF (1U << 9U)
/** Data Transfer Error Interrupt Flag */
#define DMA_CxSR_DTEIF (1U << 10U)
/** Update Link Transfer Error Interrupt Flag */
#define DMA_CxSR_ULEIF (1U << 11U)
/** User Setting Error Interrupt Flag */
#define DMA_CxSR_USEIF (1U << 12U)
/** Completed Suspension Interrupt Flag */
#define DMA_CxSR_SUSPIF (1U << 13U)
/** Trigger Overrun Interrupt Flag */
#define DMA_CxSR_TOIF (1U << 14U)

/* --- DMA Interrupt Flag offset values ------------------------------------- */

/* For API parameters. These are based on every interrupt flag and flag clear
being at the same relative location */
/** @defgroup dma_if_offset DMA Interrupt Flag Offsets within stream flag group.
@ingroup dma_defines

@{*/
/** Transfer Complete Interrupt Flag */
#define DMA_TCIF DMA_CxSR_TCIF
/** Half Transfer Interrupt Flag */
#define DMA_HTIF DMA_CxSR_HTIF
/** Data Transfer Error Interrupt Flag */
#define DMA_DTEIF DMA_CxSR_DTEIF
/** Update Link Transfer Error Interrupt Flag */
#define DMA_ULEIF DMA_CxSR_ULEIF
/** User Setting Error Interrupt Flag */
#define DMA_USEIF DMA_CxSR_USEIF
/** Completed Suspension Interrupt Flag */
#define DMA_SUSPIF DMA_CxSR_SUSPIF
/** Trigger Overrun Interrupt Flag */
#define DMA_TOIF DMA_CxSR_TOIF
/**@}*/

#define DMA_ISR_FLAGS (DMA_TCIF | DMA_HTIF | DMA_DTEIF | DMA_ULEIF | DMA_USEIF | DMA_SUSPIF | DMA_TOIF)

/* --- DMA_CxCR values ----------------------------------------------------- */

/* EN: Channel enable */
#define DMA_CxCR_EN (1U << 0U)
/* RESET: Reset channel */
#define DMA_CxCR_RESET (1U << 1U)
/* SUSP: Suspend channel */
#define DMA_CxCR_SUSP (1U << 2U)

/* PRIO[23:22]: Channel priority level */
/** @defgroup dma_ch_pri DMA Channel Priority Levels
@ingroup dma_defines

@{*/
#define DMA_CxCR_PRIO_LOW       (0U << 22U)
#define DMA_CxCR_PRIO_MEDIUM    (1U << 22U)
#define DMA_CxCR_PRIO_HIGH      (2U << 22U)
#define DMA_CxCR_PRIO_VERY_HIGH (3U << 22U)
/**@}*/
#define DMA_CxCR_PRIO_SHIFT 22U
#define DMA_CxCR_PRIO_MASK  (3U << 22U)

/* --- DMA_CxTR1 values ---------------------------------------------------- */

/* DW_LOG2[1:0]: Data width (log 2) of transfer unit, in bytes */
/** @defgroup dma_ch_dw_log2 DMA Channel Data Width
@ingroup dma_defines

@{*/
#define DMA_CxTR1_DW_BYTE      0U
#define DMA_CxTR1_DW_HALF_WORD 1U
#define DMA_CxTR1_DW_WORD      2U
#define DMA_CxTR1_DW_ERROR     3U
/**@}*/

#define DMA_CxTR1_SDW_SHIFT 0U
#define DMA_CxTR1_SDW_MASK  (0x3U << 0U)
#define DMA_CxTR1_DDW_SHIFT 16U
#define DMA_CxTR1_DDW_MASK  (0x3U << 16U)

/* SINC: Source incrementing burst */
#define DMA_CxTR1_SINC (1U << 3U)
/* SBL_1[5:0]: Source burst length minus 1 */
#define DMA_CxTR1_SBL_1_MASK  (0x3fU << 4U)
#define DMA_CxTR1_SBL_1_SHIFT 4U
/* SBX: Source byte exchange */
#define DMA_CxTR1_SBX (1U << 13U)
/* SAP: Source allocated port (0 = port 0, 1 = port 1, both AHB) */
#define DMA_CxTR1_SAP (1U << 14U)
/* SSEC: Source secure (0 = NS, 1 = S) */
#define DMA_CxTR1_SSEC (1U << 15U)
/* DINC: Destination incrementing burst */
#define DMA_CxTR1_DINC (1U << 19U)
/* DBL_1[5:0]: Destination burst length minus 1 */
#define DMA_CxTR1_DBL_1_MASK  (0x3fU << 20U)
#define DMA_CxTR1_DBL_1_SHIFT 20U
/* DBX: Destination byte exchange */
#define DMA_CxTR1_DBX (1U << 26U)
/* DHX: Destination half-word exchange */
#define DMA_CxTR1_DHX (1U << 27U)
/* DAP: Destination allocated port (0 = port 0, 1 = port 1, both AHB) */
#define DMA_CxTR1_DAP (1U << 30U)
/* DSEC: Destination secure (0 = NS, 1 = S) */
#define DMA_CxTR1_DSEC (1U << 31U)

#define DMA_CxTR1_DEST_SWAP_NONE          0U
#define DMA_CxTR1_DEST_SWAP_HALF_WORDS    DMA_CxTR1_DHX
#define DMA_CxTR1_DEST_SWAP_BYTE_HALFS    DMA_CxTR1_DBX
#define DMA_CxTR1_DEST_SWAP_ALL_BYTE_WORD (DMA_CxTR1_DHX | DMA_CxTR1_DBX)
#define DMA_CxTR1_DEST_SWAP_MASK          (DMA_CxTR1_DHX | DMA_CxTR1_DBX)

/* --- DMA_CxTR2 values ---------------------------------------------------- */

/* SWREQ: Software request */
#define DMA_CxTR2_SWREQ (1U << 9U)
/* DREQ: Destination hardware request */
#define DMA_CxTR2_DREQ (1U << 10U)
/* BREQ: Block hardware request */
#define DMA_CxTR2_BREQ (1U << 11U)

#define DMA_CxTR2_REQSEL_SHIFT  0U
/* REQSEL is 7 bits on the STM32U5 and 8 on the STM32H5 */
#define DMA_CxTR2_REQSEL_MASK   (0xffU << DMA_CxTR2_REQSEL_SHIFT)
#define DMA_CxTR2_TRIGSEL_SHIFT 16U
#define DMA_CxTR2_TRIGSEL_MASK  (0x3fU << DMA_CxTR2_TRIGSEL_SHIFT)
#define DMA_CxTR2_TCEM_SHIFT    30U
#define DMA_CxTR2_TCEM_MASK     (0x3U << DMA_CxTR2_TCEM_SHIFT)
#define DMA_CxTR2_TRIGM_SHIFT   14U
#define DMA_CxTR2_TRIGM_MASK    (0x3U << DMA_CxTR2_TRIGM_SHIFT)
#define DMA_CxTR2_TRIGPOL_SHIFT 24U
#define DMA_CxTR2_TRIGPOL_MASK  (0x3U << DMA_CxTR2_TRIGPOL_SHIFT)

/** @defgroup dma_trigm DMA Channel Trigger Mode
@ingroup dma_defines
What each trigger hit releases (dma_set_trigger_mode())
@{*/
/** A whole block */
#define DMA_CxTR2_TRIGM_BLOCK          0U
/** A whole 2D or repeated block */
#define DMA_CxTR2_TRIGM_REPEATED_BLOCK 1U
/** A linked-list item load */
#define DMA_CxTR2_TRIGM_LLI            2U
/** A single or burst transfer */
#define DMA_CxTR2_TRIGM_SINGLE_BURST   3U
/**@}*/

/** @defgroup dma_trigpol DMA Channel Trigger Polarity
@ingroup dma_defines
@{*/
/** Trigger ignored: the channel isn't trigger-gated */
#define DMA_CxTR2_TRIGPOL_NONE    0U
#define DMA_CxTR2_TRIGPOL_RISING  1U
#define DMA_CxTR2_TRIGPOL_FALLING 2U
/**@}*/

typedef enum dma_transfer_complete_mode {
	DMA_TRANSFER_COMPLETE_MODE_BLOCK = 0U,
	DMA_TRANSFER_COMPLETE_MODE_2D_BLOCK = 1U,
	DMA_TRANSFER_COMPLETE_MODE_LLI = 2U,
	DMA_TRANSFER_COMPLETE_MODE_CHANNEL = 3U,
} dma_transfer_complete_mode_e;

/* --- DMA_CxTR3 values ---------------------------------------------------- */

/* DAO[28:16]: Destination address offset (stride) */
/** @defgroup dma_ch_dao DMA Channel Destination Address Offset
@ingroup dma_defines

@{*/
#define DMA_CxTR3_DAO_MASK  0x1fff0000U
#define DMA_CxTR3_DAO_SHIFT 16U
/**@}*/

/* SAO[12:0]: Source address offset (stride) */
/** @defgroup dma_ch_sao DMA Channel Source Address Offset
@ingroup dma_defines

@{*/
#define DMA_CxTR3_SAO_MASK  0x00001fffU
#define DMA_CxTR3_SAO_SHIFT 0U
/**@}*/

/* --- DMA_CxLLR values ---------------------------------------------------- */

/** ULL: Update LLR from memory */
#define DMA_CxLLR_ULL (1U << 16U)
/** UDA: Update DAR from memory */
#define DMA_CxLLR_UDA (1U << 27U)
/** USA: Update SAR from memory */
#define DMA_CxLLR_USA (1U << 28U)
/** UB1: Update BR1 from memory */
#define DMA_CxLLR_UB1 (1U << 29U)
/** UT2: Update TR2 from memory */
#define DMA_CxLLR_UT2 (1U << 30U)
/** UT1: Update TR1 from memory */
#define DMA_CxLLR_UT1 (1U << 31U)

BEGIN_DECLS

void dma_channel_reset(uintptr_t dma, uint8_t channel);
void dma_clear_interrupt_flags(uintptr_t dma, uint8_t channel, uint32_t interrupts);
bool dma_get_interrupt_flag(uintptr_t dma, uint8_t channel, uint32_t interrupt);
void dma_enable_interrupts(uintptr_t dma, uint8_t channel, uint32_t interrupts);
void dma_disable_interrupts(uintptr_t dma, uint8_t channel, uint32_t interrupts);
void dma_set_priority(uintptr_t dma, uint8_t channel, uint32_t prio);
void dma_set_source_width(uintptr_t dma, uint8_t channel, uint8_t width);
void dma_set_destination_width(uintptr_t dma, uint8_t channel, uint8_t width);
void dma_enable_source_increment_mode(uintptr_t dma, uint8_t channel);
void dma_disable_source_increment_mode(uintptr_t dma, uint8_t channel);
void dma_enable_destination_increment_mode(uintptr_t dma, uint8_t channel);
void dma_disable_destination_increment_mode(uintptr_t dma, uint8_t channel);
void dma_setup_linked_list(uintptr_t dma, uint8_t channel, const uintptr_t *linked_list, uint32_t flags);

void dma_request_select(uintptr_t dma, uint8_t channel, uint8_t request);
void dma_trigger_select(uintptr_t dma, uint8_t channel, uint8_t trigger);
void dma_set_transfer_complete_mode(uintptr_t dma, uint8_t channel, dma_transfer_complete_mode_e mode);
void dma_set_trigger_mode(uintptr_t dma, uint8_t channel, uint8_t mode);
void dma_set_trigger_polarity(uintptr_t dma, uint8_t channel, uint8_t polarity);
bool dma_set_source_burst(uintptr_t dma, uint8_t channel, uint8_t burst);
bool dma_set_destination_burst(uintptr_t dma, uint8_t channel, uint8_t burst);
void dma_set_source_stride(uintptr_t dma, uint8_t channel, uint16_t stride);
void dma_set_destination_stride(uintptr_t dma, uint8_t channel, uint16_t stride);
void dma_set_source_secure(uintptr_t dma, uint8_t channel, bool secure);
void dma_set_destination_secure(uintptr_t dma, uint8_t channel, bool secure);
void dma_set_source_byte_swap(uintptr_t dma, uint8_t channel, bool swap);
void dma_set_destination_swapping(uintptr_t dma, uint8_t channel, uint32_t swap_mode);
bool dma_set_source_port(uintptr_t dma, uint8_t channel, uint8_t port);
bool dma_set_destination_port(uintptr_t dma, uint8_t channel, uint8_t port);
// XXX: Deal with CxTR1 PAM bits

void dma_set_block_flow_control(uintptr_t dma, uint8_t channel);
void dma_set_burst_flow_control(uintptr_t dma, uint8_t channel);
void dma_set_source_flow_control(uintptr_t dma, uint8_t channel);
void dma_set_destination_flow_control(uintptr_t dma, uint8_t channel);
void dma_set_software_request(uintptr_t dma, uint8_t channel);
void dma_set_hardware_request(uintptr_t dma, uint8_t channel);

void dma_enable_channel(uintptr_t dma, uint8_t channel);
void dma_disable_channel(uintptr_t dma, uint8_t channel);
void dma_set_source_address(uintptr_t dma, uint8_t channel, uintptr_t address);
void dma_set_destination_address(uintptr_t dma, uint8_t channel, uintptr_t address);
uint16_t dma_get_number_of_data(uintptr_t dma, uint8_t channel);
void dma_set_number_of_data(uintptr_t dma, uint8_t channel, uint16_t number);

END_DECLS
/**@}*/

/** @cond */
#else
#warning "dma_common_gpdma.h should not be included explicitly, only via dma.h"
#endif
/** @endcond */
