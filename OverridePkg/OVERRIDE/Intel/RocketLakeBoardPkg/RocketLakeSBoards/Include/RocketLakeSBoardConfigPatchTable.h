/** @file


 @copyright
  INTEL CONFIDENTIAL
  Copyright 2016 - 2020 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification Reference:
**/

#ifndef _ROCKETLAKE_CONFIG_PATCH_TABLE_H_
#define _ROCKETLAKE_CONFIG_PATCH_TABLE_H_

#include <Library/SetupInitLib.h>
#include <SetupVariable.h>

CONFIG_PATCH_TABLE  mRocketLakeSDdr4RvpSetupConfigPatchTable [] = {
//{-Type-----------------------Size-------------------------------------Offset-----------------------------------------------------------Data--},
  { SIZE_OF_FIELD (SETUP_DATA, AuxOriOverrideSupport),                  OFFSET_OF (SETUP_DATA, AuxOriOverrideSupport),                   1 },
  { SIZE_OF_FIELD (SETUP_DATA, EnableDptf),                             OFFSET_OF (SETUP_DATA, EnableDptf),                              1 }, //EIP588104 >>*////EIP562205 [USI][Lenovo-AIO][M90a-2] Add DTT function + //EIP582152 [Lenovo][USI][M90a-2] The DPTF option is Disabled after doing Load Default. (Modified to 0)
  { SIZE_OF_FIELD (SETUP_DATA, HebcValueSupport),                       OFFSET_OF (SETUP_DATA, HebcValueSupport),                        1 },
  { SIZE_OF_FIELD (SETUP_DATA, NativeAspmEnable),                       OFFSET_OF (SETUP_DATA, NativeAspmEnable),                        0 },
  { SIZE_OF_FIELD (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C3]), OFFSET_OF (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C3]), SERIAL_IO_I2C_TOUCHPANEL },
  { SIZE_OF_FIELD (SETUP_DATA, Rtd3ZpoddSupport),                       OFFSET_OF (SETUP_DATA, Rtd3ZpoddSupport),                        1 },
  { SIZE_OF_FIELD (SETUP_DATA, TbtLegacyModeSupport),                   OFFSET_OF (SETUP_DATA, TbtLegacyModeSupport),                    0 },
  { SIZE_OF_FIELD (SETUP_DATA, TbtSetupFormSupport),                    OFFSET_OF (SETUP_DATA, TbtSetupFormSupport),                     1 },
  { SIZE_OF_FIELD (SETUP_DATA, TbtSetupDTbtPegTypeSupport),             OFFSET_OF (SETUP_DATA, TbtSetupDTbtPegTypeSupport),              1 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_Link0),                          OFFSET_OF (SETUP_DATA, MipiCam_Link0),                           0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_Link1),                          OFFSET_OF (SETUP_DATA, MipiCam_Link1),                           0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_Link2),                          OFFSET_OF (SETUP_DATA, MipiCam_Link2),                           0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_ControlLogic0),                  OFFSET_OF (SETUP_DATA, MipiCam_ControlLogic0),                   0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_ControlLogic1),                  OFFSET_OF (SETUP_DATA, MipiCam_ControlLogic1),                   0 },
  { SIZE_OF_FIELD (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C1]), OFFSET_OF (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C1]), SERIAL_IO_I2C_PD02 },
  { SIZE_OF_FIELD (SETUP_DATA, TcssUcmDevice),                          OFFSET_OF (SETUP_DATA, TcssUcmDevice),                           0 }
};

CONFIG_PATCH_TABLE  mRocketLakeSDdr4RvpPchSetupConfigPatchTable [] = {
//{-Type----------------------Size--------------------------------Offset----------------------------------------------------Data-},
  { SIZE_OF_FIELD (PCH_SETUP, PchIshEnable),                      OFFSET_OF (PCH_SETUP, PchIshEnable),                      0 },
  { SIZE_OF_FIELD (PCH_SETUP, PchSerialIoUart [SERIAL_IO_UART0]), OFFSET_OF (PCH_SETUP, PchSerialIoUart [SERIAL_IO_UART0]), 0 },
//EIP592611 [Lenovo][USI][M90a-2] M90a/M838z-2 didn't have I2C Audio, I2C2 should be disabled. >>*  
//  { SIZE_OF_FIELD (PCH_SETUP, PchSerialIoI2c [SERIAL_IO_I2C2]),   OFFSET_OF (PCH_SETUP, PchSerialIoI2c [SERIAL_IO_I2C2]),   1 }
  { SIZE_OF_FIELD (PCH_SETUP, PchSerialIoI2c [SERIAL_IO_I2C2]),   OFFSET_OF (PCH_SETUP, PchSerialIoI2c [SERIAL_IO_I2C2]),   0 }
//EIP592611 [Lenovo][USI][M90a-2] M90a/M838z-2 didn't have I2C Audio, I2C2 should be disabled. <<*   
};

