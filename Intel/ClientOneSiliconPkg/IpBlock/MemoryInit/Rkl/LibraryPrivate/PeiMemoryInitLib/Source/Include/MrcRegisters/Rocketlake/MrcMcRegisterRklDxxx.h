#ifndef __MrcMcRegisterRklDxxx_h__
#define __MrcMcRegisterRklDxxx_h__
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


#define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_REG                      (0x0000D000)

  #define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_OFF     ( 0)
  #define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_WID     (64)
  #define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MSK     (0xFFFFFFFFFFFFFFFFULL)
  #define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MIN     (0)
  #define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MAX     (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_DEF     (0x40001000208)
  #define CH0_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_HSH     (0x4000D000)

#define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_REG                         (0x0000D008)

  #define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_OFF           ( 0)
  #define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_WID           (64)
  #define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MSK           (0xFFFFFFFFFFFFFFFFULL)
  #define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MIN           (0)
  #define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MAX           (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_DEF           (0xFFFFFFFFFFFFFFFF)
  #define CH0_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_HSH           (0x4000D008)

#define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_REG                        (0x0000D010)

  #define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_OFF         ( 0)
  #define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_WID         (64)
  #define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MSK         (0xFFFFFFFFFFFFFFFFULL)
  #define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MIN         (0)
  #define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MAX         (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_DEF         (0x4000100021A)
  #define CH0_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_HSH         (0x4000D010)

#define CH0_SC0_CR_CADB_CTL_REG                                        (0x0000D020)

  #define CH0_SC0_CR_CADB_CTL_START_TEST_OFF                           ( 0)
  #define CH0_SC0_CR_CADB_CTL_START_TEST_WID                           ( 1)
  #define CH0_SC0_CR_CADB_CTL_START_TEST_MSK                           (0x00000001)
  #define CH0_SC0_CR_CADB_CTL_START_TEST_MIN                           (0)
  #define CH0_SC0_CR_CADB_CTL_START_TEST_MAX                           (1) // 0x00000001
  #define CH0_SC0_CR_CADB_CTL_START_TEST_DEF                           (0x00000000)
  #define CH0_SC0_CR_CADB_CTL_START_TEST_HSH                           (0x0100D020)

  #define CH0_SC0_CR_CADB_CTL_STOP_TEST_OFF                            ( 1)
  #define CH0_SC0_CR_CADB_CTL_STOP_TEST_WID                            ( 1)
  #define CH0_SC0_CR_CADB_CTL_STOP_TEST_MSK                            (0x00000002)
  #define CH0_SC0_CR_CADB_CTL_STOP_TEST_MIN                            (0)
  #define CH0_SC0_CR_CADB_CTL_STOP_TEST_MAX                            (1) // 0x00000001
  #define CH0_SC0_CR_CADB_CTL_STOP_TEST_DEF                            (0x00000000)
  #define CH0_SC0_CR_CADB_CTL_STOP_TEST_HSH                            (0x0101D020)

