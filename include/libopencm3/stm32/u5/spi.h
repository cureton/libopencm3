/** @defgroup spi_defines SPI Defines
 *
 * @ingroup STM32U5xx_defines
 *
 * @brief <b>Defined Constants and Types for the STM32U5xx SPI</b>
 *
 * @version 1.0.0
 *
 * @date 17 November 2025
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
/**@}*/

/* Autonomous control register (SPIx_AUTOCR) */
#define SPI_AUTOCR(spi_base) MMIO32((spi_base) + 0x1cU)
#define SPI1_AUTOCR          SPI_AUTOCR(SPI1_BASE)
#define SPI2_AUTOCR          SPI_AUTOCR(SPI2_BASE)
#define SPI3_AUTOCR          SPI_AUTOCR(SPI3_BASE)

/**@}*/

#endif