//
// RKL Patch table common for both RKL-S and CML-S CPUs
//
CONFIG_PATCH_STRUCTURE mRocketLakeSDdr4RvpConfigPatchStruct [] = {
  { L"Setup",    &gSetupVariableGuid,    sizeof(SETUP_DATA), mRocketLakeSDdr4RvpSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSDdr4RvpSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"SaSetup",  &gSaSetupVariableGuid,  sizeof(SA_SETUP),   NULL, 0 },
  { L"CpuSetup", &gCpuSetupVariableGuid, sizeof(CPU_SETUP),  NULL, 0 },
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  mRocketLakeSDdr4RvpPchSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSDdr4RvpPchSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"MeSetup",  &gMeSetupVariableGuid,  sizeof(ME_SETUP),   NULL, 0 }
};

CONFIG_PATCH_TABLE  mRocketLakeSSoDdr4RvpSetupConfigPatchTable [] = {
//{-Type-----------------------Size-------------------------------------Offset-----------------------------------------------------------Data--},
  { SIZE_OF_FIELD (SETUP_DATA, AuxOriOverrideSupport),                  OFFSET_OF (SETUP_DATA, AuxOriOverrideSupport),                   1 },
  { SIZE_OF_FIELD (SETUP_DATA, EnableDptf),                             OFFSET_OF (SETUP_DATA, EnableDptf),                              0 },
  { SIZE_OF_FIELD (SETUP_DATA, HebcValueSupport),                       OFFSET_OF (SETUP_DATA, HebcValueSupport),                        1 },
  { SIZE_OF_FIELD (SETUP_DATA, NativeAspmEnable),                       OFFSET_OF (SETUP_DATA, NativeAspmEnable),                        0 },
  { SIZE_OF_FIELD (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C3]), OFFSET_OF (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C3]), SERIAL_IO_I2C_TOUCHPANEL },
  { SIZE_OF_FIELD (SETUP_DATA, Rtd3ZpoddSupport),                       OFFSET_OF (SETUP_DATA, Rtd3ZpoddSupport),                        1 },
  { SIZE_OF_FIELD (SETUP_DATA, TbtLegacyModeSupport),                   OFFSET_OF (SETUP_DATA, TbtLegacyModeSupport),                    0 },
  { SIZE_OF_FIELD (SETUP_DATA, TbtSetupFormSupport),                    OFFSET_OF (SETUP_DATA, TbtSetupFormSupport),                     1 },
  { SIZE_OF_FIELD (SETUP_DATA, TbtSetupDTbtPegTypeSupport),             OFFSET_OF (SETUP_DATA, TbtSetupDTbtPegTypeSupport),              1 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_Link0),                          OFFSET_OF (SETUP_DATA, MipiCam_Link0),                           0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_Link1),                          OFFSET_OF (SETUP_DATA, MipiCam_Link1),                           0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_Link2),                          OFFSET_OF (SETUP_DATA, MipiCam_Link2),                           0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_ControlLogic0),                  OFFSET_OF (SETUP_DATA, MipiCam_ControlLogic0),                   0 },
  { SIZE_OF_FIELD (SETUP_DATA, MipiCam_ControlLogic1),                  OFFSET_OF (SETUP_DATA, MipiCam_ControlLogic1),                   0 },
  { SIZE_OF_FIELD (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C1]), OFFSET_OF (SETUP_DATA, PchI2cSensorDevicePort[SERIAL_IO_I2C1]), SERIAL_IO_I2C_UCMC },
  { SIZE_OF_FIELD (SETUP_DATA, TcssUcmDevice),                          OFFSET_OF (SETUP_DATA, TcssUcmDevice),                           0 }
};

CONFIG_PATCH_STRUCTURE mRocketLakeSSoDdr4RvpConfigPatchStruct [] = {
  { L"Setup",    &gSetupVariableGuid,    sizeof(SETUP_DATA), mRocketLakeSSoDdr4RvpSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSSoDdr4RvpSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"SaSetup",  &gSaSetupVariableGuid,  sizeof(SA_SETUP),   NULL, 0 },
  { L"CpuSetup", &gCpuSetupVariableGuid, sizeof(CPU_SETUP),  NULL, 0 },
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  mRocketLakeSDdr4RvpPchSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSDdr4RvpPchSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"MeSetup",  &gMeSetupVariableGuid,  sizeof(ME_SETUP),   NULL, 0 }
};

