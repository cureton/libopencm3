/** @defgroup dma_defines DMA Defines
 *
 * @ingroup STM32H5xx_defines
 *
 * @brief <b>Defined Constants and Types for the STM32H5xx GPDMA controllers</b>
 *
 * The H5 has two GPDMA controllers with 8 channels each. Channels 0-5 do
 * linear transfers; channels 6 and 7 also do 2D transfers and have larger
 * FIFOs.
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

#ifndef LIBOPENCM3_DMA_H
#define LIBOPENCM3_DMA_H

#include <libopencm3/stm32/common/dma_common_gpdma.h>

/**@{*/

/* DMA controller base addresses (for convenience) */
#define GPDMA1 GPDMA1_BASE
#define GPDMA2 GPDMA2_BASE

/* --- DMA_CxTR2 request and trigger selections ----------------------------- */

/** @defgroup gpdma_reqsel GPDMA Request Selection (dma_request_select())
@ingroup dma_defines

The same for GPDMA1 and GPDMA2. Entries marked * are only on some parts.
@{*/
#define GPDMA_CxTR2_REQSEL_ADC1          0U
#define GPDMA_CxTR2_REQSEL_ADC2          1U	/* * */
#define GPDMA_CxTR2_REQSEL_DAC1_CH1      2U
#define GPDMA_CxTR2_REQSEL_DAC1_CH2      3U
#define GPDMA_CxTR2_REQSEL_TIM6_UP       4U
#define GPDMA_CxTR2_REQSEL_TIM7_UP       5U
#define GPDMA_CxTR2_REQSEL_SPI1_RX       6U
#define GPDMA_CxTR2_REQSEL_SPI1_TX       7U
#define GPDMA_CxTR2_REQSEL_SPI2_RX       8U
#define GPDMA_CxTR2_REQSEL_SPI2_TX       9U
#define GPDMA_CxTR2_REQSEL_SPI3_RX       10U
#define GPDMA_CxTR2_REQSEL_SPI3_TX       11U
#define GPDMA_CxTR2_REQSEL_I2C1_RX       12U
#define GPDMA_CxTR2_REQSEL_I2C1_TX       13U
#define GPDMA_CxTR2_REQSEL_I2C2_RX       15U
#define GPDMA_CxTR2_REQSEL_I2C2_TX       16U
#define GPDMA_CxTR2_REQSEL_I2C3_RX       18U	/* * */
#define GPDMA_CxTR2_REQSEL_I2C3_TX       19U	/* * */
#define GPDMA_CxTR2_REQSEL_USART1_RX     21U
#define GPDMA_CxTR2_REQSEL_USART1_TX     22U
#define GPDMA_CxTR2_REQSEL_USART2_RX     23U
#define GPDMA_CxTR2_REQSEL_USART2_TX     24U
#define GPDMA_CxTR2_REQSEL_USART3_RX     25U
#define GPDMA_CxTR2_REQSEL_USART3_TX     26U
#define GPDMA_CxTR2_REQSEL_UART4_RX      27U	/* * */
#define GPDMA_CxTR2_REQSEL_UART4_TX      28U	/* * */
#define GPDMA_CxTR2_REQSEL_UART5_RX      29U	/* * */
#define GPDMA_CxTR2_REQSEL_UART5_TX      30U	/* * */
#define GPDMA_CxTR2_REQSEL_USART6_RX     31U	/* * */
#define GPDMA_CxTR2_REQSEL_USART6_TX     32U	/* * */
#define GPDMA_CxTR2_REQSEL_UART7_RX      33U	/* * */
#define GPDMA_CxTR2_REQSEL_UART7_TX      34U	/* * */
#define GPDMA_CxTR2_REQSEL_UART8_RX      35U	/* * */
#define GPDMA_CxTR2_REQSEL_UART8_TX      36U	/* * */
#define GPDMA_CxTR2_REQSEL_UART9_RX      37U	/* * */
#define GPDMA_CxTR2_REQSEL_UART9_TX      38U	/* * */
#define GPDMA_CxTR2_REQSEL_USART10_RX    39U	/* * */
#define GPDMA_CxTR2_REQSEL_USART10_TX    40U	/* * */
#define GPDMA_CxTR2_REQSEL_USART11_RX    41U	/* * */
#define GPDMA_CxTR2_REQSEL_USART11_TX    42U	/* * */
#define GPDMA_CxTR2_REQSEL_UART12_RX     43U	/* * */
#define GPDMA_CxTR2_REQSEL_UART12_TX     44U	/* * */
#define GPDMA_CxTR2_REQSEL_LPUART1_RX    45U
#define GPDMA_CxTR2_REQSEL_LPUART1_TX    46U
#define GPDMA_CxTR2_REQSEL_SPI4_RX       47U	/* * */
#define GPDMA_CxTR2_REQSEL_SPI4_TX       48U	/* * */
#define GPDMA_CxTR2_REQSEL_SPI5_RX       49U	/* * */
#define GPDMA_CxTR2_REQSEL_SPI5_TX       50U	/* * */
#define GPDMA_CxTR2_REQSEL_SPI6_RX       51U	/* * */
#define GPDMA_CxTR2_REQSEL_SPI6_TX       52U	/* * */
#define GPDMA_CxTR2_REQSEL_SAI1_A        53U	/* * */
#define GPDMA_CxTR2_REQSEL_SAI1_B        54U	/* * */
#define GPDMA_CxTR2_REQSEL_SAI2_A        55U	/* * */
#define GPDMA_CxTR2_REQSEL_SAI2_B        56U	/* * */
#define GPDMA_CxTR2_REQSEL_OCTOSPI1      57U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM1_CH1      58U
#define GPDMA_CxTR2_REQSEL_TIM1_CH2      59U
#define GPDMA_CxTR2_REQSEL_TIM1_CH3      60U
#define GPDMA_CxTR2_REQSEL_TIM1_CH4      61U
#define GPDMA_CxTR2_REQSEL_TIM1_UP       62U
#define GPDMA_CxTR2_REQSEL_TIM1_TRIG     63U
#define GPDMA_CxTR2_REQSEL_TIM1_COM      64U
#define GPDMA_CxTR2_REQSEL_TIM8_CH1      65U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM8_CH2      66U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM8_CH3      67U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM8_CH4      68U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM8_UP       69U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM8_TRIG     70U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM8_COM      71U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM2_CH1      72U
#define GPDMA_CxTR2_REQSEL_TIM2_CH2      73U
#define GPDMA_CxTR2_REQSEL_TIM2_CH3      74U
#define GPDMA_CxTR2_REQSEL_TIM2_CH4      75U
#define GPDMA_CxTR2_REQSEL_TIM2_UP       76U
#define GPDMA_CxTR2_REQSEL_TIM3_CH1      77U
#define GPDMA_CxTR2_REQSEL_TIM3_CH2      78U
#define GPDMA_CxTR2_REQSEL_TIM3_CH3      79U
#define GPDMA_CxTR2_REQSEL_TIM3_CH4      80U
#define GPDMA_CxTR2_REQSEL_TIM3_UP       81U
#define GPDMA_CxTR2_REQSEL_TIM3_TRIG     82U
#define GPDMA_CxTR2_REQSEL_TIM4_CH1      83U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM4_CH2      84U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM4_CH3      85U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM4_CH4      86U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM4_UP       87U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM5_CH1      88U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM5_CH2      89U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM5_CH3      90U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM5_CH4      91U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM5_UP       92U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM5_TRIG     93U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM15_CH1     94U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM15_UP      95U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM15_TRIG    96U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM15_COM     97U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM16_CH1     98U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM16_UP      99U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM17_CH1     100U	/* * */
#define GPDMA_CxTR2_REQSEL_TIM17_UP      101U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM1_IC1    102U
#define GPDMA_CxTR2_REQSEL_LPTIM1_IC2    103U
#define GPDMA_CxTR2_REQSEL_LPTIM1_UE     104U
#define GPDMA_CxTR2_REQSEL_LPTIM2_IC1    105U
#define GPDMA_CxTR2_REQSEL_LPTIM2_IC2    106U
#define GPDMA_CxTR2_REQSEL_LPTIM2_UE     107U
#define GPDMA_CxTR2_REQSEL_DCMI          108U	/* * */
#define GPDMA_CxTR2_REQSEL_AES_OUT       109U	/* * */
#define GPDMA_CxTR2_REQSEL_AES_IN        110U	/* * */
#define GPDMA_CxTR2_REQSEL_HASH_IN       111U
#define GPDMA_CxTR2_REQSEL_UCPD1_RX      112U	/* * */
#define GPDMA_CxTR2_REQSEL_UCPD1_TX      113U	/* * */
#define GPDMA_CxTR2_REQSEL_CORDIC_READ   114U	/* * */
#define GPDMA_CxTR2_REQSEL_CORDIC_WRITE  115U	/* * */
#define GPDMA_CxTR2_REQSEL_FMAC_READ     116U	/* * */
#define GPDMA_CxTR2_REQSEL_FMAC_WRITE    117U	/* * */
#define GPDMA_CxTR2_REQSEL_SAES_OUT      118U	/* * */
#define GPDMA_CxTR2_REQSEL_SAES_IN       119U	/* * */
#define GPDMA_CxTR2_REQSEL_I3C1_RX       120U
#define GPDMA_CxTR2_REQSEL_I3C1_TX       121U
#define GPDMA_CxTR2_REQSEL_I3C1_TC       122U
#define GPDMA_CxTR2_REQSEL_I3C1_RS       123U
#define GPDMA_CxTR2_REQSEL_I2C4_RX       124U	/* * */
#define GPDMA_CxTR2_REQSEL_I2C4_TX       125U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM3_IC1    127U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM3_IC2    128U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM3_UE     129U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM5_IC1    130U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM5_IC2    131U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM5_UE     132U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM6_IC1    133U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM6_IC2    134U	/* * */
#define GPDMA_CxTR2_REQSEL_LPTIM6_UE     135U	/* * */
#define GPDMA_CxTR2_REQSEL_I3C2_RX       136U	/* * */
#define GPDMA_CxTR2_REQSEL_I3C2_TX       137U	/* * */
#define GPDMA_CxTR2_REQSEL_I3C2_TC       138U	/* * */
#define GPDMA_CxTR2_REQSEL_I3C2_RS       139U	/* * */
#define GPDMA_CxTR2_REQSEL_JPEG_RX_REQ   140U	/* * */
#define GPDMA_CxTR2_REQSEL_JPEG_TX_REQ   141U	/* * */
#define GPDMA_CxTR2_REQSEL_ADC3          142U	/* * */
#define GPDMA_CxTR2_REQSEL_OCTOSPI2      143U	/* * */
#define GPDMA_CxTR2_REQSEL_MDF1_FLT0     144U	/* * */
#define GPDMA_CxTR2_REQSEL_MDF1_FLT1     145U	/* * */
#define GPDMA_CxTR2_REQSEL_MDF1_FLT2     146U	/* * */
#define GPDMA_CxTR2_REQSEL_MDF1_FLT3     147U	/* * */
#define GPDMA_CxTR2_REQSEL_MDF1_FLT4     148U	/* * */
#define GPDMA_CxTR2_REQSEL_MDF1_FLT5     149U	/* * */
#define GPDMA_CxTR2_REQSEL_ADF1_FLT0     150U	/* * */
/**@}*/

