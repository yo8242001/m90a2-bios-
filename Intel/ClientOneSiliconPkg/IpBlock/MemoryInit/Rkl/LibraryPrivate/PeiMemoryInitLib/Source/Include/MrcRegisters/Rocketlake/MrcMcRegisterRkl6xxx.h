#ifndef __MrcMcRegisterRkl6xxx_h__
#define __MrcMcRegisterRkl6xxx_h__
/** @file
  This file was automatically generated. Modify at your own risk.
  Note that no error checking is done in these functions so ensure that the correct values are passed.

@copyright
  Copyright (c) 2010 - 2019 Intel Corporation. All rights reserved
  This software and associated documentation (if any) is furnished
  under a license and may only be used or copied in accordance
  with the terms of the license. Except as permitted by the
  license, no part of this software or documentation may be
  reproduced, stored in a retrieval system, or transmitted in any
  form or by any means without the express written consent of
  Intel Corporation.
  This file contains an 'Intel Peripheral Driver' and is uniquely
  identified as "Intel Reference Module" and is licensed for Intel
  CPUs and chipsets under the terms of your license agreement with
  Intel or your vendor. This file may be modified by the user, subject
  to additional terms of the license agreement.

@par Specification Reference:
**/

#pragma pack(push, 1)


#define CCF_IDP_CHANNEL_HASH_REG                                       (0x00006040)

  #define CCF_IDP_CHANNEL_HASH_HASH_MASK_OFF                           ( 6)
  #define CCF_IDP_CHANNEL_HASH_HASH_MASK_WID                           (14)
  #define CCF_IDP_CHANNEL_HASH_HASH_MASK_MSK                           (0x000FFFC0)
  #define CCF_IDP_CHANNEL_HASH_HASH_MASK_MIN                           (0)
  #define CCF_IDP_CHANNEL_HASH_HASH_MASK_MAX                           (16383) // 0x00003FFF
  #define CCF_IDP_CHANNEL_HASH_HASH_MASK_DEF                           (0x00000000)
  #define CCF_IDP_CHANNEL_HASH_HASH_MASK_HSH                           (0x0E066040)

  #define CCF_IDP_CHANNEL_HASH_HASH_LSB_MASK_BIT_OFF                   (24)
  #define CCF_IDP_CHANNEL_HASH_HASH_LSB_MASK_BIT_WID                   ( 3)
  #define CCF_IDP_CHANNEL_HASH_HASH_LSB_MASK_BIT_MSK                   (0x07000000)
  #define CCF_IDP_CHANNEL_HASH_HASH_LSB_MASK_BIT_MIN                   (0)
  #define CCF_IDP_CHANNEL_HASH_HASH_LSB_MASK_BIT_MAX                   (7) // 0x00000007
  #define CCF_IDP_CHANNEL_HASH_HASH_LSB_MASK_BIT_DEF                   (0x00000000)
  #define CCF_IDP_CHANNEL_HASH_HASH_LSB_MASK_BIT_HSH                   (0x03186040)

  #define CCF_IDP_CHANNEL_HASH_HASH_MODE_OFF                           (28)
  #define CCF_IDP_CHANNEL_HASH_HASH_MODE_WID                           ( 1)
  #define CCF_IDP_CHANNEL_HASH_HASH_MODE_MSK                           (0x10000000)
  #define CCF_IDP_CHANNEL_HASH_HASH_MODE_MIN                           (0)
  #define CCF_IDP_CHANNEL_HASH_HASH_MODE_MAX                           (1) // 0x00000001
  #define CCF_IDP_CHANNEL_HASH_HASH_MODE_DEF                           (0x00000000)
  #define CCF_IDP_CHANNEL_HASH_HASH_MODE_HSH                           (0x011C6040)

#define CCF_IDP_CHANNEL_EHASH_REG                                      (0x00006044)

  #define CCF_IDP_CHANNEL_EHASH_EHASH_MASK_OFF                         ( 6)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MASK_WID                         (14)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MASK_MSK                         (0x000FFFC0)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MASK_MIN                         (0)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MASK_MAX                         (16383) // 0x00003FFF
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MASK_DEF                         (0x00000000)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MASK_HSH                         (0x0E066044)

  #define CCF_IDP_CHANNEL_EHASH_EHASH_LSB_MASK_BIT_OFF                 (24)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_LSB_MASK_BIT_WID                 ( 3)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_LSB_MASK_BIT_MSK                 (0x07000000)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_LSB_MASK_BIT_MIN                 (0)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_LSB_MASK_BIT_MAX                 (7) // 0x00000007
  #define CCF_IDP_CHANNEL_EHASH_EHASH_LSB_MASK_BIT_DEF                 (0x00000000)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_LSB_MASK_BIT_HSH                 (0x03186044)

  #define CCF_IDP_CHANNEL_EHASH_EHASH_MODE_OFF                         (28)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MODE_WID                         ( 1)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MODE_MSK                         (0x10000000)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MODE_MIN                         (0)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MODE_MAX                         (1) // 0x00000001
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MODE_DEF                         (0x00000000)
  #define CCF_IDP_CHANNEL_EHASH_EHASH_MODE_HSH                         (0x011C6044)

  #define CCF_IDP_CHANNEL_EHASH_MLMC_IS_BA0_OFF                        (29)
  #define CCF_IDP_CHANNEL_EHASH_MLMC_IS_BA0_WID                        ( 1)
  #define CCF_IDP_CHANNEL_EHASH_MLMC_IS_BA0_MSK                        (0x20000000)
  #define CCF_IDP_CHANNEL_EHASH_MLMC_IS_BA0_MIN                        (0)
  #define CCF_IDP_CHANNEL_EHASH_MLMC_IS_BA0_MAX                        (1) // 0x00000001
  #define CCF_IDP_CHANNEL_EHASH_MLMC_IS_BA0_DEF                        (0x00000000)
  #define CCF_IDP_CHANNEL_EHASH_MLMC_IS_BA0_HSH                        (0x011D6044)