CONFIG_PATCH_TABLE  mRocketLakeSOCRvpPchSetupConfigPatchTable [] = {
//{-Type----------------------Size--------------------------------Offset----------------------------------------------------Data-},
  { SIZE_OF_FIELD (PCH_SETUP, PchIshEnable),                      OFFSET_OF (PCH_SETUP, PchIshEnable),                      0 },
  { SIZE_OF_FIELD (PCH_SETUP, PchSerialIoUart [SERIAL_IO_UART0]), OFFSET_OF (PCH_SETUP, PchSerialIoUart [SERIAL_IO_UART0]), 0 },
  { SIZE_OF_FIELD (PCH_SETUP, PchSerialIoI2c [SERIAL_IO_I2C2]),   OFFSET_OF (PCH_SETUP, PchSerialIoI2c [SERIAL_IO_I2C2]),   0 }
};


CONFIG_PATCH_STRUCTURE mRocketLakeSOCRvpConfigPatchStruct [] = {
  { L"Setup",    &gSetupVariableGuid,    sizeof(SETUP_DATA), mRocketLakeSDdr4RvpSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSDdr4RvpSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"SaSetup",  &gSaSetupVariableGuid,  sizeof(SA_SETUP),   NULL, 0 },
  { L"CpuSetup", &gCpuSetupVariableGuid, sizeof(CPU_SETUP),  NULL, 0 },
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  mRocketLakeSOCRvpPchSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSOCRvpPchSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"MeSetup",  &gMeSetupVariableGuid,  sizeof(ME_SETUP),   NULL, 0 }
};


CONFIG_PATCH_TABLE  mCometLakeSDdr4RvpCpuSetupConfigPatchTable [] = {
//{-Type---------------------Size----------------------------------Offset----------------------------------------------------Data-},
  { SIZE_OF_FIELD(CPU_SETUP, EnablePerCorePState),                 OFFSET_OF(CPU_SETUP, EnablePerCorePState),                0 },
  { SIZE_OF_FIELD(CPU_SETUP, EnableHwpAutoPerCorePstate),          OFFSET_OF(CPU_SETUP, EnableHwpAutoPerCorePstate),         0 },
  { SIZE_OF_FIELD(CPU_SETUP, EnableHwpAutoEppGrouping),            OFFSET_OF(CPU_SETUP, EnableHwpAutoEppGrouping),           0 },
  { SIZE_OF_FIELD(CPU_SETUP, EnableFastMsrHwpReq),                 OFFSET_OF(CPU_SETUP, EnableFastMsrHwpReq),                0 }
};


CONFIG_PATCH_TABLE  mCometLakeSDdr4RvpSaSetupConfigPatchTable [] = {
//{-Type---------------------Size----------------------------------Offset----------------------------------------------------Data-},
  { SIZE_OF_FIELD(SA_SETUP, ERDMPRTC2D),                           OFFSET_OF(SA_SETUP, ERDMPRTC2D),                          1 },
  { SIZE_OF_FIELD(SA_SETUP, RDMPRT),                               OFFSET_OF(SA_SETUP, RDMPRT),                              1 },
  { SIZE_OF_FIELD(SA_SETUP, EWRTC2D),                              OFFSET_OF(SA_SETUP, EWRTC2D),                             1 },
  { SIZE_OF_FIELD(SA_SETUP, ERDTC2D),                              OFFSET_OF(SA_SETUP, ERDTC2D),                             1 },
  { SIZE_OF_FIELD(SA_SETUP, DIMMRONT),                             OFFSET_OF(SA_SETUP, DIMMRONT),                            1 },
  { SIZE_OF_FIELD(SA_SETUP, WRSRT),                                OFFSET_OF(SA_SETUP, WRSRT),                               1 },
  { SIZE_OF_FIELD(SA_SETUP, RDVC2D),                               OFFSET_OF(SA_SETUP, RDVC2D),                              1 },
  { SIZE_OF_FIELD(SA_SETUP, ALIASCHK),                             OFFSET_OF(SA_SETUP, ALIASCHK),                            1 },
  { SIZE_OF_FIELD(SA_SETUP, RCVENC1D),                             OFFSET_OF(SA_SETUP, RCVENC1D),                            1 },
  { SIZE_OF_FIELD(SA_SETUP, RMC),                                  OFFSET_OF(SA_SETUP, RMC),                                 1 },
  { SIZE_OF_FIELD(SA_SETUP, RhPrevention),                         OFFSET_OF(SA_SETUP, RhPrevention),                        1 },
  { SIZE_OF_FIELD(SA_SETUP, WRDSEQT),                              OFFSET_OF(SA_SETUP, WRDSEQT),                             0 },
  { SIZE_OF_FIELD(SA_SETUP, ChHashMask),                           OFFSET_OF(SA_SETUP, ChHashMask),                          0x30C8 },
  { SIZE_OF_FIELD(SA_SETUP, IgdDvmt50PreAlloc),                    OFFSET_OF(SA_SETUP, IgdDvmt50PreAlloc),                   1 },
  { SIZE_OF_FIELD(SA_SETUP, CdynmaxClampEnable),                   OFFSET_OF(SA_SETUP, CdynmaxClampEnable),                  1 },
  { SIZE_OF_FIELD(SA_SETUP, GnaEnable),                            OFFSET_OF(SA_SETUP, GnaEnable),                           0 }
};

