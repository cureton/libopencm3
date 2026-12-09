/** @defgroup i2c_defines I2C Defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx I2C</b>
 *
 * @ingroup STM32H5xx_defines
 *
 * @version 1.0.0
 *
 * The H5's I2C1-I2C4 use the common v2 I2C code. i2c_set_speed() needs a
 * kernel clock of at most 64 MHz (128 MHz for 400 kHz), so select HSI,
 * CSI or a PLL output with rcc_set_peripheral_clk_sel() rather than a
 * fast PCLK, and pass rcc_get_i2c_clk_freq() / 1000000 to it.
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

#ifndef LIBOPENCM3_I2C_H
#define LIBOPENCM3_I2C_H

#include <libopencm3/stm32/common/i2c_common_v2.h>

#endif
