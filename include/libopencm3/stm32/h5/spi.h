/** @defgroup spi_defines SPI Defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx SPI</b>
 *
 * @ingroup STM32H5xx_defines
 *
 * @version 1.0.0
 *
 * The H5's SPI1-SPI6 use the common v3 SPI code, shared with the STM32U5.
 * At reset SPI1-SPI3 are clocked from PLL1 Q, which the usual
 * rcc_clock_setup_pll() configurations leave off: enable it, or pick another
 * kernel clock with rcc_set_peripheral_clk_sel(). The SCK rate is
 * rcc_get_spi_clk_freq() divided by the @ref spi_mbr prescaler.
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

#ifndef LIBOPENCM3_SPI_H
#define LIBOPENCM3_SPI_H

#include <libopencm3/stm32/common/spi_common_v3.h>

/**@{*/

/****************************************************************************/
/** @defgroup spi_reg_base SPI Register base address
@ingroup spi_defines

@{*/
#define SPI1 SPI1_BASE
#define SPI2 SPI2_BASE
#define SPI3 SPI3_BASE
#define SPI4 SPI4_BASE
#define SPI5 SPI5_BASE
#define SPI6 SPI6_BASE
/**@}*/

/* I2S configuration register (SPIx_I2SCFGR), SPI1-SPI3 only */
#define SPI_I2SCFGR(spi_base) MMIO32((spi_base) + 0x50U)

/**@}*/

#endif