CONFIG_PATCH_TABLE  mCometLakeSDdr4RvpPchSetupConfigPatchTable[] = {
//{-Type----------------------Size--------------------------------Offset----------------------------------------------------Data-},
  { SIZE_OF_FIELD (PCH_SETUP, PchHdaIDisplayLinkTmode),                      OFFSET_OF (PCH_SETUP, PchHdaIDisplayLinkTmode),                      0 }
};


//
// CML CPU Specific Patch table
//
CONFIG_PATCH_STRUCTURE mCometLakeSConfigPatchStruct[] = {
  { L"CpuSetup", &gCpuSetupVariableGuid, sizeof(CPU_SETUP),  mCometLakeSDdr4RvpCpuSetupConfigPatchTable, SIZE_OF_TABLE(mCometLakeSDdr4RvpCpuSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"SaSetup",  &gSaSetupVariableGuid,  sizeof(SA_SETUP),   mCometLakeSDdr4RvpSaSetupConfigPatchTable,  SIZE_OF_TABLE(mCometLakeSDdr4RvpSaSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  mCometLakeSDdr4RvpPchSetupConfigPatchTable, SIZE_OF_TABLE(mCometLakeSDdr4RvpPchSetupConfigPatchTable, CONFIG_PATCH_TABLE) }
};

CONFIG_PATCH_TABLE  mRocketLakeSSaSetupConfigPatchTable [] = {
//{-Type---------------------Size----------------------------------Offset----------------------------------------------------Data-},
  { SIZE_OF_FIELD(SA_SETUP, DdrFreqLimit),                         OFFSET_OF(SA_SETUP, DdrFreqLimit),                        2933 },
  { SIZE_OF_FIELD(SA_SETUP, DmiAspm),                              OFFSET_OF(SA_SETUP, DmiAspm),                             2 },
  { SIZE_OF_FIELD(SA_SETUP, DmiMaxLinkSpeed),                      OFFSET_OF(SA_SETUP, DmiMaxLinkSpeed),                     3 },
  { SIZE_OF_FIELD(SA_SETUP, FreqSaGvMid),                          OFFSET_OF(SA_SETUP, FreqSaGvMid),                         2933 },
  { SIZE_OF_FIELD(SA_SETUP, FreqSaGvLow),                          OFFSET_OF(SA_SETUP, FreqSaGvLow),                         2133 },
  { SIZE_OF_FIELD(SA_SETUP, SaGvHighGear2),                        OFFSET_OF(SA_SETUP, SaGvHighGear2),                       0 }
};

//
// RKL PCH Specific Patch table
//
CONFIG_PATCH_TABLE mRocketLakeSPchSetupConfigPatchTable[] = {
//{-Type----------------------Size--------------------------------Offset----------------------------------------------------Data-},
  { SIZE_OF_FIELD(PCH_SETUP, PchDmiAspm),                        OFFSET_OF(PCH_SETUP, PchDmiAspm),                            2 }
};

//
// RKL CPU Specific Patch table
//
CONFIG_PATCH_STRUCTURE mRocketLakeSConfigPatchStruct[] = {
  { L"SaSetup",  &gSaSetupVariableGuid,  sizeof(SA_SETUP),   mRocketLakeSSaSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSSaSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP), mRocketLakeSPchSetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSPchSetupConfigPatchTable, CONFIG_PATCH_TABLE) }
};