#define CH0_SC0_CR_CADB_CFG_REG                                        (0x0000D024)

  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_START_OFF                   ( 0)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_START_WID                   ( 4)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_START_MSK                   (0x0000000F)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_START_MIN                   (0)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_START_MAX                   (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_START_DEF                   (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_START_HSH                   (0x0400D024)

  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_OFF                    ( 4)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_WID                    ( 4)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_MSK                    (0x000000F0)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_MIN                    (0)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_MAX                    (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_DEF                    (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_HSH                    (0x0404D024)

  #define CH0_SC0_CR_CADB_CFG_LANE_DESELECT_EN_OFF                     ( 8)
  #define CH0_SC0_CR_CADB_CFG_LANE_DESELECT_EN_WID                     ( 3)
  #define CH0_SC0_CR_CADB_CFG_LANE_DESELECT_EN_MSK                     (0x00000700)
  #define CH0_SC0_CR_CADB_CFG_LANE_DESELECT_EN_MIN                     (0)
  #define CH0_SC0_CR_CADB_CFG_LANE_DESELECT_EN_MAX                     (7) // 0x00000007
  #define CH0_SC0_CR_CADB_CFG_LANE_DESELECT_EN_DEF                     (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_LANE_DESELECT_EN_HSH                     (0x0308D024)

  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_OFF                      (11)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_WID                      ( 1)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_MSK                      (0x00000800)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_MIN                      (0)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_MAX                      (1) // 0x00000001
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_DEF                      (0x00000001)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_HSH                      (0x010BD024)

  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_OFF                 (12)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_WID                 ( 1)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MSK                 (0x00001000)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MIN                 (0)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MAX                 (1) // 0x00000001
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_DEF                 (0x00000001)
  #define CH0_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_HSH                 (0x010CD024)

  #define CH0_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_OFF              (13)
  #define CH0_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_WID              ( 3)
  #define CH0_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MSK              (0x0000E000)
  #define CH0_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MIN              (0)
  #define CH0_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MAX              (7) // 0x00000007
  #define CH0_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_DEF              (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_HSH              (0x030DD024)

  #define CH0_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_OFF               (16)
  #define CH0_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_WID               ( 3)
  #define CH0_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MSK               (0x00070000)
  #define CH0_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MIN               (0)
  #define CH0_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MAX               (7) // 0x00000007
  #define CH0_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_DEF               (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_HSH               (0x0310D024)

  #define CH0_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_OFF                    (24)
  #define CH0_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_WID                    ( 1)
  #define CH0_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_MSK                    (0x01000000)
  #define CH0_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_MIN                    (0)
  #define CH0_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_MAX                    (1) // 0x00000001
  #define CH0_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_DEF                    (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_HSH                    (0x0118D024)

  #define CH0_SC0_CR_CADB_CFG_GLOBAL_START_BIND_OFF                    (25)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_START_BIND_WID                    ( 1)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_START_BIND_MSK                    (0x02000000)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_START_BIND_MIN                    (0)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_START_BIND_MAX                    (1) // 0x00000001
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_START_BIND_DEF                    (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_START_BIND_HSH                    (0x0119D024)

  #define CH0_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_OFF                     (26)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_WID                     ( 1)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_MSK                     (0x04000000)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_MIN                     (0)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_MAX                     (1) // 0x00000001
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_DEF                     (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_HSH                     (0x011AD024)

  #define CH0_SC0_CR_CADB_CFG_CADB_MODE_OFF                            (29)
  #define CH0_SC0_CR_CADB_CFG_CADB_MODE_WID                            ( 3)
  #define CH0_SC0_CR_CADB_CFG_CADB_MODE_MSK                            (0xE0000000)
  #define CH0_SC0_CR_CADB_CFG_CADB_MODE_MIN                            (0)
  #define CH0_SC0_CR_CADB_CFG_CADB_MODE_MAX                            (7) // 0x00000007
  #define CH0_SC0_CR_CADB_CFG_CADB_MODE_DEF                            (0x00000000)
  #define CH0_SC0_CR_CADB_CFG_CADB_MODE_HSH                            (0x031DD024)

#define CH0_SC0_CR_CADB_DLY_REG                                        (0x0000D028)

  #define CH0_SC0_CR_CADB_DLY_START_DELAY_OFF                          ( 0)
  #define CH0_SC0_CR_CADB_DLY_START_DELAY_WID                          (10)
  #define CH0_SC0_CR_CADB_DLY_START_DELAY_MSK                          (0x000003FF)
  #define CH0_SC0_CR_CADB_DLY_START_DELAY_MIN                          (0)
  #define CH0_SC0_CR_CADB_DLY_START_DELAY_MAX                          (1023) // 0x000003FF
  #define CH0_SC0_CR_CADB_DLY_START_DELAY_DEF                          (0x00000000)
  #define CH0_SC0_CR_CADB_DLY_START_DELAY_HSH                          (0x0A00D028)

  #define CH0_SC0_CR_CADB_DLY_STOP_DELAY_OFF                           (16)
  #define CH0_SC0_CR_CADB_DLY_STOP_DELAY_WID                           (10)
  #define CH0_SC0_CR_CADB_DLY_STOP_DELAY_MSK                           (0x03FF0000)
  #define CH0_SC0_CR_CADB_DLY_STOP_DELAY_MIN                           (0)
  #define CH0_SC0_CR_CADB_DLY_STOP_DELAY_MAX                           (1023) // 0x000003FF
  #define CH0_SC0_CR_CADB_DLY_STOP_DELAY_DEF                           (0x00000000)
  #define CH0_SC0_CR_CADB_DLY_STOP_DELAY_HSH                           (0x0A10D028)

#define CH0_SC0_CR_CADB_STATUS_REG                                     (0x0000D02C)

  #define CH0_SC0_CR_CADB_STATUS_MRS_CURR_PTR_OFF                      (21)
  #define CH0_SC0_CR_CADB_STATUS_MRS_CURR_PTR_WID                      ( 3)
  #define CH0_SC0_CR_CADB_STATUS_MRS_CURR_PTR_MSK                      (0x00E00000)
  #define CH0_SC0_CR_CADB_STATUS_MRS_CURR_PTR_MIN                      (0)
  #define CH0_SC0_CR_CADB_STATUS_MRS_CURR_PTR_MAX                      (7) // 0x00000007
  #define CH0_SC0_CR_CADB_STATUS_MRS_CURR_PTR_DEF                      (0x00000000)
  #define CH0_SC0_CR_CADB_STATUS_MRS_CURR_PTR_HSH                      (0x0315D02C)

  #define CH0_SC0_CR_CADB_STATUS_TEST_ABORTED_OFF                      (24)
  #define CH0_SC0_CR_CADB_STATUS_TEST_ABORTED_WID                      ( 1)
  #define CH0_SC0_CR_CADB_STATUS_TEST_ABORTED_MSK                      (0x01000000)
  #define CH0_SC0_CR_CADB_STATUS_TEST_ABORTED_MIN                      (0)
  #define CH0_SC0_CR_CADB_STATUS_TEST_ABORTED_MAX                      (1) // 0x00000001
  #define CH0_SC0_CR_CADB_STATUS_TEST_ABORTED_DEF                      (0x00000000)
  #define CH0_SC0_CR_CADB_STATUS_TEST_ABORTED_HSH                      (0x0118D02C)

  #define CH0_SC0_CR_CADB_STATUS_ALGO_DONE_OFF                         (28)
  #define CH0_SC0_CR_CADB_STATUS_ALGO_DONE_WID                         ( 1)
  #define CH0_SC0_CR_CADB_STATUS_ALGO_DONE_MSK                         (0x10000000)
  #define CH0_SC0_CR_CADB_STATUS_ALGO_DONE_MIN                         (0)
  #define CH0_SC0_CR_CADB_STATUS_ALGO_DONE_MAX                         (1) // 0x00000001
  #define CH0_SC0_CR_CADB_STATUS_ALGO_DONE_DEF                         (0x00000000)
  #define CH0_SC0_CR_CADB_STATUS_ALGO_DONE_HSH                         (0x011CD02C)

  #define CH0_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_OFF             (29)
  #define CH0_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_WID             ( 1)
  #define CH0_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MSK             (0x20000000)
  #define CH0_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MIN             (0)
  #define CH0_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MAX             (1) // 0x00000001
  #define CH0_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_DEF             (0x00000000)
  #define CH0_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_HSH             (0x011DD02C)

  #define CH0_SC0_CR_CADB_STATUS_TEST_BUSY_OFF                         (30)
  #define CH0_SC0_CR_CADB_STATUS_TEST_BUSY_WID                         ( 1)
  #define CH0_SC0_CR_CADB_STATUS_TEST_BUSY_MSK                         (0x40000000)
  #define CH0_SC0_CR_CADB_STATUS_TEST_BUSY_MIN                         (0)
  #define CH0_SC0_CR_CADB_STATUS_TEST_BUSY_MAX                         (1) // 0x00000001
  #define CH0_SC0_CR_CADB_STATUS_TEST_BUSY_DEF                         (0x00000000)
  #define CH0_SC0_CR_CADB_STATUS_TEST_BUSY_HSH                         (0x011ED02C)

  #define CH0_SC0_CR_CADB_STATUS_TEST_DONE_OFF                         (31)
  #define CH0_SC0_CR_CADB_STATUS_TEST_DONE_WID                         ( 1)
  #define CH0_SC0_CR_CADB_STATUS_TEST_DONE_MSK                         (0x80000000)
  #define CH0_SC0_CR_CADB_STATUS_TEST_DONE_MIN                         (0)
  #define CH0_SC0_CR_CADB_STATUS_TEST_DONE_MAX                         (1) // 0x00000001
  #define CH0_SC0_CR_CADB_STATUS_TEST_DONE_DEF                         (0x00000000)
  #define CH0_SC0_CR_CADB_STATUS_TEST_DONE_HSH                         (0x011FD02C)

#define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_REG                          (0x0000D030)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_OFF            ( 0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_WID            ( 2)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MSK            (0x00000003)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MIN            (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_DEF            (0x00000001)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_HSH            (0x0200D030)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D030)

#define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_REG                          (0x0000D031)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_OFF            ( 0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_WID            ( 2)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MSK            (0x00000003)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MIN            (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_DEF            (0x00000001)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_HSH            (0x0200D031)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D031)

#define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_REG                          (0x0000D032)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_OFF            ( 0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_WID            ( 2)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MSK            (0x00000003)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MIN            (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_DEF            (0x00000001)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_HSH            (0x0200D032)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D032)

#define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_REG                         (0x0000D034)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_OFF                   ( 0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_WID                   (32)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MSK                   (0xFFFFFFFF)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MIN                   (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_DEF                   (0x0000AA55)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_HSH                   (0x2000D034)

#define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_REG                         (0x0000D038)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_OFF                   ( 0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_WID                   (32)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MSK                   (0xFFFFFFFF)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MIN                   (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_DEF                   (0x0000AA55)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_HSH                   (0x2000D038)

#define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_REG                         (0x0000D03C)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_OFF                   ( 0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_WID                   (32)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MSK                   (0xFFFFFFFF)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MIN                   (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_DEF                   (0x0000AA55)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_HSH                   (0x2000D03C)

#define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_REG                            (0x0000D040)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_OFF                    ( 0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_WID                    ( 1)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MSK                    (0x00000001)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MIN                    (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MAX                    (1) // 0x00000001
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_DEF                    (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_HSH                    (0x0100D040)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_OFF             ( 4)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_WID             ( 4)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MSK             (0x000000F0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MIN             (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MAX             (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_DEF             (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_HSH             (0x0404D040)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_OFF                    ( 8)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_WID                    ( 8)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MSK                    (0x0000FF00)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MIN                    (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MAX                    (255) // 0x000000FF
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_DEF                    (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_HSH                    (0x0808D040)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_OFF                    (16)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_WID                    ( 8)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MSK                    (0x00FF0000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MIN                    (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MAX                    (255) // 0x000000FF
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_DEF                    (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_HSH                    (0x0810D040)

  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_OFF                    (24)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_WID                    ( 8)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MSK                    (0xFF000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MIN                    (0)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MAX                    (255) // 0x000000FF
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_DEF                    (0x00000000)
  #define CH0_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_HSH                    (0x0818D040)

#define CH0_SC0_CR_CADB_BUF_0_REG                                      (0x0000D048)

  #define CH0_SC0_CR_CADB_BUF_0_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_0_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_0_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_0_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_0_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_0_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_CS_HSH                                 (0x4400D048)

  #define CH0_SC0_CR_CADB_BUF_0_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_0_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_0_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_0_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_0_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_0_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_CID_HSH                                (0x4304D048)

  #define CH0_SC0_CR_CADB_BUF_0_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_0_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_0_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_0_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_0_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_0_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_ODT_HSH                                (0x4407D048)

  #define CH0_SC0_CR_CADB_BUF_0_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_0_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_0_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_0_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_0_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_0_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_CKE_HSH                                (0x440BD048)

  #define CH0_SC0_CR_CADB_BUF_0_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_0_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_0_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_0_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_0_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_0_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_USE_HALF_CA_HSH                        (0x410FD048)

  #define CH0_SC0_CR_CADB_BUF_0_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_0_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_0_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_0_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_0_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_0_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_VAL_HSH                                (0x4110D048)

  #define CH0_SC0_CR_CADB_BUF_0_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_0_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_0_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_0_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_0_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_0_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_PAR_HSH                                (0x4111D048)

  #define CH0_SC0_CR_CADB_BUF_0_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_0_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_0_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_0_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_0_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_0_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_0_CA_HSH                                 (0x5812D048)

#define CH0_SC0_CR_CADB_BUF_1_REG                                      (0x0000D050)

  #define CH0_SC0_CR_CADB_BUF_1_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_1_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_1_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_1_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_1_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_1_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_CS_HSH                                 (0x4400D050)

  #define CH0_SC0_CR_CADB_BUF_1_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_1_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_1_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_1_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_1_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_1_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_CID_HSH                                (0x4304D050)

  #define CH0_SC0_CR_CADB_BUF_1_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_1_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_1_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_1_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_1_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_1_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_ODT_HSH                                (0x4407D050)

  #define CH0_SC0_CR_CADB_BUF_1_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_1_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_1_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_1_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_1_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_1_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_CKE_HSH                                (0x440BD050)

  #define CH0_SC0_CR_CADB_BUF_1_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_1_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_1_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_1_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_1_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_1_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_USE_HALF_CA_HSH                        (0x410FD050)

  #define CH0_SC0_CR_CADB_BUF_1_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_1_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_1_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_1_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_1_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_1_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_VAL_HSH                                (0x4110D050)

  #define CH0_SC0_CR_CADB_BUF_1_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_1_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_1_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_1_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_1_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_1_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_PAR_HSH                                (0x4111D050)

  #define CH0_SC0_CR_CADB_BUF_1_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_1_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_1_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_1_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_1_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_1_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_1_CA_HSH                                 (0x5812D050)

#define CH0_SC0_CR_CADB_BUF_2_REG                                      (0x0000D058)

  #define CH0_SC0_CR_CADB_BUF_2_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_2_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_2_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_2_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_2_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_2_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_CS_HSH                                 (0x4400D058)

  #define CH0_SC0_CR_CADB_BUF_2_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_2_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_2_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_2_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_2_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_2_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_CID_HSH                                (0x4304D058)

  #define CH0_SC0_CR_CADB_BUF_2_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_2_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_2_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_2_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_2_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_2_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_ODT_HSH                                (0x4407D058)

  #define CH0_SC0_CR_CADB_BUF_2_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_2_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_2_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_2_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_2_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_2_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_CKE_HSH                                (0x440BD058)

  #define CH0_SC0_CR_CADB_BUF_2_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_2_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_2_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_2_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_2_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_2_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_USE_HALF_CA_HSH                        (0x410FD058)

  #define CH0_SC0_CR_CADB_BUF_2_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_2_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_2_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_2_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_2_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_2_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_VAL_HSH                                (0x4110D058)

  #define CH0_SC0_CR_CADB_BUF_2_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_2_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_2_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_2_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_2_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_2_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_PAR_HSH                                (0x4111D058)

  #define CH0_SC0_CR_CADB_BUF_2_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_2_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_2_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_2_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_2_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_2_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_2_CA_HSH                                 (0x5812D058)

#define CH0_SC0_CR_CADB_BUF_3_REG                                      (0x0000D060)

  #define CH0_SC0_CR_CADB_BUF_3_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_3_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_3_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_3_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_3_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_3_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_CS_HSH                                 (0x4400D060)

  #define CH0_SC0_CR_CADB_BUF_3_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_3_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_3_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_3_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_3_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_3_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_CID_HSH                                (0x4304D060)

  #define CH0_SC0_CR_CADB_BUF_3_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_3_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_3_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_3_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_3_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_3_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_ODT_HSH                                (0x4407D060)

  #define CH0_SC0_CR_CADB_BUF_3_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_3_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_3_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_3_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_3_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_3_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_CKE_HSH                                (0x440BD060)

  #define CH0_SC0_CR_CADB_BUF_3_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_3_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_3_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_3_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_3_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_3_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_USE_HALF_CA_HSH                        (0x410FD060)

  #define CH0_SC0_CR_CADB_BUF_3_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_3_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_3_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_3_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_3_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_3_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_VAL_HSH                                (0x4110D060)

  #define CH0_SC0_CR_CADB_BUF_3_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_3_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_3_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_3_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_3_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_3_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_PAR_HSH                                (0x4111D060)

  #define CH0_SC0_CR_CADB_BUF_3_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_3_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_3_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_3_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_3_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_3_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_3_CA_HSH                                 (0x5812D060)

#define CH0_SC0_CR_CADB_BUF_4_REG                                      (0x0000D068)

  #define CH0_SC0_CR_CADB_BUF_4_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_4_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_4_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_4_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_4_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_4_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_CS_HSH                                 (0x4400D068)

  #define CH0_SC0_CR_CADB_BUF_4_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_4_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_4_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_4_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_4_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_4_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_CID_HSH                                (0x4304D068)

  #define CH0_SC0_CR_CADB_BUF_4_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_4_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_4_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_4_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_4_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_4_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_ODT_HSH                                (0x4407D068)

  #define CH0_SC0_CR_CADB_BUF_4_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_4_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_4_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_4_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_4_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_4_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_CKE_HSH                                (0x440BD068)

  #define CH0_SC0_CR_CADB_BUF_4_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_4_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_4_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_4_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_4_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_4_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_USE_HALF_CA_HSH                        (0x410FD068)

  #define CH0_SC0_CR_CADB_BUF_4_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_4_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_4_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_4_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_4_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_4_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_VAL_HSH                                (0x4110D068)

  #define CH0_SC0_CR_CADB_BUF_4_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_4_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_4_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_4_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_4_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_4_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_PAR_HSH                                (0x4111D068)

  #define CH0_SC0_CR_CADB_BUF_4_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_4_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_4_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_4_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_4_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_4_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_4_CA_HSH                                 (0x5812D068)

#define CH0_SC0_CR_CADB_BUF_5_REG                                      (0x0000D070)

  #define CH0_SC0_CR_CADB_BUF_5_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_5_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_5_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_5_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_5_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_5_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_CS_HSH                                 (0x4400D070)

  #define CH0_SC0_CR_CADB_BUF_5_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_5_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_5_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_5_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_5_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_5_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_CID_HSH                                (0x4304D070)

  #define CH0_SC0_CR_CADB_BUF_5_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_5_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_5_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_5_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_5_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_5_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_ODT_HSH                                (0x4407D070)

  #define CH0_SC0_CR_CADB_BUF_5_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_5_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_5_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_5_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_5_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_5_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_CKE_HSH                                (0x440BD070)

  #define CH0_SC0_CR_CADB_BUF_5_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_5_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_5_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_5_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_5_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_5_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_USE_HALF_CA_HSH                        (0x410FD070)

  #define CH0_SC0_CR_CADB_BUF_5_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_5_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_5_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_5_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_5_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_5_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_VAL_HSH                                (0x4110D070)

  #define CH0_SC0_CR_CADB_BUF_5_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_5_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_5_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_5_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_5_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_5_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_PAR_HSH                                (0x4111D070)

  #define CH0_SC0_CR_CADB_BUF_5_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_5_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_5_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_5_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_5_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_5_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_5_CA_HSH                                 (0x5812D070)

#define CH0_SC0_CR_CADB_BUF_6_REG                                      (0x0000D078)

  #define CH0_SC0_CR_CADB_BUF_6_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_6_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_6_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_6_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_6_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_6_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_CS_HSH                                 (0x4400D078)

  #define CH0_SC0_CR_CADB_BUF_6_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_6_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_6_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_6_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_6_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_6_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_CID_HSH                                (0x4304D078)

  #define CH0_SC0_CR_CADB_BUF_6_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_6_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_6_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_6_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_6_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_6_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_ODT_HSH                                (0x4407D078)

  #define CH0_SC0_CR_CADB_BUF_6_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_6_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_6_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_6_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_6_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_6_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_CKE_HSH                                (0x440BD078)

  #define CH0_SC0_CR_CADB_BUF_6_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_6_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_6_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_6_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_6_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_6_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_USE_HALF_CA_HSH                        (0x410FD078)

  #define CH0_SC0_CR_CADB_BUF_6_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_6_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_6_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_6_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_6_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_6_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_VAL_HSH                                (0x4110D078)

  #define CH0_SC0_CR_CADB_BUF_6_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_6_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_6_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_6_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_6_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_6_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_PAR_HSH                                (0x4111D078)

  #define CH0_SC0_CR_CADB_BUF_6_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_6_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_6_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_6_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_6_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_6_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_6_CA_HSH                                 (0x5812D078)

#define CH0_SC0_CR_CADB_BUF_7_REG                                      (0x0000D080)

  #define CH0_SC0_CR_CADB_BUF_7_CS_OFF                                 ( 0)
  #define CH0_SC0_CR_CADB_BUF_7_CS_WID                                 ( 4)
  #define CH0_SC0_CR_CADB_BUF_7_CS_MSK                                 (0x0000000F)
  #define CH0_SC0_CR_CADB_BUF_7_CS_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_7_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_7_CS_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_CS_HSH                                 (0x4400D080)

  #define CH0_SC0_CR_CADB_BUF_7_CID_OFF                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_7_CID_WID                                ( 3)
  #define CH0_SC0_CR_CADB_BUF_7_CID_MSK                                (0x00000070)
  #define CH0_SC0_CR_CADB_BUF_7_CID_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_7_CID_MAX                                (7) // 0x00000007
  #define CH0_SC0_CR_CADB_BUF_7_CID_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_CID_HSH                                (0x4304D080)

  #define CH0_SC0_CR_CADB_BUF_7_ODT_OFF                                ( 7)
  #define CH0_SC0_CR_CADB_BUF_7_ODT_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_7_ODT_MSK                                (0x00000780)
  #define CH0_SC0_CR_CADB_BUF_7_ODT_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_7_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_7_ODT_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_ODT_HSH                                (0x4407D080)

  #define CH0_SC0_CR_CADB_BUF_7_CKE_OFF                                (11)
  #define CH0_SC0_CR_CADB_BUF_7_CKE_WID                                ( 4)
  #define CH0_SC0_CR_CADB_BUF_7_CKE_MSK                                (0x00007800)
  #define CH0_SC0_CR_CADB_BUF_7_CKE_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_7_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_BUF_7_CKE_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_CKE_HSH                                (0x440BD080)

  #define CH0_SC0_CR_CADB_BUF_7_USE_HALF_CA_OFF                        (15)
  #define CH0_SC0_CR_CADB_BUF_7_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC0_CR_CADB_BUF_7_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC0_CR_CADB_BUF_7_USE_HALF_CA_MIN                        (0)
  #define CH0_SC0_CR_CADB_BUF_7_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_7_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_USE_HALF_CA_HSH                        (0x410FD080)

  #define CH0_SC0_CR_CADB_BUF_7_VAL_OFF                                (16)
  #define CH0_SC0_CR_CADB_BUF_7_VAL_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_7_VAL_MSK                                (0x00010000)
  #define CH0_SC0_CR_CADB_BUF_7_VAL_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_7_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_7_VAL_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_VAL_HSH                                (0x4110D080)

  #define CH0_SC0_CR_CADB_BUF_7_PAR_OFF                                (17)
  #define CH0_SC0_CR_CADB_BUF_7_PAR_WID                                ( 1)
  #define CH0_SC0_CR_CADB_BUF_7_PAR_MSK                                (0x00020000)
  #define CH0_SC0_CR_CADB_BUF_7_PAR_MIN                                (0)
  #define CH0_SC0_CR_CADB_BUF_7_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_BUF_7_PAR_DEF                                (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_PAR_HSH                                (0x4111D080)

  #define CH0_SC0_CR_CADB_BUF_7_CA_OFF                                 (18)
  #define CH0_SC0_CR_CADB_BUF_7_CA_WID                                 (24)
  #define CH0_SC0_CR_CADB_BUF_7_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC0_CR_CADB_BUF_7_CA_MIN                                 (0)
  #define CH0_SC0_CR_CADB_BUF_7_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC0_CR_CADB_BUF_7_CA_DEF                                 (0x00000000)
  #define CH0_SC0_CR_CADB_BUF_7_CA_HSH                                 (0x5812D080)

#define CH0_SC0_CR_CADB_AO_MRSCFG_REG                                  (0x0000D088)

  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_OFF                  ( 0)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_WID                  ( 1)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MSK                  (0x00000001)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MIN                  (0)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MAX                  (1) // 0x00000001
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_DEF                  (0x00000000)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_HSH                  (0x0100D088)

  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_OFF                        ( 1)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_WID                        ( 4)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_MSK                        (0x0000001E)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_MIN                        (0)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_MAX                        (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_DEF                        (0x00000000)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_HSH                        (0x0401D088)

  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_OFF                 ( 8)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_WID                 (16)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MSK                 (0x00FFFF00)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MIN                 (0)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MAX                 (65535) // 0x0000FFFF
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_DEF                 (0x00000000)
  #define CH0_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_HSH                 (0x1008D088)

#define CH0_SC0_CR_CADB_SELCFG_REG                                     (0x0000D090)

  #define CH0_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_OFF                  ( 0)
  #define CH0_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_WID                  ( 3)
  #define CH0_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_MSK                  (0x00000007)
  #define CH0_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_MIN                  (0)
  #define CH0_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH0_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH0_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_HSH                  (0x0300D090)

  #define CH0_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_OFF                  ( 8)
  #define CH0_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_WID                  ( 3)
  #define CH0_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_MSK                  (0x00000700)
  #define CH0_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_MIN                  (0)
  #define CH0_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH0_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH0_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_HSH                  (0x0308D090)

  #define CH0_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_OFF                 (16)
  #define CH0_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_WID                 ( 3)
  #define CH0_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MSK                 (0x00070000)
  #define CH0_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MIN                 (0)
  #define CH0_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH0_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH0_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_HSH                 (0x0310D090)

  #define CH0_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_OFF                 (24)
  #define CH0_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_WID                 ( 3)
  #define CH0_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MSK                 (0x07000000)
  #define CH0_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MIN                 (0)
  #define CH0_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH0_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH0_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_HSH                 (0x0318D090)

  #define CH0_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_OFF               (28)
  #define CH0_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_WID               ( 1)
  #define CH0_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MSK               (0x10000000)
  #define CH0_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MIN               (0)
  #define CH0_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MAX               (1) // 0x00000001
  #define CH0_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_DEF               (0x00000001)
  #define CH0_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_HSH               (0x011CD090)

#define CH0_SC0_CR_CADB_MRSCFG_REG                                     (0x0000D098)

  #define CH0_SC0_CR_CADB_MRSCFG_CS_CLOCKS_OFF                         ( 0)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_CLOCKS_WID                         ( 3)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_CLOCKS_MSK                         (0x00000007)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_CLOCKS_MIN                         (0)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_CLOCKS_MAX                         (7) // 0x00000007
  #define CH0_SC0_CR_CADB_MRSCFG_CS_CLOCKS_DEF                         (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_CLOCKS_HSH                         (0x4300D098)

  #define CH0_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_OFF                       ( 3)
  #define CH0_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_WID                       ( 4)
  #define CH0_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_MSK                       (0x00000078)
  #define CH0_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_MIN                       (0)
  #define CH0_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_MAX                       (15) // 0x0000000F
  #define CH0_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_DEF                       (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_HSH                       (0x4403D098)

  #define CH0_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_OFF                      ( 8)
  #define CH0_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_WID                      ( 3)
  #define CH0_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_MSK                      (0x00000700)
  #define CH0_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_MIN                      (0)
  #define CH0_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_MAX                      (7) // 0x00000007
  #define CH0_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_DEF                      (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_HSH                      (0x4308D098)

  #define CH0_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_OFF                (11)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_WID                ( 1)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MSK                (0x00000800)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MIN                (0)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MAX                (1) // 0x00000001
  #define CH0_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_DEF                (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_HSH                (0x410BD098)

  #define CH0_SC0_CR_CADB_MRSCFG_MRS_START_PTR_OFF                     (12)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_START_PTR_WID                     ( 3)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_START_PTR_MSK                     (0x00007000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_START_PTR_MIN                     (0)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_START_PTR_MAX                     (7) // 0x00000007
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_START_PTR_DEF                     (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_START_PTR_HSH                     (0x430CD098)

  #define CH0_SC0_CR_CADB_MRSCFG_MRS_END_PTR_OFF                       (16)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_END_PTR_WID                       ( 3)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_END_PTR_MSK                       (0x00070000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_END_PTR_MIN                       (0)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_END_PTR_MAX                       (7) // 0x00000007
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_END_PTR_DEF                       (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_END_PTR_HSH                       (0x4310D098)

  #define CH0_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_OFF                      (19)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_WID                      ( 3)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_MSK                      (0x00380000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_MIN                      (0)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_MAX                      (7) // 0x00000007
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_DEF                      (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_HSH                      (0x4313D098)

  #define CH0_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_OFF                       (22)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_WID                       ( 2)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_MSK                       (0x00C00000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_MIN                       (0)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_MAX                       (3) // 0x00000003
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_DEF                       (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_HSH                       (0x4216D098)

  #define CH0_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_OFF                     (24)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_WID                     (16)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_MSK                     (0x000000FFFF000000ULL)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_MIN                     (0)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_MAX                     (65535) // 0x0000FFFF
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_DEF                     (0x00000000)
  #define CH0_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_HSH                     (0x5018D098)

#define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_REG                      (0x0000D100)

  #define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_OFF     ( 0)
  #define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_WID     (64)
  #define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MSK     (0xFFFFFFFFFFFFFFFFULL)
  #define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MIN     (0)
  #define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MAX     (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_DEF     (0x40001000208)
  #define CH0_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_HSH     (0x4000D100)

#define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_REG                         (0x0000D108)

  #define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_OFF           ( 0)
  #define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_WID           (64)
  #define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MSK           (0xFFFFFFFFFFFFFFFFULL)
  #define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MIN           (0)
  #define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MAX           (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_DEF           (0xFFFFFFFFFFFFFFFF)
  #define CH0_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_HSH           (0x4000D108)

#define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_REG                        (0x0000D110)

  #define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_OFF         ( 0)
  #define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_WID         (64)
  #define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MSK         (0xFFFFFFFFFFFFFFFFULL)
  #define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MIN         (0)
  #define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MAX         (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_DEF         (0x4000100021A)
  #define CH0_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_HSH         (0x4000D110)

#define CH0_SC1_CR_CADB_CTL_REG                                        (0x0000D120)

  #define CH0_SC1_CR_CADB_CTL_START_TEST_OFF                           ( 0)
  #define CH0_SC1_CR_CADB_CTL_START_TEST_WID                           ( 1)
  #define CH0_SC1_CR_CADB_CTL_START_TEST_MSK                           (0x00000001)
  #define CH0_SC1_CR_CADB_CTL_START_TEST_MIN                           (0)
  #define CH0_SC1_CR_CADB_CTL_START_TEST_MAX                           (1) // 0x00000001
  #define CH0_SC1_CR_CADB_CTL_START_TEST_DEF                           (0x00000000)
  #define CH0_SC1_CR_CADB_CTL_START_TEST_HSH                           (0x0100D120)

  #define CH0_SC1_CR_CADB_CTL_STOP_TEST_OFF                            ( 1)
  #define CH0_SC1_CR_CADB_CTL_STOP_TEST_WID                            ( 1)
  #define CH0_SC1_CR_CADB_CTL_STOP_TEST_MSK                            (0x00000002)
  #define CH0_SC1_CR_CADB_CTL_STOP_TEST_MIN                            (0)
  #define CH0_SC1_CR_CADB_CTL_STOP_TEST_MAX                            (1) // 0x00000001
  #define CH0_SC1_CR_CADB_CTL_STOP_TEST_DEF                            (0x00000000)
  #define CH0_SC1_CR_CADB_CTL_STOP_TEST_HSH                            (0x0101D120)

#define CH0_SC1_CR_CADB_CFG_REG                                        (0x0000D124)

  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_START_OFF                   ( 0)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_START_WID                   ( 4)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_START_MSK                   (0x0000000F)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_START_MIN                   (0)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_START_MAX                   (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_START_DEF                   (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_START_HSH                   (0x0400D124)

  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_OFF                    ( 4)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_WID                    ( 4)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_MSK                    (0x000000F0)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_MIN                    (0)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_MAX                    (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_DEF                    (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_HSH                    (0x0404D124)

  #define CH0_SC1_CR_CADB_CFG_LANE_DESELECT_EN_OFF                     ( 8)
  #define CH0_SC1_CR_CADB_CFG_LANE_DESELECT_EN_WID                     ( 3)
  #define CH0_SC1_CR_CADB_CFG_LANE_DESELECT_EN_MSK                     (0x00000700)
  #define CH0_SC1_CR_CADB_CFG_LANE_DESELECT_EN_MIN                     (0)
  #define CH0_SC1_CR_CADB_CFG_LANE_DESELECT_EN_MAX                     (7) // 0x00000007
  #define CH0_SC1_CR_CADB_CFG_LANE_DESELECT_EN_DEF                     (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_LANE_DESELECT_EN_HSH                     (0x0308D124)

  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_OFF                      (11)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_WID                      ( 1)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_MSK                      (0x00000800)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_MIN                      (0)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_MAX                      (1) // 0x00000001
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_DEF                      (0x00000001)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_HSH                      (0x010BD124)

  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_OFF                 (12)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_WID                 ( 1)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MSK                 (0x00001000)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MIN                 (0)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MAX                 (1) // 0x00000001
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_DEF                 (0x00000001)
  #define CH0_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_HSH                 (0x010CD124)

  #define CH0_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_OFF              (13)
  #define CH0_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_WID              ( 3)
  #define CH0_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MSK              (0x0000E000)
  #define CH0_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MIN              (0)
  #define CH0_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MAX              (7) // 0x00000007
  #define CH0_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_DEF              (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_HSH              (0x030DD124)

  #define CH0_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_OFF               (16)
  #define CH0_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_WID               ( 3)
  #define CH0_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MSK               (0x00070000)
  #define CH0_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MIN               (0)
  #define CH0_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MAX               (7) // 0x00000007
  #define CH0_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_DEF               (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_HSH               (0x0310D124)

  #define CH0_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_OFF                    (24)
  #define CH0_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_WID                    ( 1)
  #define CH0_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_MSK                    (0x01000000)
  #define CH0_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_MIN                    (0)
  #define CH0_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_MAX                    (1) // 0x00000001
  #define CH0_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_DEF                    (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_HSH                    (0x0118D124)

  #define CH0_SC1_CR_CADB_CFG_GLOBAL_START_BIND_OFF                    (25)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_START_BIND_WID                    ( 1)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_START_BIND_MSK                    (0x02000000)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_START_BIND_MIN                    (0)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_START_BIND_MAX                    (1) // 0x00000001
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_START_BIND_DEF                    (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_START_BIND_HSH                    (0x0119D124)

  #define CH0_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_OFF                     (26)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_WID                     ( 1)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_MSK                     (0x04000000)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_MIN                     (0)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_MAX                     (1) // 0x00000001
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_DEF                     (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_HSH                     (0x011AD124)

  #define CH0_SC1_CR_CADB_CFG_CADB_MODE_OFF                            (29)
  #define CH0_SC1_CR_CADB_CFG_CADB_MODE_WID                            ( 3)
  #define CH0_SC1_CR_CADB_CFG_CADB_MODE_MSK                            (0xE0000000)
  #define CH0_SC1_CR_CADB_CFG_CADB_MODE_MIN                            (0)
  #define CH0_SC1_CR_CADB_CFG_CADB_MODE_MAX                            (7) // 0x00000007
  #define CH0_SC1_CR_CADB_CFG_CADB_MODE_DEF                            (0x00000000)
  #define CH0_SC1_CR_CADB_CFG_CADB_MODE_HSH                            (0x031DD124)

#define CH0_SC1_CR_CADB_DLY_REG                                        (0x0000D128)

  #define CH0_SC1_CR_CADB_DLY_START_DELAY_OFF                          ( 0)
  #define CH0_SC1_CR_CADB_DLY_START_DELAY_WID                          (10)
  #define CH0_SC1_CR_CADB_DLY_START_DELAY_MSK                          (0x000003FF)
  #define CH0_SC1_CR_CADB_DLY_START_DELAY_MIN                          (0)
  #define CH0_SC1_CR_CADB_DLY_START_DELAY_MAX                          (1023) // 0x000003FF
  #define CH0_SC1_CR_CADB_DLY_START_DELAY_DEF                          (0x00000000)
  #define CH0_SC1_CR_CADB_DLY_START_DELAY_HSH                          (0x0A00D128)

  #define CH0_SC1_CR_CADB_DLY_STOP_DELAY_OFF                           (16)
  #define CH0_SC1_CR_CADB_DLY_STOP_DELAY_WID                           (10)
  #define CH0_SC1_CR_CADB_DLY_STOP_DELAY_MSK                           (0x03FF0000)
  #define CH0_SC1_CR_CADB_DLY_STOP_DELAY_MIN                           (0)
  #define CH0_SC1_CR_CADB_DLY_STOP_DELAY_MAX                           (1023) // 0x000003FF
  #define CH0_SC1_CR_CADB_DLY_STOP_DELAY_DEF                           (0x00000000)
  #define CH0_SC1_CR_CADB_DLY_STOP_DELAY_HSH                           (0x0A10D128)

#define CH0_SC1_CR_CADB_STATUS_REG                                     (0x0000D12C)

  #define CH0_SC1_CR_CADB_STATUS_MRS_CURR_PTR_OFF                      (21)
  #define CH0_SC1_CR_CADB_STATUS_MRS_CURR_PTR_WID                      ( 3)
  #define CH0_SC1_CR_CADB_STATUS_MRS_CURR_PTR_MSK                      (0x00E00000)
  #define CH0_SC1_CR_CADB_STATUS_MRS_CURR_PTR_MIN                      (0)
  #define CH0_SC1_CR_CADB_STATUS_MRS_CURR_PTR_MAX                      (7) // 0x00000007
  #define CH0_SC1_CR_CADB_STATUS_MRS_CURR_PTR_DEF                      (0x00000000)
  #define CH0_SC1_CR_CADB_STATUS_MRS_CURR_PTR_HSH                      (0x0315D12C)

  #define CH0_SC1_CR_CADB_STATUS_TEST_ABORTED_OFF                      (24)
  #define CH0_SC1_CR_CADB_STATUS_TEST_ABORTED_WID                      ( 1)
  #define CH0_SC1_CR_CADB_STATUS_TEST_ABORTED_MSK                      (0x01000000)
  #define CH0_SC1_CR_CADB_STATUS_TEST_ABORTED_MIN                      (0)
  #define CH0_SC1_CR_CADB_STATUS_TEST_ABORTED_MAX                      (1) // 0x00000001
  #define CH0_SC1_CR_CADB_STATUS_TEST_ABORTED_DEF                      (0x00000000)
  #define CH0_SC1_CR_CADB_STATUS_TEST_ABORTED_HSH                      (0x0118D12C)

  #define CH0_SC1_CR_CADB_STATUS_ALGO_DONE_OFF                         (28)
  #define CH0_SC1_CR_CADB_STATUS_ALGO_DONE_WID                         ( 1)
  #define CH0_SC1_CR_CADB_STATUS_ALGO_DONE_MSK                         (0x10000000)
  #define CH0_SC1_CR_CADB_STATUS_ALGO_DONE_MIN                         (0)
  #define CH0_SC1_CR_CADB_STATUS_ALGO_DONE_MAX                         (1) // 0x00000001
  #define CH0_SC1_CR_CADB_STATUS_ALGO_DONE_DEF                         (0x00000000)
  #define CH0_SC1_CR_CADB_STATUS_ALGO_DONE_HSH                         (0x011CD12C)

  #define CH0_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_OFF             (29)
  #define CH0_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_WID             ( 1)
  #define CH0_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MSK             (0x20000000)
  #define CH0_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MIN             (0)
  #define CH0_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MAX             (1) // 0x00000001
  #define CH0_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_DEF             (0x00000000)
  #define CH0_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_HSH             (0x011DD12C)

  #define CH0_SC1_CR_CADB_STATUS_TEST_BUSY_OFF                         (30)
  #define CH0_SC1_CR_CADB_STATUS_TEST_BUSY_WID                         ( 1)
  #define CH0_SC1_CR_CADB_STATUS_TEST_BUSY_MSK                         (0x40000000)
  #define CH0_SC1_CR_CADB_STATUS_TEST_BUSY_MIN                         (0)
  #define CH0_SC1_CR_CADB_STATUS_TEST_BUSY_MAX                         (1) // 0x00000001
  #define CH0_SC1_CR_CADB_STATUS_TEST_BUSY_DEF                         (0x00000000)
  #define CH0_SC1_CR_CADB_STATUS_TEST_BUSY_HSH                         (0x011ED12C)

  #define CH0_SC1_CR_CADB_STATUS_TEST_DONE_OFF                         (31)
  #define CH0_SC1_CR_CADB_STATUS_TEST_DONE_WID                         ( 1)
  #define CH0_SC1_CR_CADB_STATUS_TEST_DONE_MSK                         (0x80000000)
  #define CH0_SC1_CR_CADB_STATUS_TEST_DONE_MIN                         (0)
  #define CH0_SC1_CR_CADB_STATUS_TEST_DONE_MAX                         (1) // 0x00000001
  #define CH0_SC1_CR_CADB_STATUS_TEST_DONE_DEF                         (0x00000000)
  #define CH0_SC1_CR_CADB_STATUS_TEST_DONE_HSH                         (0x011FD12C)

#define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_REG                          (0x0000D130)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_OFF            ( 0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_WID            ( 2)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MSK            (0x00000003)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MIN            (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_DEF            (0x00000001)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_HSH            (0x0200D130)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D130)

#define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_REG                          (0x0000D131)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_OFF            ( 0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_WID            ( 2)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MSK            (0x00000003)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MIN            (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_DEF            (0x00000001)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_HSH            (0x0200D131)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D131)

#define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_REG                          (0x0000D132)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_OFF            ( 0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_WID            ( 2)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MSK            (0x00000003)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MIN            (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_DEF            (0x00000001)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_HSH            (0x0200D132)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D132)

#define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_REG                         (0x0000D134)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_OFF                   ( 0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_WID                   (32)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MSK                   (0xFFFFFFFF)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MIN                   (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_DEF                   (0x0000AA55)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_HSH                   (0x2000D134)

#define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_REG                         (0x0000D138)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_OFF                   ( 0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_WID                   (32)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MSK                   (0xFFFFFFFF)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MIN                   (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_DEF                   (0x0000AA55)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_HSH                   (0x2000D138)

#define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_REG                         (0x0000D13C)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_OFF                   ( 0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_WID                   (32)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MSK                   (0xFFFFFFFF)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MIN                   (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_DEF                   (0x0000AA55)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_HSH                   (0x2000D13C)

#define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_REG                            (0x0000D140)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_OFF                    ( 0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_WID                    ( 1)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MSK                    (0x00000001)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MIN                    (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MAX                    (1) // 0x00000001
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_DEF                    (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_HSH                    (0x0100D140)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_OFF             ( 4)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_WID             ( 4)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MSK             (0x000000F0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MIN             (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MAX             (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_DEF             (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_HSH             (0x0404D140)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_OFF                    ( 8)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_WID                    ( 8)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MSK                    (0x0000FF00)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MIN                    (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MAX                    (255) // 0x000000FF
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_DEF                    (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_HSH                    (0x0808D140)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_OFF                    (16)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_WID                    ( 8)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MSK                    (0x00FF0000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MIN                    (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MAX                    (255) // 0x000000FF
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_DEF                    (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_HSH                    (0x0810D140)

  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_OFF                    (24)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_WID                    ( 8)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MSK                    (0xFF000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MIN                    (0)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MAX                    (255) // 0x000000FF
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_DEF                    (0x00000000)
  #define CH0_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_HSH                    (0x0818D140)

#define CH0_SC1_CR_CADB_BUF_0_REG                                      (0x0000D148)

  #define CH0_SC1_CR_CADB_BUF_0_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_0_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_0_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_0_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_0_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_0_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_CS_HSH                                 (0x4400D148)

  #define CH0_SC1_CR_CADB_BUF_0_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_0_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_0_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_0_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_0_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_0_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_CID_HSH                                (0x4304D148)

  #define CH0_SC1_CR_CADB_BUF_0_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_0_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_0_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_0_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_0_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_0_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_ODT_HSH                                (0x4407D148)

  #define CH0_SC1_CR_CADB_BUF_0_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_0_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_0_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_0_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_0_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_0_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_CKE_HSH                                (0x440BD148)

  #define CH0_SC1_CR_CADB_BUF_0_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_0_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_0_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_0_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_0_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_0_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_USE_HALF_CA_HSH                        (0x410FD148)

  #define CH0_SC1_CR_CADB_BUF_0_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_0_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_0_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_0_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_0_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_0_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_VAL_HSH                                (0x4110D148)

  #define CH0_SC1_CR_CADB_BUF_0_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_0_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_0_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_0_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_0_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_0_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_PAR_HSH                                (0x4111D148)

  #define CH0_SC1_CR_CADB_BUF_0_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_0_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_0_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_0_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_0_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_0_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_0_CA_HSH                                 (0x5812D148)

#define CH0_SC1_CR_CADB_BUF_1_REG                                      (0x0000D150)

  #define CH0_SC1_CR_CADB_BUF_1_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_1_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_1_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_1_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_1_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_1_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_CS_HSH                                 (0x4400D150)

  #define CH0_SC1_CR_CADB_BUF_1_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_1_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_1_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_1_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_1_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_1_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_CID_HSH                                (0x4304D150)

  #define CH0_SC1_CR_CADB_BUF_1_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_1_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_1_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_1_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_1_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_1_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_ODT_HSH                                (0x4407D150)

  #define CH0_SC1_CR_CADB_BUF_1_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_1_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_1_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_1_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_1_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_1_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_CKE_HSH                                (0x440BD150)

  #define CH0_SC1_CR_CADB_BUF_1_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_1_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_1_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_1_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_1_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_1_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_USE_HALF_CA_HSH                        (0x410FD150)

  #define CH0_SC1_CR_CADB_BUF_1_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_1_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_1_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_1_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_1_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_1_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_VAL_HSH                                (0x4110D150)

  #define CH0_SC1_CR_CADB_BUF_1_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_1_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_1_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_1_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_1_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_1_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_PAR_HSH                                (0x4111D150)

  #define CH0_SC1_CR_CADB_BUF_1_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_1_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_1_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_1_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_1_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_1_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_1_CA_HSH                                 (0x5812D150)

#define CH0_SC1_CR_CADB_BUF_2_REG                                      (0x0000D158)

  #define CH0_SC1_CR_CADB_BUF_2_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_2_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_2_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_2_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_2_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_2_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_CS_HSH                                 (0x4400D158)

  #define CH0_SC1_CR_CADB_BUF_2_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_2_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_2_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_2_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_2_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_2_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_CID_HSH                                (0x4304D158)

  #define CH0_SC1_CR_CADB_BUF_2_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_2_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_2_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_2_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_2_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_2_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_ODT_HSH                                (0x4407D158)

  #define CH0_SC1_CR_CADB_BUF_2_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_2_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_2_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_2_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_2_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_2_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_CKE_HSH                                (0x440BD158)

  #define CH0_SC1_CR_CADB_BUF_2_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_2_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_2_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_2_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_2_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_2_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_USE_HALF_CA_HSH                        (0x410FD158)

  #define CH0_SC1_CR_CADB_BUF_2_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_2_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_2_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_2_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_2_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_2_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_VAL_HSH                                (0x4110D158)

  #define CH0_SC1_CR_CADB_BUF_2_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_2_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_2_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_2_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_2_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_2_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_PAR_HSH                                (0x4111D158)

  #define CH0_SC1_CR_CADB_BUF_2_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_2_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_2_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_2_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_2_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_2_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_2_CA_HSH                                 (0x5812D158)

#define CH0_SC1_CR_CADB_BUF_3_REG                                      (0x0000D160)

  #define CH0_SC1_CR_CADB_BUF_3_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_3_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_3_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_3_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_3_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_3_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_CS_HSH                                 (0x4400D160)

  #define CH0_SC1_CR_CADB_BUF_3_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_3_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_3_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_3_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_3_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_3_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_CID_HSH                                (0x4304D160)

  #define CH0_SC1_CR_CADB_BUF_3_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_3_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_3_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_3_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_3_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_3_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_ODT_HSH                                (0x4407D160)

  #define CH0_SC1_CR_CADB_BUF_3_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_3_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_3_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_3_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_3_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_3_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_CKE_HSH                                (0x440BD160)

  #define CH0_SC1_CR_CADB_BUF_3_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_3_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_3_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_3_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_3_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_3_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_USE_HALF_CA_HSH                        (0x410FD160)

  #define CH0_SC1_CR_CADB_BUF_3_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_3_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_3_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_3_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_3_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_3_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_VAL_HSH                                (0x4110D160)

  #define CH0_SC1_CR_CADB_BUF_3_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_3_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_3_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_3_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_3_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_3_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_PAR_HSH                                (0x4111D160)

  #define CH0_SC1_CR_CADB_BUF_3_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_3_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_3_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_3_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_3_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_3_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_3_CA_HSH                                 (0x5812D160)

#define CH0_SC1_CR_CADB_BUF_4_REG                                      (0x0000D168)

  #define CH0_SC1_CR_CADB_BUF_4_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_4_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_4_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_4_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_4_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_4_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_CS_HSH                                 (0x4400D168)

  #define CH0_SC1_CR_CADB_BUF_4_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_4_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_4_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_4_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_4_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_4_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_CID_HSH                                (0x4304D168)

  #define CH0_SC1_CR_CADB_BUF_4_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_4_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_4_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_4_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_4_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_4_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_ODT_HSH                                (0x4407D168)

  #define CH0_SC1_CR_CADB_BUF_4_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_4_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_4_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_4_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_4_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_4_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_CKE_HSH                                (0x440BD168)

  #define CH0_SC1_CR_CADB_BUF_4_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_4_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_4_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_4_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_4_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_4_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_USE_HALF_CA_HSH                        (0x410FD168)

  #define CH0_SC1_CR_CADB_BUF_4_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_4_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_4_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_4_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_4_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_4_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_VAL_HSH                                (0x4110D168)

  #define CH0_SC1_CR_CADB_BUF_4_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_4_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_4_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_4_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_4_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_4_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_PAR_HSH                                (0x4111D168)

  #define CH0_SC1_CR_CADB_BUF_4_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_4_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_4_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_4_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_4_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_4_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_4_CA_HSH                                 (0x5812D168)

#define CH0_SC1_CR_CADB_BUF_5_REG                                      (0x0000D170)

  #define CH0_SC1_CR_CADB_BUF_5_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_5_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_5_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_5_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_5_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_5_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_CS_HSH                                 (0x4400D170)

  #define CH0_SC1_CR_CADB_BUF_5_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_5_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_5_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_5_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_5_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_5_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_CID_HSH                                (0x4304D170)

  #define CH0_SC1_CR_CADB_BUF_5_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_5_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_5_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_5_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_5_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_5_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_ODT_HSH                                (0x4407D170)

  #define CH0_SC1_CR_CADB_BUF_5_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_5_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_5_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_5_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_5_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_5_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_CKE_HSH                                (0x440BD170)

  #define CH0_SC1_CR_CADB_BUF_5_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_5_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_5_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_5_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_5_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_5_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_USE_HALF_CA_HSH                        (0x410FD170)

  #define CH0_SC1_CR_CADB_BUF_5_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_5_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_5_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_5_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_5_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_5_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_VAL_HSH                                (0x4110D170)

  #define CH0_SC1_CR_CADB_BUF_5_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_5_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_5_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_5_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_5_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_5_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_PAR_HSH                                (0x4111D170)

  #define CH0_SC1_CR_CADB_BUF_5_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_5_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_5_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_5_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_5_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_5_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_5_CA_HSH                                 (0x5812D170)

#define CH0_SC1_CR_CADB_BUF_6_REG                                      (0x0000D178)

  #define CH0_SC1_CR_CADB_BUF_6_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_6_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_6_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_6_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_6_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_6_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_CS_HSH                                 (0x4400D178)

  #define CH0_SC1_CR_CADB_BUF_6_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_6_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_6_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_6_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_6_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_6_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_CID_HSH                                (0x4304D178)

  #define CH0_SC1_CR_CADB_BUF_6_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_6_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_6_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_6_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_6_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_6_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_ODT_HSH                                (0x4407D178)

  #define CH0_SC1_CR_CADB_BUF_6_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_6_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_6_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_6_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_6_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_6_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_CKE_HSH                                (0x440BD178)

  #define CH0_SC1_CR_CADB_BUF_6_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_6_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_6_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_6_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_6_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_6_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_USE_HALF_CA_HSH                        (0x410FD178)

  #define CH0_SC1_CR_CADB_BUF_6_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_6_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_6_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_6_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_6_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_6_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_VAL_HSH                                (0x4110D178)

  #define CH0_SC1_CR_CADB_BUF_6_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_6_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_6_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_6_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_6_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_6_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_PAR_HSH                                (0x4111D178)

  #define CH0_SC1_CR_CADB_BUF_6_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_6_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_6_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_6_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_6_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_6_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_6_CA_HSH                                 (0x5812D178)

#define CH0_SC1_CR_CADB_BUF_7_REG                                      (0x0000D180)

  #define CH0_SC1_CR_CADB_BUF_7_CS_OFF                                 ( 0)
  #define CH0_SC1_CR_CADB_BUF_7_CS_WID                                 ( 4)
  #define CH0_SC1_CR_CADB_BUF_7_CS_MSK                                 (0x0000000F)
  #define CH0_SC1_CR_CADB_BUF_7_CS_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_7_CS_MAX                                 (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_7_CS_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_CS_HSH                                 (0x4400D180)

  #define CH0_SC1_CR_CADB_BUF_7_CID_OFF                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_7_CID_WID                                ( 3)
  #define CH0_SC1_CR_CADB_BUF_7_CID_MSK                                (0x00000070)
  #define CH0_SC1_CR_CADB_BUF_7_CID_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_7_CID_MAX                                (7) // 0x00000007
  #define CH0_SC1_CR_CADB_BUF_7_CID_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_CID_HSH                                (0x4304D180)

  #define CH0_SC1_CR_CADB_BUF_7_ODT_OFF                                ( 7)
  #define CH0_SC1_CR_CADB_BUF_7_ODT_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_7_ODT_MSK                                (0x00000780)
  #define CH0_SC1_CR_CADB_BUF_7_ODT_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_7_ODT_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_7_ODT_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_ODT_HSH                                (0x4407D180)

  #define CH0_SC1_CR_CADB_BUF_7_CKE_OFF                                (11)
  #define CH0_SC1_CR_CADB_BUF_7_CKE_WID                                ( 4)
  #define CH0_SC1_CR_CADB_BUF_7_CKE_MSK                                (0x00007800)
  #define CH0_SC1_CR_CADB_BUF_7_CKE_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_7_CKE_MAX                                (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_BUF_7_CKE_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_CKE_HSH                                (0x440BD180)

  #define CH0_SC1_CR_CADB_BUF_7_USE_HALF_CA_OFF                        (15)
  #define CH0_SC1_CR_CADB_BUF_7_USE_HALF_CA_WID                        ( 1)
  #define CH0_SC1_CR_CADB_BUF_7_USE_HALF_CA_MSK                        (0x00008000)
  #define CH0_SC1_CR_CADB_BUF_7_USE_HALF_CA_MIN                        (0)
  #define CH0_SC1_CR_CADB_BUF_7_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_7_USE_HALF_CA_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_USE_HALF_CA_HSH                        (0x410FD180)

  #define CH0_SC1_CR_CADB_BUF_7_VAL_OFF                                (16)
  #define CH0_SC1_CR_CADB_BUF_7_VAL_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_7_VAL_MSK                                (0x00010000)
  #define CH0_SC1_CR_CADB_BUF_7_VAL_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_7_VAL_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_7_VAL_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_VAL_HSH                                (0x4110D180)

  #define CH0_SC1_CR_CADB_BUF_7_PAR_OFF                                (17)
  #define CH0_SC1_CR_CADB_BUF_7_PAR_WID                                ( 1)
  #define CH0_SC1_CR_CADB_BUF_7_PAR_MSK                                (0x00020000)
  #define CH0_SC1_CR_CADB_BUF_7_PAR_MIN                                (0)
  #define CH0_SC1_CR_CADB_BUF_7_PAR_MAX                                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_BUF_7_PAR_DEF                                (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_PAR_HSH                                (0x4111D180)

  #define CH0_SC1_CR_CADB_BUF_7_CA_OFF                                 (18)
  #define CH0_SC1_CR_CADB_BUF_7_CA_WID                                 (24)
  #define CH0_SC1_CR_CADB_BUF_7_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH0_SC1_CR_CADB_BUF_7_CA_MIN                                 (0)
  #define CH0_SC1_CR_CADB_BUF_7_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH0_SC1_CR_CADB_BUF_7_CA_DEF                                 (0x00000000)
  #define CH0_SC1_CR_CADB_BUF_7_CA_HSH                                 (0x5812D180)

#define CH0_SC1_CR_CADB_AO_MRSCFG_REG                                  (0x0000D188)

  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_OFF                  ( 0)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_WID                  ( 1)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MSK                  (0x00000001)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MIN                  (0)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MAX                  (1) // 0x00000001
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_DEF                  (0x00000000)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_HSH                  (0x0100D188)

  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_OFF                        ( 1)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_WID                        ( 4)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_MSK                        (0x0000001E)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_MIN                        (0)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_MAX                        (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_DEF                        (0x00000000)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_HSH                        (0x0401D188)

  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_OFF                 ( 8)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_WID                 (16)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MSK                 (0x00FFFF00)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MIN                 (0)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MAX                 (65535) // 0x0000FFFF
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_DEF                 (0x00000000)
  #define CH0_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_HSH                 (0x1008D188)

#define CH0_SC1_CR_CADB_SELCFG_REG                                     (0x0000D190)

  #define CH0_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_OFF                  ( 0)
  #define CH0_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_WID                  ( 3)
  #define CH0_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_MSK                  (0x00000007)
  #define CH0_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_MIN                  (0)
  #define CH0_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH0_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH0_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_HSH                  (0x0300D190)

  #define CH0_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_OFF                  ( 8)
  #define CH0_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_WID                  ( 3)
  #define CH0_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_MSK                  (0x00000700)
  #define CH0_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_MIN                  (0)
  #define CH0_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH0_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH0_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_HSH                  (0x0308D190)

  #define CH0_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_OFF                 (16)
  #define CH0_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_WID                 ( 3)
  #define CH0_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MSK                 (0x00070000)
  #define CH0_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MIN                 (0)
  #define CH0_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH0_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH0_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_HSH                 (0x0310D190)

  #define CH0_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_OFF                 (24)
  #define CH0_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_WID                 ( 3)
  #define CH0_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MSK                 (0x07000000)
  #define CH0_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MIN                 (0)
  #define CH0_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH0_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH0_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_HSH                 (0x0318D190)

  #define CH0_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_OFF               (28)
  #define CH0_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_WID               ( 1)
  #define CH0_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MSK               (0x10000000)
  #define CH0_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MIN               (0)
  #define CH0_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MAX               (1) // 0x00000001
  #define CH0_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_DEF               (0x00000001)
  #define CH0_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_HSH               (0x011CD190)

#define CH0_SC1_CR_CADB_MRSCFG_REG                                     (0x0000D198)

  #define CH0_SC1_CR_CADB_MRSCFG_CS_CLOCKS_OFF                         ( 0)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_CLOCKS_WID                         ( 3)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_CLOCKS_MSK                         (0x00000007)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_CLOCKS_MIN                         (0)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_CLOCKS_MAX                         (7) // 0x00000007
  #define CH0_SC1_CR_CADB_MRSCFG_CS_CLOCKS_DEF                         (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_CLOCKS_HSH                         (0x4300D198)

  #define CH0_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_OFF                       ( 3)
  #define CH0_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_WID                       ( 4)
  #define CH0_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_MSK                       (0x00000078)
  #define CH0_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_MIN                       (0)
  #define CH0_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_MAX                       (15) // 0x0000000F
  #define CH0_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_DEF                       (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_HSH                       (0x4403D198)

  #define CH0_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_OFF                      ( 8)
  #define CH0_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_WID                      ( 3)
  #define CH0_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_MSK                      (0x00000700)
  #define CH0_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_MIN                      (0)
  #define CH0_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_MAX                      (7) // 0x00000007
  #define CH0_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_DEF                      (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_HSH                      (0x4308D198)

  #define CH0_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_OFF                (11)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_WID                ( 1)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MSK                (0x00000800)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MIN                (0)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MAX                (1) // 0x00000001
  #define CH0_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_DEF                (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_HSH                (0x410BD198)

  #define CH0_SC1_CR_CADB_MRSCFG_MRS_START_PTR_OFF                     (12)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_START_PTR_WID                     ( 3)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_START_PTR_MSK                     (0x00007000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_START_PTR_MIN                     (0)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_START_PTR_MAX                     (7) // 0x00000007
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_START_PTR_DEF                     (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_START_PTR_HSH                     (0x430CD198)

  #define CH0_SC1_CR_CADB_MRSCFG_MRS_END_PTR_OFF                       (16)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_END_PTR_WID                       ( 3)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_END_PTR_MSK                       (0x00070000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_END_PTR_MIN                       (0)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_END_PTR_MAX                       (7) // 0x00000007
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_END_PTR_DEF                       (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_END_PTR_HSH                       (0x4310D198)

  #define CH0_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_OFF                      (19)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_WID                      ( 3)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_MSK                      (0x00380000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_MIN                      (0)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_MAX                      (7) // 0x00000007
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_DEF                      (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_HSH                      (0x4313D198)

  #define CH0_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_OFF                       (22)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_WID                       ( 2)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_MSK                       (0x00C00000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_MIN                       (0)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_MAX                       (3) // 0x00000003
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_DEF                       (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_HSH                       (0x4216D198)

  #define CH0_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_OFF                     (24)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_WID                     (16)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_MSK                     (0x000000FFFF000000ULL)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_MIN                     (0)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_MAX                     (65535) // 0x0000FFFF
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_DEF                     (0x00000000)
  #define CH0_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_HSH                     (0x5018D198)

#define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_REG                      (0x0000D200)

  #define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_OFF     ( 0)
  #define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_WID     (64)
  #define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MSK     (0xFFFFFFFFFFFFFFFFULL)
  #define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MIN     (0)
  #define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MAX     (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_DEF     (0x40001000208)
  #define CH1_SC0_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_HSH     (0x4000D200)

#define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_REG                         (0x0000D208)

  #define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_OFF           ( 0)
  #define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_WID           (64)
  #define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MSK           (0xFFFFFFFFFFFFFFFFULL)
  #define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MIN           (0)
  #define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MAX           (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_DEF           (0xFFFFFFFFFFFFFFFF)
  #define CH1_SC0_CR_CADB_ACCESS_READ_POLICY_Read_Policy_HSH           (0x4000D208)

#define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_REG                        (0x0000D210)

  #define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_OFF         ( 0)
  #define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_WID         (64)
  #define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MSK         (0xFFFFFFFFFFFFFFFFULL)
  #define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MIN         (0)
  #define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MAX         (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_DEF         (0x4000100021A)
  #define CH1_SC0_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_HSH         (0x4000D210)

#define CH1_SC0_CR_CADB_CTL_REG                                        (0x0000D220)

  #define CH1_SC0_CR_CADB_CTL_START_TEST_OFF                           ( 0)
  #define CH1_SC0_CR_CADB_CTL_START_TEST_WID                           ( 1)
  #define CH1_SC0_CR_CADB_CTL_START_TEST_MSK                           (0x00000001)
  #define CH1_SC0_CR_CADB_CTL_START_TEST_MIN                           (0)
  #define CH1_SC0_CR_CADB_CTL_START_TEST_MAX                           (1) // 0x00000001
  #define CH1_SC0_CR_CADB_CTL_START_TEST_DEF                           (0x00000000)
  #define CH1_SC0_CR_CADB_CTL_START_TEST_HSH                           (0x0100D220)

  #define CH1_SC0_CR_CADB_CTL_STOP_TEST_OFF                            ( 1)
  #define CH1_SC0_CR_CADB_CTL_STOP_TEST_WID                            ( 1)
  #define CH1_SC0_CR_CADB_CTL_STOP_TEST_MSK                            (0x00000002)
  #define CH1_SC0_CR_CADB_CTL_STOP_TEST_MIN                            (0)
  #define CH1_SC0_CR_CADB_CTL_STOP_TEST_MAX                            (1) // 0x00000001
  #define CH1_SC0_CR_CADB_CTL_STOP_TEST_DEF                            (0x00000000)
  #define CH1_SC0_CR_CADB_CTL_STOP_TEST_HSH                            (0x0101D220)

#define CH1_SC0_CR_CADB_CFG_REG                                        (0x0000D224)

  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_START_OFF                   ( 0)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_START_WID                   ( 4)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_START_MSK                   (0x0000000F)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_START_MIN                   (0)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_START_MAX                   (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_START_DEF                   (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_START_HSH                   (0x0400D224)

  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_OFF                    ( 4)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_WID                    ( 4)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_MSK                    (0x000000F0)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_MIN                    (0)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_MAX                    (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_DEF                    (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_CMD_DESELECT_STOP_HSH                    (0x0404D224)

  #define CH1_SC0_CR_CADB_CFG_LANE_DESELECT_EN_OFF                     ( 8)
  #define CH1_SC0_CR_CADB_CFG_LANE_DESELECT_EN_WID                     ( 3)
  #define CH1_SC0_CR_CADB_CFG_LANE_DESELECT_EN_MSK                     (0x00000700)
  #define CH1_SC0_CR_CADB_CFG_LANE_DESELECT_EN_MIN                     (0)
  #define CH1_SC0_CR_CADB_CFG_LANE_DESELECT_EN_MAX                     (7) // 0x00000007
  #define CH1_SC0_CR_CADB_CFG_LANE_DESELECT_EN_DEF                     (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_LANE_DESELECT_EN_HSH                     (0x0308D224)

  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_OFF                      (11)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_WID                      ( 1)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_MSK                      (0x00000800)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_MIN                      (0)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_MAX                      (1) // 0x00000001
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_DEF                      (0x00000001)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_EN_HSH                      (0x010BD224)

  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_OFF                 (12)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_WID                 ( 1)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MSK                 (0x00001000)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MIN                 (0)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MAX                 (1) // 0x00000001
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_DEF                 (0x00000001)
  #define CH1_SC0_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_HSH                 (0x010CD224)

  #define CH1_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_OFF              (13)
  #define CH1_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_WID              ( 3)
  #define CH1_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MSK              (0x0000E000)
  #define CH1_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MIN              (0)
  #define CH1_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MAX              (7) // 0x00000007
  #define CH1_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_DEF              (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_HSH              (0x030DD224)

  #define CH1_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_OFF               (16)
  #define CH1_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_WID               ( 3)
  #define CH1_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MSK               (0x00070000)
  #define CH1_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MIN               (0)
  #define CH1_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MAX               (7) // 0x00000007
  #define CH1_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_DEF               (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_HSH               (0x0310D224)

  #define CH1_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_OFF                    (24)
  #define CH1_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_WID                    ( 1)
  #define CH1_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_MSK                    (0x01000000)
  #define CH1_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_MIN                    (0)
  #define CH1_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_MAX                    (1) // 0x00000001
  #define CH1_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_DEF                    (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_CADB_TO_CPGC_BIND_HSH                    (0x0118D224)

  #define CH1_SC0_CR_CADB_CFG_GLOBAL_START_BIND_OFF                    (25)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_START_BIND_WID                    ( 1)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_START_BIND_MSK                    (0x02000000)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_START_BIND_MIN                    (0)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_START_BIND_MAX                    (1) // 0x00000001
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_START_BIND_DEF                    (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_START_BIND_HSH                    (0x0119D224)

  #define CH1_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_OFF                     (26)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_WID                     ( 1)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_MSK                     (0x04000000)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_MIN                     (0)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_MAX                     (1) // 0x00000001
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_DEF                     (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_GLOBAL_STOP_BIND_HSH                     (0x011AD224)

  #define CH1_SC0_CR_CADB_CFG_CADB_MODE_OFF                            (29)
  #define CH1_SC0_CR_CADB_CFG_CADB_MODE_WID                            ( 3)
  #define CH1_SC0_CR_CADB_CFG_CADB_MODE_MSK                            (0xE0000000)
  #define CH1_SC0_CR_CADB_CFG_CADB_MODE_MIN                            (0)
  #define CH1_SC0_CR_CADB_CFG_CADB_MODE_MAX                            (7) // 0x00000007
  #define CH1_SC0_CR_CADB_CFG_CADB_MODE_DEF                            (0x00000000)
  #define CH1_SC0_CR_CADB_CFG_CADB_MODE_HSH                            (0x031DD224)

#define CH1_SC0_CR_CADB_DLY_REG                                        (0x0000D228)

  #define CH1_SC0_CR_CADB_DLY_START_DELAY_OFF                          ( 0)
  #define CH1_SC0_CR_CADB_DLY_START_DELAY_WID                          (10)
  #define CH1_SC0_CR_CADB_DLY_START_DELAY_MSK                          (0x000003FF)
  #define CH1_SC0_CR_CADB_DLY_START_DELAY_MIN                          (0)
  #define CH1_SC0_CR_CADB_DLY_START_DELAY_MAX                          (1023) // 0x000003FF
  #define CH1_SC0_CR_CADB_DLY_START_DELAY_DEF                          (0x00000000)
  #define CH1_SC0_CR_CADB_DLY_START_DELAY_HSH                          (0x0A00D228)

  #define CH1_SC0_CR_CADB_DLY_STOP_DELAY_OFF                           (16)
  #define CH1_SC0_CR_CADB_DLY_STOP_DELAY_WID                           (10)
  #define CH1_SC0_CR_CADB_DLY_STOP_DELAY_MSK                           (0x03FF0000)
  #define CH1_SC0_CR_CADB_DLY_STOP_DELAY_MIN                           (0)
  #define CH1_SC0_CR_CADB_DLY_STOP_DELAY_MAX                           (1023) // 0x000003FF
  #define CH1_SC0_CR_CADB_DLY_STOP_DELAY_DEF                           (0x00000000)
  #define CH1_SC0_CR_CADB_DLY_STOP_DELAY_HSH                           (0x0A10D228)

#define CH1_SC0_CR_CADB_STATUS_REG                                     (0x0000D22C)

  #define CH1_SC0_CR_CADB_STATUS_MRS_CURR_PTR_OFF                      (21)
  #define CH1_SC0_CR_CADB_STATUS_MRS_CURR_PTR_WID                      ( 3)
  #define CH1_SC0_CR_CADB_STATUS_MRS_CURR_PTR_MSK                      (0x00E00000)
  #define CH1_SC0_CR_CADB_STATUS_MRS_CURR_PTR_MIN                      (0)
  #define CH1_SC0_CR_CADB_STATUS_MRS_CURR_PTR_MAX                      (7) // 0x00000007
  #define CH1_SC0_CR_CADB_STATUS_MRS_CURR_PTR_DEF                      (0x00000000)
  #define CH1_SC0_CR_CADB_STATUS_MRS_CURR_PTR_HSH                      (0x0315D22C)

  #define CH1_SC0_CR_CADB_STATUS_TEST_ABORTED_OFF                      (24)
  #define CH1_SC0_CR_CADB_STATUS_TEST_ABORTED_WID                      ( 1)
  #define CH1_SC0_CR_CADB_STATUS_TEST_ABORTED_MSK                      (0x01000000)
  #define CH1_SC0_CR_CADB_STATUS_TEST_ABORTED_MIN                      (0)
  #define CH1_SC0_CR_CADB_STATUS_TEST_ABORTED_MAX                      (1) // 0x00000001
  #define CH1_SC0_CR_CADB_STATUS_TEST_ABORTED_DEF                      (0x00000000)
  #define CH1_SC0_CR_CADB_STATUS_TEST_ABORTED_HSH                      (0x0118D22C)

  #define CH1_SC0_CR_CADB_STATUS_ALGO_DONE_OFF                         (28)
  #define CH1_SC0_CR_CADB_STATUS_ALGO_DONE_WID                         ( 1)
  #define CH1_SC0_CR_CADB_STATUS_ALGO_DONE_MSK                         (0x10000000)
  #define CH1_SC0_CR_CADB_STATUS_ALGO_DONE_MIN                         (0)
  #define CH1_SC0_CR_CADB_STATUS_ALGO_DONE_MAX                         (1) // 0x00000001
  #define CH1_SC0_CR_CADB_STATUS_ALGO_DONE_DEF                         (0x00000000)
  #define CH1_SC0_CR_CADB_STATUS_ALGO_DONE_HSH                         (0x011CD22C)

  #define CH1_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_OFF             (29)
  #define CH1_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_WID             ( 1)
  #define CH1_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MSK             (0x20000000)
  #define CH1_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MIN             (0)
  #define CH1_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MAX             (1) // 0x00000001
  #define CH1_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_DEF             (0x00000000)
  #define CH1_SC0_CR_CADB_STATUS_START_TEST_DELAY_BUSY_HSH             (0x011DD22C)

  #define CH1_SC0_CR_CADB_STATUS_TEST_BUSY_OFF                         (30)
  #define CH1_SC0_CR_CADB_STATUS_TEST_BUSY_WID                         ( 1)
  #define CH1_SC0_CR_CADB_STATUS_TEST_BUSY_MSK                         (0x40000000)
  #define CH1_SC0_CR_CADB_STATUS_TEST_BUSY_MIN                         (0)
  #define CH1_SC0_CR_CADB_STATUS_TEST_BUSY_MAX                         (1) // 0x00000001
  #define CH1_SC0_CR_CADB_STATUS_TEST_BUSY_DEF                         (0x00000000)
  #define CH1_SC0_CR_CADB_STATUS_TEST_BUSY_HSH                         (0x011ED22C)

  #define CH1_SC0_CR_CADB_STATUS_TEST_DONE_OFF                         (31)
  #define CH1_SC0_CR_CADB_STATUS_TEST_DONE_WID                         ( 1)
  #define CH1_SC0_CR_CADB_STATUS_TEST_DONE_MSK                         (0x80000000)
  #define CH1_SC0_CR_CADB_STATUS_TEST_DONE_MIN                         (0)
  #define CH1_SC0_CR_CADB_STATUS_TEST_DONE_MAX                         (1) // 0x00000001
  #define CH1_SC0_CR_CADB_STATUS_TEST_DONE_DEF                         (0x00000000)
  #define CH1_SC0_CR_CADB_STATUS_TEST_DONE_HSH                         (0x011FD22C)

#define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_REG                          (0x0000D230)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_OFF            ( 0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_WID            ( 2)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MSK            (0x00000003)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MIN            (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_DEF            (0x00000001)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_HSH            (0x0200D230)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D230)

#define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_REG                          (0x0000D231)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_OFF            ( 0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_WID            ( 2)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MSK            (0x00000003)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MIN            (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_DEF            (0x00000001)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_HSH            (0x0200D231)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D231)

#define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_REG                          (0x0000D232)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_OFF            ( 0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_WID            ( 2)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MSK            (0x00000003)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MIN            (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_DEF            (0x00000001)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_HSH            (0x0200D232)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D232)

#define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_REG                         (0x0000D234)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_OFF                   ( 0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_WID                   (32)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MSK                   (0xFFFFFFFF)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MIN                   (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_DEF                   (0x0000AA55)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_HSH                   (0x2000D234)

#define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_REG                         (0x0000D238)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_OFF                   ( 0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_WID                   (32)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MSK                   (0xFFFFFFFF)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MIN                   (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_DEF                   (0x0000AA55)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_HSH                   (0x2000D238)

#define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_REG                         (0x0000D23C)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_OFF                   ( 0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_WID                   (32)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MSK                   (0xFFFFFFFF)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MIN                   (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_DEF                   (0x0000AA55)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_HSH                   (0x2000D23C)

#define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_REG                            (0x0000D240)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_OFF                    ( 0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_WID                    ( 1)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MSK                    (0x00000001)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MIN                    (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MAX                    (1) // 0x00000001
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_DEF                    (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_HSH                    (0x0100D240)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_OFF             ( 4)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_WID             ( 4)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MSK             (0x000000F0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MIN             (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MAX             (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_DEF             (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_HSH             (0x0404D240)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_OFF                    ( 8)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_WID                    ( 8)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MSK                    (0x0000FF00)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MIN                    (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MAX                    (255) // 0x000000FF
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_DEF                    (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_HSH                    (0x0808D240)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_OFF                    (16)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_WID                    ( 8)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MSK                    (0x00FF0000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MIN                    (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MAX                    (255) // 0x000000FF
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_DEF                    (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_HSH                    (0x0810D240)

  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_OFF                    (24)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_WID                    ( 8)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MSK                    (0xFF000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MIN                    (0)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MAX                    (255) // 0x000000FF
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_DEF                    (0x00000000)
  #define CH1_SC0_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_HSH                    (0x0818D240)

#define CH1_SC0_CR_CADB_BUF_0_REG                                      (0x0000D248)

  #define CH1_SC0_CR_CADB_BUF_0_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_0_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_0_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_0_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_0_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_0_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_CS_HSH                                 (0x4400D248)

  #define CH1_SC0_CR_CADB_BUF_0_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_0_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_0_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_0_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_0_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_0_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_CID_HSH                                (0x4304D248)

  #define CH1_SC0_CR_CADB_BUF_0_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_0_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_0_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_0_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_0_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_0_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_ODT_HSH                                (0x4407D248)

  #define CH1_SC0_CR_CADB_BUF_0_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_0_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_0_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_0_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_0_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_0_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_CKE_HSH                                (0x440BD248)

  #define CH1_SC0_CR_CADB_BUF_0_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_0_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_0_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_0_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_0_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_0_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_USE_HALF_CA_HSH                        (0x410FD248)

  #define CH1_SC0_CR_CADB_BUF_0_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_0_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_0_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_0_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_0_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_0_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_VAL_HSH                                (0x4110D248)

  #define CH1_SC0_CR_CADB_BUF_0_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_0_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_0_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_0_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_0_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_0_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_PAR_HSH                                (0x4111D248)

  #define CH1_SC0_CR_CADB_BUF_0_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_0_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_0_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_0_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_0_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_0_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_0_CA_HSH                                 (0x5812D248)

#define CH1_SC0_CR_CADB_BUF_1_REG                                      (0x0000D250)

  #define CH1_SC0_CR_CADB_BUF_1_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_1_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_1_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_1_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_1_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_1_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_CS_HSH                                 (0x4400D250)

  #define CH1_SC0_CR_CADB_BUF_1_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_1_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_1_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_1_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_1_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_1_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_CID_HSH                                (0x4304D250)

  #define CH1_SC0_CR_CADB_BUF_1_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_1_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_1_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_1_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_1_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_1_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_ODT_HSH                                (0x4407D250)

  #define CH1_SC0_CR_CADB_BUF_1_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_1_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_1_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_1_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_1_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_1_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_CKE_HSH                                (0x440BD250)

  #define CH1_SC0_CR_CADB_BUF_1_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_1_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_1_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_1_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_1_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_1_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_USE_HALF_CA_HSH                        (0x410FD250)

  #define CH1_SC0_CR_CADB_BUF_1_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_1_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_1_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_1_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_1_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_1_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_VAL_HSH                                (0x4110D250)

  #define CH1_SC0_CR_CADB_BUF_1_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_1_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_1_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_1_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_1_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_1_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_PAR_HSH                                (0x4111D250)

  #define CH1_SC0_CR_CADB_BUF_1_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_1_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_1_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_1_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_1_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_1_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_1_CA_HSH                                 (0x5812D250)

#define CH1_SC0_CR_CADB_BUF_2_REG                                      (0x0000D258)

  #define CH1_SC0_CR_CADB_BUF_2_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_2_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_2_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_2_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_2_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_2_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_CS_HSH                                 (0x4400D258)

  #define CH1_SC0_CR_CADB_BUF_2_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_2_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_2_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_2_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_2_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_2_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_CID_HSH                                (0x4304D258)

  #define CH1_SC0_CR_CADB_BUF_2_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_2_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_2_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_2_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_2_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_2_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_ODT_HSH                                (0x4407D258)

  #define CH1_SC0_CR_CADB_BUF_2_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_2_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_2_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_2_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_2_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_2_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_CKE_HSH                                (0x440BD258)

  #define CH1_SC0_CR_CADB_BUF_2_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_2_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_2_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_2_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_2_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_2_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_USE_HALF_CA_HSH                        (0x410FD258)

  #define CH1_SC0_CR_CADB_BUF_2_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_2_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_2_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_2_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_2_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_2_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_VAL_HSH                                (0x4110D258)

  #define CH1_SC0_CR_CADB_BUF_2_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_2_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_2_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_2_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_2_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_2_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_PAR_HSH                                (0x4111D258)

  #define CH1_SC0_CR_CADB_BUF_2_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_2_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_2_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_2_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_2_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_2_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_2_CA_HSH                                 (0x5812D258)

#define CH1_SC0_CR_CADB_BUF_3_REG                                      (0x0000D260)

  #define CH1_SC0_CR_CADB_BUF_3_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_3_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_3_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_3_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_3_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_3_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_CS_HSH                                 (0x4400D260)

  #define CH1_SC0_CR_CADB_BUF_3_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_3_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_3_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_3_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_3_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_3_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_CID_HSH                                (0x4304D260)

  #define CH1_SC0_CR_CADB_BUF_3_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_3_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_3_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_3_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_3_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_3_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_ODT_HSH                                (0x4407D260)

  #define CH1_SC0_CR_CADB_BUF_3_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_3_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_3_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_3_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_3_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_3_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_CKE_HSH                                (0x440BD260)

  #define CH1_SC0_CR_CADB_BUF_3_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_3_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_3_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_3_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_3_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_3_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_USE_HALF_CA_HSH                        (0x410FD260)

  #define CH1_SC0_CR_CADB_BUF_3_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_3_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_3_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_3_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_3_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_3_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_VAL_HSH                                (0x4110D260)

  #define CH1_SC0_CR_CADB_BUF_3_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_3_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_3_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_3_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_3_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_3_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_PAR_HSH                                (0x4111D260)

  #define CH1_SC0_CR_CADB_BUF_3_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_3_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_3_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_3_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_3_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_3_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_3_CA_HSH                                 (0x5812D260)

#define CH1_SC0_CR_CADB_BUF_4_REG                                      (0x0000D268)

  #define CH1_SC0_CR_CADB_BUF_4_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_4_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_4_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_4_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_4_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_4_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_CS_HSH                                 (0x4400D268)

  #define CH1_SC0_CR_CADB_BUF_4_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_4_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_4_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_4_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_4_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_4_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_CID_HSH                                (0x4304D268)

  #define CH1_SC0_CR_CADB_BUF_4_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_4_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_4_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_4_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_4_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_4_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_ODT_HSH                                (0x4407D268)

  #define CH1_SC0_CR_CADB_BUF_4_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_4_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_4_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_4_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_4_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_4_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_CKE_HSH                                (0x440BD268)

  #define CH1_SC0_CR_CADB_BUF_4_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_4_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_4_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_4_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_4_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_4_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_USE_HALF_CA_HSH                        (0x410FD268)

  #define CH1_SC0_CR_CADB_BUF_4_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_4_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_4_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_4_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_4_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_4_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_VAL_HSH                                (0x4110D268)

  #define CH1_SC0_CR_CADB_BUF_4_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_4_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_4_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_4_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_4_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_4_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_PAR_HSH                                (0x4111D268)

  #define CH1_SC0_CR_CADB_BUF_4_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_4_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_4_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_4_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_4_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_4_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_4_CA_HSH                                 (0x5812D268)

#define CH1_SC0_CR_CADB_BUF_5_REG                                      (0x0000D270)

  #define CH1_SC0_CR_CADB_BUF_5_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_5_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_5_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_5_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_5_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_5_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_CS_HSH                                 (0x4400D270)

  #define CH1_SC0_CR_CADB_BUF_5_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_5_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_5_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_5_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_5_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_5_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_CID_HSH                                (0x4304D270)

  #define CH1_SC0_CR_CADB_BUF_5_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_5_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_5_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_5_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_5_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_5_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_ODT_HSH                                (0x4407D270)

  #define CH1_SC0_CR_CADB_BUF_5_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_5_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_5_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_5_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_5_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_5_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_CKE_HSH                                (0x440BD270)

  #define CH1_SC0_CR_CADB_BUF_5_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_5_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_5_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_5_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_5_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_5_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_USE_HALF_CA_HSH                        (0x410FD270)

  #define CH1_SC0_CR_CADB_BUF_5_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_5_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_5_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_5_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_5_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_5_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_VAL_HSH                                (0x4110D270)

  #define CH1_SC0_CR_CADB_BUF_5_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_5_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_5_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_5_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_5_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_5_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_PAR_HSH                                (0x4111D270)

  #define CH1_SC0_CR_CADB_BUF_5_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_5_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_5_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_5_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_5_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_5_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_5_CA_HSH                                 (0x5812D270)

#define CH1_SC0_CR_CADB_BUF_6_REG                                      (0x0000D278)

  #define CH1_SC0_CR_CADB_BUF_6_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_6_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_6_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_6_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_6_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_6_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_CS_HSH                                 (0x4400D278)

  #define CH1_SC0_CR_CADB_BUF_6_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_6_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_6_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_6_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_6_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_6_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_CID_HSH                                (0x4304D278)

  #define CH1_SC0_CR_CADB_BUF_6_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_6_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_6_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_6_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_6_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_6_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_ODT_HSH                                (0x4407D278)

  #define CH1_SC0_CR_CADB_BUF_6_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_6_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_6_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_6_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_6_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_6_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_CKE_HSH                                (0x440BD278)

  #define CH1_SC0_CR_CADB_BUF_6_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_6_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_6_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_6_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_6_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_6_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_USE_HALF_CA_HSH                        (0x410FD278)

  #define CH1_SC0_CR_CADB_BUF_6_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_6_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_6_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_6_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_6_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_6_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_VAL_HSH                                (0x4110D278)

  #define CH1_SC0_CR_CADB_BUF_6_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_6_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_6_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_6_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_6_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_6_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_PAR_HSH                                (0x4111D278)

  #define CH1_SC0_CR_CADB_BUF_6_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_6_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_6_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_6_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_6_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_6_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_6_CA_HSH                                 (0x5812D278)

#define CH1_SC0_CR_CADB_BUF_7_REG                                      (0x0000D280)

  #define CH1_SC0_CR_CADB_BUF_7_CS_OFF                                 ( 0)
  #define CH1_SC0_CR_CADB_BUF_7_CS_WID                                 ( 4)
  #define CH1_SC0_CR_CADB_BUF_7_CS_MSK                                 (0x0000000F)
  #define CH1_SC0_CR_CADB_BUF_7_CS_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_7_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_7_CS_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_CS_HSH                                 (0x4400D280)

  #define CH1_SC0_CR_CADB_BUF_7_CID_OFF                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_7_CID_WID                                ( 3)
  #define CH1_SC0_CR_CADB_BUF_7_CID_MSK                                (0x00000070)
  #define CH1_SC0_CR_CADB_BUF_7_CID_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_7_CID_MAX                                (7) // 0x00000007
  #define CH1_SC0_CR_CADB_BUF_7_CID_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_CID_HSH                                (0x4304D280)

  #define CH1_SC0_CR_CADB_BUF_7_ODT_OFF                                ( 7)
  #define CH1_SC0_CR_CADB_BUF_7_ODT_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_7_ODT_MSK                                (0x00000780)
  #define CH1_SC0_CR_CADB_BUF_7_ODT_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_7_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_7_ODT_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_ODT_HSH                                (0x4407D280)

  #define CH1_SC0_CR_CADB_BUF_7_CKE_OFF                                (11)
  #define CH1_SC0_CR_CADB_BUF_7_CKE_WID                                ( 4)
  #define CH1_SC0_CR_CADB_BUF_7_CKE_MSK                                (0x00007800)
  #define CH1_SC0_CR_CADB_BUF_7_CKE_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_7_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_BUF_7_CKE_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_CKE_HSH                                (0x440BD280)

  #define CH1_SC0_CR_CADB_BUF_7_USE_HALF_CA_OFF                        (15)
  #define CH1_SC0_CR_CADB_BUF_7_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC0_CR_CADB_BUF_7_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC0_CR_CADB_BUF_7_USE_HALF_CA_MIN                        (0)
  #define CH1_SC0_CR_CADB_BUF_7_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_7_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_USE_HALF_CA_HSH                        (0x410FD280)

  #define CH1_SC0_CR_CADB_BUF_7_VAL_OFF                                (16)
  #define CH1_SC0_CR_CADB_BUF_7_VAL_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_7_VAL_MSK                                (0x00010000)
  #define CH1_SC0_CR_CADB_BUF_7_VAL_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_7_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_7_VAL_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_VAL_HSH                                (0x4110D280)

  #define CH1_SC0_CR_CADB_BUF_7_PAR_OFF                                (17)
  #define CH1_SC0_CR_CADB_BUF_7_PAR_WID                                ( 1)
  #define CH1_SC0_CR_CADB_BUF_7_PAR_MSK                                (0x00020000)
  #define CH1_SC0_CR_CADB_BUF_7_PAR_MIN                                (0)
  #define CH1_SC0_CR_CADB_BUF_7_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_BUF_7_PAR_DEF                                (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_PAR_HSH                                (0x4111D280)

  #define CH1_SC0_CR_CADB_BUF_7_CA_OFF                                 (18)
  #define CH1_SC0_CR_CADB_BUF_7_CA_WID                                 (24)
  #define CH1_SC0_CR_CADB_BUF_7_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC0_CR_CADB_BUF_7_CA_MIN                                 (0)
  #define CH1_SC0_CR_CADB_BUF_7_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC0_CR_CADB_BUF_7_CA_DEF                                 (0x00000000)
  #define CH1_SC0_CR_CADB_BUF_7_CA_HSH                                 (0x5812D280)

#define CH1_SC0_CR_CADB_AO_MRSCFG_REG                                  (0x0000D288)

  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_OFF                  ( 0)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_WID                  ( 1)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MSK                  (0x00000001)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MIN                  (0)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MAX                  (1) // 0x00000001
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_DEF                  (0x00000000)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_HSH                  (0x0100D288)

  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_OFF                        ( 1)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_WID                        ( 4)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_MSK                        (0x0000001E)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_MIN                        (0)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_MAX                        (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_DEF                        (0x00000000)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_GAP_HSH                        (0x0401D288)

  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_OFF                 ( 8)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_WID                 (16)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MSK                 (0x00FFFF00)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MIN                 (0)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MAX                 (65535) // 0x0000FFFF
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_DEF                 (0x00000000)
  #define CH1_SC0_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_HSH                 (0x1008D288)

#define CH1_SC0_CR_CADB_SELCFG_REG                                     (0x0000D290)

  #define CH1_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_OFF                  ( 0)
  #define CH1_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_WID                  ( 3)
  #define CH1_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_MSK                  (0x00000007)
  #define CH1_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_MIN                  (0)
  #define CH1_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH1_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH1_SC0_CR_CADB_SELCFG_WR_SELECT_ENABLE_HSH                  (0x0300D290)

  #define CH1_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_OFF                  ( 8)
  #define CH1_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_WID                  ( 3)
  #define CH1_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_MSK                  (0x00000700)
  #define CH1_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_MIN                  (0)
  #define CH1_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH1_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH1_SC0_CR_CADB_SELCFG_RD_SELECT_ENABLE_HSH                  (0x0308D290)

  #define CH1_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_OFF                 (16)
  #define CH1_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_WID                 ( 3)
  #define CH1_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MSK                 (0x00070000)
  #define CH1_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MIN                 (0)
  #define CH1_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH1_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH1_SC0_CR_CADB_SELCFG_ACT_SELECT_ENABLE_HSH                 (0x0310D290)

  #define CH1_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_OFF                 (24)
  #define CH1_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_WID                 ( 3)
  #define CH1_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MSK                 (0x07000000)
  #define CH1_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MIN                 (0)
  #define CH1_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH1_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH1_SC0_CR_CADB_SELCFG_PRE_SELECT_ENABLE_HSH                 (0x0318D290)

  #define CH1_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_OFF               (28)
  #define CH1_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_WID               ( 1)
  #define CH1_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MSK               (0x10000000)
  #define CH1_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MIN               (0)
  #define CH1_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MAX               (1) // 0x00000001
  #define CH1_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_DEF               (0x00000001)
  #define CH1_SC0_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_HSH               (0x011CD290)

#define CH1_SC0_CR_CADB_MRSCFG_REG                                     (0x0000D298)

  #define CH1_SC0_CR_CADB_MRSCFG_CS_CLOCKS_OFF                         ( 0)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_CLOCKS_WID                         ( 3)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_CLOCKS_MSK                         (0x00000007)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_CLOCKS_MIN                         (0)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_CLOCKS_MAX                         (7) // 0x00000007
  #define CH1_SC0_CR_CADB_MRSCFG_CS_CLOCKS_DEF                         (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_CLOCKS_HSH                         (0x4300D298)

  #define CH1_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_OFF                       ( 3)
  #define CH1_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_WID                       ( 4)
  #define CH1_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_MSK                       (0x00000078)
  #define CH1_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_MIN                       (0)
  #define CH1_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_MAX                       (15) // 0x0000000F
  #define CH1_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_DEF                       (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_DSEL_CLOCKS_HSH                       (0x4403D298)

  #define CH1_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_OFF                      ( 8)
  #define CH1_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_WID                      ( 3)
  #define CH1_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_MSK                      (0x00000700)
  #define CH1_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_MIN                      (0)
  #define CH1_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_MAX                      (7) // 0x00000007
  #define CH1_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_DEF                      (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_SETUP_CLOCKS_HSH                      (0x4308D298)

  #define CH1_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_OFF                (11)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_WID                ( 1)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MSK                (0x00000800)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MIN                (0)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MAX                (1) // 0x00000001
  #define CH1_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_DEF                (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_HSH                (0x410BD298)

  #define CH1_SC0_CR_CADB_MRSCFG_MRS_START_PTR_OFF                     (12)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_START_PTR_WID                     ( 3)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_START_PTR_MSK                     (0x00007000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_START_PTR_MIN                     (0)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_START_PTR_MAX                     (7) // 0x00000007
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_START_PTR_DEF                     (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_START_PTR_HSH                     (0x430CD298)

  #define CH1_SC0_CR_CADB_MRSCFG_MRS_END_PTR_OFF                       (16)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_END_PTR_WID                       ( 3)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_END_PTR_MSK                       (0x00070000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_END_PTR_MIN                       (0)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_END_PTR_MAX                       (7) // 0x00000007
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_END_PTR_DEF                       (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_END_PTR_HSH                       (0x4310D298)

  #define CH1_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_OFF                      (19)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_WID                      ( 3)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_MSK                      (0x00380000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_MIN                      (0)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_MAX                      (7) // 0x00000007
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_DEF                      (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_GOTO_PTR_HSH                      (0x4313D298)

  #define CH1_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_OFF                       (22)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_WID                       ( 2)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_MSK                       (0x00C00000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_MIN                       (0)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_MAX                       (3) // 0x00000003
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_DEF                       (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_CS_MODE_HSH                       (0x4216D298)

  #define CH1_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_OFF                     (24)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_WID                     (16)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_MSK                     (0x000000FFFF000000ULL)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_MIN                     (0)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_MAX                     (65535) // 0x0000FFFF
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_DEF                     (0x00000000)
  #define CH1_SC0_CR_CADB_MRSCFG_MRS_DELAY_CNT_HSH                     (0x5018D298)

#define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_REG                      (0x0000D300)

  #define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_OFF     ( 0)
  #define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_WID     (64)
  #define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MSK     (0xFFFFFFFFFFFFFFFFULL)
  #define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MIN     (0)
  #define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_MAX     (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_DEF     (0x40001000208)
  #define CH1_SC1_CR_CADB_ACCESS_CONTROL_POLICY_Control_Policy_HSH     (0x4000D300)

#define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_REG                         (0x0000D308)

  #define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_OFF           ( 0)
  #define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_WID           (64)
  #define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MSK           (0xFFFFFFFFFFFFFFFFULL)
  #define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MIN           (0)
  #define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_MAX           (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_DEF           (0xFFFFFFFFFFFFFFFF)
  #define CH1_SC1_CR_CADB_ACCESS_READ_POLICY_Read_Policy_HSH           (0x4000D308)

#define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_REG                        (0x0000D310)

  #define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_OFF         ( 0)
  #define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_WID         (64)
  #define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MSK         (0xFFFFFFFFFFFFFFFFULL)
  #define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MIN         (0)
  #define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_MAX         (18446744073709551615ULL) // 0xFFFFFFFFFFFFFFFF
  #define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_DEF         (0x4000100021A)
  #define CH1_SC1_CR_CADB_ACCESS_WRITE_POLICY_Write_Policy_HSH         (0x4000D310)

#define CH1_SC1_CR_CADB_CTL_REG                                        (0x0000D320)

  #define CH1_SC1_CR_CADB_CTL_START_TEST_OFF                           ( 0)
  #define CH1_SC1_CR_CADB_CTL_START_TEST_WID                           ( 1)
  #define CH1_SC1_CR_CADB_CTL_START_TEST_MSK                           (0x00000001)
  #define CH1_SC1_CR_CADB_CTL_START_TEST_MIN                           (0)
  #define CH1_SC1_CR_CADB_CTL_START_TEST_MAX                           (1) // 0x00000001
  #define CH1_SC1_CR_CADB_CTL_START_TEST_DEF                           (0x00000000)
  #define CH1_SC1_CR_CADB_CTL_START_TEST_HSH                           (0x0100D320)

  #define CH1_SC1_CR_CADB_CTL_STOP_TEST_OFF                            ( 1)
  #define CH1_SC1_CR_CADB_CTL_STOP_TEST_WID                            ( 1)
  #define CH1_SC1_CR_CADB_CTL_STOP_TEST_MSK                            (0x00000002)
  #define CH1_SC1_CR_CADB_CTL_STOP_TEST_MIN                            (0)
  #define CH1_SC1_CR_CADB_CTL_STOP_TEST_MAX                            (1) // 0x00000001
  #define CH1_SC1_CR_CADB_CTL_STOP_TEST_DEF                            (0x00000000)
  #define CH1_SC1_CR_CADB_CTL_STOP_TEST_HSH                            (0x0101D320)

#define CH1_SC1_CR_CADB_CFG_REG                                        (0x0000D324)

  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_START_OFF                   ( 0)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_START_WID                   ( 4)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_START_MSK                   (0x0000000F)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_START_MIN                   (0)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_START_MAX                   (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_START_DEF                   (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_START_HSH                   (0x0400D324)

  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_OFF                    ( 4)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_WID                    ( 4)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_MSK                    (0x000000F0)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_MIN                    (0)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_MAX                    (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_DEF                    (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_CMD_DESELECT_STOP_HSH                    (0x0404D324)

  #define CH1_SC1_CR_CADB_CFG_LANE_DESELECT_EN_OFF                     ( 8)
  #define CH1_SC1_CR_CADB_CFG_LANE_DESELECT_EN_WID                     ( 3)
  #define CH1_SC1_CR_CADB_CFG_LANE_DESELECT_EN_MSK                     (0x00000700)
  #define CH1_SC1_CR_CADB_CFG_LANE_DESELECT_EN_MIN                     (0)
  #define CH1_SC1_CR_CADB_CFG_LANE_DESELECT_EN_MAX                     (7) // 0x00000007
  #define CH1_SC1_CR_CADB_CFG_LANE_DESELECT_EN_DEF                     (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_LANE_DESELECT_EN_HSH                     (0x0308D324)

  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_OFF                      (11)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_WID                      ( 1)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_MSK                      (0x00000800)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_MIN                      (0)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_MAX                      (1) // 0x00000001
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_DEF                      (0x00000001)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_EN_HSH                      (0x010BD324)

  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_OFF                 (12)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_WID                 ( 1)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MSK                 (0x00001000)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MIN                 (0)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_MAX                 (1) // 0x00000001
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_DEF                 (0x00000001)
  #define CH1_SC1_CR_CADB_CFG_INITIAL_DSEL_SSEQ_EN_HSH                 (0x010CD324)

  #define CH1_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_OFF              (13)
  #define CH1_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_WID              ( 3)
  #define CH1_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MSK              (0x0000E000)
  #define CH1_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MIN              (0)
  #define CH1_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_MAX              (7) // 0x00000007
  #define CH1_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_DEF              (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_CADB_DSEL_THROTTLE_MODE_HSH              (0x030DD324)

  #define CH1_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_OFF               (16)
  #define CH1_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_WID               ( 3)
  #define CH1_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MSK               (0x00070000)
  #define CH1_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MIN               (0)
  #define CH1_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_MAX               (7) // 0x00000007
  #define CH1_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_DEF               (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_CADB_SEL_THROTTLE_MODE_HSH               (0x0310D324)

  #define CH1_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_OFF                    (24)
  #define CH1_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_WID                    ( 1)
  #define CH1_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_MSK                    (0x01000000)
  #define CH1_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_MIN                    (0)
  #define CH1_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_MAX                    (1) // 0x00000001
  #define CH1_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_DEF                    (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_CADB_TO_CPGC_BIND_HSH                    (0x0118D324)

  #define CH1_SC1_CR_CADB_CFG_GLOBAL_START_BIND_OFF                    (25)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_START_BIND_WID                    ( 1)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_START_BIND_MSK                    (0x02000000)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_START_BIND_MIN                    (0)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_START_BIND_MAX                    (1) // 0x00000001
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_START_BIND_DEF                    (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_START_BIND_HSH                    (0x0119D324)

  #define CH1_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_OFF                     (26)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_WID                     ( 1)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_MSK                     (0x04000000)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_MIN                     (0)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_MAX                     (1) // 0x00000001
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_DEF                     (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_GLOBAL_STOP_BIND_HSH                     (0x011AD324)

  #define CH1_SC1_CR_CADB_CFG_CADB_MODE_OFF                            (29)
  #define CH1_SC1_CR_CADB_CFG_CADB_MODE_WID                            ( 3)
  #define CH1_SC1_CR_CADB_CFG_CADB_MODE_MSK                            (0xE0000000)
  #define CH1_SC1_CR_CADB_CFG_CADB_MODE_MIN                            (0)
  #define CH1_SC1_CR_CADB_CFG_CADB_MODE_MAX                            (7) // 0x00000007
  #define CH1_SC1_CR_CADB_CFG_CADB_MODE_DEF                            (0x00000000)
  #define CH1_SC1_CR_CADB_CFG_CADB_MODE_HSH                            (0x031DD324)

#define CH1_SC1_CR_CADB_DLY_REG                                        (0x0000D328)

  #define CH1_SC1_CR_CADB_DLY_START_DELAY_OFF                          ( 0)
  #define CH1_SC1_CR_CADB_DLY_START_DELAY_WID                          (10)
  #define CH1_SC1_CR_CADB_DLY_START_DELAY_MSK                          (0x000003FF)
  #define CH1_SC1_CR_CADB_DLY_START_DELAY_MIN                          (0)
  #define CH1_SC1_CR_CADB_DLY_START_DELAY_MAX                          (1023) // 0x000003FF
  #define CH1_SC1_CR_CADB_DLY_START_DELAY_DEF                          (0x00000000)
  #define CH1_SC1_CR_CADB_DLY_START_DELAY_HSH                          (0x0A00D328)

  #define CH1_SC1_CR_CADB_DLY_STOP_DELAY_OFF                           (16)
  #define CH1_SC1_CR_CADB_DLY_STOP_DELAY_WID                           (10)
  #define CH1_SC1_CR_CADB_DLY_STOP_DELAY_MSK                           (0x03FF0000)
  #define CH1_SC1_CR_CADB_DLY_STOP_DELAY_MIN                           (0)
  #define CH1_SC1_CR_CADB_DLY_STOP_DELAY_MAX                           (1023) // 0x000003FF
  #define CH1_SC1_CR_CADB_DLY_STOP_DELAY_DEF                           (0x00000000)
  #define CH1_SC1_CR_CADB_DLY_STOP_DELAY_HSH                           (0x0A10D328)

#define CH1_SC1_CR_CADB_STATUS_REG                                     (0x0000D32C)

  #define CH1_SC1_CR_CADB_STATUS_MRS_CURR_PTR_OFF                      (21)
  #define CH1_SC1_CR_CADB_STATUS_MRS_CURR_PTR_WID                      ( 3)
  #define CH1_SC1_CR_CADB_STATUS_MRS_CURR_PTR_MSK                      (0x00E00000)
  #define CH1_SC1_CR_CADB_STATUS_MRS_CURR_PTR_MIN                      (0)
  #define CH1_SC1_CR_CADB_STATUS_MRS_CURR_PTR_MAX                      (7) // 0x00000007
  #define CH1_SC1_CR_CADB_STATUS_MRS_CURR_PTR_DEF                      (0x00000000)
  #define CH1_SC1_CR_CADB_STATUS_MRS_CURR_PTR_HSH                      (0x0315D32C)

  #define CH1_SC1_CR_CADB_STATUS_TEST_ABORTED_OFF                      (24)
  #define CH1_SC1_CR_CADB_STATUS_TEST_ABORTED_WID                      ( 1)
  #define CH1_SC1_CR_CADB_STATUS_TEST_ABORTED_MSK                      (0x01000000)
  #define CH1_SC1_CR_CADB_STATUS_TEST_ABORTED_MIN                      (0)
  #define CH1_SC1_CR_CADB_STATUS_TEST_ABORTED_MAX                      (1) // 0x00000001
  #define CH1_SC1_CR_CADB_STATUS_TEST_ABORTED_DEF                      (0x00000000)
  #define CH1_SC1_CR_CADB_STATUS_TEST_ABORTED_HSH                      (0x0118D32C)

  #define CH1_SC1_CR_CADB_STATUS_ALGO_DONE_OFF                         (28)
  #define CH1_SC1_CR_CADB_STATUS_ALGO_DONE_WID                         ( 1)
  #define CH1_SC1_CR_CADB_STATUS_ALGO_DONE_MSK                         (0x10000000)
  #define CH1_SC1_CR_CADB_STATUS_ALGO_DONE_MIN                         (0)
  #define CH1_SC1_CR_CADB_STATUS_ALGO_DONE_MAX                         (1) // 0x00000001
  #define CH1_SC1_CR_CADB_STATUS_ALGO_DONE_DEF                         (0x00000000)
  #define CH1_SC1_CR_CADB_STATUS_ALGO_DONE_HSH                         (0x011CD32C)

  #define CH1_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_OFF             (29)
  #define CH1_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_WID             ( 1)
  #define CH1_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MSK             (0x20000000)
  #define CH1_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MIN             (0)
  #define CH1_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_MAX             (1) // 0x00000001
  #define CH1_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_DEF             (0x00000000)
  #define CH1_SC1_CR_CADB_STATUS_START_TEST_DELAY_BUSY_HSH             (0x011DD32C)

  #define CH1_SC1_CR_CADB_STATUS_TEST_BUSY_OFF                         (30)
  #define CH1_SC1_CR_CADB_STATUS_TEST_BUSY_WID                         ( 1)
  #define CH1_SC1_CR_CADB_STATUS_TEST_BUSY_MSK                         (0x40000000)
  #define CH1_SC1_CR_CADB_STATUS_TEST_BUSY_MIN                         (0)
  #define CH1_SC1_CR_CADB_STATUS_TEST_BUSY_MAX                         (1) // 0x00000001
  #define CH1_SC1_CR_CADB_STATUS_TEST_BUSY_DEF                         (0x00000000)
  #define CH1_SC1_CR_CADB_STATUS_TEST_BUSY_HSH                         (0x011ED32C)

  #define CH1_SC1_CR_CADB_STATUS_TEST_DONE_OFF                         (31)
  #define CH1_SC1_CR_CADB_STATUS_TEST_DONE_WID                         ( 1)
  #define CH1_SC1_CR_CADB_STATUS_TEST_DONE_MSK                         (0x80000000)
  #define CH1_SC1_CR_CADB_STATUS_TEST_DONE_MIN                         (0)
  #define CH1_SC1_CR_CADB_STATUS_TEST_DONE_MAX                         (1) // 0x00000001
  #define CH1_SC1_CR_CADB_STATUS_TEST_DONE_DEF                         (0x00000000)
  #define CH1_SC1_CR_CADB_STATUS_TEST_DONE_HSH                         (0x011FD32C)

#define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_REG                          (0x0000D330)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_OFF            ( 0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_WID            ( 2)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MSK            (0x00000003)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MIN            (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_DEF            (0x00000001)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_MODE_HSH            (0x0200D330)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_0_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D330)

#define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_REG                          (0x0000D331)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_OFF            ( 0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_WID            ( 2)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MSK            (0x00000003)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MIN            (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_DEF            (0x00000001)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_MODE_HSH            (0x0200D331)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_1_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D331)

#define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_REG                          (0x0000D332)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_OFF            ( 0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_WID            ( 2)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MSK            (0x00000003)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MIN            (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_MAX            (3) // 0x00000003
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_DEF            (0x00000001)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_MODE_HSH            (0x0200D332)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_OFF ( 3)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_WID ( 3)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MSK (0x00000038)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MIN (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_MAX (7) // 0x00000007
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_DEF (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_CFG_2_UNISEQ_LFSR_POLYNOMIAL_SIZE_HSH (0x0303D332)

#define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_REG                         (0x0000D334)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_OFF                   ( 0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_WID                   (32)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MSK                   (0xFFFFFFFF)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MIN                   (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_DEF                   (0x0000AA55)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_0_CMD_HSH                   (0x2000D334)

#define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_REG                         (0x0000D338)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_OFF                   ( 0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_WID                   (32)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MSK                   (0xFFFFFFFF)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MIN                   (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_DEF                   (0x0000AA55)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_1_CMD_HSH                   (0x2000D338)

#define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_REG                         (0x0000D33C)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_OFF                   ( 0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_WID                   (32)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MSK                   (0xFFFFFFFF)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MIN                   (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_MAX                   (4294967295) // 0xFFFFFFFF
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_DEF                   (0x0000AA55)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_PBUF_2_CMD_HSH                   (0x2000D33C)

#define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_REG                            (0x0000D340)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_OFF                    ( 0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_WID                    ( 1)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MSK                    (0x00000001)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MIN                    (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_MAX                    (1) // 0x00000001
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_DEF                    (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_SEL_HSH                    (0x0100D340)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_OFF             ( 4)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_WID             ( 4)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MSK             (0x000000F0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MIN             (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_MAX             (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_DEF             (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_COUNTER_HI_HSH             (0x0404D340)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_OFF                    ( 8)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_WID                    ( 8)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MSK                    (0x0000FF00)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MIN                    (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_MAX                    (255) // 0x000000FF
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_DEF                    (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_L_CNT_HSH                    (0x0808D340)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_OFF                    (16)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_WID                    ( 8)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MSK                    (0x00FF0000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MIN                    (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_MAX                    (255) // 0x000000FF
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_DEF                    (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_N_CNT_HSH                    (0x0810D340)

  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_OFF                    (24)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_WID                    ( 8)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MSK                    (0xFF000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MIN                    (0)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_MAX                    (255) // 0x000000FF
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_DEF                    (0x00000000)
  #define CH1_SC1_CR_CADB_DSEL_UNISEQ_LMN_M_CNT_HSH                    (0x0818D340)

#define CH1_SC1_CR_CADB_BUF_0_REG                                      (0x0000D348)

  #define CH1_SC1_CR_CADB_BUF_0_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_0_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_0_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_0_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_0_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_0_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_CS_HSH                                 (0x4400D348)

  #define CH1_SC1_CR_CADB_BUF_0_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_0_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_0_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_0_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_0_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_0_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_CID_HSH                                (0x4304D348)

  #define CH1_SC1_CR_CADB_BUF_0_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_0_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_0_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_0_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_0_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_0_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_ODT_HSH                                (0x4407D348)

  #define CH1_SC1_CR_CADB_BUF_0_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_0_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_0_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_0_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_0_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_0_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_CKE_HSH                                (0x440BD348)

  #define CH1_SC1_CR_CADB_BUF_0_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_0_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_0_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_0_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_0_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_0_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_USE_HALF_CA_HSH                        (0x410FD348)

  #define CH1_SC1_CR_CADB_BUF_0_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_0_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_0_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_0_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_0_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_0_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_VAL_HSH                                (0x4110D348)

  #define CH1_SC1_CR_CADB_BUF_0_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_0_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_0_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_0_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_0_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_0_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_PAR_HSH                                (0x4111D348)

  #define CH1_SC1_CR_CADB_BUF_0_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_0_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_0_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_0_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_0_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_0_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_0_CA_HSH                                 (0x5812D348)

#define CH1_SC1_CR_CADB_BUF_1_REG                                      (0x0000D350)

  #define CH1_SC1_CR_CADB_BUF_1_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_1_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_1_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_1_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_1_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_1_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_CS_HSH                                 (0x4400D350)

  #define CH1_SC1_CR_CADB_BUF_1_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_1_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_1_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_1_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_1_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_1_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_CID_HSH                                (0x4304D350)

  #define CH1_SC1_CR_CADB_BUF_1_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_1_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_1_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_1_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_1_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_1_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_ODT_HSH                                (0x4407D350)

  #define CH1_SC1_CR_CADB_BUF_1_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_1_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_1_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_1_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_1_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_1_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_CKE_HSH                                (0x440BD350)

  #define CH1_SC1_CR_CADB_BUF_1_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_1_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_1_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_1_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_1_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_1_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_USE_HALF_CA_HSH                        (0x410FD350)

  #define CH1_SC1_CR_CADB_BUF_1_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_1_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_1_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_1_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_1_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_1_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_VAL_HSH                                (0x4110D350)

  #define CH1_SC1_CR_CADB_BUF_1_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_1_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_1_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_1_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_1_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_1_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_PAR_HSH                                (0x4111D350)

  #define CH1_SC1_CR_CADB_BUF_1_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_1_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_1_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_1_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_1_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_1_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_1_CA_HSH                                 (0x5812D350)

#define CH1_SC1_CR_CADB_BUF_2_REG                                      (0x0000D358)

  #define CH1_SC1_CR_CADB_BUF_2_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_2_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_2_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_2_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_2_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_2_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_CS_HSH                                 (0x4400D358)

  #define CH1_SC1_CR_CADB_BUF_2_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_2_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_2_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_2_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_2_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_2_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_CID_HSH                                (0x4304D358)

  #define CH1_SC1_CR_CADB_BUF_2_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_2_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_2_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_2_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_2_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_2_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_ODT_HSH                                (0x4407D358)

  #define CH1_SC1_CR_CADB_BUF_2_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_2_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_2_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_2_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_2_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_2_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_CKE_HSH                                (0x440BD358)

  #define CH1_SC1_CR_CADB_BUF_2_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_2_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_2_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_2_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_2_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_2_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_USE_HALF_CA_HSH                        (0x410FD358)

  #define CH1_SC1_CR_CADB_BUF_2_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_2_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_2_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_2_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_2_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_2_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_VAL_HSH                                (0x4110D358)

  #define CH1_SC1_CR_CADB_BUF_2_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_2_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_2_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_2_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_2_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_2_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_PAR_HSH                                (0x4111D358)

  #define CH1_SC1_CR_CADB_BUF_2_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_2_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_2_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_2_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_2_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_2_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_2_CA_HSH                                 (0x5812D358)

#define CH1_SC1_CR_CADB_BUF_3_REG                                      (0x0000D360)

  #define CH1_SC1_CR_CADB_BUF_3_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_3_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_3_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_3_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_3_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_3_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_CS_HSH                                 (0x4400D360)

  #define CH1_SC1_CR_CADB_BUF_3_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_3_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_3_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_3_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_3_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_3_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_CID_HSH                                (0x4304D360)

  #define CH1_SC1_CR_CADB_BUF_3_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_3_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_3_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_3_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_3_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_3_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_ODT_HSH                                (0x4407D360)

  #define CH1_SC1_CR_CADB_BUF_3_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_3_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_3_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_3_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_3_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_3_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_CKE_HSH                                (0x440BD360)

  #define CH1_SC1_CR_CADB_BUF_3_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_3_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_3_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_3_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_3_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_3_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_USE_HALF_CA_HSH                        (0x410FD360)

  #define CH1_SC1_CR_CADB_BUF_3_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_3_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_3_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_3_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_3_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_3_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_VAL_HSH                                (0x4110D360)

  #define CH1_SC1_CR_CADB_BUF_3_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_3_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_3_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_3_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_3_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_3_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_PAR_HSH                                (0x4111D360)

  #define CH1_SC1_CR_CADB_BUF_3_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_3_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_3_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_3_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_3_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_3_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_3_CA_HSH                                 (0x5812D360)

#define CH1_SC1_CR_CADB_BUF_4_REG                                      (0x0000D368)

  #define CH1_SC1_CR_CADB_BUF_4_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_4_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_4_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_4_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_4_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_4_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_CS_HSH                                 (0x4400D368)

  #define CH1_SC1_CR_CADB_BUF_4_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_4_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_4_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_4_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_4_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_4_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_CID_HSH                                (0x4304D368)

  #define CH1_SC1_CR_CADB_BUF_4_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_4_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_4_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_4_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_4_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_4_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_ODT_HSH                                (0x4407D368)

  #define CH1_SC1_CR_CADB_BUF_4_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_4_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_4_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_4_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_4_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_4_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_CKE_HSH                                (0x440BD368)

  #define CH1_SC1_CR_CADB_BUF_4_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_4_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_4_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_4_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_4_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_4_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_USE_HALF_CA_HSH                        (0x410FD368)

  #define CH1_SC1_CR_CADB_BUF_4_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_4_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_4_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_4_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_4_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_4_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_VAL_HSH                                (0x4110D368)

  #define CH1_SC1_CR_CADB_BUF_4_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_4_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_4_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_4_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_4_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_4_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_PAR_HSH                                (0x4111D368)

  #define CH1_SC1_CR_CADB_BUF_4_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_4_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_4_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_4_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_4_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_4_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_4_CA_HSH                                 (0x5812D368)

#define CH1_SC1_CR_CADB_BUF_5_REG                                      (0x0000D370)

  #define CH1_SC1_CR_CADB_BUF_5_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_5_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_5_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_5_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_5_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_5_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_CS_HSH                                 (0x4400D370)

  #define CH1_SC1_CR_CADB_BUF_5_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_5_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_5_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_5_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_5_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_5_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_CID_HSH                                (0x4304D370)

  #define CH1_SC1_CR_CADB_BUF_5_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_5_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_5_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_5_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_5_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_5_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_ODT_HSH                                (0x4407D370)

  #define CH1_SC1_CR_CADB_BUF_5_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_5_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_5_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_5_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_5_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_5_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_CKE_HSH                                (0x440BD370)

  #define CH1_SC1_CR_CADB_BUF_5_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_5_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_5_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_5_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_5_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_5_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_USE_HALF_CA_HSH                        (0x410FD370)

  #define CH1_SC1_CR_CADB_BUF_5_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_5_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_5_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_5_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_5_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_5_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_VAL_HSH                                (0x4110D370)

  #define CH1_SC1_CR_CADB_BUF_5_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_5_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_5_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_5_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_5_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_5_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_PAR_HSH                                (0x4111D370)

  #define CH1_SC1_CR_CADB_BUF_5_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_5_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_5_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_5_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_5_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_5_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_5_CA_HSH                                 (0x5812D370)

#define CH1_SC1_CR_CADB_BUF_6_REG                                      (0x0000D378)

  #define CH1_SC1_CR_CADB_BUF_6_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_6_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_6_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_6_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_6_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_6_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_CS_HSH                                 (0x4400D378)

  #define CH1_SC1_CR_CADB_BUF_6_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_6_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_6_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_6_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_6_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_6_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_CID_HSH                                (0x4304D378)

  #define CH1_SC1_CR_CADB_BUF_6_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_6_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_6_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_6_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_6_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_6_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_ODT_HSH                                (0x4407D378)

  #define CH1_SC1_CR_CADB_BUF_6_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_6_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_6_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_6_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_6_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_6_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_CKE_HSH                                (0x440BD378)

  #define CH1_SC1_CR_CADB_BUF_6_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_6_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_6_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_6_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_6_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_6_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_USE_HALF_CA_HSH                        (0x410FD378)

  #define CH1_SC1_CR_CADB_BUF_6_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_6_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_6_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_6_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_6_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_6_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_VAL_HSH                                (0x4110D378)

  #define CH1_SC1_CR_CADB_BUF_6_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_6_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_6_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_6_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_6_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_6_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_PAR_HSH                                (0x4111D378)

  #define CH1_SC1_CR_CADB_BUF_6_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_6_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_6_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_6_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_6_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_6_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_6_CA_HSH                                 (0x5812D378)

#define CH1_SC1_CR_CADB_BUF_7_REG                                      (0x0000D380)

  #define CH1_SC1_CR_CADB_BUF_7_CS_OFF                                 ( 0)
  #define CH1_SC1_CR_CADB_BUF_7_CS_WID                                 ( 4)
  #define CH1_SC1_CR_CADB_BUF_7_CS_MSK                                 (0x0000000F)
  #define CH1_SC1_CR_CADB_BUF_7_CS_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_7_CS_MAX                                 (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_7_CS_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_CS_HSH                                 (0x4400D380)

  #define CH1_SC1_CR_CADB_BUF_7_CID_OFF                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_7_CID_WID                                ( 3)
  #define CH1_SC1_CR_CADB_BUF_7_CID_MSK                                (0x00000070)
  #define CH1_SC1_CR_CADB_BUF_7_CID_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_7_CID_MAX                                (7) // 0x00000007
  #define CH1_SC1_CR_CADB_BUF_7_CID_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_CID_HSH                                (0x4304D380)

  #define CH1_SC1_CR_CADB_BUF_7_ODT_OFF                                ( 7)
  #define CH1_SC1_CR_CADB_BUF_7_ODT_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_7_ODT_MSK                                (0x00000780)
  #define CH1_SC1_CR_CADB_BUF_7_ODT_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_7_ODT_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_7_ODT_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_ODT_HSH                                (0x4407D380)

  #define CH1_SC1_CR_CADB_BUF_7_CKE_OFF                                (11)
  #define CH1_SC1_CR_CADB_BUF_7_CKE_WID                                ( 4)
  #define CH1_SC1_CR_CADB_BUF_7_CKE_MSK                                (0x00007800)
  #define CH1_SC1_CR_CADB_BUF_7_CKE_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_7_CKE_MAX                                (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_BUF_7_CKE_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_CKE_HSH                                (0x440BD380)

  #define CH1_SC1_CR_CADB_BUF_7_USE_HALF_CA_OFF                        (15)
  #define CH1_SC1_CR_CADB_BUF_7_USE_HALF_CA_WID                        ( 1)
  #define CH1_SC1_CR_CADB_BUF_7_USE_HALF_CA_MSK                        (0x00008000)
  #define CH1_SC1_CR_CADB_BUF_7_USE_HALF_CA_MIN                        (0)
  #define CH1_SC1_CR_CADB_BUF_7_USE_HALF_CA_MAX                        (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_7_USE_HALF_CA_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_USE_HALF_CA_HSH                        (0x410FD380)

  #define CH1_SC1_CR_CADB_BUF_7_VAL_OFF                                (16)
  #define CH1_SC1_CR_CADB_BUF_7_VAL_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_7_VAL_MSK                                (0x00010000)
  #define CH1_SC1_CR_CADB_BUF_7_VAL_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_7_VAL_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_7_VAL_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_VAL_HSH                                (0x4110D380)

  #define CH1_SC1_CR_CADB_BUF_7_PAR_OFF                                (17)
  #define CH1_SC1_CR_CADB_BUF_7_PAR_WID                                ( 1)
  #define CH1_SC1_CR_CADB_BUF_7_PAR_MSK                                (0x00020000)
  #define CH1_SC1_CR_CADB_BUF_7_PAR_MIN                                (0)
  #define CH1_SC1_CR_CADB_BUF_7_PAR_MAX                                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_BUF_7_PAR_DEF                                (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_PAR_HSH                                (0x4111D380)

  #define CH1_SC1_CR_CADB_BUF_7_CA_OFF                                 (18)
  #define CH1_SC1_CR_CADB_BUF_7_CA_WID                                 (24)
  #define CH1_SC1_CR_CADB_BUF_7_CA_MSK                                 (0x000003FFFFFC0000ULL)
  #define CH1_SC1_CR_CADB_BUF_7_CA_MIN                                 (0)
  #define CH1_SC1_CR_CADB_BUF_7_CA_MAX                                 (16777215) // 0x00FFFFFF
  #define CH1_SC1_CR_CADB_BUF_7_CA_DEF                                 (0x00000000)
  #define CH1_SC1_CR_CADB_BUF_7_CA_HSH                                 (0x5812D380)

#define CH1_SC1_CR_CADB_AO_MRSCFG_REG                                  (0x0000D388)

  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_OFF                  ( 0)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_WID                  ( 1)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MSK                  (0x00000001)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MIN                  (0)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_MAX                  (1) // 0x00000001
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_DEF                  (0x00000000)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_SCALE_HSH                  (0x0100D388)

  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_OFF                        ( 1)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_WID                        ( 4)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_MSK                        (0x0000001E)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_MIN                        (0)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_MAX                        (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_DEF                        (0x00000000)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_GAP_HSH                        (0x0401D388)

  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_OFF                 ( 8)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_WID                 (16)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MSK                 (0x00FFFF00)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MIN                 (0)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_MAX                 (65535) // 0x0000FFFF
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_DEF                 (0x00000000)
  #define CH1_SC1_CR_CADB_AO_MRSCFG_MRS_AO_REPEATS_HSH                 (0x1008D388)

#define CH1_SC1_CR_CADB_SELCFG_REG                                     (0x0000D390)

  #define CH1_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_OFF                  ( 0)
  #define CH1_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_WID                  ( 3)
  #define CH1_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_MSK                  (0x00000007)
  #define CH1_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_MIN                  (0)
  #define CH1_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH1_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH1_SC1_CR_CADB_SELCFG_WR_SELECT_ENABLE_HSH                  (0x0300D390)

  #define CH1_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_OFF                  ( 8)
  #define CH1_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_WID                  ( 3)
  #define CH1_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_MSK                  (0x00000700)
  #define CH1_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_MIN                  (0)
  #define CH1_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_MAX                  (7) // 0x00000007
  #define CH1_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_DEF                  (0x00000000)
  #define CH1_SC1_CR_CADB_SELCFG_RD_SELECT_ENABLE_HSH                  (0x0308D390)

  #define CH1_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_OFF                 (16)
  #define CH1_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_WID                 ( 3)
  #define CH1_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MSK                 (0x00070000)
  #define CH1_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MIN                 (0)
  #define CH1_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH1_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH1_SC1_CR_CADB_SELCFG_ACT_SELECT_ENABLE_HSH                 (0x0310D390)

  #define CH1_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_OFF                 (24)
  #define CH1_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_WID                 ( 3)
  #define CH1_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MSK                 (0x07000000)
  #define CH1_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MIN                 (0)
  #define CH1_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_MAX                 (7) // 0x00000007
  #define CH1_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_DEF                 (0x00000000)
  #define CH1_SC1_CR_CADB_SELCFG_PRE_SELECT_ENABLE_HSH                 (0x0318D390)

  #define CH1_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_OFF               (28)
  #define CH1_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_WID               ( 1)
  #define CH1_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MSK               (0x10000000)
  #define CH1_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MIN               (0)
  #define CH1_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_MAX               (1) // 0x00000001
  #define CH1_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_DEF               (0x00000001)
  #define CH1_SC1_CR_CADB_SELCFG_INITIAL_SEL_SSEQ_EN_HSH               (0x011CD390)

#define CH1_SC1_CR_CADB_MRSCFG_REG                                     (0x0000D398)

  #define CH1_SC1_CR_CADB_MRSCFG_CS_CLOCKS_OFF                         ( 0)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_CLOCKS_WID                         ( 3)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_CLOCKS_MSK                         (0x00000007)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_CLOCKS_MIN                         (0)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_CLOCKS_MAX                         (7) // 0x00000007
  #define CH1_SC1_CR_CADB_MRSCFG_CS_CLOCKS_DEF                         (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_CLOCKS_HSH                         (0x4300D398)

  #define CH1_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_OFF                       ( 3)
  #define CH1_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_WID                       ( 4)
  #define CH1_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_MSK                       (0x00000078)
  #define CH1_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_MIN                       (0)
  #define CH1_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_MAX                       (15) // 0x0000000F
  #define CH1_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_DEF                       (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_DSEL_CLOCKS_HSH                       (0x4403D398)

  #define CH1_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_OFF                      ( 8)
  #define CH1_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_WID                      ( 3)
  #define CH1_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_MSK                      (0x00000700)
  #define CH1_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_MIN                      (0)
  #define CH1_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_MAX                      (7) // 0x00000007
  #define CH1_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_DEF                      (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_SETUP_CLOCKS_HSH                      (0x4308D398)

  #define CH1_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_OFF                (11)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_WID                ( 1)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MSK                (0x00000800)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MIN                (0)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_MAX                (1) // 0x00000001
  #define CH1_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_DEF                (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_CS_ACTIVE_POLARITY_HSH                (0x410BD398)

  #define CH1_SC1_CR_CADB_MRSCFG_MRS_START_PTR_OFF                     (12)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_START_PTR_WID                     ( 3)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_START_PTR_MSK                     (0x00007000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_START_PTR_MIN                     (0)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_START_PTR_MAX                     (7) // 0x00000007
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_START_PTR_DEF                     (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_START_PTR_HSH                     (0x430CD398)

  #define CH1_SC1_CR_CADB_MRSCFG_MRS_END_PTR_OFF                       (16)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_END_PTR_WID                       ( 3)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_END_PTR_MSK                       (0x00070000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_END_PTR_MIN                       (0)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_END_PTR_MAX                       (7) // 0x00000007
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_END_PTR_DEF                       (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_END_PTR_HSH                       (0x4310D398)

  #define CH1_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_OFF                      (19)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_WID                      ( 3)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_MSK                      (0x00380000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_MIN                      (0)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_MAX                      (7) // 0x00000007
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_DEF                      (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_GOTO_PTR_HSH                      (0x4313D398)

  #define CH1_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_OFF                       (22)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_WID                       ( 2)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_MSK                       (0x00C00000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_MIN                       (0)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_MAX                       (3) // 0x00000003
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_DEF                       (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_CS_MODE_HSH                       (0x4216D398)

  #define CH1_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_OFF                     (24)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_WID                     (16)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_MSK                     (0x000000FFFF000000ULL)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_MIN                     (0)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_MAX                     (65535) // 0x0000FFFF
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_DEF                     (0x00000000)
  #define CH1_SC1_CR_CADB_MRSCFG_MRS_DELAY_CNT_HSH                     (0x5018D398)

  #define IBECC_IBECC_ACTIVATE                                         (0x0000DC00)
  #define IBECC_ECC_STORAGE_ADDR                                       (0x0000DC2C)
  #define IBECC_PARITY_CONTROL                                         (0x0000DC98)
  #define IBECC_IBECC_CONTROL                                          (0x0000DD94)

#pragma pack(pop)
#endif