#define CCF_IDP_MAD_INTER_CHANNEL_REG                                  (0x00006048)

  #define CCF_IDP_MAD_INTER_CHANNEL_DDR_TYPE_OFF                       ( 0)
  #define CCF_IDP_MAD_INTER_CHANNEL_DDR_TYPE_WID                       ( 3)
  #define CCF_IDP_MAD_INTER_CHANNEL_DDR_TYPE_MSK                       (0x00000007)
  #define CCF_IDP_MAD_INTER_CHANNEL_DDR_TYPE_MIN                       (0)
  #define CCF_IDP_MAD_INTER_CHANNEL_DDR_TYPE_MAX                       (7) // 0x00000007
  #define CCF_IDP_MAD_INTER_CHANNEL_DDR_TYPE_DEF                       (0x00000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_DDR_TYPE_HSH                       (0x03006048)

  #define CCF_IDP_MAD_INTER_CHANNEL_ECHM_OFF                           ( 3)
  #define CCF_IDP_MAD_INTER_CHANNEL_ECHM_WID                           ( 1)
  #define CCF_IDP_MAD_INTER_CHANNEL_ECHM_MSK                           (0x00000008)
  #define CCF_IDP_MAD_INTER_CHANNEL_ECHM_MIN                           (0)
  #define CCF_IDP_MAD_INTER_CHANNEL_ECHM_MAX                           (1) // 0x00000001
  #define CCF_IDP_MAD_INTER_CHANNEL_ECHM_DEF                           (0x00000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_ECHM_HSH                           (0x01036048)

  #define CCF_IDP_MAD_INTER_CHANNEL_CH_L_MAP_OFF                       ( 4)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_L_MAP_WID                       ( 1)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_L_MAP_MSK                       (0x00000010)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_L_MAP_MIN                       (0)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_L_MAP_MAX                       (1) // 0x00000001
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_L_MAP_DEF                       (0x00000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_L_MAP_HSH                       (0x01046048)

  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_OFF                      ( 8)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_WID                      ( 1)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_MSK                      (0x00000100)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_MIN                      (0)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_MAX                      (1) // 0x00000001
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_DEF                      (0x00000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_HSH                      (0x01086048)

  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH1_OFF                  ( 9)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH1_WID                  ( 1)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH1_MSK                  (0x00000200)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH1_MIN                  (0)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH1_MAX                  (1) // 0x00000001
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH1_DEF                  (0x00000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH1_HSH                  (0x01096048)

  #define CCF_IDP_MAD_INTER_CHANNEL_CH_S_SIZE_OFF                      (12)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_S_SIZE_WID                      ( 8)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_S_SIZE_MSK                      (0x000FF000)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_S_SIZE_MIN                      (0)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_S_SIZE_MAX                      (255) // 0x000000FF
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_S_SIZE_DEF                      (0x00000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_CH_S_SIZE_HSH                      (0x080C6048)

  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH_BITS_OFF              (24)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH_BITS_WID              ( 3)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH_BITS_MSK              (0x07000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH_BITS_MIN              (0)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH_BITS_MAX              (7) // 0x00000007
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH_BITS_DEF              (0x00000000)
  #define CCF_IDP_MAD_INTER_CHANNEL_STKD_MODE_CH_BITS_HSH              (0x03186048)

#define CCF_IDP_MAD_INTRA_CH0_REG                                      (0x0000604C)

  #define CCF_IDP_MAD_INTRA_CH0_DIMM_L_MAP_OFF                         ( 0)
  #define CCF_IDP_MAD_INTRA_CH0_DIMM_L_MAP_WID                         ( 1)
  #define CCF_IDP_MAD_INTRA_CH0_DIMM_L_MAP_MSK                         (0x00000001)
  #define CCF_IDP_MAD_INTRA_CH0_DIMM_L_MAP_MIN                         (0)
  #define CCF_IDP_MAD_INTRA_CH0_DIMM_L_MAP_MAX                         (1) // 0x00000001
  #define CCF_IDP_MAD_INTRA_CH0_DIMM_L_MAP_DEF                         (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH0_DIMM_L_MAP_HSH                         (0x0100604C)

  #define CCF_IDP_MAD_INTRA_CH0_RI_OFF                                 ( 4)
  #define CCF_IDP_MAD_INTRA_CH0_RI_WID                                 ( 1)
  #define CCF_IDP_MAD_INTRA_CH0_RI_MSK                                 (0x00000010)
  #define CCF_IDP_MAD_INTRA_CH0_RI_MIN                                 (0)
  #define CCF_IDP_MAD_INTRA_CH0_RI_MAX                                 (1) // 0x00000001
  #define CCF_IDP_MAD_INTRA_CH0_RI_DEF                                 (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH0_RI_HSH                                 (0x0104604C)

  #define CCF_IDP_MAD_INTRA_CH0_EIM_OFF                                ( 8)
  #define CCF_IDP_MAD_INTRA_CH0_EIM_WID                                ( 1)
  #define CCF_IDP_MAD_INTRA_CH0_EIM_MSK                                (0x00000100)
  #define CCF_IDP_MAD_INTRA_CH0_EIM_MIN                                (0)
  #define CCF_IDP_MAD_INTRA_CH0_EIM_MAX                                (1) // 0x00000001
  #define CCF_IDP_MAD_INTRA_CH0_EIM_DEF                                (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH0_EIM_HSH                                (0x0108604C)

  #define CCF_IDP_MAD_INTRA_CH0_ECC_OFF                                (12)
  #define CCF_IDP_MAD_INTRA_CH0_ECC_WID                                ( 2)
  #define CCF_IDP_MAD_INTRA_CH0_ECC_MSK                                (0x00003000)
  #define CCF_IDP_MAD_INTRA_CH0_ECC_MIN                                (0)
  #define CCF_IDP_MAD_INTRA_CH0_ECC_MAX                                (3) // 0x00000003
  #define CCF_IDP_MAD_INTRA_CH0_ECC_DEF                                (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH0_ECC_HSH                                (0x020C604C)

#define CCF_IDP_MAD_INTRA_CH1_REG                                      (0x00006050)

  #define CCF_IDP_MAD_INTRA_CH1_DIMM_L_MAP_OFF                         ( 0)
  #define CCF_IDP_MAD_INTRA_CH1_DIMM_L_MAP_WID                         ( 1)
  #define CCF_IDP_MAD_INTRA_CH1_DIMM_L_MAP_MSK                         (0x00000001)
  #define CCF_IDP_MAD_INTRA_CH1_DIMM_L_MAP_MIN                         (0)
  #define CCF_IDP_MAD_INTRA_CH1_DIMM_L_MAP_MAX                         (1) // 0x00000001
  #define CCF_IDP_MAD_INTRA_CH1_DIMM_L_MAP_DEF                         (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH1_DIMM_L_MAP_HSH                         (0x01006050)

  #define CCF_IDP_MAD_INTRA_CH1_RI_OFF                                 ( 4)
  #define CCF_IDP_MAD_INTRA_CH1_RI_WID                                 ( 1)
  #define CCF_IDP_MAD_INTRA_CH1_RI_MSK                                 (0x00000010)
  #define CCF_IDP_MAD_INTRA_CH1_RI_MIN                                 (0)
  #define CCF_IDP_MAD_INTRA_CH1_RI_MAX                                 (1) // 0x00000001
  #define CCF_IDP_MAD_INTRA_CH1_RI_DEF                                 (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH1_RI_HSH                                 (0x01046050)

  #define CCF_IDP_MAD_INTRA_CH1_EIM_OFF                                ( 8)
  #define CCF_IDP_MAD_INTRA_CH1_EIM_WID                                ( 1)
  #define CCF_IDP_MAD_INTRA_CH1_EIM_MSK                                (0x00000100)
  #define CCF_IDP_MAD_INTRA_CH1_EIM_MIN                                (0)
  #define CCF_IDP_MAD_INTRA_CH1_EIM_MAX                                (1) // 0x00000001
  #define CCF_IDP_MAD_INTRA_CH1_EIM_DEF                                (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH1_EIM_HSH                                (0x01086050)

  #define CCF_IDP_MAD_INTRA_CH1_ECC_OFF                                (12)
  #define CCF_IDP_MAD_INTRA_CH1_ECC_WID                                ( 2)
  #define CCF_IDP_MAD_INTRA_CH1_ECC_MSK                                (0x00003000)
  #define CCF_IDP_MAD_INTRA_CH1_ECC_MIN                                (0)
  #define CCF_IDP_MAD_INTRA_CH1_ECC_MAX                                (3) // 0x00000003
  #define CCF_IDP_MAD_INTRA_CH1_ECC_DEF                                (0x00000000)
  #define CCF_IDP_MAD_INTRA_CH1_ECC_HSH                                (0x020C6050)

#define CCF_IDP_MAD_DIMM_CH0_REG                                       (0x00006054)

  #define CCF_IDP_MAD_DIMM_CH0_DIMM_L_SIZE_OFF                         ( 0)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_L_SIZE_WID                         ( 7)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_L_SIZE_MSK                         (0x0000007F)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_L_SIZE_MIN                         (0)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_L_SIZE_MAX                         (127) // 0x0000007F
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_L_SIZE_DEF                         (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_L_SIZE_HSH                         (0x07006054)

  #define CCF_IDP_MAD_DIMM_CH0_DLW_OFF                                 ( 7)
  #define CCF_IDP_MAD_DIMM_CH0_DLW_WID                                 ( 2)
  #define CCF_IDP_MAD_DIMM_CH0_DLW_MSK                                 (0x00000180)
  #define CCF_IDP_MAD_DIMM_CH0_DLW_MIN                                 (0)
  #define CCF_IDP_MAD_DIMM_CH0_DLW_MAX                                 (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH0_DLW_DEF                                 (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DLW_HSH                                 (0x02076054)

  #define CCF_IDP_MAD_DIMM_CH0_DLNOR_OFF                               ( 9)
  #define CCF_IDP_MAD_DIMM_CH0_DLNOR_WID                               ( 2)
  #define CCF_IDP_MAD_DIMM_CH0_DLNOR_MSK                               (0x00000600)
  #define CCF_IDP_MAD_DIMM_CH0_DLNOR_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH0_DLNOR_MAX                               (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH0_DLNOR_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DLNOR_HSH                               (0x02096054)

  #define CCF_IDP_MAD_DIMM_CH0_DL8Gb_OFF                               (11)
  #define CCF_IDP_MAD_DIMM_CH0_DL8Gb_WID                               ( 1)
  #define CCF_IDP_MAD_DIMM_CH0_DL8Gb_MSK                               (0x00000800)
  #define CCF_IDP_MAD_DIMM_CH0_DL8Gb_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH0_DL8Gb_MAX                               (1) // 0x00000001
  #define CCF_IDP_MAD_DIMM_CH0_DL8Gb_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DL8Gb_HSH                               (0x010B6054)

  #define CCF_IDP_MAD_DIMM_CH0_DIMM_S_SIZE_OFF                         (16)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_S_SIZE_WID                         ( 7)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_S_SIZE_MSK                         (0x007F0000)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_S_SIZE_MIN                         (0)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_S_SIZE_MAX                         (127) // 0x0000007F
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_S_SIZE_DEF                         (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DIMM_S_SIZE_HSH                         (0x07106054)

  #define CCF_IDP_MAD_DIMM_CH0_DSW_OFF                                 (24)
  #define CCF_IDP_MAD_DIMM_CH0_DSW_WID                                 ( 2)
  #define CCF_IDP_MAD_DIMM_CH0_DSW_MSK                                 (0x03000000)
  #define CCF_IDP_MAD_DIMM_CH0_DSW_MIN                                 (0)
  #define CCF_IDP_MAD_DIMM_CH0_DSW_MAX                                 (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH0_DSW_DEF                                 (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DSW_HSH                                 (0x02186054)

  #define CCF_IDP_MAD_DIMM_CH0_DSNOR_OFF                               (26)
  #define CCF_IDP_MAD_DIMM_CH0_DSNOR_WID                               ( 2)
  #define CCF_IDP_MAD_DIMM_CH0_DSNOR_MSK                               (0x0C000000)
  #define CCF_IDP_MAD_DIMM_CH0_DSNOR_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH0_DSNOR_MAX                               (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH0_DSNOR_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DSNOR_HSH                               (0x021A6054)

  #define CCF_IDP_MAD_DIMM_CH0_DS8Gb_OFF                               (28)
  #define CCF_IDP_MAD_DIMM_CH0_DS8Gb_WID                               ( 1)
  #define CCF_IDP_MAD_DIMM_CH0_DS8Gb_MSK                               (0x10000000)
  #define CCF_IDP_MAD_DIMM_CH0_DS8Gb_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH0_DS8Gb_MAX                               (1) // 0x00000001
  #define CCF_IDP_MAD_DIMM_CH0_DS8Gb_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DS8Gb_HSH                               (0x011C6054)

  #define CCF_IDP_MAD_DIMM_CH0_DLS_BG0_on_bit_11_OFF                   (29)
  #define CCF_IDP_MAD_DIMM_CH0_DLS_BG0_on_bit_11_WID                   ( 1)
  #define CCF_IDP_MAD_DIMM_CH0_DLS_BG0_on_bit_11_MSK                   (0x20000000)
  #define CCF_IDP_MAD_DIMM_CH0_DLS_BG0_on_bit_11_MIN                   (0)
  #define CCF_IDP_MAD_DIMM_CH0_DLS_BG0_on_bit_11_MAX                   (1) // 0x00000001
  #define CCF_IDP_MAD_DIMM_CH0_DLS_BG0_on_bit_11_DEF                   (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH0_DLS_BG0_on_bit_11_HSH                   (0x011D6054)

#define CCF_IDP_MAD_DIMM_CH1_REG                                       (0x00006058)

  #define CCF_IDP_MAD_DIMM_CH1_DIMM_L_SIZE_OFF                         ( 0)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_L_SIZE_WID                         ( 7)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_L_SIZE_MSK                         (0x0000007F)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_L_SIZE_MIN                         (0)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_L_SIZE_MAX                         (127) // 0x0000007F
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_L_SIZE_DEF                         (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_L_SIZE_HSH                         (0x07006058)

  #define CCF_IDP_MAD_DIMM_CH1_DLW_OFF                                 ( 7)
  #define CCF_IDP_MAD_DIMM_CH1_DLW_WID                                 ( 2)
  #define CCF_IDP_MAD_DIMM_CH1_DLW_MSK                                 (0x00000180)
  #define CCF_IDP_MAD_DIMM_CH1_DLW_MIN                                 (0)
  #define CCF_IDP_MAD_DIMM_CH1_DLW_MAX                                 (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH1_DLW_DEF                                 (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DLW_HSH                                 (0x02076058)

  #define CCF_IDP_MAD_DIMM_CH1_DLNOR_OFF                               ( 9)
  #define CCF_IDP_MAD_DIMM_CH1_DLNOR_WID                               ( 2)
  #define CCF_IDP_MAD_DIMM_CH1_DLNOR_MSK                               (0x00000600)
  #define CCF_IDP_MAD_DIMM_CH1_DLNOR_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH1_DLNOR_MAX                               (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH1_DLNOR_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DLNOR_HSH                               (0x02096058)

  #define CCF_IDP_MAD_DIMM_CH1_DL8Gb_OFF                               (11)
  #define CCF_IDP_MAD_DIMM_CH1_DL8Gb_WID                               ( 1)
  #define CCF_IDP_MAD_DIMM_CH1_DL8Gb_MSK                               (0x00000800)
  #define CCF_IDP_MAD_DIMM_CH1_DL8Gb_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH1_DL8Gb_MAX                               (1) // 0x00000001
  #define CCF_IDP_MAD_DIMM_CH1_DL8Gb_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DL8Gb_HSH                               (0x010B6058)

  #define CCF_IDP_MAD_DIMM_CH1_DIMM_S_SIZE_OFF                         (16)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_S_SIZE_WID                         ( 7)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_S_SIZE_MSK                         (0x007F0000)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_S_SIZE_MIN                         (0)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_S_SIZE_MAX                         (127) // 0x0000007F
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_S_SIZE_DEF                         (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DIMM_S_SIZE_HSH                         (0x07106058)

  #define CCF_IDP_MAD_DIMM_CH1_DSW_OFF                                 (24)
  #define CCF_IDP_MAD_DIMM_CH1_DSW_WID                                 ( 2)
  #define CCF_IDP_MAD_DIMM_CH1_DSW_MSK                                 (0x03000000)
  #define CCF_IDP_MAD_DIMM_CH1_DSW_MIN                                 (0)
  #define CCF_IDP_MAD_DIMM_CH1_DSW_MAX                                 (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH1_DSW_DEF                                 (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DSW_HSH                                 (0x02186058)

  #define CCF_IDP_MAD_DIMM_CH1_DSNOR_OFF                               (26)
  #define CCF_IDP_MAD_DIMM_CH1_DSNOR_WID                               ( 2)
  #define CCF_IDP_MAD_DIMM_CH1_DSNOR_MSK                               (0x0C000000)
  #define CCF_IDP_MAD_DIMM_CH1_DSNOR_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH1_DSNOR_MAX                               (3) // 0x00000003
  #define CCF_IDP_MAD_DIMM_CH1_DSNOR_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DSNOR_HSH                               (0x021A6058)

  #define CCF_IDP_MAD_DIMM_CH1_DS8Gb_OFF                               (28)
  #define CCF_IDP_MAD_DIMM_CH1_DS8Gb_WID                               ( 1)
  #define CCF_IDP_MAD_DIMM_CH1_DS8Gb_MSK                               (0x10000000)
  #define CCF_IDP_MAD_DIMM_CH1_DS8Gb_MIN                               (0)
  #define CCF_IDP_MAD_DIMM_CH1_DS8Gb_MAX                               (1) // 0x00000001
  #define CCF_IDP_MAD_DIMM_CH1_DS8Gb_DEF                               (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DS8Gb_HSH                               (0x011C6058)

  #define CCF_IDP_MAD_DIMM_CH1_DLS_BG0_on_bit_11_OFF                   (29)
  #define CCF_IDP_MAD_DIMM_CH1_DLS_BG0_on_bit_11_WID                   ( 1)
  #define CCF_IDP_MAD_DIMM_CH1_DLS_BG0_on_bit_11_MSK                   (0x20000000)
  #define CCF_IDP_MAD_DIMM_CH1_DLS_BG0_on_bit_11_MIN                   (0)
  #define CCF_IDP_MAD_DIMM_CH1_DLS_BG0_on_bit_11_MAX                   (1) // 0x00000001
  #define CCF_IDP_MAD_DIMM_CH1_DLS_BG0_on_bit_11_DEF                   (0x00000000)
  #define CCF_IDP_MAD_DIMM_CH1_DLS_BG0_on_bit_11_HSH                   (0x011D6058)

#define CCF_IDP_MARS_ENABLE_REG                                        (0x0000605C)

  #define CCF_IDP_MARS_ENABLE_MARS_Enable_OFF                          ( 0)
  #define CCF_IDP_MARS_ENABLE_MARS_Enable_WID                          ( 1)
  #define CCF_IDP_MARS_ENABLE_MARS_Enable_MSK                          (0x00000001)
  #define CCF_IDP_MARS_ENABLE_MARS_Enable_MIN                          (0)
  #define CCF_IDP_MARS_ENABLE_MARS_Enable_MAX                          (1) // 0x00000001
  #define CCF_IDP_MARS_ENABLE_MARS_Enable_DEF                          (0x00000000)
  #define CCF_IDP_MARS_ENABLE_MARS_Enable_HSH                          (0x0100605C)

// IDP1
#define CCF_IDP1_CHANNEL_HASH_REG                                      (0x00006240)
#define CCF_IDP1_CHANNEL_EHASH_REG                                     (0x00006244)
#define CCF_IDP1_MAD_INTER_CHANNEL_REG                                 (0x00006248)
#define CCF_IDP1_MAD_INTRA_CH0_REG                                     (0x0000624C)
#define CCF_IDP1_MAD_INTRA_CH1_REG                                     (0x00006250)
#define CCF_IDP1_MAD_DIMM_CH0_REG                                      (0x00006254)
#define CCF_IDP1_MAD_DIMM_CH1_REG                                      (0x00006258)
#define CCF_IDP1_MARS_ENABLE_REG                                       (0x0000625C)

#define TRUSTED_ACCESS_POLICY_CP_REG                                   (0x00006400)

  #define TRUSTED_ACCESS_POLICY_CP_SAI_MASK_OFF                        ( 0)
  #define TRUSTED_ACCESS_POLICY_CP_SAI_MASK_WID                        (64)
  #define TRUSTED_ACCESS_POLICY_CP_SAI_MASK_MSK                        (0xFFFFFFFFFFFFFFFFULL)
  #define TRUSTED_ACCESS_POLICY_CP_SAI_MASK_MIN                        (0)
  #define TRUSTED_ACCESS_POLICY_CP_SAI_MASK_MAX                        (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define TRUSTED_ACCESS_POLICY_CP_SAI_MASK_DEF                        (0x40001000208)
  #define TRUSTED_ACCESS_POLICY_CP_SAI_MASK_HSH                        (0x40006400)

#define TRUSTED_ACCESS_POLICY_WAC_REG                                  (0x00006408)

  #define TRUSTED_ACCESS_POLICY_WAC_SAI_MASK_OFF                       ( 0)
  #define TRUSTED_ACCESS_POLICY_WAC_SAI_MASK_WID                       (64)
  #define TRUSTED_ACCESS_POLICY_WAC_SAI_MASK_MSK                       (0xFFFFFFFFFFFFFFFFULL)
  #define TRUSTED_ACCESS_POLICY_WAC_SAI_MASK_MIN                       (0)
  #define TRUSTED_ACCESS_POLICY_WAC_SAI_MASK_MAX                       (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define TRUSTED_ACCESS_POLICY_WAC_SAI_MASK_DEF                       (0x4000100021A)
  #define TRUSTED_ACCESS_POLICY_WAC_SAI_MASK_HSH                       (0x40006408)

#define TRUSTED_ACCESS_POLICY_RAC_REG                                  (0x00006410)

  #define TRUSTED_ACCESS_POLICY_RAC_SAI_MASK_OFF                       ( 0)
  #define TRUSTED_ACCESS_POLICY_RAC_SAI_MASK_WID                       (64)
  #define TRUSTED_ACCESS_POLICY_RAC_SAI_MASK_MSK                       (0xFFFFFFFFFFFFFFFFULL)
  #define TRUSTED_ACCESS_POLICY_RAC_SAI_MASK_MIN                       (0)
  #define TRUSTED_ACCESS_POLICY_RAC_SAI_MASK_MAX                       (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define TRUSTED_ACCESS_POLICY_RAC_SAI_MASK_DEF                       (0xFFFFFFFFFFFFFFFF)
  #define TRUSTED_ACCESS_POLICY_RAC_SAI_MASK_HSH                       (0x40006410)

#define PRIO_THRESHOLD_REG                                             (0x00006418)

  #define PRIO_THRESHOLD_NON_VC1_PRIO_THRESHOLD_OFF                    ( 0)
  #define PRIO_THRESHOLD_NON_VC1_PRIO_THRESHOLD_WID                    (16)
  #define PRIO_THRESHOLD_NON_VC1_PRIO_THRESHOLD_MSK                    (0x0000FFFF)
  #define PRIO_THRESHOLD_NON_VC1_PRIO_THRESHOLD_MIN                    (0)
  #define PRIO_THRESHOLD_NON_VC1_PRIO_THRESHOLD_MAX                    (65535) // 0x0000FFFF
  #define PRIO_THRESHOLD_NON_VC1_PRIO_THRESHOLD_DEF                    (0x00000008)
  #define PRIO_THRESHOLD_NON_VC1_PRIO_THRESHOLD_HSH                    (0x10006418)

  #define PRIO_THRESHOLD_VC1_RD_PRIO_THRESHOLD_OFF                     (16)
  #define PRIO_THRESHOLD_VC1_RD_PRIO_THRESHOLD_WID                     (16)
  #define PRIO_THRESHOLD_VC1_RD_PRIO_THRESHOLD_MSK                     (0xFFFF0000)
  #define PRIO_THRESHOLD_VC1_RD_PRIO_THRESHOLD_MIN                     (0)
  #define PRIO_THRESHOLD_VC1_RD_PRIO_THRESHOLD_MAX                     (65535) // 0x0000FFFF
  #define PRIO_THRESHOLD_VC1_RD_PRIO_THRESHOLD_DEF                     (0x00000008)
  #define PRIO_THRESHOLD_VC1_RD_PRIO_THRESHOLD_HSH                     (0x10106418)

#define PRIO_LIM_REG                                                   (0x0000641C)

  #define PRIO_LIM_LOW_PRIORITY_LIM_OFF                                ( 0)
  #define PRIO_LIM_LOW_PRIORITY_LIM_WID                                (16)
  #define PRIO_LIM_LOW_PRIORITY_LIM_MSK                                (0x0000FFFF)
  #define PRIO_LIM_LOW_PRIORITY_LIM_MIN                                (0)
  #define PRIO_LIM_LOW_PRIORITY_LIM_MAX                                (65535) // 0x0000FFFF
  #define PRIO_LIM_LOW_PRIORITY_LIM_DEF                                (0x00000001)
  #define PRIO_LIM_LOW_PRIORITY_LIM_HSH                                (0x1000641C)

  #define PRIO_LIM_HIGH_PRIORITY_LIM_OFF                               (16)
  #define PRIO_LIM_HIGH_PRIORITY_LIM_WID                               (16)
  #define PRIO_LIM_HIGH_PRIORITY_LIM_MSK                               (0xFFFF0000)
  #define PRIO_LIM_HIGH_PRIORITY_LIM_MIN                               (0)
  #define PRIO_LIM_HIGH_PRIORITY_LIM_MAX                               (65535) // 0x0000FFFF
  #define PRIO_LIM_HIGH_PRIORITY_LIM_DEF                               (0x00000004)
  #define PRIO_LIM_HIGH_PRIORITY_LIM_HSH                               (0x1010641C)

#define CMF_GLOBAL_CFG_REG                                             (0x00006420)

  #define CMF_GLOBAL_CFG_CREDITS_CONFIG_DONE_OFF                       ( 0)
  #define CMF_GLOBAL_CFG_CREDITS_CONFIG_DONE_WID                       ( 1)
  #define CMF_GLOBAL_CFG_CREDITS_CONFIG_DONE_MSK                       (0x00000001)
  #define CMF_GLOBAL_CFG_CREDITS_CONFIG_DONE_MIN                       (0)
  #define CMF_GLOBAL_CFG_CREDITS_CONFIG_DONE_MAX                       (1) // 0x00000001
  #define CMF_GLOBAL_CFG_CREDITS_CONFIG_DONE_DEF                       (0x00000000)
  #define CMF_GLOBAL_CFG_CREDITS_CONFIG_DONE_HSH                       (0x01006420)

  #define CMF_GLOBAL_CFG_RESERVED_0_OFF                                ( 1)
  #define CMF_GLOBAL_CFG_RESERVED_0_WID                                (31)
  #define CMF_GLOBAL_CFG_RESERVED_0_MSK                                (0xFFFFFFFE)
  #define CMF_GLOBAL_CFG_RESERVED_0_MIN                                (0)
  #define CMF_GLOBAL_CFG_RESERVED_0_MAX                                (2147483647) // 0x7FFFFFFF
  #define CMF_GLOBAL_CFG_RESERVED_0_DEF                                (0x00000000)
  #define CMF_GLOBAL_CFG_RESERVED_0_HSH                                (0x1F016420)

#define CMF_GLOBAL_STATUS_REG                                          (0x0000643C)

  #define CMF_GLOBAL_STATUS_MUX_DEMUX_STS_OFF                          ( 0)
  #define CMF_GLOBAL_STATUS_MUX_DEMUX_STS_WID                          ( 1)
  #define CMF_GLOBAL_STATUS_MUX_DEMUX_STS_MSK                          (0x00000001)
  #define CMF_GLOBAL_STATUS_MUX_DEMUX_STS_MIN                          (0)
  #define CMF_GLOBAL_STATUS_MUX_DEMUX_STS_MAX                          (1) // 0x00000001
  #define CMF_GLOBAL_STATUS_MUX_DEMUX_STS_DEF                          (0x00000001)
  #define CMF_GLOBAL_STATUS_MUX_DEMUX_STS_HSH                          (0x0100643C)

  #define CMF_GLOBAL_STATUS_RESERVED_OFF                               ( 1)
  #define CMF_GLOBAL_STATUS_RESERVED_WID                               (31)
  #define CMF_GLOBAL_STATUS_RESERVED_MSK                               (0xFFFFFFFE)
  #define CMF_GLOBAL_STATUS_RESERVED_MIN                               (0)
  #define CMF_GLOBAL_STATUS_RESERVED_MAX                               (2147483647) // 0x7FFFFFFF
  #define CMF_GLOBAL_STATUS_RESERVED_DEF                               (0x00000000)
  #define CMF_GLOBAL_STATUS_RESERVED_HSH                               (0x1F01643C)

#define CMF_GLOBAL_CFG_1_REG                                           (0x00006440)

  #define CMF_GLOBAL_CFG_1_ISM_IDLE_TIME_OFF                           ( 0)
  #define CMF_GLOBAL_CFG_1_ISM_IDLE_TIME_WID                           ( 8)
  #define CMF_GLOBAL_CFG_1_ISM_IDLE_TIME_MSK                           (0x000000FF)
  #define CMF_GLOBAL_CFG_1_ISM_IDLE_TIME_MIN                           (0)
  #define CMF_GLOBAL_CFG_1_ISM_IDLE_TIME_MAX                           (255) // 0x000000FF
  #define CMF_GLOBAL_CFG_1_ISM_IDLE_TIME_DEF                           (0x00000010)
  #define CMF_GLOBAL_CFG_1_ISM_IDLE_TIME_HSH                           (0x08006440)

  #define CMF_GLOBAL_CFG_1_FIXED_WINDOW_OFF                            ( 8)
  #define CMF_GLOBAL_CFG_1_FIXED_WINDOW_WID                            ( 1)
  #define CMF_GLOBAL_CFG_1_FIXED_WINDOW_MSK                            (0x00000100)
  #define CMF_GLOBAL_CFG_1_FIXED_WINDOW_MIN                            (0)
  #define CMF_GLOBAL_CFG_1_FIXED_WINDOW_MAX                            (1) // 0x00000001
  #define CMF_GLOBAL_CFG_1_FIXED_WINDOW_DEF                            (0x00000000)
  #define CMF_GLOBAL_CFG_1_FIXED_WINDOW_HSH                            (0x01086440)

  #define CMF_GLOBAL_CFG_1_CLK_GATE_EN_OFF                             ( 9)
  #define CMF_GLOBAL_CFG_1_CLK_GATE_EN_WID                             ( 1)
  #define CMF_GLOBAL_CFG_1_CLK_GATE_EN_MSK                             (0x00000200)
  #define CMF_GLOBAL_CFG_1_CLK_GATE_EN_MIN                             (0)
  #define CMF_GLOBAL_CFG_1_CLK_GATE_EN_MAX                             (1) // 0x00000001
  #define CMF_GLOBAL_CFG_1_CLK_GATE_EN_DEF                             (0x00000001)
  #define CMF_GLOBAL_CFG_1_CLK_GATE_EN_HSH                             (0x01096440)

  #define CMF_GLOBAL_CFG_1_FORCE_ISM_ACTIVE_OFF                        (10)
  #define CMF_GLOBAL_CFG_1_FORCE_ISM_ACTIVE_WID                        ( 1)
  #define CMF_GLOBAL_CFG_1_FORCE_ISM_ACTIVE_MSK                        (0x00000400)
  #define CMF_GLOBAL_CFG_1_FORCE_ISM_ACTIVE_MIN                        (0)
  #define CMF_GLOBAL_CFG_1_FORCE_ISM_ACTIVE_MAX                        (1) // 0x00000001
  #define CMF_GLOBAL_CFG_1_FORCE_ISM_ACTIVE_DEF                        (0x00000000)
  #define CMF_GLOBAL_CFG_1_FORCE_ISM_ACTIVE_HSH                        (0x010A6440)

  #define CMF_GLOBAL_CFG_1_BYPASS_EN_OFF                               (11)
  #define CMF_GLOBAL_CFG_1_BYPASS_EN_WID                               ( 1)
  #define CMF_GLOBAL_CFG_1_BYPASS_EN_MSK                               (0x00000800)
  #define CMF_GLOBAL_CFG_1_BYPASS_EN_MIN                               (0)
  #define CMF_GLOBAL_CFG_1_BYPASS_EN_MAX                               (1) // 0x00000001
  #define CMF_GLOBAL_CFG_1_BYPASS_EN_DEF                               (0x00000001)
  #define CMF_GLOBAL_CFG_1_BYPASS_EN_HSH                               (0x010B6440)

  #define CMF_GLOBAL_CFG_1_FAST_WAKE_BUG_FIX_DIS_OFF                   (12)
  #define CMF_GLOBAL_CFG_1_FAST_WAKE_BUG_FIX_DIS_WID                   ( 1)
  #define CMF_GLOBAL_CFG_1_FAST_WAKE_BUG_FIX_DIS_MSK                   (0x00001000)
  #define CMF_GLOBAL_CFG_1_FAST_WAKE_BUG_FIX_DIS_MIN                   (0)
  #define CMF_GLOBAL_CFG_1_FAST_WAKE_BUG_FIX_DIS_MAX                   (1) // 0x00000001
  #define CMF_GLOBAL_CFG_1_FAST_WAKE_BUG_FIX_DIS_DEF                   (0x00000000)
  #define CMF_GLOBAL_CFG_1_FAST_WAKE_BUG_FIX_DIS_HSH                   (0x010C6440)

  #define CMF_GLOBAL_CFG_1_RESERVED_OFF                                (13)
  #define CMF_GLOBAL_CFG_1_RESERVED_WID                                (19)
  #define CMF_GLOBAL_CFG_1_RESERVED_MSK                                (0xFFFFE000)
  #define CMF_GLOBAL_CFG_1_RESERVED_MIN                                (0)
  #define CMF_GLOBAL_CFG_1_RESERVED_MAX                                (524287) // 0x0007FFFF
  #define CMF_GLOBAL_CFG_1_RESERVED_DEF                                (0x00000000)
  #define CMF_GLOBAL_CFG_1_RESERVED_HSH                                (0x130D6440)

#define CMI_IOSF_SB_EP_CTRL_REG                                        (0x00006444)

  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEDEF_OFF                    ( 0)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEDEF_WID                    ( 1)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEDEF_MSK                    (0x00000001)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEDEF_MIN                    (0)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEDEF_MAX                    (1) // 0x00000001
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEDEF_DEF                    (0x00000000)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEDEF_HSH                    (0x01006444)

  #define CMI_IOSF_SB_EP_CTRL_RSVD0_OFF                                ( 1)
  #define CMI_IOSF_SB_EP_CTRL_RSVD0_WID                                ( 7)
  #define CMI_IOSF_SB_EP_CTRL_RSVD0_MSK                                (0x000000FE)
  #define CMI_IOSF_SB_EP_CTRL_RSVD0_MIN                                (0)
  #define CMI_IOSF_SB_EP_CTRL_RSVD0_MAX                                (127) // 0x0000007F
  #define CMI_IOSF_SB_EP_CTRL_RSVD0_DEF                                (0x00000000)
  #define CMI_IOSF_SB_EP_CTRL_RSVD0_HSH                                (0x07016444)

  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEN_OFF                      ( 8)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEN_WID                      ( 1)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEN_MSK                      (0x00000100)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEN_MIN                      (0)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEN_MAX                      (1) // 0x00000001
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEN_DEF                      (0x00000001)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_CLKGATEN_HSH                      (0x01086444)

  #define CMI_IOSF_SB_EP_CTRL_RSVD1_OFF                                ( 9)
  #define CMI_IOSF_SB_EP_CTRL_RSVD1_WID                                ( 7)
  #define CMI_IOSF_SB_EP_CTRL_RSVD1_MSK                                (0x0000FE00)
  #define CMI_IOSF_SB_EP_CTRL_RSVD1_MIN                                (0)
  #define CMI_IOSF_SB_EP_CTRL_RSVD1_MAX                                (127) // 0x0000007F
  #define CMI_IOSF_SB_EP_CTRL_RSVD1_DEF                                (0x00000000)
  #define CMI_IOSF_SB_EP_CTRL_RSVD1_HSH                                (0x07096444)

  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_IDLECNT_OFF                       (16)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_IDLECNT_WID                       ( 8)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_IDLECNT_MSK                       (0x00FF0000)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_IDLECNT_MIN                       (0)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_IDLECNT_MAX                       (255) // 0x000000FF
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_IDLECNT_DEF                       (0x00000010)
  #define CMI_IOSF_SB_EP_CTRL_CGCTRL_IDLECNT_HSH                       (0x08106444)

  #define CMI_IOSF_SB_EP_CTRL_RSVD2_OFF                                (24)
  #define CMI_IOSF_SB_EP_CTRL_RSVD2_WID                                ( 8)
  #define CMI_IOSF_SB_EP_CTRL_RSVD2_MSK                                (0xFF000000)
  #define CMI_IOSF_SB_EP_CTRL_RSVD2_MIN                                (0)
  #define CMI_IOSF_SB_EP_CTRL_RSVD2_MAX                                (255) // 0x000000FF
  #define CMI_IOSF_SB_EP_CTRL_RSVD2_DEF                                (0x00000000)
  #define CMI_IOSF_SB_EP_CTRL_RSVD2_HSH                                (0x08186444)

#define CLK_GATE_EN_0_REG                                              (0x00006448)

  #define CLK_GATE_EN_0_CLK_GATE_EN_OFF                                ( 0)
  #define CLK_GATE_EN_0_CLK_GATE_EN_WID                                (32)
  #define CLK_GATE_EN_0_CLK_GATE_EN_MSK                                (0xFFFFFFFF)
  #define CLK_GATE_EN_0_CLK_GATE_EN_MIN                                (0)
  #define CLK_GATE_EN_0_CLK_GATE_EN_MAX                                (4294967295) // 0xFFFFFFFF
  #define CLK_GATE_EN_0_CLK_GATE_EN_DEF                                (0xFFFFFFFF)
  #define CLK_GATE_EN_0_CLK_GATE_EN_HSH                                (0x20006448)

#define CLK_GATE_EN_1_REG                                              (0x0000644C)

  #define CLK_GATE_EN_1_CLK_GATE_EN_OFF                                ( 0)
  #define CLK_GATE_EN_1_CLK_GATE_EN_WID                                (32)
  #define CLK_GATE_EN_1_CLK_GATE_EN_MSK                                (0xFFFFFFFF)
  #define CLK_GATE_EN_1_CLK_GATE_EN_MIN                                (0)
  #define CLK_GATE_EN_1_CLK_GATE_EN_MAX                                (4294967295) // 0xFFFFFFFF
  #define CLK_GATE_EN_1_CLK_GATE_EN_DEF                                (0xFFFFFFFF)
  #define CLK_GATE_EN_1_CLK_GATE_EN_HSH                                (0x2000644C)

#define CMF_ACCUM_CTRL_REG                                             (0x00006450)

  #define CMF_ACCUM_CTRL_CMD_CLEAR_OFF                                 ( 0)
  #define CMF_ACCUM_CTRL_CMD_CLEAR_WID                                 ( 1)
  #define CMF_ACCUM_CTRL_CMD_CLEAR_MSK                                 (0x00000001)
  #define CMF_ACCUM_CTRL_CMD_CLEAR_MIN                                 (0)
  #define CMF_ACCUM_CTRL_CMD_CLEAR_MAX                                 (1) // 0x00000001
  #define CMF_ACCUM_CTRL_CMD_CLEAR_DEF                                 (0x00000000)
  #define CMF_ACCUM_CTRL_CMD_CLEAR_HSH                                 (0x01006450)

  #define CMF_ACCUM_CTRL_CMD_ENABLE_OFF                                ( 1)
  #define CMF_ACCUM_CTRL_CMD_ENABLE_WID                                ( 1)
  #define CMF_ACCUM_CTRL_CMD_ENABLE_MSK                                (0x00000002)
  #define CMF_ACCUM_CTRL_CMD_ENABLE_MIN                                (0)
  #define CMF_ACCUM_CTRL_CMD_ENABLE_MAX                                (1) // 0x00000001
  #define CMF_ACCUM_CTRL_CMD_ENABLE_DEF                                (0x00000000)
  #define CMF_ACCUM_CTRL_CMD_ENABLE_HSH                                (0x01016450)

  #define CMF_ACCUM_CTRL_CMD_FUNC_OV_OFF                               ( 2)
  #define CMF_ACCUM_CTRL_CMD_FUNC_OV_WID                               ( 1)
  #define CMF_ACCUM_CTRL_CMD_FUNC_OV_MSK                               (0x00000004)
  #define CMF_ACCUM_CTRL_CMD_FUNC_OV_MIN                               (0)
  #define CMF_ACCUM_CTRL_CMD_FUNC_OV_MAX                               (1) // 0x00000001
  #define CMF_ACCUM_CTRL_CMD_FUNC_OV_DEF                               (0x00000000)
  #define CMF_ACCUM_CTRL_CMD_FUNC_OV_HSH                               (0x01026450)

  #define CMF_ACCUM_CTRL_RESERVED_OFF                                  ( 3)
  #define CMF_ACCUM_CTRL_RESERVED_WID                                  (29)
  #define CMF_ACCUM_CTRL_RESERVED_MSK                                  (0xFFFFFFF8)
  #define CMF_ACCUM_CTRL_RESERVED_MIN                                  (0)
  #define CMF_ACCUM_CTRL_RESERVED_MAX                                  (536870911) // 0x1FFFFFFF
  #define CMF_ACCUM_CTRL_RESERVED_DEF                                  (0x00000000)
  #define CMF_ACCUM_CTRL_RESERVED_HSH                                  (0x1D036450)

#define CMF_RSVD0_REG                                                  (0x00006460)

  #define CMF_RSVD0_RESERVED_OFF                                       ( 0)
  #define CMF_RSVD0_RESERVED_WID                                       (32)
  #define CMF_RSVD0_RESERVED_MSK                                       (0xFFFFFFFF)
  #define CMF_RSVD0_RESERVED_MIN                                       (0)
  #define CMF_RSVD0_RESERVED_MAX                                       (4294967295) // 0xFFFFFFFF
  #define CMF_RSVD0_RESERVED_DEF                                       (0x00000000)
  #define CMF_RSVD0_RESERVED_HSH                                       (0x20006460)

#define CMF_RSVD1_REG                                                  (0x00006464)

  #define CMF_RSVD1_RESERVED_OFF                                       ( 0)
  #define CMF_RSVD1_RESERVED_WID                                       (32)
  #define CMF_RSVD1_RESERVED_MSK                                       (0xFFFFFFFF)
  #define CMF_RSVD1_RESERVED_MIN                                       (0)
  #define CMF_RSVD1_RESERVED_MAX                                       (4294967295) // 0xFFFFFFFF
  #define CMF_RSVD1_RESERVED_DEF                                       (0xFFFFFFFF)
  #define CMF_RSVD1_RESERVED_HSH                                       (0x20006464)

#define P_U_CODE_PG_ACCESS_POLICY_CP_REG                               (0x00006470)

  #define P_U_CODE_PG_ACCESS_POLICY_CP_SAI_MASK_OFF                    ( 0)
  #define P_U_CODE_PG_ACCESS_POLICY_CP_SAI_MASK_WID                    (64)
  #define P_U_CODE_PG_ACCESS_POLICY_CP_SAI_MASK_MSK                    (0xFFFFFFFFFFFFFFFFULL)
  #define P_U_CODE_PG_ACCESS_POLICY_CP_SAI_MASK_MIN                    (0)
  #define P_U_CODE_PG_ACCESS_POLICY_CP_SAI_MASK_MAX                    (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define P_U_CODE_PG_ACCESS_POLICY_CP_SAI_MASK_DEF                    (0x40001000208)
  #define P_U_CODE_PG_ACCESS_POLICY_CP_SAI_MASK_HSH                    (0x40006470)

#define P_U_CODE_PG_ACCESS_POLICY_WAC_REG                              (0x00006478)

  #define P_U_CODE_PG_ACCESS_POLICY_WAC_SAI_MASK_OFF                   ( 0)
  #define P_U_CODE_PG_ACCESS_POLICY_WAC_SAI_MASK_WID                   (64)
  #define P_U_CODE_PG_ACCESS_POLICY_WAC_SAI_MASK_MSK                   (0xFFFFFFFFFFFFFFFFULL)
  #define P_U_CODE_PG_ACCESS_POLICY_WAC_SAI_MASK_MIN                   (0)
  #define P_U_CODE_PG_ACCESS_POLICY_WAC_SAI_MASK_MAX                   (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define P_U_CODE_PG_ACCESS_POLICY_WAC_SAI_MASK_DEF                   (0x4000100020A)
  #define P_U_CODE_PG_ACCESS_POLICY_WAC_SAI_MASK_HSH                   (0x40006478)

#define P_U_CODE_PG_ACCESS_POLICY_RAC_REG                              (0x00006480)

  #define P_U_CODE_PG_ACCESS_POLICY_RAC_SAI_MASK_OFF                   ( 0)
  #define P_U_CODE_PG_ACCESS_POLICY_RAC_SAI_MASK_WID                   (64)
  #define P_U_CODE_PG_ACCESS_POLICY_RAC_SAI_MASK_MSK                   (0xFFFFFFFFFFFFFFFFULL)
  #define P_U_CODE_PG_ACCESS_POLICY_RAC_SAI_MASK_MIN                   (0)
  #define P_U_CODE_PG_ACCESS_POLICY_RAC_SAI_MASK_MAX                   (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define P_U_CODE_PG_ACCESS_POLICY_RAC_SAI_MASK_DEF                   (0x4000100020A)
  #define P_U_CODE_PG_ACCESS_POLICY_RAC_SAI_MASK_HSH                   (0x40006480)

#define CMF_TOPOLOGY_GLOBAL_CFG_0_REG                                  (0x00006488)

  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_2LM_1LM_OFF                    ( 0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_2LM_1LM_WID                    ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_2LM_1LM_MSK                    (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_2LM_1LM_MIN                    (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_2LM_1LM_MAX                    (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_2LM_1LM_DEF                    (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_2LM_1LM_HSH                    (0x01006488)

  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_TME_ON_OFF                     ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_TME_ON_WID                     ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_TME_ON_MSK                     (0x00000002)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_TME_ON_MIN                     (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_TME_ON_MAX                     (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_TME_ON_DEF                     (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_TME_ON_HSH                     (0x01016488)

  #define CMF_TOPOLOGY_GLOBAL_CFG_0_EDRAM_ON_OFF_CB_OFF                ( 2)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_EDRAM_ON_OFF_CB_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_EDRAM_ON_OFF_CB_MSK                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_EDRAM_ON_OFF_CB_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_EDRAM_ON_OFF_CB_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_EDRAM_ON_OFF_CB_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_EDRAM_ON_OFF_CB_HSH                (0x01026488)

  #define CMF_TOPOLOGY_GLOBAL_CFG_0_RSV_OFF                            ( 3)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_RSV_WID                            (27)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_RSV_MSK                            (0x3FFFFFF8)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_RSV_MIN                            (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_RSV_MAX                            (134217727) // 0x07FFFFFF
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_RSV_DEF                            (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_RSV_HSH                            (0x1B036488)

  #define CMF_TOPOLOGY_GLOBAL_CFG_0_CMF1_CLKEN_POK_OFF                 (30)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_CMF1_CLKEN_POK_WID                 ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_CMF1_CLKEN_POK_MSK                 (0x40000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_CMF1_CLKEN_POK_MIN                 (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_CMF1_CLKEN_POK_MAX                 (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_CMF1_CLKEN_POK_DEF                 (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_CMF1_CLKEN_POK_HSH                 (0x011E6488)

  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_EDRAM_ON_OFF                   (31)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_EDRAM_ON_WID                   ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_EDRAM_ON_MSK                   (0x80000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_EDRAM_ON_MIN                   (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_EDRAM_ON_MAX                   (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_EDRAM_ON_DEF                   (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_0_SEL_EDRAM_ON_HSH                   (0x011F6488)

#define CMF_TOPOLOGY_GLOBAL_CFG_1_REG                                  (0x0000648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID0_OFF                ( 0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID0_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID0_MSK                (0x0000001F)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID0_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID0_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID0_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID0_HSH                (0x0500648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID1_OFF                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID1_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID1_MSK                (0x000003E0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID1_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID1_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID1_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_GLOBAL_DEST_ID1_HSH                (0x0505648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_AGENT_WR_RSP_OFF                   (10)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_AGENT_WR_RSP_WID                   ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_AGENT_WR_RSP_MSK                   (0x00007C00)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_AGENT_WR_RSP_MIN                   (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_AGENT_WR_RSP_MAX                   (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_AGENT_WR_RSP_DEF                   (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_AGENT_WR_RSP_HSH                   (0x050A648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_0_OFF                         (15)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_0_WID                         ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_0_MSK                         (0x000F8000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_0_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_0_MAX                         (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_0_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_0_HSH                         (0x050F648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_MUX_2_CFG_OFF                  (20)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_MUX_2_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_MUX_2_CFG_MSK                  (0x00100000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_MUX_2_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_MUX_2_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_MUX_2_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_MUX_2_CFG_HSH                  (0x0114648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_DEMUX_2_CFG_OFF                (21)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_DEMUX_2_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_DEMUX_2_CFG_MSK                (0x00200000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_DEMUX_2_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_DEMUX_2_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_DEMUX_2_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_CPL_DEMUX_2_CFG_HSH                (0x0115648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_1_CFG_OFF                  (22)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_1_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_1_CFG_MSK                  (0x00400000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_1_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_1_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_1_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_1_CFG_HSH                  (0x0116648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_1_CFG_OFF                (23)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_1_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_1_CFG_MSK                (0x00800000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_1_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_1_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_1_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_1_CFG_HSH                (0x0117648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_0_CFG_OFF                  (24)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_0_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_0_CFG_MSK                  (0x01000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_0_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_0_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_0_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_MUX_0_CFG_HSH                  (0x0118648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_0_CFG_OFF                (25)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_0_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_0_CFG_MSK                (0x02000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_0_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_0_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_0_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_REQ_DEMUX_0_CFG_HSH                (0x0119648C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_1_OFF                         (26)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_1_WID                         ( 6)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_1_MSK                         (0xFC000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_1_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_1_MAX                         (63) // 0x0000003F
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_1_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_1_RSVD_1_HSH                         (0x061A648C)

#define CMF_TOPOLOGY_GLOBAL_CFG_2_REG                                  (0x00006490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID0_OFF                ( 0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID0_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID0_MSK                (0x0000001F)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID0_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID0_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID0_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID0_HSH                (0x05006490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID1_OFF                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID1_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID1_MSK                (0x000003E0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID1_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID1_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID1_DEF                (0x00000010)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_GLOBAL_DEST_ID1_HSH                (0x05056490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_AGENT_WR_RSP_OFF                   (10)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_AGENT_WR_RSP_WID                   ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_AGENT_WR_RSP_MSK                   (0x00007C00)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_AGENT_WR_RSP_MIN                   (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_AGENT_WR_RSP_MAX                   (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_AGENT_WR_RSP_DEF                   (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_AGENT_WR_RSP_HSH                   (0x050A6490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_0_OFF                         (15)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_0_WID                         ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_0_MSK                         (0x000F8000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_0_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_0_MAX                         (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_0_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_0_HSH                         (0x050F6490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_MUX_2_CFG_OFF                  (20)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_MUX_2_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_MUX_2_CFG_MSK                  (0x00100000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_MUX_2_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_MUX_2_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_MUX_2_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_MUX_2_CFG_HSH                  (0x01146490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_DEMUX_2_CFG_OFF                (21)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_DEMUX_2_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_DEMUX_2_CFG_MSK                (0x00200000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_DEMUX_2_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_DEMUX_2_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_DEMUX_2_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_CPL_DEMUX_2_CFG_HSH                (0x01156490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_1_CFG_OFF                  (22)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_1_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_1_CFG_MSK                  (0x00400000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_1_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_1_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_1_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_1_CFG_HSH                  (0x01166490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_1_CFG_OFF                (23)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_1_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_1_CFG_MSK                (0x00800000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_1_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_1_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_1_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_1_CFG_HSH                (0x01176490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_0_CFG_OFF                  (24)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_0_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_0_CFG_MSK                  (0x01000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_0_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_0_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_0_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_MUX_0_CFG_HSH                  (0x01186490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_0_CFG_OFF                (25)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_0_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_0_CFG_MSK                (0x02000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_0_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_0_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_0_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_REQ_DEMUX_0_CFG_HSH                (0x01196490)

  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_1_OFF                         (26)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_1_WID                         ( 6)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_1_MSK                         (0xFC000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_1_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_1_MAX                         (63) // 0x0000003F
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_1_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_2_RSVD_1_HSH                         (0x061A6490)

#define CMF_TOPOLOGY_GLOBAL_CFG_3_REG                                  (0x00006494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID0_OFF                ( 0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID0_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID0_MSK                (0x0000001F)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID0_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID0_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID0_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID0_HSH                (0x05006494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID1_OFF                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID1_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID1_MSK                (0x000003E0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID1_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID1_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID1_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_GLOBAL_DEST_ID1_HSH                (0x05056494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_AGENT_WR_RSP_OFF                   (10)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_AGENT_WR_RSP_WID                   ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_AGENT_WR_RSP_MSK                   (0x00007C00)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_AGENT_WR_RSP_MIN                   (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_AGENT_WR_RSP_MAX                   (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_AGENT_WR_RSP_DEF                   (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_AGENT_WR_RSP_HSH                   (0x050A6494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_0_OFF                         (15)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_0_WID                         ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_0_MSK                         (0x000F8000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_0_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_0_MAX                         (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_0_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_0_HSH                         (0x050F6494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_MUX_2_CFG_OFF                  (20)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_MUX_2_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_MUX_2_CFG_MSK                  (0x00100000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_MUX_2_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_MUX_2_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_MUX_2_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_MUX_2_CFG_HSH                  (0x01146494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_DEMUX_2_CFG_OFF                (21)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_DEMUX_2_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_DEMUX_2_CFG_MSK                (0x00200000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_DEMUX_2_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_DEMUX_2_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_DEMUX_2_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_CPL_DEMUX_2_CFG_HSH                (0x01156494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_1_CFG_OFF                  (22)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_1_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_1_CFG_MSK                  (0x00400000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_1_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_1_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_1_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_1_CFG_HSH                  (0x01166494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_1_CFG_OFF                (23)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_1_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_1_CFG_MSK                (0x00800000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_1_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_1_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_1_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_1_CFG_HSH                (0x01176494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_0_CFG_OFF                  (24)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_0_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_0_CFG_MSK                  (0x01000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_0_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_0_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_0_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_MUX_0_CFG_HSH                  (0x01186494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_0_CFG_OFF                (25)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_0_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_0_CFG_MSK                (0x02000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_0_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_0_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_0_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_REQ_DEMUX_0_CFG_HSH                (0x01196494)

  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_1_OFF                         (26)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_1_WID                         ( 6)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_1_MSK                         (0xFC000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_1_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_1_MAX                         (63) // 0x0000003F
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_1_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_3_RSVD_1_HSH                         (0x061A6494)

#define CMF_TOPOLOGY_GLOBAL_CFG_4_REG                                  (0x00006498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID0_OFF                ( 0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID0_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID0_MSK                (0x0000001F)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID0_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID0_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID0_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID0_HSH                (0x05006498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID1_OFF                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID1_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID1_MSK                (0x000003E0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID1_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID1_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID1_DEF                (0x00000010)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_GLOBAL_DEST_ID1_HSH                (0x05056498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_AGENT_WR_RSP_OFF                   (10)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_AGENT_WR_RSP_WID                   ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_AGENT_WR_RSP_MSK                   (0x00007C00)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_AGENT_WR_RSP_MIN                   (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_AGENT_WR_RSP_MAX                   (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_AGENT_WR_RSP_DEF                   (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_AGENT_WR_RSP_HSH                   (0x050A6498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_0_OFF                         (15)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_0_WID                         ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_0_MSK                         (0x000F8000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_0_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_0_MAX                         (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_0_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_0_HSH                         (0x050F6498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_MUX_2_CFG_OFF                  (20)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_MUX_2_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_MUX_2_CFG_MSK                  (0x00100000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_MUX_2_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_MUX_2_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_MUX_2_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_MUX_2_CFG_HSH                  (0x01146498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_DEMUX_2_CFG_OFF                (21)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_DEMUX_2_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_DEMUX_2_CFG_MSK                (0x00200000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_DEMUX_2_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_DEMUX_2_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_DEMUX_2_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_CPL_DEMUX_2_CFG_HSH                (0x01156498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_1_CFG_OFF                  (22)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_1_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_1_CFG_MSK                  (0x00400000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_1_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_1_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_1_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_1_CFG_HSH                  (0x01166498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_1_CFG_OFF                (23)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_1_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_1_CFG_MSK                (0x00800000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_1_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_1_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_1_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_1_CFG_HSH                (0x01176498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_0_CFG_OFF                  (24)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_0_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_0_CFG_MSK                  (0x01000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_0_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_0_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_0_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_MUX_0_CFG_HSH                  (0x01186498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_0_CFG_OFF                (25)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_0_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_0_CFG_MSK                (0x02000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_0_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_0_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_0_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_REQ_DEMUX_0_CFG_HSH                (0x01196498)

  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_1_OFF                         (26)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_1_WID                         ( 6)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_1_MSK                         (0xFC000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_1_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_1_MAX                         (63) // 0x0000003F
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_1_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_4_RSVD_1_HSH                         (0x061A6498)

#define CMF_TOPOLOGY_GLOBAL_CFG_5_REG                                  (0x0000649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID0_OFF                ( 0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID0_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID0_MSK                (0x0000001F)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID0_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID0_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID0_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID0_HSH                (0x0500649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID1_OFF                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID1_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID1_MSK                (0x000003E0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID1_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID1_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID1_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_GLOBAL_DEST_ID1_HSH                (0x0505649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_AGENT_WR_RSP_OFF                   (10)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_AGENT_WR_RSP_WID                   ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_AGENT_WR_RSP_MSK                   (0x00007C00)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_AGENT_WR_RSP_MIN                   (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_AGENT_WR_RSP_MAX                   (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_AGENT_WR_RSP_DEF                   (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_AGENT_WR_RSP_HSH                   (0x050A649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_0_OFF                         (15)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_0_WID                         ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_0_MSK                         (0x000F8000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_0_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_0_MAX                         (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_0_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_0_HSH                         (0x050F649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_MUX_2_CFG_OFF                  (20)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_MUX_2_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_MUX_2_CFG_MSK                  (0x00100000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_MUX_2_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_MUX_2_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_MUX_2_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_MUX_2_CFG_HSH                  (0x0114649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_DEMUX_2_CFG_OFF                (21)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_DEMUX_2_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_DEMUX_2_CFG_MSK                (0x00200000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_DEMUX_2_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_DEMUX_2_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_DEMUX_2_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_CPL_DEMUX_2_CFG_HSH                (0x0115649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_1_CFG_OFF                  (22)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_1_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_1_CFG_MSK                  (0x00400000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_1_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_1_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_1_CFG_DEF                  (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_1_CFG_HSH                  (0x0116649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_1_CFG_OFF                (23)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_1_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_1_CFG_MSK                (0x00800000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_1_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_1_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_1_CFG_DEF                (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_1_CFG_HSH                (0x0117649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_0_CFG_OFF                  (24)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_0_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_0_CFG_MSK                  (0x01000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_0_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_0_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_0_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_MUX_0_CFG_HSH                  (0x0118649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_0_CFG_OFF                (25)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_0_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_0_CFG_MSK                (0x02000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_0_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_0_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_0_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_REQ_DEMUX_0_CFG_HSH                (0x0119649C)

  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_1_OFF                         (26)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_1_WID                         ( 6)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_1_MSK                         (0xFC000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_1_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_1_MAX                         (63) // 0x0000003F
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_1_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_5_RSVD_1_HSH                         (0x061A649C)

#define CMF_TOPOLOGY_GLOBAL_CFG_6_REG                                  (0x000064A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID0_OFF                ( 0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID0_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID0_MSK                (0x0000001F)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID0_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID0_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID0_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID0_HSH                (0x050064A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID1_OFF                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID1_WID                ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID1_MSK                (0x000003E0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID1_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID1_MAX                (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID1_DEF                (0x00000004)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_GLOBAL_DEST_ID1_HSH                (0x050564A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_AGENT_WR_RSP_OFF                   (10)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_AGENT_WR_RSP_WID                   ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_AGENT_WR_RSP_MSK                   (0x00007C00)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_AGENT_WR_RSP_MIN                   (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_AGENT_WR_RSP_MAX                   (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_AGENT_WR_RSP_DEF                   (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_AGENT_WR_RSP_HSH                   (0x050A64A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_0_OFF                         (15)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_0_WID                         ( 5)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_0_MSK                         (0x000F8000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_0_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_0_MAX                         (31) // 0x0000001F
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_0_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_0_HSH                         (0x050F64A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_MUX_2_CFG_OFF                  (20)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_MUX_2_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_MUX_2_CFG_MSK                  (0x00100000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_MUX_2_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_MUX_2_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_MUX_2_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_MUX_2_CFG_HSH                  (0x011464A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_DEMUX_2_CFG_OFF                (21)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_DEMUX_2_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_DEMUX_2_CFG_MSK                (0x00200000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_DEMUX_2_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_DEMUX_2_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_DEMUX_2_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_CPL_DEMUX_2_CFG_HSH                (0x011564A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_1_CFG_OFF                  (22)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_1_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_1_CFG_MSK                  (0x00400000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_1_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_1_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_1_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_1_CFG_HSH                  (0x011664A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_1_CFG_OFF                (23)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_1_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_1_CFG_MSK                (0x00800000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_1_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_1_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_1_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_1_CFG_HSH                (0x011764A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_0_CFG_OFF                  (24)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_0_CFG_WID                  ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_0_CFG_MSK                  (0x01000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_0_CFG_MIN                  (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_0_CFG_MAX                  (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_0_CFG_DEF                  (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_MUX_0_CFG_HSH                  (0x011864A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_0_CFG_OFF                (25)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_0_CFG_WID                ( 1)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_0_CFG_MSK                (0x02000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_0_CFG_MIN                (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_0_CFG_MAX                (1) // 0x00000001
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_0_CFG_DEF                (0x00000001)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_REQ_DEMUX_0_CFG_HSH                (0x011964A0)

  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_1_OFF                         (26)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_1_WID                         ( 6)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_1_MSK                         (0xFC000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_1_MIN                         (0)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_1_MAX                         (63) // 0x0000003F
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_1_DEF                         (0x00000000)
  #define CMF_TOPOLOGY_GLOBAL_CFG_6_RSVD_1_HSH                         (0x061A64A0)

#define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REG                      (0x000064D0)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_HSH   (0x040064D0)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_HSH       (0x030464D0)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_HSH (0x010764D0)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_HSH   (0x040864D0)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C64D0)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_DEF  (0x00000002)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_HSH  (0x081064D0)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_DEF  (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_HSH  (0x081864D0)

#define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REG                      (0x000064D4)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_HSH   (0x040064D4)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_HSH       (0x030464D4)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_HSH (0x010764D4)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_HSH   (0x040864D4)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C64D4)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_DEF  (0x00000002)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_HSH  (0x081064D4)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_DEF  (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_HSH  (0x081864D4)

#define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REG                      (0x000064D8)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_HSH   (0x040064D8)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_HSH       (0x030464D8)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_HSH (0x010764D8)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_HSH   (0x040864D8)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C64D8)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_HSH  (0x081064D8)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_HSH  (0x081864D8)

#define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REG                      (0x000064DC)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_HSH   (0x040064DC)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_HSH       (0x030464DC)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_HSH (0x010764DC)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_HSH   (0x040864DC)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C64DC)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_HSH  (0x081064DC)

  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_HSH  (0x081864DC)

#define REQUEST_PORT_0_REQ_CONFIG_1_REG                                (0x000064E0)

  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_OFF            ( 0)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MSK            (0x000000FF)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_DEF            (0x00000004)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_HSH            (0x080064E0)

  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_OFF            ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MSK            (0x0000FF00)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_DEF            (0x00000006)
  #define REQUEST_PORT_0_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_HSH            (0x080864E0)

  #define REQUEST_PORT_0_REQ_CONFIG_1_RESERVED1_OFF                    (16)
  #define REQUEST_PORT_0_REQ_CONFIG_1_RESERVED1_WID                    (16)
  #define REQUEST_PORT_0_REQ_CONFIG_1_RESERVED1_MSK                    (0xFFFF0000)
  #define REQUEST_PORT_0_REQ_CONFIG_1_RESERVED1_MIN                    (0)
  #define REQUEST_PORT_0_REQ_CONFIG_1_RESERVED1_MAX                    (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_REQ_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define REQUEST_PORT_0_REQ_CONFIG_1_RESERVED1_HSH                    (0x101064E0)

#define REQUEST_PORT_0_STALL_REG                                       (0x000064E4)

  #define REQUEST_PORT_0_STALL_REQ_STALL_OFF                           ( 0)
  #define REQUEST_PORT_0_STALL_REQ_STALL_WID                           ( 1)
  #define REQUEST_PORT_0_STALL_REQ_STALL_MSK                           (0x00000001)
  #define REQUEST_PORT_0_STALL_REQ_STALL_MIN                           (0)
  #define REQUEST_PORT_0_STALL_REQ_STALL_MAX                           (1) // 0x00000001
  #define REQUEST_PORT_0_STALL_REQ_STALL_DEF                           (0x00000000)
  #define REQUEST_PORT_0_STALL_REQ_STALL_HSH                           (0x010064E4)

  #define REQUEST_PORT_0_STALL_RSVD0_OFF                               ( 1)
  #define REQUEST_PORT_0_STALL_RSVD0_WID                               ( 4)
  #define REQUEST_PORT_0_STALL_RSVD0_MSK                               (0x0000001E)
  #define REQUEST_PORT_0_STALL_RSVD0_MIN                               (0)
  #define REQUEST_PORT_0_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define REQUEST_PORT_0_STALL_RSVD0_DEF                               (0x00000000)
  #define REQUEST_PORT_0_STALL_RSVD0_HSH                               (0x040164E4)

  #define REQUEST_PORT_0_STALL_RSVD1_OFF                               ( 5)
  #define REQUEST_PORT_0_STALL_RSVD1_WID                               ( 3)
  #define REQUEST_PORT_0_STALL_RSVD1_MSK                               (0x000000E0)
  #define REQUEST_PORT_0_STALL_RSVD1_MIN                               (0)
  #define REQUEST_PORT_0_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define REQUEST_PORT_0_STALL_RSVD1_DEF                               (0x00000000)
  #define REQUEST_PORT_0_STALL_RSVD1_HSH                               (0x030564E4)

  #define REQUEST_PORT_0_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define REQUEST_PORT_0_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define REQUEST_PORT_0_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define REQUEST_PORT_0_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define REQUEST_PORT_0_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define REQUEST_PORT_0_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x100864E4)

#define REQUEST_PORT_0_RESERVED_0_REG                                  (0x000064E8)

  #define REQUEST_PORT_0_RESERVED_0_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_0_RESERVED_0_RESERVED_WID                       (32)
  #define REQUEST_PORT_0_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_0_RESERVED_0_RESERVED_MIN                       (0)
  #define REQUEST_PORT_0_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_0_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_0_RESERVED_0_RESERVED_HSH                       (0x200064E8)

#define REQUEST_PORT_0_RESERVED_1_REG                                  (0x000064EC)

  #define REQUEST_PORT_0_RESERVED_1_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_0_RESERVED_1_RESERVED_WID                       (32)
  #define REQUEST_PORT_0_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_0_RESERVED_1_RESERVED_MIN                       (0)
  #define REQUEST_PORT_0_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_0_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_0_RESERVED_1_RESERVED_HSH                       (0x200064EC)

#define REQUEST_PORT_0_RESERVED_2_REG                                  (0x000064F0)

  #define REQUEST_PORT_0_RESERVED_2_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_0_RESERVED_2_RESERVED_WID                       (32)
  #define REQUEST_PORT_0_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_0_RESERVED_2_RESERVED_MIN                       (0)
  #define REQUEST_PORT_0_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_0_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_0_RESERVED_2_RESERVED_HSH                       (0x200064F0)

#define REQUEST_PORT_0_ACCUM_REQ_IN_REG                                (0x000064F4)

  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_CMD_SUM_OFF                  ( 0)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_CMD_SUM_WID                  (16)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_CMD_SUM_MSK                  (0x0000FFFF)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_CMD_SUM_MIN                  (0)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_CMD_SUM_DEF                  (0x00000000)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_CMD_SUM_HSH                  (0x100064F4)

  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_DATA_SUM_OFF                 (16)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_DATA_SUM_WID                 (16)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_DATA_SUM_MSK                 (0xFFFF0000)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_DATA_SUM_MIN                 (0)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_DATA_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_DATA_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_0_ACCUM_REQ_IN_REQ_DATA_SUM_HSH                 (0x101064F4)

#define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_REG                            (0x000064F8)

  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_OFF           ( 0)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_WID           (16)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MSK           (0x0000FFFF)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MIN           (0)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MAX           (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_DEF           (0x00000000)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_HSH           (0x100064F8)

  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_OFF          (16)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_WID          (16)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MSK          (0xFFFF0000)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MIN          (0)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MAX          (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_DEF          (0x00000000)
  #define REQUEST_PORT_0_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_HSH          (0x101064F8)

#define REQUEST_PORT_0_ACCUM_RSP_OUT_REG                               (0x000064FC)

  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSP_CMD_SUM_OFF                 ( 0)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSP_CMD_SUM_WID                 (16)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSP_CMD_SUM_MSK                 (0x0000FFFF)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSP_CMD_SUM_MIN                 (0)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSP_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSP_CMD_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSP_CMD_SUM_HSH                 (0x100064FC)

  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSVD_OFF                        (16)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSVD_WID                        (16)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSVD_MSK                        (0xFFFF0000)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSVD_MIN                        (0)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSVD_MAX                        (65535) // 0x0000FFFF
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSVD_DEF                        (0x00000000)
  #define REQUEST_PORT_0_ACCUM_RSP_OUT_RSVD_HSH                        (0x101064FC)

#define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REG                      (0x00006500)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_HSH   (0x04006500)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_HSH       (0x03046500)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076500)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_HSH   (0x04086500)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C6500)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_DEF  (0x00000002)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_HSH  (0x08106500)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_DEF  (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_HSH  (0x08186500)

#define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REG                      (0x00006504)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_HSH   (0x04006504)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_HSH       (0x03046504)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076504)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_HSH   (0x04086504)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C6504)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_HSH  (0x08106504)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_HSH  (0x08186504)

#define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REG                      (0x00006508)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_HSH   (0x04006508)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_HSH       (0x03046508)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076508)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_HSH   (0x04086508)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C6508)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_HSH  (0x08106508)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_HSH  (0x08186508)

#define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REG                      (0x0000650C)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_HSH   (0x0400650C)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_HSH       (0x0304650C)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_HSH (0x0107650C)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_HSH   (0x0408650C)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C650C)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_DEF  (0x00000002)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_HSH  (0x0810650C)

  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_DEF  (0x00000003)
  #define REQUEST_PORT_1_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_HSH  (0x0818650C)

#define REQUEST_PORT_1_REQ_CONFIG_1_REG                                (0x00006510)

  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_OFF            ( 0)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MSK            (0x000000FF)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_DEF            (0x00000004)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_HSH            (0x08006510)

  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_OFF            ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MSK            (0x0000FF00)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_DEF            (0x00000006)
  #define REQUEST_PORT_1_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_HSH            (0x08086510)

  #define REQUEST_PORT_1_REQ_CONFIG_1_RESERVED1_OFF                    (16)
  #define REQUEST_PORT_1_REQ_CONFIG_1_RESERVED1_WID                    (16)
  #define REQUEST_PORT_1_REQ_CONFIG_1_RESERVED1_MSK                    (0xFFFF0000)
  #define REQUEST_PORT_1_REQ_CONFIG_1_RESERVED1_MIN                    (0)
  #define REQUEST_PORT_1_REQ_CONFIG_1_RESERVED1_MAX                    (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_REQ_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define REQUEST_PORT_1_REQ_CONFIG_1_RESERVED1_HSH                    (0x10106510)

#define REQUEST_PORT_1_STALL_REG                                       (0x00006514)

  #define REQUEST_PORT_1_STALL_REQ_STALL_OFF                           ( 0)
  #define REQUEST_PORT_1_STALL_REQ_STALL_WID                           ( 1)
  #define REQUEST_PORT_1_STALL_REQ_STALL_MSK                           (0x00000001)
  #define REQUEST_PORT_1_STALL_REQ_STALL_MIN                           (0)
  #define REQUEST_PORT_1_STALL_REQ_STALL_MAX                           (1) // 0x00000001
  #define REQUEST_PORT_1_STALL_REQ_STALL_DEF                           (0x00000000)
  #define REQUEST_PORT_1_STALL_REQ_STALL_HSH                           (0x01006514)

  #define REQUEST_PORT_1_STALL_RSVD0_OFF                               ( 1)
  #define REQUEST_PORT_1_STALL_RSVD0_WID                               ( 4)
  #define REQUEST_PORT_1_STALL_RSVD0_MSK                               (0x0000001E)
  #define REQUEST_PORT_1_STALL_RSVD0_MIN                               (0)
  #define REQUEST_PORT_1_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define REQUEST_PORT_1_STALL_RSVD0_DEF                               (0x00000000)
  #define REQUEST_PORT_1_STALL_RSVD0_HSH                               (0x04016514)

  #define REQUEST_PORT_1_STALL_RSVD1_OFF                               ( 5)
  #define REQUEST_PORT_1_STALL_RSVD1_WID                               ( 3)
  #define REQUEST_PORT_1_STALL_RSVD1_MSK                               (0x000000E0)
  #define REQUEST_PORT_1_STALL_RSVD1_MIN                               (0)
  #define REQUEST_PORT_1_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define REQUEST_PORT_1_STALL_RSVD1_DEF                               (0x00000000)
  #define REQUEST_PORT_1_STALL_RSVD1_HSH                               (0x03056514)

  #define REQUEST_PORT_1_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define REQUEST_PORT_1_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define REQUEST_PORT_1_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define REQUEST_PORT_1_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define REQUEST_PORT_1_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define REQUEST_PORT_1_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x10086514)

#define REQUEST_PORT_1_RESERVED_0_REG                                  (0x00006518)

  #define REQUEST_PORT_1_RESERVED_0_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_1_RESERVED_0_RESERVED_WID                       (32)
  #define REQUEST_PORT_1_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_1_RESERVED_0_RESERVED_MIN                       (0)
  #define REQUEST_PORT_1_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_1_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_1_RESERVED_0_RESERVED_HSH                       (0x20006518)

#define REQUEST_PORT_1_RESERVED_1_REG                                  (0x0000651C)

  #define REQUEST_PORT_1_RESERVED_1_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_1_RESERVED_1_RESERVED_WID                       (32)
  #define REQUEST_PORT_1_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_1_RESERVED_1_RESERVED_MIN                       (0)
  #define REQUEST_PORT_1_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_1_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_1_RESERVED_1_RESERVED_HSH                       (0x2000651C)

#define REQUEST_PORT_1_RESERVED_2_REG                                  (0x00006520)

  #define REQUEST_PORT_1_RESERVED_2_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_1_RESERVED_2_RESERVED_WID                       (32)
  #define REQUEST_PORT_1_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_1_RESERVED_2_RESERVED_MIN                       (0)
  #define REQUEST_PORT_1_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_1_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_1_RESERVED_2_RESERVED_HSH                       (0x20006520)

#define REQUEST_PORT_1_ACCUM_REQ_IN_REG                                (0x00006524)

  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_CMD_SUM_OFF                  ( 0)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_CMD_SUM_WID                  (16)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_CMD_SUM_MSK                  (0x0000FFFF)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_CMD_SUM_MIN                  (0)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_CMD_SUM_DEF                  (0x00000000)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_CMD_SUM_HSH                  (0x10006524)

  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_DATA_SUM_OFF                 (16)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_DATA_SUM_WID                 (16)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_DATA_SUM_MSK                 (0xFFFF0000)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_DATA_SUM_MIN                 (0)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_DATA_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_DATA_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_1_ACCUM_REQ_IN_REQ_DATA_SUM_HSH                 (0x10106524)

#define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_REG                            (0x00006528)

  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_OFF           ( 0)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_WID           (16)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MSK           (0x0000FFFF)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MIN           (0)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MAX           (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_DEF           (0x00000000)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_HSH           (0x10006528)

  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_OFF          (16)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_WID          (16)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MSK          (0xFFFF0000)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MIN          (0)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MAX          (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_DEF          (0x00000000)
  #define REQUEST_PORT_1_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_HSH          (0x10106528)

#define REQUEST_PORT_1_ACCUM_RSP_OUT_REG                               (0x0000652C)

  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSP_CMD_SUM_OFF                 ( 0)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSP_CMD_SUM_WID                 (16)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSP_CMD_SUM_MSK                 (0x0000FFFF)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSP_CMD_SUM_MIN                 (0)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSP_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSP_CMD_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSP_CMD_SUM_HSH                 (0x1000652C)

  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSVD_OFF                        (16)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSVD_WID                        (16)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSVD_MSK                        (0xFFFF0000)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSVD_MIN                        (0)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSVD_MAX                        (65535) // 0x0000FFFF
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSVD_DEF                        (0x00000000)
  #define REQUEST_PORT_1_ACCUM_RSP_OUT_RSVD_HSH                        (0x1010652C)

#define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REG                      (0x00006530)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_HSH   (0x04006530)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_HSH       (0x03046530)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076530)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_HSH   (0x04086530)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C6530)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_DEF  (0x00000002)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_HSH  (0x08106530)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_DEF  (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_HSH  (0x08186530)

#define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REG                      (0x00006534)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_HSH   (0x04006534)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_HSH       (0x03046534)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076534)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_HSH   (0x04086534)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C6534)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_HSH  (0x08106534)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_HSH  (0x08186534)

#define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REG                      (0x00006538)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_HSH   (0x04006538)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_HSH       (0x03046538)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076538)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_HSH   (0x04086538)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C6538)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_HSH  (0x08106538)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_HSH  (0x08186538)

#define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REG                      (0x0000653C)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_HSH   (0x0400653C)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_HSH       (0x0304653C)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_HSH (0x0107653C)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_HSH   (0x0408653C)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C653C)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_HSH  (0x0810653C)

  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_HSH  (0x0818653C)

#define REQUEST_PORT_2_REQ_CONFIG_1_REG                                (0x00006540)

  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_OFF            ( 0)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MSK            (0x000000FF)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_DEF            (0x00000002)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_HSH            (0x08006540)

  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_OFF            ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MSK            (0x0000FF00)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_DEF            (0x00000003)
  #define REQUEST_PORT_2_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_HSH            (0x08086540)

  #define REQUEST_PORT_2_REQ_CONFIG_1_RESERVED1_OFF                    (16)
  #define REQUEST_PORT_2_REQ_CONFIG_1_RESERVED1_WID                    (16)
  #define REQUEST_PORT_2_REQ_CONFIG_1_RESERVED1_MSK                    (0xFFFF0000)
  #define REQUEST_PORT_2_REQ_CONFIG_1_RESERVED1_MIN                    (0)
  #define REQUEST_PORT_2_REQ_CONFIG_1_RESERVED1_MAX                    (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_REQ_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define REQUEST_PORT_2_REQ_CONFIG_1_RESERVED1_HSH                    (0x10106540)

#define REQUEST_PORT_2_STALL_REG                                       (0x00006544)

  #define REQUEST_PORT_2_STALL_REQ_STALL_OFF                           ( 0)
  #define REQUEST_PORT_2_STALL_REQ_STALL_WID                           ( 1)
  #define REQUEST_PORT_2_STALL_REQ_STALL_MSK                           (0x00000001)
  #define REQUEST_PORT_2_STALL_REQ_STALL_MIN                           (0)
  #define REQUEST_PORT_2_STALL_REQ_STALL_MAX                           (1) // 0x00000001
  #define REQUEST_PORT_2_STALL_REQ_STALL_DEF                           (0x00000000)
  #define REQUEST_PORT_2_STALL_REQ_STALL_HSH                           (0x01006544)

  #define REQUEST_PORT_2_STALL_RSVD0_OFF                               ( 1)
  #define REQUEST_PORT_2_STALL_RSVD0_WID                               ( 4)
  #define REQUEST_PORT_2_STALL_RSVD0_MSK                               (0x0000001E)
  #define REQUEST_PORT_2_STALL_RSVD0_MIN                               (0)
  #define REQUEST_PORT_2_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define REQUEST_PORT_2_STALL_RSVD0_DEF                               (0x00000000)
  #define REQUEST_PORT_2_STALL_RSVD0_HSH                               (0x04016544)

  #define REQUEST_PORT_2_STALL_RSVD1_OFF                               ( 5)
  #define REQUEST_PORT_2_STALL_RSVD1_WID                               ( 3)
  #define REQUEST_PORT_2_STALL_RSVD1_MSK                               (0x000000E0)
  #define REQUEST_PORT_2_STALL_RSVD1_MIN                               (0)
  #define REQUEST_PORT_2_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define REQUEST_PORT_2_STALL_RSVD1_DEF                               (0x00000000)
  #define REQUEST_PORT_2_STALL_RSVD1_HSH                               (0x03056544)

  #define REQUEST_PORT_2_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define REQUEST_PORT_2_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define REQUEST_PORT_2_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define REQUEST_PORT_2_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define REQUEST_PORT_2_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define REQUEST_PORT_2_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x10086544)

#define REQUEST_PORT_2_RESERVED_0_REG                                  (0x00006548)

  #define REQUEST_PORT_2_RESERVED_0_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_2_RESERVED_0_RESERVED_WID                       (32)
  #define REQUEST_PORT_2_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_2_RESERVED_0_RESERVED_MIN                       (0)
  #define REQUEST_PORT_2_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_2_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_2_RESERVED_0_RESERVED_HSH                       (0x20006548)

#define REQUEST_PORT_2_RESERVED_1_REG                                  (0x0000654C)

  #define REQUEST_PORT_2_RESERVED_1_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_2_RESERVED_1_RESERVED_WID                       (32)
  #define REQUEST_PORT_2_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_2_RESERVED_1_RESERVED_MIN                       (0)
  #define REQUEST_PORT_2_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_2_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_2_RESERVED_1_RESERVED_HSH                       (0x2000654C)

#define REQUEST_PORT_2_RESERVED_2_REG                                  (0x00006550)

  #define REQUEST_PORT_2_RESERVED_2_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_2_RESERVED_2_RESERVED_WID                       (32)
  #define REQUEST_PORT_2_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_2_RESERVED_2_RESERVED_MIN                       (0)
  #define REQUEST_PORT_2_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_2_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_2_RESERVED_2_RESERVED_HSH                       (0x20006550)

#define REQUEST_PORT_2_ACCUM_REQ_IN_REG                                (0x00006554)

  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_CMD_SUM_OFF                  ( 0)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_CMD_SUM_WID                  (16)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_CMD_SUM_MSK                  (0x0000FFFF)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_CMD_SUM_MIN                  (0)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_CMD_SUM_DEF                  (0x00000000)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_CMD_SUM_HSH                  (0x10006554)

  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_DATA_SUM_OFF                 (16)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_DATA_SUM_WID                 (16)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_DATA_SUM_MSK                 (0xFFFF0000)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_DATA_SUM_MIN                 (0)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_DATA_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_DATA_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_2_ACCUM_REQ_IN_REQ_DATA_SUM_HSH                 (0x10106554)

#define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_REG                            (0x00006558)

  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_OFF           ( 0)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_WID           (16)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MSK           (0x0000FFFF)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MIN           (0)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MAX           (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_DEF           (0x00000000)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_HSH           (0x10006558)

  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_OFF          (16)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_WID          (16)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MSK          (0xFFFF0000)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MIN          (0)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MAX          (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_DEF          (0x00000000)
  #define REQUEST_PORT_2_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_HSH          (0x10106558)

#define REQUEST_PORT_2_ACCUM_RSP_OUT_REG                               (0x0000655C)

  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSP_CMD_SUM_OFF                 ( 0)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSP_CMD_SUM_WID                 (16)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSP_CMD_SUM_MSK                 (0x0000FFFF)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSP_CMD_SUM_MIN                 (0)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSP_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSP_CMD_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSP_CMD_SUM_HSH                 (0x1000655C)

  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSVD_OFF                        (16)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSVD_WID                        (16)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSVD_MSK                        (0xFFFF0000)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSVD_MIN                        (0)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSVD_MAX                        (65535) // 0x0000FFFF
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSVD_DEF                        (0x00000000)
  #define REQUEST_PORT_2_ACCUM_RSP_OUT_RSVD_HSH                        (0x1010655C)

#define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REG                      (0x00006560)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_HSH   (0x04006560)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_HSH       (0x03046560)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076560)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_HSH   (0x04086560)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C6560)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_HSH  (0x08106560)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_HSH  (0x08186560)

#define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REG                      (0x00006564)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_HSH   (0x04006564)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_HSH       (0x03046564)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076564)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_HSH   (0x04086564)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C6564)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_HSH  (0x08106564)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_HSH  (0x08186564)

#define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REG                      (0x00006568)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_HSH   (0x04006568)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_HSH       (0x03046568)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076568)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_HSH   (0x04086568)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C6568)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_HSH  (0x08106568)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_HSH  (0x08186568)

#define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REG                      (0x0000656C)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_HSH   (0x0400656C)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_HSH       (0x0304656C)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_HSH (0x0107656C)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_HSH   (0x0408656C)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C656C)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_HSH  (0x0810656C)

  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_HSH  (0x0818656C)

#define REQUEST_PORT_3_REQ_CONFIG_1_REG                                (0x00006570)

  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_OFF            ( 0)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MSK            (0x000000FF)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_DEF            (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_HSH            (0x08006570)

  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_OFF            ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MSK            (0x0000FF00)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_DEF            (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_HSH            (0x08086570)

  #define REQUEST_PORT_3_REQ_CONFIG_1_RESERVED1_OFF                    (16)
  #define REQUEST_PORT_3_REQ_CONFIG_1_RESERVED1_WID                    (16)
  #define REQUEST_PORT_3_REQ_CONFIG_1_RESERVED1_MSK                    (0xFFFF0000)
  #define REQUEST_PORT_3_REQ_CONFIG_1_RESERVED1_MIN                    (0)
  #define REQUEST_PORT_3_REQ_CONFIG_1_RESERVED1_MAX                    (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_REQ_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define REQUEST_PORT_3_REQ_CONFIG_1_RESERVED1_HSH                    (0x10106570)

#define REQUEST_PORT_3_STALL_REG                                       (0x00006574)

  #define REQUEST_PORT_3_STALL_REQ_STALL_OFF                           ( 0)
  #define REQUEST_PORT_3_STALL_REQ_STALL_WID                           ( 1)
  #define REQUEST_PORT_3_STALL_REQ_STALL_MSK                           (0x00000001)
  #define REQUEST_PORT_3_STALL_REQ_STALL_MIN                           (0)
  #define REQUEST_PORT_3_STALL_REQ_STALL_MAX                           (1) // 0x00000001
  #define REQUEST_PORT_3_STALL_REQ_STALL_DEF                           (0x00000000)
  #define REQUEST_PORT_3_STALL_REQ_STALL_HSH                           (0x01006574)

  #define REQUEST_PORT_3_STALL_RSVD0_OFF                               ( 1)
  #define REQUEST_PORT_3_STALL_RSVD0_WID                               ( 4)
  #define REQUEST_PORT_3_STALL_RSVD0_MSK                               (0x0000001E)
  #define REQUEST_PORT_3_STALL_RSVD0_MIN                               (0)
  #define REQUEST_PORT_3_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define REQUEST_PORT_3_STALL_RSVD0_DEF                               (0x00000000)
  #define REQUEST_PORT_3_STALL_RSVD0_HSH                               (0x04016574)

  #define REQUEST_PORT_3_STALL_RSVD1_OFF                               ( 5)
  #define REQUEST_PORT_3_STALL_RSVD1_WID                               ( 3)
  #define REQUEST_PORT_3_STALL_RSVD1_MSK                               (0x000000E0)
  #define REQUEST_PORT_3_STALL_RSVD1_MIN                               (0)
  #define REQUEST_PORT_3_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define REQUEST_PORT_3_STALL_RSVD1_DEF                               (0x00000000)
  #define REQUEST_PORT_3_STALL_RSVD1_HSH                               (0x03056574)

  #define REQUEST_PORT_3_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define REQUEST_PORT_3_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define REQUEST_PORT_3_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define REQUEST_PORT_3_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define REQUEST_PORT_3_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define REQUEST_PORT_3_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x10086574)

#define REQUEST_PORT_3_RESERVED_0_REG                                  (0x00006578)

  #define REQUEST_PORT_3_RESERVED_0_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_3_RESERVED_0_RESERVED_WID                       (32)
  #define REQUEST_PORT_3_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_3_RESERVED_0_RESERVED_MIN                       (0)
  #define REQUEST_PORT_3_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_3_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_3_RESERVED_0_RESERVED_HSH                       (0x20006578)

#define REQUEST_PORT_3_RESERVED_1_REG                                  (0x0000657C)

  #define REQUEST_PORT_3_RESERVED_1_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_3_RESERVED_1_RESERVED_WID                       (32)
  #define REQUEST_PORT_3_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_3_RESERVED_1_RESERVED_MIN                       (0)
  #define REQUEST_PORT_3_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_3_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_3_RESERVED_1_RESERVED_HSH                       (0x2000657C)

#define REQUEST_PORT_3_RESERVED_2_REG                                  (0x00006580)

  #define REQUEST_PORT_3_RESERVED_2_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_3_RESERVED_2_RESERVED_WID                       (32)
  #define REQUEST_PORT_3_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_3_RESERVED_2_RESERVED_MIN                       (0)
  #define REQUEST_PORT_3_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_3_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_3_RESERVED_2_RESERVED_HSH                       (0x20006580)

#define REQUEST_PORT_3_ACCUM_REQ_IN_REG                                (0x00006584)

  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_CMD_SUM_OFF                  ( 0)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_CMD_SUM_WID                  (16)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_CMD_SUM_MSK                  (0x0000FFFF)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_CMD_SUM_MIN                  (0)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_CMD_SUM_DEF                  (0x00000000)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_CMD_SUM_HSH                  (0x10006584)

  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_DATA_SUM_OFF                 (16)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_DATA_SUM_WID                 (16)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_DATA_SUM_MSK                 (0xFFFF0000)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_DATA_SUM_MIN                 (0)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_DATA_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_DATA_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_3_ACCUM_REQ_IN_REQ_DATA_SUM_HSH                 (0x10106584)

#define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_REG                            (0x00006588)

  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_OFF           ( 0)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_WID           (16)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MSK           (0x0000FFFF)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MIN           (0)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MAX           (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_DEF           (0x00000000)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_HSH           (0x10006588)

  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_OFF          (16)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_WID          (16)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MSK          (0xFFFF0000)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MIN          (0)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MAX          (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_DEF          (0x00000000)
  #define REQUEST_PORT_3_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_HSH          (0x10106588)

#define REQUEST_PORT_3_ACCUM_RSP_OUT_REG                               (0x0000658C)

  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSP_CMD_SUM_OFF                 ( 0)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSP_CMD_SUM_WID                 (16)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSP_CMD_SUM_MSK                 (0x0000FFFF)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSP_CMD_SUM_MIN                 (0)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSP_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSP_CMD_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSP_CMD_SUM_HSH                 (0x1000658C)

  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSVD_OFF                        (16)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSVD_WID                        (16)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSVD_MSK                        (0xFFFF0000)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSVD_MIN                        (0)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSVD_MAX                        (65535) // 0x0000FFFF
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSVD_DEF                        (0x00000000)
  #define REQUEST_PORT_3_ACCUM_RSP_OUT_RSVD_HSH                        (0x1010658C)

#define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REG                      (0x00006590)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_PARK_SIZE_HSH   (0x04006590)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_HSH       (0x03046590)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076590)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_PARK_SIZE_HSH   (0x04086590)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C6590)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_WR_MAX_CREDIT_HSH  (0x08106590)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_0_REQ_RD_MAX_CREDIT_HSH  (0x08186590)

#define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REG                      (0x00006594)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_PARK_SIZE_HSH   (0x04006594)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_HSH       (0x03046594)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076594)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_PARK_SIZE_HSH   (0x04086594)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C6594)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_WR_MAX_CREDIT_HSH  (0x08106594)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_1_REQ_RD_MAX_CREDIT_HSH  (0x08186594)

#define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REG                      (0x00006598)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_PARK_SIZE_HSH   (0x04006598)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_HSH       (0x03046598)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_VC1WR_WINDOW_FIX_DISABLE_HSH (0x01076598)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_PARK_SIZE_HSH   (0x04086598)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C6598)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_WR_MAX_CREDIT_HSH  (0x08106598)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_2_REQ_RD_MAX_CREDIT_HSH  (0x08186598)

#define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REG                      (0x0000659C)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_OFF   ( 0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MSK   (0x0000000F)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_PARK_SIZE_HSH   (0x0400659C)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_OFF       ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_WID       ( 3)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MSK       (0x00000070)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MIN       (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_MAX       (7) // 0x00000007
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_DEF       (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_HSH       (0x0304659C)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_OFF ( 7)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_WID ( 1)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MSK (0x00000080)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MIN (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_MAX (1) // 0x00000001
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_DEF (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_VC1WR_WINDOW_FIX_DISABLE_HSH (0x0107659C)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_OFF   ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_WID   ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MSK   (0x00000F00)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MIN   (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_MAX   (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_DEF   (0x00000003)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_PARK_SIZE_HSH   (0x0408659C)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C659C)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_OFF  (16)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MSK  (0x00FF0000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_WR_MAX_CREDIT_HSH  (0x0810659C)

  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_OFF  (24)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_WID  ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MSK  (0xFF000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MIN  (0)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_DEF  (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_0_CHANNEL_3_REQ_RD_MAX_CREDIT_HSH  (0x0818659C)

#define REQUEST_PORT_4_REQ_CONFIG_1_REG                                (0x000065A0)

  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_OFF            ( 0)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MSK            (0x000000FF)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_DEF            (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_WR_QUEUEDEPTH_HSH            (0x080065A0)

  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_OFF            ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_WID            ( 8)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MSK            (0x0000FF00)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MIN            (0)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_DEF            (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_1_REQ_RD_QUEUEDEPTH_HSH            (0x080865A0)

  #define REQUEST_PORT_4_REQ_CONFIG_1_RESERVED1_OFF                    (16)
  #define REQUEST_PORT_4_REQ_CONFIG_1_RESERVED1_WID                    (16)
  #define REQUEST_PORT_4_REQ_CONFIG_1_RESERVED1_MSK                    (0xFFFF0000)
  #define REQUEST_PORT_4_REQ_CONFIG_1_RESERVED1_MIN                    (0)
  #define REQUEST_PORT_4_REQ_CONFIG_1_RESERVED1_MAX                    (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_REQ_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define REQUEST_PORT_4_REQ_CONFIG_1_RESERVED1_HSH                    (0x101065A0)

#define REQUEST_PORT_4_STALL_REG                                       (0x000065A4)

  #define REQUEST_PORT_4_STALL_REQ_STALL_OFF                           ( 0)
  #define REQUEST_PORT_4_STALL_REQ_STALL_WID                           ( 1)
  #define REQUEST_PORT_4_STALL_REQ_STALL_MSK                           (0x00000001)
  #define REQUEST_PORT_4_STALL_REQ_STALL_MIN                           (0)
  #define REQUEST_PORT_4_STALL_REQ_STALL_MAX                           (1) // 0x00000001
  #define REQUEST_PORT_4_STALL_REQ_STALL_DEF                           (0x00000000)
  #define REQUEST_PORT_4_STALL_REQ_STALL_HSH                           (0x010065A4)

  #define REQUEST_PORT_4_STALL_RSVD0_OFF                               ( 1)
  #define REQUEST_PORT_4_STALL_RSVD0_WID                               ( 4)
  #define REQUEST_PORT_4_STALL_RSVD0_MSK                               (0x0000001E)
  #define REQUEST_PORT_4_STALL_RSVD0_MIN                               (0)
  #define REQUEST_PORT_4_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define REQUEST_PORT_4_STALL_RSVD0_DEF                               (0x00000000)
  #define REQUEST_PORT_4_STALL_RSVD0_HSH                               (0x040165A4)

  #define REQUEST_PORT_4_STALL_RSVD1_OFF                               ( 5)
  #define REQUEST_PORT_4_STALL_RSVD1_WID                               ( 3)
  #define REQUEST_PORT_4_STALL_RSVD1_MSK                               (0x000000E0)
  #define REQUEST_PORT_4_STALL_RSVD1_MIN                               (0)
  #define REQUEST_PORT_4_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define REQUEST_PORT_4_STALL_RSVD1_DEF                               (0x00000000)
  #define REQUEST_PORT_4_STALL_RSVD1_HSH                               (0x030565A4)

  #define REQUEST_PORT_4_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define REQUEST_PORT_4_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define REQUEST_PORT_4_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define REQUEST_PORT_4_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define REQUEST_PORT_4_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define REQUEST_PORT_4_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x100865A4)

#define REQUEST_PORT_4_RESERVED_0_REG                                  (0x000065A8)

  #define REQUEST_PORT_4_RESERVED_0_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_4_RESERVED_0_RESERVED_WID                       (32)
  #define REQUEST_PORT_4_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_4_RESERVED_0_RESERVED_MIN                       (0)
  #define REQUEST_PORT_4_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_4_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_4_RESERVED_0_RESERVED_HSH                       (0x200065A8)

#define REQUEST_PORT_4_RESERVED_1_REG                                  (0x000065AC)

  #define REQUEST_PORT_4_RESERVED_1_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_4_RESERVED_1_RESERVED_WID                       (32)
  #define REQUEST_PORT_4_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_4_RESERVED_1_RESERVED_MIN                       (0)
  #define REQUEST_PORT_4_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_4_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_4_RESERVED_1_RESERVED_HSH                       (0x200065AC)

#define REQUEST_PORT_4_RESERVED_2_REG                                  (0x000065B0)

  #define REQUEST_PORT_4_RESERVED_2_RESERVED_OFF                       ( 0)
  #define REQUEST_PORT_4_RESERVED_2_RESERVED_WID                       (32)
  #define REQUEST_PORT_4_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define REQUEST_PORT_4_RESERVED_2_RESERVED_MIN                       (0)
  #define REQUEST_PORT_4_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define REQUEST_PORT_4_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define REQUEST_PORT_4_RESERVED_2_RESERVED_HSH                       (0x200065B0)

#define REQUEST_PORT_4_ACCUM_REQ_IN_REG                                (0x000065B4)

  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_CMD_SUM_OFF                  ( 0)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_CMD_SUM_WID                  (16)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_CMD_SUM_MSK                  (0x0000FFFF)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_CMD_SUM_MIN                  (0)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_CMD_SUM_DEF                  (0x00000000)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_CMD_SUM_HSH                  (0x100065B4)

  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_DATA_SUM_OFF                 (16)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_DATA_SUM_WID                 (16)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_DATA_SUM_MSK                 (0xFFFF0000)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_DATA_SUM_MIN                 (0)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_DATA_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_DATA_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_4_ACCUM_REQ_IN_REQ_DATA_SUM_HSH                 (0x101065B4)

#define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_REG                            (0x000065B8)

  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_OFF           ( 0)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_WID           (16)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MSK           (0x0000FFFF)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MIN           (0)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_MAX           (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_DEF           (0x00000000)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_CMD_SUM_HSH           (0x100065B8)

  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_OFF          (16)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_WID          (16)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MSK          (0xFFFF0000)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MIN          (0)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_MAX          (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_DEF          (0x00000000)
  #define REQUEST_PORT_4_ACCUM_RD_CPL_OUT_RD_CPL_DATA_SUM_HSH          (0x101065B8)

#define REQUEST_PORT_4_ACCUM_RSP_OUT_REG                               (0x000065BC)

  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSP_CMD_SUM_OFF                 ( 0)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSP_CMD_SUM_WID                 (16)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSP_CMD_SUM_MSK                 (0x0000FFFF)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSP_CMD_SUM_MIN                 (0)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSP_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSP_CMD_SUM_DEF                 (0x00000000)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSP_CMD_SUM_HSH                 (0x100065BC)

  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSVD_OFF                        (16)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSVD_WID                        (16)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSVD_MSK                        (0xFFFF0000)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSVD_MIN                        (0)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSVD_MAX                        (65535) // 0x0000FFFF
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSVD_DEF                        (0x00000000)
  #define REQUEST_PORT_4_ACCUM_RSP_OUT_RSVD_HSH                        (0x101065BC)

#define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_REG                      (0x00006680)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_HSH      (0x04006680)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED0_HSH          (0x04046680)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_HSH   (0x04086680)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C6680)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_HSH     (0x08106680)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_HSH  (0x08186680)

#define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_REG                      (0x00006684)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_HSH      (0x04006684)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED0_HSH          (0x04046684)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_HSH   (0x04086684)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C6684)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_HSH     (0x08106684)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_HSH  (0x08186684)

#define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_REG                      (0x00006688)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_HSH      (0x04006688)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED0_HSH          (0x04046688)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_HSH   (0x04086688)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C6688)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_HSH     (0x08106688)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_HSH  (0x08186688)

#define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_REG                      (0x0000668C)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_HSH      (0x0400668C)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED0_HSH          (0x0404668C)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_HSH   (0x0408668C)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C668C)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_DEF     (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_HSH     (0x0810668C)

  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_DEF  (0x00000002)
  #define RESPOND_PORT_0_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_HSH  (0x0818668C)

#define RESPOND_PORT_0_CPL_CONFIG_1_REG                                (0x00006690)

  #define RESPOND_PORT_0_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_OFF            ( 0)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_WID            ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MSK            (0x000000FF)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MIN            (0)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_DEF            (0x00000002)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_HSH            (0x08006690)

  #define RESPOND_PORT_0_CPL_CONFIG_1_RSP_QUEUEDEPTH_OFF               ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RSP_QUEUEDEPTH_WID               ( 8)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RSP_QUEUEDEPTH_MSK               (0x0000FF00)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RSP_QUEUEDEPTH_MIN               (0)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RSP_QUEUEDEPTH_MAX               (255) // 0x000000FF
  #define RESPOND_PORT_0_CPL_CONFIG_1_RSP_QUEUEDEPTH_DEF               (0x00000003)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RSP_QUEUEDEPTH_HSH               (0x08086690)

  #define RESPOND_PORT_0_CPL_CONFIG_1_REQ_FAST_WAKE_OFF                (16)
  #define RESPOND_PORT_0_CPL_CONFIG_1_REQ_FAST_WAKE_WID                ( 1)
  #define RESPOND_PORT_0_CPL_CONFIG_1_REQ_FAST_WAKE_MSK                (0x00010000)
  #define RESPOND_PORT_0_CPL_CONFIG_1_REQ_FAST_WAKE_MIN                (0)
  #define RESPOND_PORT_0_CPL_CONFIG_1_REQ_FAST_WAKE_MAX                (1) // 0x00000001
  #define RESPOND_PORT_0_CPL_CONFIG_1_REQ_FAST_WAKE_DEF                (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_1_REQ_FAST_WAKE_HSH                (0x01106690)

  #define RESPOND_PORT_0_CPL_CONFIG_1_RESERVED1_OFF                    (17)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RESERVED1_WID                    (15)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RESERVED1_MSK                    (0xFFFE0000)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RESERVED1_MIN                    (0)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RESERVED1_MAX                    (32767) // 0x00007FFF
  #define RESPOND_PORT_0_CPL_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define RESPOND_PORT_0_CPL_CONFIG_1_RESERVED1_HSH                    (0x0F116690)

#define RESPOND_PORT_0_STALL_REG                                       (0x00006694)

  #define RESPOND_PORT_0_STALL_RSVD0_OFF                               ( 0)
  #define RESPOND_PORT_0_STALL_RSVD0_WID                               ( 4)
  #define RESPOND_PORT_0_STALL_RSVD0_MSK                               (0x0000000F)
  #define RESPOND_PORT_0_STALL_RSVD0_MIN                               (0)
  #define RESPOND_PORT_0_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define RESPOND_PORT_0_STALL_RSVD0_DEF                               (0x00000000)
  #define RESPOND_PORT_0_STALL_RSVD0_HSH                               (0x04006694)

  #define RESPOND_PORT_0_STALL_RSP_RD_CPL_STALL_OFF                    ( 4)
  #define RESPOND_PORT_0_STALL_RSP_RD_CPL_STALL_WID                    ( 1)
  #define RESPOND_PORT_0_STALL_RSP_RD_CPL_STALL_MSK                    (0x00000010)
  #define RESPOND_PORT_0_STALL_RSP_RD_CPL_STALL_MIN                    (0)
  #define RESPOND_PORT_0_STALL_RSP_RD_CPL_STALL_MAX                    (1) // 0x00000001
  #define RESPOND_PORT_0_STALL_RSP_RD_CPL_STALL_DEF                    (0x00000000)
  #define RESPOND_PORT_0_STALL_RSP_RD_CPL_STALL_HSH                    (0x01046694)

  #define RESPOND_PORT_0_STALL_RSVD1_OFF                               ( 5)
  #define RESPOND_PORT_0_STALL_RSVD1_WID                               ( 3)
  #define RESPOND_PORT_0_STALL_RSVD1_MSK                               (0x000000E0)
  #define RESPOND_PORT_0_STALL_RSVD1_MIN                               (0)
  #define RESPOND_PORT_0_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define RESPOND_PORT_0_STALL_RSVD1_DEF                               (0x00000000)
  #define RESPOND_PORT_0_STALL_RSVD1_HSH                               (0x03056694)

  #define RESPOND_PORT_0_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define RESPOND_PORT_0_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define RESPOND_PORT_0_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define RESPOND_PORT_0_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define RESPOND_PORT_0_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define RESPOND_PORT_0_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define RESPOND_PORT_0_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x10086694)

#define RESPOND_PORT_0_RESERVED_0_REG                                  (0x00006698)

  #define RESPOND_PORT_0_RESERVED_0_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_0_RESERVED_0_RESERVED_WID                       (32)
  #define RESPOND_PORT_0_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_0_RESERVED_0_RESERVED_MIN                       (0)
  #define RESPOND_PORT_0_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_0_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_0_RESERVED_0_RESERVED_HSH                       (0x20006698)

#define RESPOND_PORT_0_RESERVED_1_REG                                  (0x0000669C)

  #define RESPOND_PORT_0_RESERVED_1_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_0_RESERVED_1_RESERVED_WID                       (32)
  #define RESPOND_PORT_0_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_0_RESERVED_1_RESERVED_MIN                       (0)
  #define RESPOND_PORT_0_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_0_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_0_RESERVED_1_RESERVED_HSH                       (0x2000669C)

#define RESPOND_PORT_0_RESERVED_2_REG                                  (0x000066A0)

  #define RESPOND_PORT_0_RESERVED_2_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_0_RESERVED_2_RESERVED_WID                       (32)
  #define RESPOND_PORT_0_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_0_RESERVED_2_RESERVED_MIN                       (0)
  #define RESPOND_PORT_0_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_0_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_0_RESERVED_2_RESERVED_HSH                       (0x200066A0)

#define RESPOND_PORT_0_ACCUM_REQ_OUT_REG                               (0x000066A4)

  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_CMD_SUM_OFF                 ( 0)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_CMD_SUM_WID                 (16)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_CMD_SUM_MSK                 (0x0000FFFF)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_CMD_SUM_MIN                 (0)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_CMD_SUM_DEF                 (0x00000000)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_CMD_SUM_HSH                 (0x100066A4)

  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_DATA_SUM_OFF                (16)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_DATA_SUM_WID                (16)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_DATA_SUM_MSK                (0xFFFF0000)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_DATA_SUM_MIN                (0)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_DATA_SUM_MAX                (65535) // 0x0000FFFF
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_DATA_SUM_DEF                (0x00000000)
  #define RESPOND_PORT_0_ACCUM_REQ_OUT_REQ_DATA_SUM_HSH                (0x101066A4)

#define RESPOND_PORT_0_ACCUM_RD_CPL_IN_REG                             (0x000066A8)

  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_OFF            ( 0)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_WID            (16)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MSK            (0x0000FFFF)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MIN            (0)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MAX            (65535) // 0x0000FFFF
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_DEF            (0x00000000)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_HSH            (0x100066A8)

  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_OFF           (16)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_WID           (16)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MSK           (0xFFFF0000)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MIN           (0)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MAX           (65535) // 0x0000FFFF
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_DEF           (0x00000000)
  #define RESPOND_PORT_0_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_HSH           (0x101066A8)

#define RESPOND_PORT_0_ACCUM_RSP_IN_REG                                (0x000066AC)

  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSP_CMD_SUM_OFF                  ( 0)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSP_CMD_SUM_WID                  (16)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSP_CMD_SUM_MSK                  (0x0000FFFF)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSP_CMD_SUM_MIN                  (0)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSP_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSP_CMD_SUM_DEF                  (0x00000000)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSP_CMD_SUM_HSH                  (0x100066AC)

  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSVD_OFF                         (16)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSVD_WID                         (16)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSVD_MSK                         (0xFFFF0000)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSVD_MIN                         (0)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSVD_MAX                         (65535) // 0x0000FFFF
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSVD_DEF                         (0x00000000)
  #define RESPOND_PORT_0_ACCUM_RSP_IN_RSVD_HSH                         (0x101066AC)

#define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_REG                      (0x000066B0)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_HSH      (0x040066B0)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED0_HSH          (0x040466B0)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_HSH   (0x040866B0)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C66B0)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_DEF     (0x00000007)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_HSH     (0x081066B0)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_DEF  (0x00000004)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_HSH  (0x081866B0)

#define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_REG                      (0x000066B4)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_HSH      (0x040066B4)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED0_HSH          (0x040466B4)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_HSH   (0x040866B4)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C66B4)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_DEF     (0x00000007)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_HSH     (0x081066B4)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_DEF  (0x00000004)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_HSH  (0x081866B4)

#define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_REG                      (0x000066B8)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_HSH      (0x040066B8)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED0_HSH          (0x040466B8)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_HSH   (0x040866B8)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C66B8)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_HSH     (0x081066B8)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_HSH  (0x081866B8)

#define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_REG                      (0x000066BC)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_HSH      (0x040066BC)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED0_HSH          (0x040466BC)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_HSH   (0x040866BC)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C66BC)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_HSH     (0x081066BC)

  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_HSH  (0x081866BC)

#define RESPOND_PORT_1_CPL_CONFIG_1_REG                                (0x000066C0)

  #define RESPOND_PORT_1_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_OFF            ( 0)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_WID            ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MSK            (0x000000FF)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MIN            (0)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_DEF            (0x00000008)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_HSH            (0x080066C0)

  #define RESPOND_PORT_1_CPL_CONFIG_1_RSP_QUEUEDEPTH_OFF               ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RSP_QUEUEDEPTH_WID               ( 8)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RSP_QUEUEDEPTH_MSK               (0x0000FF00)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RSP_QUEUEDEPTH_MIN               (0)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RSP_QUEUEDEPTH_MAX               (255) // 0x000000FF
  #define RESPOND_PORT_1_CPL_CONFIG_1_RSP_QUEUEDEPTH_DEF               (0x0000000E)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RSP_QUEUEDEPTH_HSH               (0x080866C0)

  #define RESPOND_PORT_1_CPL_CONFIG_1_REQ_FAST_WAKE_OFF                (16)
  #define RESPOND_PORT_1_CPL_CONFIG_1_REQ_FAST_WAKE_WID                ( 1)
  #define RESPOND_PORT_1_CPL_CONFIG_1_REQ_FAST_WAKE_MSK                (0x00010000)
  #define RESPOND_PORT_1_CPL_CONFIG_1_REQ_FAST_WAKE_MIN                (0)
  #define RESPOND_PORT_1_CPL_CONFIG_1_REQ_FAST_WAKE_MAX                (1) // 0x00000001
  #define RESPOND_PORT_1_CPL_CONFIG_1_REQ_FAST_WAKE_DEF                (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_1_REQ_FAST_WAKE_HSH                (0x011066C0)

  #define RESPOND_PORT_1_CPL_CONFIG_1_RESERVED1_OFF                    (17)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RESERVED1_WID                    (15)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RESERVED1_MSK                    (0xFFFE0000)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RESERVED1_MIN                    (0)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RESERVED1_MAX                    (32767) // 0x00007FFF
  #define RESPOND_PORT_1_CPL_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define RESPOND_PORT_1_CPL_CONFIG_1_RESERVED1_HSH                    (0x0F1166C0)

#define RESPOND_PORT_1_STALL_REG                                       (0x000066C4)

  #define RESPOND_PORT_1_STALL_RSVD0_OFF                               ( 0)
  #define RESPOND_PORT_1_STALL_RSVD0_WID                               ( 4)
  #define RESPOND_PORT_1_STALL_RSVD0_MSK                               (0x0000000F)
  #define RESPOND_PORT_1_STALL_RSVD0_MIN                               (0)
  #define RESPOND_PORT_1_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define RESPOND_PORT_1_STALL_RSVD0_DEF                               (0x00000000)
  #define RESPOND_PORT_1_STALL_RSVD0_HSH                               (0x040066C4)

  #define RESPOND_PORT_1_STALL_RSP_RD_CPL_STALL_OFF                    ( 4)
  #define RESPOND_PORT_1_STALL_RSP_RD_CPL_STALL_WID                    ( 1)
  #define RESPOND_PORT_1_STALL_RSP_RD_CPL_STALL_MSK                    (0x00000010)
  #define RESPOND_PORT_1_STALL_RSP_RD_CPL_STALL_MIN                    (0)
  #define RESPOND_PORT_1_STALL_RSP_RD_CPL_STALL_MAX                    (1) // 0x00000001
  #define RESPOND_PORT_1_STALL_RSP_RD_CPL_STALL_DEF                    (0x00000000)
  #define RESPOND_PORT_1_STALL_RSP_RD_CPL_STALL_HSH                    (0x010466C4)

  #define RESPOND_PORT_1_STALL_RSVD1_OFF                               ( 5)
  #define RESPOND_PORT_1_STALL_RSVD1_WID                               ( 3)
  #define RESPOND_PORT_1_STALL_RSVD1_MSK                               (0x000000E0)
  #define RESPOND_PORT_1_STALL_RSVD1_MIN                               (0)
  #define RESPOND_PORT_1_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define RESPOND_PORT_1_STALL_RSVD1_DEF                               (0x00000000)
  #define RESPOND_PORT_1_STALL_RSVD1_HSH                               (0x030566C4)

  #define RESPOND_PORT_1_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define RESPOND_PORT_1_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define RESPOND_PORT_1_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define RESPOND_PORT_1_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define RESPOND_PORT_1_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define RESPOND_PORT_1_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define RESPOND_PORT_1_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x100866C4)

#define RESPOND_PORT_1_RESERVED_0_REG                                  (0x000066C8)

  #define RESPOND_PORT_1_RESERVED_0_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_1_RESERVED_0_RESERVED_WID                       (32)
  #define RESPOND_PORT_1_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_1_RESERVED_0_RESERVED_MIN                       (0)
  #define RESPOND_PORT_1_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_1_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_1_RESERVED_0_RESERVED_HSH                       (0x200066C8)

#define RESPOND_PORT_1_RESERVED_1_REG                                  (0x000066CC)

  #define RESPOND_PORT_1_RESERVED_1_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_1_RESERVED_1_RESERVED_WID                       (32)
  #define RESPOND_PORT_1_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_1_RESERVED_1_RESERVED_MIN                       (0)
  #define RESPOND_PORT_1_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_1_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_1_RESERVED_1_RESERVED_HSH                       (0x200066CC)

#define RESPOND_PORT_1_RESERVED_2_REG                                  (0x000066D0)

  #define RESPOND_PORT_1_RESERVED_2_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_1_RESERVED_2_RESERVED_WID                       (32)
  #define RESPOND_PORT_1_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_1_RESERVED_2_RESERVED_MIN                       (0)
  #define RESPOND_PORT_1_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_1_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_1_RESERVED_2_RESERVED_HSH                       (0x200066D0)

#define RESPOND_PORT_1_ACCUM_REQ_OUT_REG                               (0x000066D4)

  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_CMD_SUM_OFF                 ( 0)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_CMD_SUM_WID                 (16)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_CMD_SUM_MSK                 (0x0000FFFF)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_CMD_SUM_MIN                 (0)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_CMD_SUM_DEF                 (0x00000000)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_CMD_SUM_HSH                 (0x100066D4)

  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_DATA_SUM_OFF                (16)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_DATA_SUM_WID                (16)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_DATA_SUM_MSK                (0xFFFF0000)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_DATA_SUM_MIN                (0)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_DATA_SUM_MAX                (65535) // 0x0000FFFF
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_DATA_SUM_DEF                (0x00000000)
  #define RESPOND_PORT_1_ACCUM_REQ_OUT_REQ_DATA_SUM_HSH                (0x101066D4)

#define RESPOND_PORT_1_ACCUM_RD_CPL_IN_REG                             (0x000066D8)

  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_OFF            ( 0)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_WID            (16)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MSK            (0x0000FFFF)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MIN            (0)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MAX            (65535) // 0x0000FFFF
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_DEF            (0x00000000)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_HSH            (0x100066D8)

  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_OFF           (16)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_WID           (16)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MSK           (0xFFFF0000)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MIN           (0)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MAX           (65535) // 0x0000FFFF
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_DEF           (0x00000000)
  #define RESPOND_PORT_1_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_HSH           (0x101066D8)

#define RESPOND_PORT_1_ACCUM_RSP_IN_REG                                (0x000066DC)

  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSP_CMD_SUM_OFF                  ( 0)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSP_CMD_SUM_WID                  (16)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSP_CMD_SUM_MSK                  (0x0000FFFF)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSP_CMD_SUM_MIN                  (0)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSP_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSP_CMD_SUM_DEF                  (0x00000000)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSP_CMD_SUM_HSH                  (0x100066DC)

  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSVD_OFF                         (16)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSVD_WID                         (16)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSVD_MSK                         (0xFFFF0000)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSVD_MIN                         (0)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSVD_MAX                         (65535) // 0x0000FFFF
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSVD_DEF                         (0x00000000)
  #define RESPOND_PORT_1_ACCUM_RSP_IN_RSVD_HSH                         (0x101066DC)

#define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_REG                      (0x000066E0)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_HSH      (0x040066E0)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED0_HSH          (0x040466E0)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_HSH   (0x040866E0)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C66E0)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_HSH     (0x081066E0)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_HSH  (0x081866E0)

#define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_REG                      (0x000066E4)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_HSH      (0x040066E4)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED0_HSH          (0x040466E4)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_HSH   (0x040866E4)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C66E4)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_HSH     (0x081066E4)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_HSH  (0x081866E4)

#define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_REG                      (0x000066E8)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_HSH      (0x040066E8)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED0_HSH          (0x040466E8)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_HSH   (0x040866E8)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C66E8)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_HSH     (0x081066E8)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_HSH  (0x081866E8)

#define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_REG                      (0x000066EC)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_HSH      (0x040066EC)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED0_HSH          (0x040466EC)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_HSH   (0x040866EC)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C66EC)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_HSH     (0x081066EC)

  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_HSH  (0x081866EC)

#define RESPOND_PORT_2_CPL_CONFIG_1_REG                                (0x000066F0)

  #define RESPOND_PORT_2_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_OFF            ( 0)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_WID            ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MSK            (0x000000FF)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MIN            (0)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_DEF            (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_HSH            (0x080066F0)

  #define RESPOND_PORT_2_CPL_CONFIG_1_RSP_QUEUEDEPTH_OFF               ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RSP_QUEUEDEPTH_WID               ( 8)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RSP_QUEUEDEPTH_MSK               (0x0000FF00)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RSP_QUEUEDEPTH_MIN               (0)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RSP_QUEUEDEPTH_MAX               (255) // 0x000000FF
  #define RESPOND_PORT_2_CPL_CONFIG_1_RSP_QUEUEDEPTH_DEF               (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RSP_QUEUEDEPTH_HSH               (0x080866F0)

  #define RESPOND_PORT_2_CPL_CONFIG_1_REQ_FAST_WAKE_OFF                (16)
  #define RESPOND_PORT_2_CPL_CONFIG_1_REQ_FAST_WAKE_WID                ( 1)
  #define RESPOND_PORT_2_CPL_CONFIG_1_REQ_FAST_WAKE_MSK                (0x00010000)
  #define RESPOND_PORT_2_CPL_CONFIG_1_REQ_FAST_WAKE_MIN                (0)
  #define RESPOND_PORT_2_CPL_CONFIG_1_REQ_FAST_WAKE_MAX                (1) // 0x00000001
  #define RESPOND_PORT_2_CPL_CONFIG_1_REQ_FAST_WAKE_DEF                (0x00000001)
  #define RESPOND_PORT_2_CPL_CONFIG_1_REQ_FAST_WAKE_HSH                (0x011066F0)

  #define RESPOND_PORT_2_CPL_CONFIG_1_RESERVED1_OFF                    (17)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RESERVED1_WID                    (15)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RESERVED1_MSK                    (0xFFFE0000)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RESERVED1_MIN                    (0)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RESERVED1_MAX                    (32767) // 0x00007FFF
  #define RESPOND_PORT_2_CPL_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define RESPOND_PORT_2_CPL_CONFIG_1_RESERVED1_HSH                    (0x0F1166F0)

#define RESPOND_PORT_2_STALL_REG                                       (0x000066F4)

  #define RESPOND_PORT_2_STALL_RSVD0_OFF                               ( 0)
  #define RESPOND_PORT_2_STALL_RSVD0_WID                               ( 4)
  #define RESPOND_PORT_2_STALL_RSVD0_MSK                               (0x0000000F)
  #define RESPOND_PORT_2_STALL_RSVD0_MIN                               (0)
  #define RESPOND_PORT_2_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define RESPOND_PORT_2_STALL_RSVD0_DEF                               (0x00000000)
  #define RESPOND_PORT_2_STALL_RSVD0_HSH                               (0x040066F4)

  #define RESPOND_PORT_2_STALL_RSP_RD_CPL_STALL_OFF                    ( 4)
  #define RESPOND_PORT_2_STALL_RSP_RD_CPL_STALL_WID                    ( 1)
  #define RESPOND_PORT_2_STALL_RSP_RD_CPL_STALL_MSK                    (0x00000010)
  #define RESPOND_PORT_2_STALL_RSP_RD_CPL_STALL_MIN                    (0)
  #define RESPOND_PORT_2_STALL_RSP_RD_CPL_STALL_MAX                    (1) // 0x00000001
  #define RESPOND_PORT_2_STALL_RSP_RD_CPL_STALL_DEF                    (0x00000000)
  #define RESPOND_PORT_2_STALL_RSP_RD_CPL_STALL_HSH                    (0x010466F4)

  #define RESPOND_PORT_2_STALL_RSVD1_OFF                               ( 5)
  #define RESPOND_PORT_2_STALL_RSVD1_WID                               ( 3)
  #define RESPOND_PORT_2_STALL_RSVD1_MSK                               (0x000000E0)
  #define RESPOND_PORT_2_STALL_RSVD1_MIN                               (0)
  #define RESPOND_PORT_2_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define RESPOND_PORT_2_STALL_RSVD1_DEF                               (0x00000000)
  #define RESPOND_PORT_2_STALL_RSVD1_HSH                               (0x030566F4)

  #define RESPOND_PORT_2_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define RESPOND_PORT_2_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define RESPOND_PORT_2_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define RESPOND_PORT_2_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define RESPOND_PORT_2_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define RESPOND_PORT_2_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define RESPOND_PORT_2_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x100866F4)

#define RESPOND_PORT_2_RESERVED_0_REG                                  (0x000066F8)

  #define RESPOND_PORT_2_RESERVED_0_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_2_RESERVED_0_RESERVED_WID                       (32)
  #define RESPOND_PORT_2_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_2_RESERVED_0_RESERVED_MIN                       (0)
  #define RESPOND_PORT_2_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_2_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_2_RESERVED_0_RESERVED_HSH                       (0x200066F8)

#define RESPOND_PORT_2_RESERVED_1_REG                                  (0x000066FC)

  #define RESPOND_PORT_2_RESERVED_1_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_2_RESERVED_1_RESERVED_WID                       (32)
  #define RESPOND_PORT_2_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_2_RESERVED_1_RESERVED_MIN                       (0)
  #define RESPOND_PORT_2_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_2_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_2_RESERVED_1_RESERVED_HSH                       (0x200066FC)

#define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_REG                   (0x00006700)

  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_RD_PARK_SIZE_CH_0_OFF ( 0)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_RD_PARK_SIZE_CH_0_WID ( 4)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_RD_PARK_SIZE_CH_0_MSK (0x0000000F)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_RD_PARK_SIZE_CH_0_MIN (0)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_RD_PARK_SIZE_CH_0_MAX (15) // 0x0000000F
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_RD_PARK_SIZE_CH_0_DEF (0x00000003)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_RD_PARK_SIZE_CH_0_HSH (0x04006700)

  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_WR_PARK_SIZE_CH_0_OFF ( 4)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_WR_PARK_SIZE_CH_0_WID ( 4)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_WR_PARK_SIZE_CH_0_MSK (0x000000F0)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_WR_PARK_SIZE_CH_0_MIN (0)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_WR_PARK_SIZE_CH_0_MAX (15) // 0x0000000F
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_WR_PARK_SIZE_CH_0_DEF (0x00000003)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_FIRST_LEVEL_BID_WR_PARK_SIZE_CH_0_HSH (0x04046700)

  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_RESERVED_OFF        ( 8)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_RESERVED_WID        (24)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_RESERVED_MSK        (0xFFFFFF00)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_RESERVED_MIN        (0)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_RESERVED_MAX        (16777215) // 0x00FFFFFF
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_RESERVED_DEF        (0x00000000)
  #define RESPOND_PORT_2_FIRST_LEVEL_BID_PARK_SIZE_RESERVED_HSH        (0x18086700)

#define RESPOND_PORT_2_ACCUM_REQ_OUT_REG                               (0x00006704)

  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_CMD_SUM_OFF                 ( 0)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_CMD_SUM_WID                 (16)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_CMD_SUM_MSK                 (0x0000FFFF)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_CMD_SUM_MIN                 (0)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_CMD_SUM_DEF                 (0x00000000)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_CMD_SUM_HSH                 (0x10006704)

  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_DATA_SUM_OFF                (16)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_DATA_SUM_WID                (16)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_DATA_SUM_MSK                (0xFFFF0000)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_DATA_SUM_MIN                (0)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_DATA_SUM_MAX                (65535) // 0x0000FFFF
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_DATA_SUM_DEF                (0x00000000)
  #define RESPOND_PORT_2_ACCUM_REQ_OUT_REQ_DATA_SUM_HSH                (0x10106704)

#define RESPOND_PORT_2_ACCUM_RD_CPL_IN_REG                             (0x00006708)

  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_OFF            ( 0)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_WID            (16)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MSK            (0x0000FFFF)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MIN            (0)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MAX            (65535) // 0x0000FFFF
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_DEF            (0x00000000)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_HSH            (0x10006708)

  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_OFF           (16)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_WID           (16)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MSK           (0xFFFF0000)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MIN           (0)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MAX           (65535) // 0x0000FFFF
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_DEF           (0x00000000)
  #define RESPOND_PORT_2_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_HSH           (0x10106708)

#define RESPOND_PORT_2_ACCUM_RSP_IN_REG                                (0x0000670C)

  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSP_CMD_SUM_OFF                  ( 0)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSP_CMD_SUM_WID                  (16)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSP_CMD_SUM_MSK                  (0x0000FFFF)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSP_CMD_SUM_MIN                  (0)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSP_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSP_CMD_SUM_DEF                  (0x00000000)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSP_CMD_SUM_HSH                  (0x1000670C)

  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSVD_OFF                         (16)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSVD_WID                         (16)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSVD_MSK                         (0xFFFF0000)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSVD_MIN                         (0)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSVD_MAX                         (65535) // 0x0000FFFF
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSVD_DEF                         (0x00000000)
  #define RESPOND_PORT_2_ACCUM_RSP_IN_RSVD_HSH                         (0x1010670C)

#define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_REG                      (0x00006710)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_HSH      (0x04006710)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED0_HSH          (0x04046710)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_HSH   (0x04086710)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C6710)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_HSH     (0x08106710)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_HSH  (0x08186710)

#define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_REG                      (0x00006714)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_HSH      (0x04006714)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED0_HSH          (0x04046714)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_HSH   (0x04086714)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C6714)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_HSH     (0x08106714)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_HSH  (0x08186714)

#define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_REG                      (0x00006718)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_HSH      (0x04006718)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED0_HSH          (0x04046718)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_HSH   (0x04086718)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C6718)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_HSH     (0x08106718)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_HSH  (0x08186718)

#define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_REG                      (0x0000671C)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_HSH      (0x0400671C)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED0_HSH          (0x0404671C)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_HSH   (0x0408671C)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C671C)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_HSH     (0x0810671C)

  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_HSH  (0x0818671C)

#define RESPOND_PORT_3_CPL_CONFIG_1_REG                                (0x00006720)

  #define RESPOND_PORT_3_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_OFF            ( 0)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_WID            ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MSK            (0x000000FF)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MIN            (0)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_DEF            (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_HSH            (0x08006720)

  #define RESPOND_PORT_3_CPL_CONFIG_1_RSP_QUEUEDEPTH_OFF               ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RSP_QUEUEDEPTH_WID               ( 8)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RSP_QUEUEDEPTH_MSK               (0x0000FF00)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RSP_QUEUEDEPTH_MIN               (0)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RSP_QUEUEDEPTH_MAX               (255) // 0x000000FF
  #define RESPOND_PORT_3_CPL_CONFIG_1_RSP_QUEUEDEPTH_DEF               (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RSP_QUEUEDEPTH_HSH               (0x08086720)

  #define RESPOND_PORT_3_CPL_CONFIG_1_REQ_FAST_WAKE_OFF                (16)
  #define RESPOND_PORT_3_CPL_CONFIG_1_REQ_FAST_WAKE_WID                ( 1)
  #define RESPOND_PORT_3_CPL_CONFIG_1_REQ_FAST_WAKE_MSK                (0x00010000)
  #define RESPOND_PORT_3_CPL_CONFIG_1_REQ_FAST_WAKE_MIN                (0)
  #define RESPOND_PORT_3_CPL_CONFIG_1_REQ_FAST_WAKE_MAX                (1) // 0x00000001
  #define RESPOND_PORT_3_CPL_CONFIG_1_REQ_FAST_WAKE_DEF                (0x00000001)
  #define RESPOND_PORT_3_CPL_CONFIG_1_REQ_FAST_WAKE_HSH                (0x01106720)

  #define RESPOND_PORT_3_CPL_CONFIG_1_RESERVED1_OFF                    (17)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RESERVED1_WID                    (15)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RESERVED1_MSK                    (0xFFFE0000)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RESERVED1_MIN                    (0)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RESERVED1_MAX                    (32767) // 0x00007FFF
  #define RESPOND_PORT_3_CPL_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define RESPOND_PORT_3_CPL_CONFIG_1_RESERVED1_HSH                    (0x0F116720)

#define RESPOND_PORT_3_STALL_REG                                       (0x00006724)

  #define RESPOND_PORT_3_STALL_RSVD0_OFF                               ( 0)
  #define RESPOND_PORT_3_STALL_RSVD0_WID                               ( 4)
  #define RESPOND_PORT_3_STALL_RSVD0_MSK                               (0x0000000F)
  #define RESPOND_PORT_3_STALL_RSVD0_MIN                               (0)
  #define RESPOND_PORT_3_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define RESPOND_PORT_3_STALL_RSVD0_DEF                               (0x00000000)
  #define RESPOND_PORT_3_STALL_RSVD0_HSH                               (0x04006724)

  #define RESPOND_PORT_3_STALL_RSP_RD_CPL_STALL_OFF                    ( 4)
  #define RESPOND_PORT_3_STALL_RSP_RD_CPL_STALL_WID                    ( 1)
  #define RESPOND_PORT_3_STALL_RSP_RD_CPL_STALL_MSK                    (0x00000010)
  #define RESPOND_PORT_3_STALL_RSP_RD_CPL_STALL_MIN                    (0)
  #define RESPOND_PORT_3_STALL_RSP_RD_CPL_STALL_MAX                    (1) // 0x00000001
  #define RESPOND_PORT_3_STALL_RSP_RD_CPL_STALL_DEF                    (0x00000000)
  #define RESPOND_PORT_3_STALL_RSP_RD_CPL_STALL_HSH                    (0x01046724)

  #define RESPOND_PORT_3_STALL_RSVD1_OFF                               ( 5)
  #define RESPOND_PORT_3_STALL_RSVD1_WID                               ( 3)
  #define RESPOND_PORT_3_STALL_RSVD1_MSK                               (0x000000E0)
  #define RESPOND_PORT_3_STALL_RSVD1_MIN                               (0)
  #define RESPOND_PORT_3_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define RESPOND_PORT_3_STALL_RSVD1_DEF                               (0x00000000)
  #define RESPOND_PORT_3_STALL_RSVD1_HSH                               (0x03056724)

  #define RESPOND_PORT_3_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define RESPOND_PORT_3_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define RESPOND_PORT_3_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define RESPOND_PORT_3_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define RESPOND_PORT_3_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define RESPOND_PORT_3_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define RESPOND_PORT_3_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x10086724)

#define RESPOND_PORT_3_RESERVED_0_REG                                  (0x00006728)

  #define RESPOND_PORT_3_RESERVED_0_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_3_RESERVED_0_RESERVED_WID                       (32)
  #define RESPOND_PORT_3_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_3_RESERVED_0_RESERVED_MIN                       (0)
  #define RESPOND_PORT_3_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_3_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_3_RESERVED_0_RESERVED_HSH                       (0x20006728)

#define RESPOND_PORT_3_RESERVED_1_REG                                  (0x0000672C)

  #define RESPOND_PORT_3_RESERVED_1_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_3_RESERVED_1_RESERVED_WID                       (32)
  #define RESPOND_PORT_3_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_3_RESERVED_1_RESERVED_MIN                       (0)
  #define RESPOND_PORT_3_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_3_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_3_RESERVED_1_RESERVED_HSH                       (0x2000672C)

#define RESPOND_PORT_3_RESERVED_2_REG                                  (0x00006730)

  #define RESPOND_PORT_3_RESERVED_2_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_3_RESERVED_2_RESERVED_WID                       (32)
  #define RESPOND_PORT_3_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_3_RESERVED_2_RESERVED_MIN                       (0)
  #define RESPOND_PORT_3_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_3_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_3_RESERVED_2_RESERVED_HSH                       (0x20006730)

#define RESPOND_PORT_3_ACCUM_REQ_OUT_REG                               (0x00006734)

  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_CMD_SUM_OFF                 ( 0)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_CMD_SUM_WID                 (16)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_CMD_SUM_MSK                 (0x0000FFFF)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_CMD_SUM_MIN                 (0)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_CMD_SUM_DEF                 (0x00000000)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_CMD_SUM_HSH                 (0x10006734)

  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_DATA_SUM_OFF                (16)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_DATA_SUM_WID                (16)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_DATA_SUM_MSK                (0xFFFF0000)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_DATA_SUM_MIN                (0)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_DATA_SUM_MAX                (65535) // 0x0000FFFF
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_DATA_SUM_DEF                (0x00000000)
  #define RESPOND_PORT_3_ACCUM_REQ_OUT_REQ_DATA_SUM_HSH                (0x10106734)

#define RESPOND_PORT_3_ACCUM_RD_CPL_IN_REG                             (0x00006738)

  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_OFF            ( 0)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_WID            (16)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MSK            (0x0000FFFF)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MIN            (0)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MAX            (65535) // 0x0000FFFF
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_DEF            (0x00000000)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_HSH            (0x10006738)

  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_OFF           (16)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_WID           (16)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MSK           (0xFFFF0000)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MIN           (0)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MAX           (65535) // 0x0000FFFF
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_DEF           (0x00000000)
  #define RESPOND_PORT_3_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_HSH           (0x10106738)

#define RESPOND_PORT_3_ACCUM_RSP_IN_REG                                (0x0000673C)

  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSP_CMD_SUM_OFF                  ( 0)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSP_CMD_SUM_WID                  (16)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSP_CMD_SUM_MSK                  (0x0000FFFF)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSP_CMD_SUM_MIN                  (0)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSP_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSP_CMD_SUM_DEF                  (0x00000000)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSP_CMD_SUM_HSH                  (0x1000673C)

  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSVD_OFF                         (16)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSVD_WID                         (16)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSVD_MSK                         (0xFFFF0000)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSVD_MIN                         (0)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSVD_MAX                         (65535) // 0x0000FFFF
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSVD_DEF                         (0x00000000)
  #define RESPOND_PORT_3_ACCUM_RSP_IN_RSVD_HSH                         (0x1010673C)

#define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_REG                      (0x00006740)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_PARK_SIZE_HSH      (0x04006740)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED0_HSH          (0x04046740)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_PARK_SIZE_HSH   (0x04086740)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED1_OFF          (12)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RESERVED1_HSH          (0x040C6740)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RSP_MAX_CREDIT_HSH     (0x08106740)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_0_RD_CPL_MAX_CREDIT_HSH  (0x08186740)

#define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_REG                      (0x00006744)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_PARK_SIZE_HSH      (0x04006744)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED0_HSH          (0x04046744)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_PARK_SIZE_HSH   (0x04086744)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED1_OFF          (12)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RESERVED1_HSH          (0x040C6744)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RSP_MAX_CREDIT_HSH     (0x08106744)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_1_RD_CPL_MAX_CREDIT_HSH  (0x08186744)

#define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_REG                      (0x00006748)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_PARK_SIZE_HSH      (0x04006748)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED0_HSH          (0x04046748)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_PARK_SIZE_HSH   (0x04086748)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED1_OFF          (12)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RESERVED1_HSH          (0x040C6748)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RSP_MAX_CREDIT_HSH     (0x08106748)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_2_RD_CPL_MAX_CREDIT_HSH  (0x08186748)

#define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_REG                      (0x0000674C)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_OFF      ( 0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_WID      ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MSK      (0x0000000F)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MIN      (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_MAX      (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_DEF      (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_PARK_SIZE_HSH      (0x0400674C)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED0_OFF          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED0_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MSK          (0x000000F0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED0_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED0_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED0_HSH          (0x0404674C)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_OFF   ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_WID   ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MSK   (0x00000F00)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MIN   (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_MAX   (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_DEF   (0x00000003)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_PARK_SIZE_HSH   (0x0408674C)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED1_OFF          (12)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED1_WID          ( 4)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MSK          (0x0000F000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MIN          (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED1_MAX          (15) // 0x0000000F
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED1_DEF          (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RESERVED1_HSH          (0x040C674C)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_OFF     (16)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_WID     ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MSK     (0x00FF0000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MIN     (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_MAX     (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_DEF     (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RSP_MAX_CREDIT_HSH     (0x0810674C)

  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_OFF  (24)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_WID  ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MSK  (0xFF000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MIN  (0)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_MAX  (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_DEF  (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_0_CHANNEL_3_RD_CPL_MAX_CREDIT_HSH  (0x0818674C)

#define RESPOND_PORT_4_CPL_CONFIG_1_REG                                (0x00006750)

  #define RESPOND_PORT_4_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_OFF            ( 0)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_WID            ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MSK            (0x000000FF)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MIN            (0)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_MAX            (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_DEF            (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RD_CPL_QUEUEDEPTH_HSH            (0x08006750)

  #define RESPOND_PORT_4_CPL_CONFIG_1_RSP_QUEUEDEPTH_OFF               ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RSP_QUEUEDEPTH_WID               ( 8)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RSP_QUEUEDEPTH_MSK               (0x0000FF00)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RSP_QUEUEDEPTH_MIN               (0)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RSP_QUEUEDEPTH_MAX               (255) // 0x000000FF
  #define RESPOND_PORT_4_CPL_CONFIG_1_RSP_QUEUEDEPTH_DEF               (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RSP_QUEUEDEPTH_HSH               (0x08086750)

  #define RESPOND_PORT_4_CPL_CONFIG_1_REQ_FAST_WAKE_OFF                (16)
  #define RESPOND_PORT_4_CPL_CONFIG_1_REQ_FAST_WAKE_WID                ( 1)
  #define RESPOND_PORT_4_CPL_CONFIG_1_REQ_FAST_WAKE_MSK                (0x00010000)
  #define RESPOND_PORT_4_CPL_CONFIG_1_REQ_FAST_WAKE_MIN                (0)
  #define RESPOND_PORT_4_CPL_CONFIG_1_REQ_FAST_WAKE_MAX                (1) // 0x00000001
  #define RESPOND_PORT_4_CPL_CONFIG_1_REQ_FAST_WAKE_DEF                (0x00000001)
  #define RESPOND_PORT_4_CPL_CONFIG_1_REQ_FAST_WAKE_HSH                (0x01106750)

  #define RESPOND_PORT_4_CPL_CONFIG_1_RESERVED1_OFF                    (17)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RESERVED1_WID                    (15)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RESERVED1_MSK                    (0xFFFE0000)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RESERVED1_MIN                    (0)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RESERVED1_MAX                    (32767) // 0x00007FFF
  #define RESPOND_PORT_4_CPL_CONFIG_1_RESERVED1_DEF                    (0x00000000)
  #define RESPOND_PORT_4_CPL_CONFIG_1_RESERVED1_HSH                    (0x0F116750)

#define RESPOND_PORT_4_STALL_REG                                       (0x00006754)

  #define RESPOND_PORT_4_STALL_RSVD0_OFF                               ( 0)
  #define RESPOND_PORT_4_STALL_RSVD0_WID                               ( 4)
  #define RESPOND_PORT_4_STALL_RSVD0_MSK                               (0x0000000F)
  #define RESPOND_PORT_4_STALL_RSVD0_MIN                               (0)
  #define RESPOND_PORT_4_STALL_RSVD0_MAX                               (15) // 0x0000000F
  #define RESPOND_PORT_4_STALL_RSVD0_DEF                               (0x00000000)
  #define RESPOND_PORT_4_STALL_RSVD0_HSH                               (0x04006754)

  #define RESPOND_PORT_4_STALL_RSP_RD_CPL_STALL_OFF                    ( 4)
  #define RESPOND_PORT_4_STALL_RSP_RD_CPL_STALL_WID                    ( 1)
  #define RESPOND_PORT_4_STALL_RSP_RD_CPL_STALL_MSK                    (0x00000010)
  #define RESPOND_PORT_4_STALL_RSP_RD_CPL_STALL_MIN                    (0)
  #define RESPOND_PORT_4_STALL_RSP_RD_CPL_STALL_MAX                    (1) // 0x00000001
  #define RESPOND_PORT_4_STALL_RSP_RD_CPL_STALL_DEF                    (0x00000000)
  #define RESPOND_PORT_4_STALL_RSP_RD_CPL_STALL_HSH                    (0x01046754)

  #define RESPOND_PORT_4_STALL_RSVD1_OFF                               ( 5)
  #define RESPOND_PORT_4_STALL_RSVD1_WID                               ( 3)
  #define RESPOND_PORT_4_STALL_RSVD1_MSK                               (0x000000E0)
  #define RESPOND_PORT_4_STALL_RSVD1_MIN                               (0)
  #define RESPOND_PORT_4_STALL_RSVD1_MAX                               (7) // 0x00000007
  #define RESPOND_PORT_4_STALL_RSVD1_DEF                               (0x00000000)
  #define RESPOND_PORT_4_STALL_RSVD1_HSH                               (0x03056754)

  #define RESPOND_PORT_4_STALL_UNSTALL_COUNTER_VALUE_OFF               ( 8)
  #define RESPOND_PORT_4_STALL_UNSTALL_COUNTER_VALUE_WID               (16)
  #define RESPOND_PORT_4_STALL_UNSTALL_COUNTER_VALUE_MSK               (0x00FFFF00)
  #define RESPOND_PORT_4_STALL_UNSTALL_COUNTER_VALUE_MIN               (0)
  #define RESPOND_PORT_4_STALL_UNSTALL_COUNTER_VALUE_MAX               (65535) // 0x0000FFFF
  #define RESPOND_PORT_4_STALL_UNSTALL_COUNTER_VALUE_DEF               (0x00000000)
  #define RESPOND_PORT_4_STALL_UNSTALL_COUNTER_VALUE_HSH               (0x10086754)

#define RESPOND_PORT_4_RESERVED_0_REG                                  (0x00006758)

  #define RESPOND_PORT_4_RESERVED_0_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_4_RESERVED_0_RESERVED_WID                       (32)
  #define RESPOND_PORT_4_RESERVED_0_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_4_RESERVED_0_RESERVED_MIN                       (0)
  #define RESPOND_PORT_4_RESERVED_0_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_4_RESERVED_0_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_4_RESERVED_0_RESERVED_HSH                       (0x20006758)

#define RESPOND_PORT_4_RESERVED_1_REG                                  (0x0000675C)

  #define RESPOND_PORT_4_RESERVED_1_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_4_RESERVED_1_RESERVED_WID                       (32)
  #define RESPOND_PORT_4_RESERVED_1_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_4_RESERVED_1_RESERVED_MIN                       (0)
  #define RESPOND_PORT_4_RESERVED_1_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_4_RESERVED_1_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_4_RESERVED_1_RESERVED_HSH                       (0x2000675C)

#define RESPOND_PORT_4_RESERVED_2_REG                                  (0x00006760)

  #define RESPOND_PORT_4_RESERVED_2_RESERVED_OFF                       ( 0)
  #define RESPOND_PORT_4_RESERVED_2_RESERVED_WID                       (32)
  #define RESPOND_PORT_4_RESERVED_2_RESERVED_MSK                       (0xFFFFFFFF)
  #define RESPOND_PORT_4_RESERVED_2_RESERVED_MIN                       (0)
  #define RESPOND_PORT_4_RESERVED_2_RESERVED_MAX                       (4294967295) // 0xFFFFFFFF
  #define RESPOND_PORT_4_RESERVED_2_RESERVED_DEF                       (0x00000000)
  #define RESPOND_PORT_4_RESERVED_2_RESERVED_HSH                       (0x20006760)

#define RESPOND_PORT_4_ACCUM_REQ_OUT_REG                               (0x00006764)

  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_CMD_SUM_OFF                 ( 0)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_CMD_SUM_WID                 (16)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_CMD_SUM_MSK                 (0x0000FFFF)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_CMD_SUM_MIN                 (0)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_CMD_SUM_MAX                 (65535) // 0x0000FFFF
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_CMD_SUM_DEF                 (0x00000000)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_CMD_SUM_HSH                 (0x10006764)

  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_DATA_SUM_OFF                (16)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_DATA_SUM_WID                (16)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_DATA_SUM_MSK                (0xFFFF0000)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_DATA_SUM_MIN                (0)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_DATA_SUM_MAX                (65535) // 0x0000FFFF
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_DATA_SUM_DEF                (0x00000000)
  #define RESPOND_PORT_4_ACCUM_REQ_OUT_REQ_DATA_SUM_HSH                (0x10106764)

#define RESPOND_PORT_4_ACCUM_RD_CPL_IN_REG                             (0x00006768)

  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_OFF            ( 0)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_WID            (16)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MSK            (0x0000FFFF)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MIN            (0)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_MAX            (65535) // 0x0000FFFF
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_DEF            (0x00000000)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_CMD_SUM_HSH            (0x10006768)

  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_OFF           (16)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_WID           (16)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MSK           (0xFFFF0000)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MIN           (0)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_MAX           (65535) // 0x0000FFFF
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_DEF           (0x00000000)
  #define RESPOND_PORT_4_ACCUM_RD_CPL_IN_RD_CPL_DATA_SUM_HSH           (0x10106768)

#define RESPOND_PORT_4_ACCUM_RSP_IN_REG                                (0x0000676C)

  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSP_CMD_SUM_OFF                  ( 0)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSP_CMD_SUM_WID                  (16)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSP_CMD_SUM_MSK                  (0x0000FFFF)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSP_CMD_SUM_MIN                  (0)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSP_CMD_SUM_MAX                  (65535) // 0x0000FFFF
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSP_CMD_SUM_DEF                  (0x00000000)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSP_CMD_SUM_HSH                  (0x1000676C)

  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSVD_OFF                         (16)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSVD_WID                         (16)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSVD_MSK                         (0xFFFF0000)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSVD_MIN                         (0)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSVD_MAX                         (65535) // 0x0000FFFF
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSVD_DEF                         (0x00000000)
  #define RESPOND_PORT_4_ACCUM_RSP_IN_RSVD_HSH                         (0x1010676C)

#define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_REG                            (0x00006A40)

  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_lock_OFF                     ( 0)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_lock_WID                     ( 1)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_lock_MSK                     (0x00000001)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_lock_MIN                     (0)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_lock_MAX                     (1) // 0x00000001
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_lock_DEF                     (0x00000000)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_lock_HSH                     (0x41006A40)

  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_imriaexcbase_OFF             (10)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_imriaexcbase_WID             (29)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_imriaexcbase_MSK             (0x0000007FFFFFFC00ULL)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_imriaexcbase_MIN             (0)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_imriaexcbase_MAX             (536870911) // 0x1FFFFFFF
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_imriaexcbase_DEF             (0x00000000)
  #define IMRIAEXCBASE_MCHBAR_CBO_INGRESS_imriaexcbase_HSH             (0x5D0A6A40)

#define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_REG                           (0x00006A48)

  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_lock_OFF                    ( 0)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_lock_WID                    ( 1)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_lock_MSK                    (0x00000001)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_lock_MIN                    (0)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_lock_MAX                    (1) // 0x00000001
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_lock_DEF                    (0x00000000)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_lock_HSH                    (0x41006A48)

  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_imriaexclimit_OFF           (10)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_imriaexclimit_WID           (29)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_imriaexclimit_MSK           (0x0000007FFFFFFC00ULL)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_imriaexclimit_MIN           (0)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_imriaexclimit_MAX           (536870911) // 0x1FFFFFFF
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_imriaexclimit_DEF           (0x00000000)
  #define IMRIAEXCLIMIT_MCHBAR_CBO_INGRESS_imriaexclimit_HSH           (0x5D0A6A48)

#define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_REG                            (0x00006A50)

  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_lock_OFF                     ( 0)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_lock_WID                     ( 1)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_lock_MSK                     (0x00000001)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_lock_MIN                     (0)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_lock_MAX                     (1) // 0x00000001
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_lock_DEF                     (0x00000000)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_lock_HSH                     (0x41006A50)

  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_imrgtexcbase_OFF             (10)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_imrgtexcbase_WID             (29)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_imrgtexcbase_MSK             (0x0000007FFFFFFC00ULL)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_imrgtexcbase_MIN             (0)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_imrgtexcbase_MAX             (536870911) // 0x1FFFFFFF
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_imrgtexcbase_DEF             (0x00000000)
  #define IMRGTEXCBASE_MCHBAR_CBO_INGRESS_imrgtexcbase_HSH             (0x5D0A6A50)

#define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_REG                           (0x00006A58)

  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_lock_OFF                    ( 0)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_lock_WID                    ( 1)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_lock_MSK                    (0x00000001)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_lock_MIN                    (0)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_lock_MAX                    (1) // 0x00000001
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_lock_DEF                    (0x00000000)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_lock_HSH                    (0x41006A58)

  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_imrgtexclimit_OFF           (10)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_imrgtexclimit_WID           (29)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_imrgtexclimit_MSK           (0x0000007FFFFFFC00ULL)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_imrgtexclimit_MIN           (0)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_imrgtexclimit_MAX           (536870911) // 0x1FFFFFFF
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_imrgtexclimit_DEF           (0x00000000)
  #define IMRGTEXCLIMIT_MCHBAR_CBO_INGRESS_imrgtexclimit_HSH           (0x5D0A6A58)

#pragma pack(pop)
#endif