/** @defgroup gpdma_trigsel GPDMA Trigger Selection (dma_trigger_select())
@ingroup dma_defines

The same for GPDMA1 and GPDMA2. Entries marked * are only on some parts.
@{*/
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE0         0U
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE1         1U
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE2         2U
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE3         3U
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE4         4U
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE5         5U
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE6         6U
#define GPDMA_CxTR2_TRIGSEL_EXTI_LINE7         7U
#define GPDMA_CxTR2_TRIGSEL_TAMP_TRG1          8U
#define GPDMA_CxTR2_TRIGSEL_TAMP_TRG2          9U
#define GPDMA_CxTR2_TRIGSEL_TAMP_TRG3          10U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM1_CH1         11U
#define GPDMA_CxTR2_TRIGSEL_LPTIM1_CH2         12U
#define GPDMA_CxTR2_TRIGSEL_LPTIM2_CH1         13U
#define GPDMA_CxTR2_TRIGSEL_LPTIM2_CH2         14U
#define GPDMA_CxTR2_TRIGSEL_RTC_ALRA_TRG       15U
#define GPDMA_CxTR2_TRIGSEL_RTC_ALRB_TRG       16U
#define GPDMA_CxTR2_TRIGSEL_RTC_WUT_TRG        17U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH0_TCF     18U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH1_TCF     19U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH2_TCF     20U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH3_TCF     21U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH4_TCF     22U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH5_TCF     23U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH6_TCF     24U
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH7_TCF     25U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH0_TCF     26U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH1_TCF     27U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH2_TCF     28U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH3_TCF     29U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH4_TCF     30U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH5_TCF     31U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH6_TCF     32U
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH7_TCF     33U
#define GPDMA_CxTR2_TRIGSEL_TIM2_TRGO          34U
#define GPDMA_CxTR2_TRIGSEL_TIM15_TRGO         35U	/* * */
#define GPDMA_CxTR2_TRIGSEL_TIM12_TRGO         36U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM3_CH1         37U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM3_CH2         38U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM4_AIT         39U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM5_CH1         40U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM5_CH2         41U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM6_CH1         42U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LPTIM6_CH2         43U	/* * */
#define GPDMA_CxTR2_TRIGSEL_COMP1_OUT          44U	/* * */
#define GPDMA_CxTR2_TRIGSEL_EVENTOUT           45U	/* * */
#define GPDMA_CxTR2_TRIGSEL_COMP2_OUT          46U	/* * */
#define GPDMA_CxTR2_TRIGSEL_DMA2D_TC_FLAG      47U	/* * */
#define GPDMA_CxTR2_TRIGSEL_DMA2D_CTC_FLAG     48U	/* * */
#define GPDMA_CxTR2_TRIGSEL_DMA2D_TW_FLAG      49U	/* * */
#define GPDMA_CxTR2_TRIGSEL_DMA2D_GPFLAGS0     50U	/* * */
#define GPDMA_CxTR2_TRIGSEL_DMA2D_GPFLAGS1     51U	/* * */
#define GPDMA_CxTR2_TRIGSEL_DMA2D_GPFLAGS2     52U	/* * */
#define GPDMA_CxTR2_TRIGSEL_DMA2D_GPFLAGS3     53U	/* * */
#define GPDMA_CxTR2_TRIGSEL_JPEG_IFT_FLAG      54U	/* * */
#define GPDMA_CxTR2_TRIGSEL_JPEG_IFNF_FLAG     55U	/* * */
#define GPDMA_CxTR2_TRIGSEL_JPEG_OFT_FLAG      56U	/* * */
#define GPDMA_CxTR2_TRIGSEL_JPEG_OFNE_FLAG     57U	/* * */
#define GPDMA_CxTR2_TRIGSEL_JPEG_EOC_FLAG      58U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GFXTIM_EVT1        59U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GFXTIM_EVT2        60U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GFXTIM_EVT3        61U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GFXTIM_EVT4        62U	/* * */
#define GPDMA_CxTR2_TRIGSEL_LCD_CTRL_SCANLINE  63U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH8_TCF     64U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH9_TCF     65U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH10_TCF    66U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA1_CH11_TCF    67U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH8_TCF     68U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH9_TCF     69U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH10_TCF    70U	/* * */
#define GPDMA_CxTR2_TRIGSEL_GPDMA2_CH11_TCF    71U	/* * */
#define GPDMA_CxTR2_TRIGSEL_PLAY1_OUT15        72U	/* * */
/**@}*/

/**@}*/

#endif