//
// TGP-H A0 Specific Patch table
//
CONFIG_PATCH_TABLE  mRocketLakeSPchA0SetupConfigPatchTable[] = {
//{-Type------------------Size-------------------------------------------Offset------------------------------------Data-------------},
  { SIZE_OF_FIELD(PCH_SETUP, PchRetToLowCurModeVolTranTime),       OFFSET_OF(PCH_SETUP, PchRetToLowCurModeVolTranTime),         0 },
  { SIZE_OF_FIELD(PCH_SETUP, PchRetToHighCurModeVolTranTime),      OFFSET_OF(PCH_SETUP, PchRetToHighCurModeVolTranTime),        0 }
};

CONFIG_PATCH_STRUCTURE mRklSPchA0ConfigPatchStruct[] = {
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  mRocketLakeSPchA0SetupConfigPatchTable, SIZE_OF_TABLE(mRocketLakeSPchA0SetupConfigPatchTable, CONFIG_PATCH_TABLE) }
};

//
// RKL-S 6L board Specific Patch table
//
CONFIG_PATCH_TABLE  mRocketLakeS6LSaSetupConfigPatchTable[] = {
//{-Type------------------Size-------------------------------------------Offset------------------------------------Data-------------},
  { SIZE_OF_FIELD(SA_SETUP, FreqSaGvMid),                          OFFSET_OF(SA_SETUP, FreqSaGvMid),                         3200 },
};

CONFIG_PATCH_STRUCTURE mRocketLakeS6LSetupConfigPatchTable[] = {
  { L"SaSetup",  &gSaSetupVariableGuid,  sizeof (SA_SETUP),   mRocketLakeS6LSaSetupConfigPatchTable, SIZE_OF_TABLE (mRocketLakeS6LSaSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
};

//
// RKL-S 4L board Specific Patch table
//
CONFIG_PATCH_TABLE  mRocketLakeS4LSaSetupConfigPatchTable[] = {
//{-Type------------------Size-------------------------------------------Offset------------------------------------Data-------------},
  { SIZE_OF_FIELD(SA_SETUP, FreqSaGvLow),                          OFFSET_OF(SA_SETUP, FreqSaGvLow),                         2933 },
};

CONFIG_PATCH_STRUCTURE mRocketLakeS4LSetupConfigPatchTable[] = {
  { L"SaSetup",  &gSaSetupVariableGuid,  sizeof (SA_SETUP),   mRocketLakeS4LSaSetupConfigPatchTable, SIZE_OF_TABLE (mRocketLakeS4LSaSetupConfigPatchTable, CONFIG_PATCH_TABLE) },
};


/**
  Patch Table to support IOTG Skew
**/
// AMI_OVERRIDE_START >>> EIP530637 - GCC build fail
#if 0
CONFIG_PATCH_TABLE  mRocketlakeEmbeddedConfigPatchTable[] = {
#else
CONFIG_PATCH_TABLE  mRocketlakeSEmbeddedConfigPatchTable[] = {
#endif
// AMI_OVERRIDE_START <<< EIP530637 - GCC build fail
//{-Type------------------Size-------------------------------------------Offset------------------------------------Data-------------},
  { SIZE_OF_FIELD(PCH_SETUP, IehMode),  OFFSET_OF(PCH_SETUP, IehMode),   1 },
  { SIZE_OF_FIELD(PCH_SETUP, EnableTcoTimer),  OFFSET_OF(PCH_SETUP, EnableTcoTimer),   1 }
};
// AMI_OVERRIDE_START >>> EIP530637 - GCC build fail
#if 0
CONFIG_PATCH_STRUCTURE mRocketLakeEmbeddedConfigPatchStruct[] = {
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  mRocketlakeEmbeddedConfigPatchTable, SIZE_OF_TABLE(mRocketlakeEmbeddedConfigPatchTable, CONFIG_PATCH_TABLE) }
#else
CONFIG_PATCH_STRUCTURE mRocketLakeSEmbeddedConfigPatchStruct[] = {
  { L"PchSetup", &gPchSetupVariableGuid, sizeof(PCH_SETUP),  mRocketlakeSEmbeddedConfigPatchTable, SIZE_OF_TABLE(mRocketlakeSEmbeddedConfigPatchTable, CONFIG_PATCH_TABLE) }
#endif
// AMI_OVERRIDE_START <<< EIP530637 - GCC build fail
};
#endif // _ROCKETLAKE_CONFIG_PATCH_TABLE_H_
