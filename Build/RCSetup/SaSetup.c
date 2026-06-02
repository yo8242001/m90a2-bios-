/** @file
  The file contains SA related setup options

@copyright
  INTEL CONFIDENTIAL
  Copyright 2010 - 2020 Intel Corporation.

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

#include <SetupPrivate.h>
#include "OemSetup.h"
#include "SaSetup.h"
#include "PlatformBoardId.h"
#include "CpuRegs.h"
#include "DimmInfo.h"
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/CpuPlatformLib.h>
#include <Protocol/SaPolicy.h>
#include <Protocol/SmbusHc.h>
#include <Protocol/MemInfo.h>
#include <Protocol/GopPolicy.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Library/CpuPcieInitCommon.h>
#include <CpuPcieHob.h>
#include <Library/CpuRegbarAccessLib.h>
#include <VmdInfoHob.h>
#include <Register/SataRegs.h>
#include <Library/SataSocLib.h>
#include <Library/GraphicsInfoLib.h>
#include <Library/PchPciBdfLib.h>
#include <Register/SaPcieDmiRegs.h>
#include <Library/GraphicsInfoFruLib.h>
// AMI_OVERRIDE_START >>> For AMI setup style
#include "AmiSetupPrivate.h"
// AMI_OVERRIDE_END <<< For AMI setup style

typedef union {
  struct {
    UINT32  Low;
    UINT32  High;
  } Data32;
  UINT64 Data;
} UINT64_STRUCT;

static EFI_HII_HANDLE     gHiiHandle;
// AMI_OVERRIDE_START >>> Build error
static SA_SETUP                 mSaSetup;
static SETUP_DATA               mSetupData;
static SETUP_VOLATILE_DATA      mSetupVolatileData;
UINT64 gMemorySize;  // Used for SA setup callback function.
// AMI_OVERRIDE_END <<< Build error


VOID
UpdatePegInfo (
  EFI_HII_HANDLE HiiHandle,
  UINT16         Class
  );

VOID
UpdateDmiInfo (
  EFI_HII_HANDLE HiiHandle,
  UINT16         Class
  );

EFI_STATUS
EFIAPI
UpdateVmdInfo (
  EFI_HII_HANDLE HiiHandle
  );
#define NB_MIN(a, b)  (((a) < (b)) ? (a) : (b))

EFI_STRING_ID  DimmSizeString[SLOT_NUM] = {
  STRING_TOKEN (STR_DIMM_SIZE_CH0_SLT0_VALUE),
  STRING_TOKEN (STR_DIMM_SIZE_CH0_SLT1_VALUE),
  STRING_TOKEN (STR_DIMM_SIZE_CH1_SLT0_VALUE),
  STRING_TOKEN (STR_DIMM_SIZE_CH1_SLT1_VALUE)
};

EFI_STRING_ID  RankInDimmString[SLOT_NUM] = {
  STRING_TOKEN (STR_DIMM_CH0_SLT0_RANK_VALUE),
  STRING_TOKEN (STR_DIMM_CH0_SLT1_RANK_VALUE),
  STRING_TOKEN (STR_DIMM_CH1_SLT0_RANK_VALUE),
  STRING_TOKEN (STR_DIMM_CH1_SLT1_RANK_VALUE)
};

EFI_STRING_ID  DimmMfgString[SLOT_NUM] = {
  STRING_TOKEN (STR_DIMM_CH0_SLT0_MFG_VALUE),
  STRING_TOKEN (STR_DIMM_CH0_SLT1_MFG_VALUE),
  STRING_TOKEN (STR_DIMM_CH1_SLT0_MFG_VALUE),
  STRING_TOKEN (STR_DIMM_CH1_SLT1_MFG_VALUE)
};

EFI_STRING_ID  DimmStatusString[SLOT_NUM] = {
  STRING_TOKEN (STR_DIMM_CH0_SLT0_STATUS),
  STRING_TOKEN (STR_DIMM_CH0_SLT1_STATUS),
  STRING_TOKEN (STR_DIMM_CH1_SLT0_STATUS),
  STRING_TOKEN (STR_DIMM_CH1_SLT1_STATUS)
};

EFI_STRING_ID  PegInfo[4] = {
  STRING_TOKEN (STR_PEG0_INFO_VALUE),
  STRING_TOKEN (STR_PEG1_INFO_VALUE),
  STRING_TOKEN (STR_PEG2_INFO_VALUE),
  STRING_TOKEN (STR_PEG3_INFO_VALUE)
};

// AMI_OVERRIDE_START >>> Created SA setup callback function for some SA features and mistake-proofing.
VOID
InitSaSetupCallback (
  VOID
  );

EFI_STATUS
EFIAPI
NbSetupCallback (
  IN AMI_HII_CALLBACK_PARAMETERS  *CallbackValues
)
{
  EFI_STATUS              Status = EFI_SUCCESS;
  EFI_GUID                SetupGuid = SETUP_GUID;
  SETUP_DATA              *SetupData = NULL;
  SA_SETUP                *SaSetup = NULL;
  PCH_SETUP               *PchSetup = NULL;
  UINTN                   BufferSize;
  UINT32                  IgdMemSize;
  EFI_BROWSER_ACTION      Action;
  EFI_QUESTION_ID         KeyValue;
  EFI_IFR_TYPE_VALUE      *Value;

  Action = CallbackValues->Action;
  KeyValue = CallbackValues->QuestionId;
  Value = CallbackValues->Value;

  ///
  /// No action to perform on Action Changing
  ///
  if (Action == EFI_BROWSER_ACTION_CHANGING) {
    return EFI_SUCCESS;
  }

  if (Action != EFI_BROWSER_ACTION_CHANGED) {
    return EFI_UNSUPPORTED;
  }

  BufferSize= sizeof(PCH_SETUP);
  PchSetup = AllocatePool(BufferSize);
  ASSERT (PchSetup != NULL);
  if (PchSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  if(!HiiGetBrowserData(
             &gPchSetupVariableGuid, L"PchSetup",
             BufferSize, (UINT8*) PchSetup
             ))
      return EFI_NOT_FOUND;

  BufferSize= sizeof(SA_SETUP);
  SaSetup = AllocatePool(BufferSize);
  ASSERT (SaSetup != NULL);
  if (SaSetup == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  if(!HiiGetBrowserData(
             &gSaSetupVariableGuid, L"SaSetup",
             BufferSize, (UINT8*) SaSetup
             ))
      return EFI_NOT_FOUND;

#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
  BufferSize= sizeof(SETUP_DATA);
  SetupData = AllocatePool(BufferSize);
  ASSERT (SetupData != NULL);
  if (SetupData == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }

  Status = HiiGetBrowserData(
             &SetupGuid, L"Setup",
             BufferSize, (UINT8*) SetupData
             );
  if (EFI_ERROR(Status)) return Status;
#endif

  switch (KeyValue) {
      case NB_CRID_KEY:
        // Sync up value of CridEnable to PchCrid.
         PchSetup->PchCrid = Value->u8;
        break;

      case NB_APERTURE_SIZE_KEY:
        // Above 4GB MMIO BIOS assignment is automatically enabled when selecting 2048 aperture. (SystemAgent\SaInit\Dxe\GraphicsInit.c)
        // To use this feature, please disable CSM Support.
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
        if (Value->u8 >= 15) {
          if (SetupData->CsmSupport == 1) {
            SaSetup->ApertureSize = 7;  // APERTURE_SIZE_1024MB
          }
        }
#endif
         break;
         
      case NB_MAX_TOLUD_KEY:
        // Delete MemCeil Variable because of MaxTolud changing.
        gRT->SetVariable(
               L"MemCeil.",
               &gAmiChipsetVariableGuid,
               0,
               0,
               NULL 
               );          
        break;          

      case NB_ICL_IGD_DVMT50_PREALLOC_KEY:
        // IgdDvmt50PreAlloc <- Value->u8
        if (Value->u8 < 240) {
          IgdMemSize = 32 * Value->u8;
        } else {
          IgdMemSize = 4 * (Value->u8 - 239);
        }
        // Make sure gMemorySize is more than IgdDvmt50PreAlloc + 1024MB.
        if ((IgdMemSize + 1024) > gMemorySize) {
          SaSetup->IgdDvmt50PreAlloc = 1; // STR_DVMT50_PRE_ALLOC_32M
        }
        // Note: enlarging pre-allocated memory for iGFX may need to reduce MmioSize because of 4GB boundary limitation. (Reference: GraphicsConfig.h)
        if ( (Value->u8 == 64) && (SaSetup->MaxTolud < MAX_TOLUD_3G) ) {
          SaSetup->IgdDvmt50PreAlloc = 1; // STR_DVMT50_PRE_ALLOC_32M
        }
        break;
  }
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)  
  BufferSize= sizeof(SETUP_DATA);
  if(!HiiSetBrowserData(
               &SetupGuid, L"Setup", 
               BufferSize, (UINT8 *) SetupData, NULL
               ))   {
     Status = EFI_NOT_FOUND;
     ASSERT_EFI_ERROR(Status);
	 return Status;
  }
#endif
  BufferSize= sizeof(PCH_SETUP);
  if(!HiiSetBrowserData(
               &gPchSetupVariableGuid, L"PchSetup",
               BufferSize, (UINT8 *) PchSetup, NULL
               ))  {
    Status = EFI_NOT_FOUND;
    ASSERT_EFI_ERROR(Status);
	return Status;
  }

  BufferSize= sizeof(SA_SETUP);
  if(!HiiSetBrowserData(
               &gSaSetupVariableGuid, L"SaSetup",
               BufferSize, (UINT8 *) SaSetup, NULL
               ))  {
    Status = EFI_NOT_FOUND;
    ASSERT_EFI_ERROR(Status);
	return Status;
  }
#if defined(CSM_SUPPORT) && (CSM_SUPPORT == 1)
  FreePool(SetupData);
#endif
  FreePool(SaSetup);
  FreePool(PchSetup);
  return Status;
}
// AMI_OVERRIDE_END <<< Created SA setup callback function for some SA features and mistake-proofing.

VOID
InitSaStrings (
  EFI_HII_HANDLE HiiHandle,
  UINT16         Class
  )
{
  UINT8                           MemoryType;
  UINT8                           Profile;
  UINT64                          MemorySize;
  UINT16                          DdrFrequency;
  UINT16                          VendorId;
  EFI_STATUS                      Status;
  UINTN                           SaSetupVariableSize;
  UINTN                           SetupVolVariableSize;
  UINT32                          Value32;
  UINTN                           Slot;
  UINT8                           w;
  UINT8                           x;
  UINT8                           y;
  UINT8                           z;
  UINT8                           Rp0;
  UINT8                           Rpn;
  UINT16                          Data16;
  UINT8                           DimmStatus[SLOT_NUM];
  UINT8                           RankInDimm[SLOT_NUM];

  MEM_INFO_PROTOCOL               *MemInfoProtocol;
  MEMORY_INFO_DATA                *MemInfoData;
  MEMORY_TIMING                   *Timing;
  SA_POLICY_PROTOCOL              *SaPolicy;
  CHAR8                           *DimmStatusStr;
  UINT32                          SaVariableAttributes;
  UINT32                          SetupVolAttributes;
  GRAPHICS_DXE_CONFIG             *GraphicsDxeConfig;
  UINT8                           CpuSku;
  UINT32                          EdramSize;
  UINT64                          IgdPciD2F0RegBase;
  UINT8                           IndexOfMemTypeList;
  UINT32                          DssmClockSel;
  UINT64                          GttMmAdr;
  UINT64_STRUCT                   Data64;
  BOOLEAN                         GraphicsGen9Enable;
  CPU_GENERATION                  CpuGeneration;

  DssmClockSel = 0;
  SetupVolVariableSize = 0;
  GraphicsGen9Enable   = IsGraphicsGen9();
  CpuGeneration        = GetCpuGeneration();

// AMI_OVERRIDE_START >>> For AMI setup style
//  if ((Class != MAIN_FORM_SET_CLASS) && (Class != ADVANCED_FORM_SET_CLASS)) {
  if ((Class != MAIN_FORM_SET_CLASS) && (Class != CHIPSET_FORM_SET_CLASS)) {
// AMI_OVERRIDE_END <<< For AMI setup style
    return;
  }

  DEBUG ((DEBUG_INFO, "<InitSaStrings>"));

  CpuSku = GetCpuSku();
  Status = gBS->LocateProtocol (&gSaPolicyProtocolGuid, NULL, (VOID **) &SaPolicy);
  ASSERT_EFI_ERROR (Status);

  Status = GetConfigBlock ((VOID *)SaPolicy, &gGraphicsDxeConfigGuid, (VOID *)&GraphicsDxeConfig);
  ASSERT_EFI_ERROR (Status);

  SaSetupVariableSize = sizeof (SA_SETUP);
  Status = gRT->GetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  &SaVariableAttributes,
                  &SaSetupVariableSize,
                  &mSaSetup
                  );
  DEBUG((DEBUG_INFO, "GetVariable 'SaSetup' Status = %r", Status));

  if (!GraphicsGen9Enable) {
    SetupVolVariableSize = sizeof (SETUP_VOLATILE_DATA);
    Status = gRT->GetVariable (
                    L"SetupVolatileData",
                    &gSetupVariableGuid,
                    &SetupVolAttributes,
                    &SetupVolVariableSize,
                    &mSetupVolatileData
                    );
    ASSERT_EFI_ERROR (Status);
  }

  if (EFI_ERROR (Status)) {
    return;
  }


  //
  // Get the Memory Info HOB Protocol if it exists.
  //
  Status = gBS->LocateProtocol (&gMemInfoProtocolGuid, NULL, (VOID **) &MemInfoProtocol);
  ASSERT_EFI_ERROR (Status);
  if (EFI_ERROR (Status)) {
    return;
  }

  MemInfoData = &MemInfoProtocol->MemInfoData;

  //
  // Force the DiSM policy to the Max allowed DiSM size in GB, for the DDR space available
  //
  if ((MemInfoData->memSize == MEM_4GB) && (mSaSetup.DismSize >= 1)) {
    mSaSetup.DismSize = 1;
  } else if ((MemInfoData->memSize == MEM_8GB) && (mSaSetup.DismSize >= 3)) {
    mSaSetup.DismSize = 3;
  } else if ((MemInfoData->memSize == MEM_12GB) && (mSaSetup.DismSize >= 5)) {
    mSaSetup.DismSize = 5;
  }

  // For 2LM Sku, DSM is still required but only needs to be 4MB
  //
  if (mSaSetup.DismSize != 0) {
    mSaSetup.IgdDvmt50PreAlloc = 240; // 4 MB
  }

  MemoryType    = MemInfoData->DdrType;
  DdrFrequency  = MemInfoData->ddrFreq;
  Profile       = MemInfoData->Profile;
  Timing        = &MemInfoData->Timing[Profile];

  mSaSetup.XmpProfileEnable = MemInfoData->XmpProfileEnable;
// AMI_OVERRIDE_START >>> Use correct setup size to set variable.
  SaSetupVariableSize = sizeof (SA_SETUP);
// AMI_OVERRIDE_END <<< Use correct setup size to set variable.
  Status = gRT->SetVariable (
                  L"SaSetup",
                  &gSaSetupVariableGuid,
                  SaVariableAttributes,
                  SaSetupVariableSize,
                  &mSaSetup
                  );
  for (Slot = 0; Slot < SLOT_NUM; Slot++) {
    DimmStatus[Slot] = MemInfoData->DimmStatus[Slot];
    RankInDimm[Slot] = MemInfoData->RankInDimm[Slot];
  }

  //
  // Update the memory size string for main page and chipset page
  //
// AMI_OVERRIDE_START >>> For AMI setup style
//  if ((Class == MAIN_FORM_SET_CLASS) || (Class == ADVANCED_FORM_SET_CLASS)) {
  if ((Class == MAIN_FORM_SET_CLASS) || (Class == CHIPSET_FORM_SET_CLASS)) {
    gMemorySize = MemInfoData->memSize; // Used for SA setup callback function.
// AMI_OVERRIDE_END <<< For AMI setup style
    MemorySize = MemInfoData->memSize;
    InitString (HiiHandle, STRING_TOKEN (STR_MEMORY_SIZE_VALUE), L"%5ld MB", MemorySize);
    InitString (HiiHandle, STRING_TOKEN (STR_MEMORY_FREQ_VALUE), L"%5ld MHz", DdrFrequency);

    //
    // MCDECS_CR_MRC_REVISION - MRC version
    //
    Value32 = MmioRead32 ((UINTN) PcdGet64 (PcdMchBaseAddress) + 0x5034);
    x       = (UINT8) ((Value32 & 0xFF000000) >> 24);
    y       = (UINT8) ((Value32 & 0xFF0000) >> 16);
    z       = (UINT8) ((Value32 & 0xFF00) >> 8);
    w       = (UINT8) (Value32 & 0xFF);

    InitString (HiiHandle, STRING_TOKEN (STR_MRC_REV_VALUE), L"%d.%d.%d.%d", x, y, z, w);
  }

  IgdPciD2F0RegBase = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, GetIgdBusNumber(), GetIgdDevNumber(), GetIgdFuncNumber(), 0);
  if (!GraphicsGen9Enable) {
    Data64.Data32.High = (PciSegmentRead32 (IgdPciD2F0RegBase + GetGttMmAdrOffset() + 4)) & 0xFFFFFFFF;
    Data64.Data32.Low  = (PciSegmentRead32 (IgdPciD2F0RegBase + GetGttMmAdrOffset())) & 0xFFFFFFF0;
  }
  GttMmAdr = (UINT64)Data64.Data;

  if (PciSegmentRead16 (IgdPciD2F0RegBase + 0x2) != 0xFFFF) {
    InitString (
      HiiHandle,
      STRING_TOKEN (STR_CHIP_IGFX_GOP_REV_VALUE),
      L"%s",
      &GraphicsDxeConfig->GopVersion
    );
  }

  //
  // GT frequency setting
  //
  if ((PciSegmentRead16 (IgdPciD2F0RegBase + 0x2) != 0xFFFF)) {
    Value32 = MmioRead32 ((UINTN) PcdGet64 (PcdMchBaseAddress) + 0x5998);
    Rpn = (UINT8) ((Value32 & 0xFF0000) >> 16);
    Rp0 = (UINT8) (Value32 & 0xFF);
    InitString (HiiHandle, STRING_TOKEN (STR_GT_FREQ_HELP), L"Maximum GT frequency limited by the user. Choose between %dMHz (RPN) and %dMHz (RP0). Value beyond the range will be clipped to min/max supported by SKU", Rpn*50, Rp0*50);
  }
  if (!GraphicsGen9Enable) {
    //
    // Populate CdClockSelector variable here.
    //
    if (!IgfxCmdRegEnabled()) {
      ///
      /// Enable Bus Master and Memory access on 0:2:0
      ///
      PciSegmentOr16 (IgdPciD2F0RegBase + PCI_COMMAND_OFFSET, (BIT2 | BIT1));
    }
    if (CpuGeneration != EnumCmlCpu) {
      DssmClockSel = GetIgdDssmRefClockFreqValue (GttMmAdr);
    }
    DEBUG ((DEBUG_INFO, "DssmClockSel = %d\n ",DssmClockSel));
    switch (DssmClockSel) {
      case 0: // 24Mhz
        mSetupVolatileData.CdClockSelector = 2;
        break;
      case 1: // 19.2MHz
        mSetupVolatileData.CdClockSelector = 0;
        break;
      case 2: // 38.4MHz
        mSetupVolatileData.CdClockSelector = 1;
        break;
      case 3: // 25Mhz
        mSetupVolatileData.CdClockSelector = 3;
        break;
      default:
        mSetupVolatileData.CdClockSelector = 2;
        break;
    }
    DEBUG ((DEBUG_INFO, "mSaSetupVolatileDataetup.CdClockSelector = %d\n",mSetupVolatileData.CdClockSelector));

    Status = gRT->SetVariable (
                L"SetupVolatileData",
                &gSetupVariableGuid,
                SetupVolAttributes,
                SetupVolVariableSize,
                &mSetupVolatileData
                );
  }

  if (Class == MAIN_FORM_SET_CLASS) {
    gHiiHandle = HiiHandle;
    Data16 = PciSegmentRead16 (IgdPciD2F0RegBase + 0x2);
    if (Data16 != 0xFFFF) {
      InitString (gHiiHandle, STRING_TOKEN (STR_PROCESSOR_GT_VALUE), L"0x%X", Data16);
    }

    //
    // EDRAM Size display
    //
    if (IsEdramEnable ()) {
      EdramSize = 0;
      if ((CpuSku == EnumCpuUlt) || (CpuSku == EnumCpuUlx)) {
        EdramSize = 64;
      } else if ((CpuSku == EnumCpuTrad) || (CpuSku == EnumCpuHalo)) {
        EdramSize = 128;
        /*if (CpuGeneration == EnumCmlCpu) {
          if ((Data16 != 0xFFFF) && ((Data16 == V_SA_PCI_DEV_2_GT4_SDT_ID) || (Data16 == V_SA_PCI_DEV_2_GT4_KDT_ID))) {
            //
            // Exception for GT4e LGA sku due to LGA packaging limitation
            //
            EdramSize = 64;
          }
        }*/
      }
      InitString (
        HiiHandle,
        STRING_TOKEN (STR_EDRAM_SIZE_VALUE),
        L"%d MB",
        EdramSize
      );
    }

  }

// AMI_OVERRIDE_START >>> For AMI setup style
//  if (Class == ADVANCED_FORM_SET_CLASS) {
  if (Class == CHIPSET_FORM_SET_CLASS) {
// AMI_OVERRIDE_END <<< For AMI setup style
    //
    //Find the memory type in the List
    //
    for (IndexOfMemTypeList = 0; IndexOfMemTypeList < MemoryTypeListSize; IndexOfMemTypeList++) {
      if (MemoryType == MemoryTypeList[IndexOfMemTypeList].DdrTypeNum) {
        break;
      }
    }

    SetupVolVariableSize = sizeof (SETUP_VOLATILE_DATA);
    Status = gRT->GetVariable (
                    L"SetupVolatileData",
                    &gSetupVariableGuid,
                    &SetupVolAttributes,
                    &SetupVolVariableSize,
                    &mSetupVolatileData
                    );
    ASSERT_EFI_ERROR (Status);
    if (!EFI_ERROR (Status)) {
      for (Slot = 0; Slot < (CH_NUM * DIMM_NUM); Slot++) {
        InitString (
          HiiHandle,
          DimmSizeString[Slot],
          L"%4ld MB (%a)",
          MemInfoData->dimmSize[Slot],
          (IndexOfMemTypeList < MemoryTypeListSize) ? MemoryTypeList[IndexOfMemTypeList].Meaning : "Unknown"
          );
      }

      for (Slot = 0; Slot < SLOT_NUM; Slot++) {
        if (DimmStatus[Slot] < DIMM_NOT_PRESENT) {
          mSetupVolatileData.DimmPresent[Slot] = 1;
          InitString (
            HiiHandle,
            RankInDimmString[Slot],
            L"%1d",
            RankInDimm[Slot]
            );

          DimmStatusStr = (DimmStatus[Slot] == DIMM_DISABLED) ? "Populated & Disabled" : "Populated & Enabled";

          /**
            Get the Memory Module Vendor JEDEC ID
            Byte 117-118 for DDR3/LPDDR3 and byte 320-321 for DDR4
            It's from first byte of SPD buffer.
          **/
          VendorId = *(UINT16 *) (UINTN) (MemInfoData->DimmsSpdData[Slot]);
          VendorId &= ~(BIT7);  // Clear the parity bit
          for (y = 0; y < MemoryModuleManufacturerListSize; y++) {
            if (VendorId == MemoryModuleManufacturerList[y].MfgId) {
              InitString (
                HiiHandle,
                DimmMfgString[Slot],
                L"%a",
                MemoryModuleManufacturerList[y].String
                );
              break;
            }
          }
        } else {
          mSetupVolatileData.DimmPresent[Slot] = 0;
          DimmStatusStr = "Not Populated / Disabled";
        }
        InitString (
          HiiHandle,
          DimmStatusString[Slot],
          L"%a",
          DimmStatusStr
          );
      }// for Slot
      //
      // SA PCIe code version
      //
      if (IsCmlCpu ()) {
        Value32 = MmioRead32 ((UINTN) PcdGet64 (PcdDmiBaseAddress) + R_SA_DMIBAR_SCRATCHPAD1_OFFSET);
        w       = (UINT8) ((Value32 & 0xFF000000) >> 24);
        x       = (UINT8) ((Value32 & 0x00FF0000) >> 16);
        y       = (UINT8) ((Value32 & 0x0000FF00) >> 8);
        z       = (UINT8)  (Value32 & 0x000000FF);

        InitString (
          HiiHandle,
          STRING_TOKEN (STR_CPU_PCIE_CODE_VERSION_VALUE),
          L"%d.%d.%d.%d",
          w,
          x,
          y,
          z
          );
      }
      //
      // VT-d status report
      //
      InitString (
        HiiHandle,
        STRING_TOKEN (STR_SA_VTD_VALUE),
        mSetupVolatileData.VTdAvailable ? L"Supported" : L"Unsupported"
        );

      Status = gRT->SetVariable (
                      L"SetupVolatileData",
                      &gSetupVariableGuid,
                      SetupVolAttributes,
                      SetupVolVariableSize,
                      &mSetupVolatileData
                      );
      ASSERT_EFI_ERROR (Status);
    } // if SetupVolatileData found
    //
    // Update the tCL, tRCD, tRP and tRAS string with data obtained from MemInfo protocol
    //
// AMI_OVERRIDE_START >>> depend on OVER_CLOCK_SUPPORT token
#if defined(OVER_CLOCK_SUPPORT) && (OVER_CLOCK_SUPPORT == 1)
// AMI_OVERRIDE_END <<< depend on OVER_CLOCK_SUPPORT token 
    InitString (
      HiiHandle,
      STRING_TOKEN (STR_MEMORY_VDD_VALUE),
      L"%d",
      MemInfoData->VddVoltage[Profile]
      );
// AMI_OVERRIDE_START >>> depend on OVER_CLOCK_SUPPORT token
#endif
// AMI_OVERRIDE_END <<< depend on OVER_CLOCK_SUPPORT token

    InitString (
      HiiHandle,
      STRING_TOKEN (STR_MEMORY_TIMINGS_VALUE),
      L"%d-%d-%d-%d",
      Timing->tCL,
      Timing->tRCDtRP,
      Timing->tRCDtRP,
      Timing->tRAS
      );

// AMI_OVERRIDE_START >>> Created SA setup callback function for some SA features and mistake-proofing.
    InitSaSetupCallback();
// AMI_OVERRIDE_END <<< Created SA setup callback function for some SA features and mistake-proofing.

  } // if ADVANCED_FORM_SET_CLASS

  //
  // Locate Platform Info Protocol.
  //
  if (PcdGet8 (PcdPlatformType) == TypeTrad) {
    UpdatePegInfo (HiiHandle, Class);
    UpdateDmiInfo (HiiHandle, Class);
  }

}

VOID
UpdatePegInfo (
  EFI_HII_HANDLE HiiHandle,
  UINT16         Class
  )
{
  UINT16              Data16;
  UINT8               Index;
  UINT8               PegDeviceNumber;
  UINT8               PegFunctionNumber;
  UINTN               SetupVolVariableSize;
  UINT32              SetupVolAttributes;
  EFI_STATUS          Status;

  Data16 = 0;

// AMI_OVERRIDE_START >>> For AMI setup style
//  if (Class == ADVANCED_FORM_SET_CLASS) {
  if (Class == CHIPSET_FORM_SET_CLASS) {
// AMI_OVERRIDE_END <<< For AMI setup style

    SetupVolVariableSize = sizeof (SETUP_VOLATILE_DATA);
    Status = gRT->GetVariable (
                    L"SetupVolatileData",
                    &gSetupVariableGuid,
                    &SetupVolAttributes,
                    &SetupVolVariableSize,
                    &mSetupVolatileData
                    );
    ASSERT_EFI_ERROR (Status);

    for (Index = 0; Index < 4; Index++) {

      if (Index == 3) { // PEG 3 is at 0.6.0
        PegDeviceNumber   = SA_PEG3_DEV_NUM;
        PegFunctionNumber = SA_PEG3_FUN_NUM;
      } else {
        PegDeviceNumber   = SA_PEG0_DEV_NUM;
        PegFunctionNumber = Index;
      }

      //
      // Initialize PegPresent = 0 (Not Present)
      //
      mSetupVolatileData.PegPresent[Index] = 0;

      //
      // Check for DID VID to check Root Port is present
      //
      Data16 = PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_PEG_BUS_NUM, PegDeviceNumber, PegFunctionNumber, 0x0));

      if (Data16 != 0xFFFF) {
        //
        // Read Slot Status register
        //
        Data16 = PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_PEG_BUS_NUM, PegDeviceNumber, PegFunctionNumber, R_SA_PEG_SLOTSTS_OFFSET));

        //
        // Check for Presence Detect State SlotStatus 0xba[6]
        //
        if (Data16 & 0x40) {
          //
          // Read LinkStatus 0xb2[3-0]-Current Link Speed, [9-4]-Negotiated Link Width.
          //
          Data16 = PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_PEG_BUS_NUM, PegDeviceNumber, PegFunctionNumber, R_SA_PEG_LSTS_OFFSET));

          InitString (
            HiiHandle,
            PegInfo[Index],
            L"x%d  Gen%1d",
            ((Data16 & 0x3f0) >> 4),
            (Data16 & 0xf)
            );

          //
          // Initialize PegPresent = 1 (Present)
          //
          mSetupVolatileData.PegPresent[Index] = 1;

        }
      }
    }
    //
    // for loop
    //
    Status = gRT->SetVariable (
                    L"SetupVolatileData",
                    &gSetupVariableGuid,
                    SetupVolAttributes,
                    SetupVolVariableSize,
                    &mSetupVolatileData
                    );
    ASSERT_EFI_ERROR (Status);

  }
  //
  // ADVANCED_FORM_SET_CLASS
  //
}

VOID
UpdateDmiInfo (
  EFI_HII_HANDLE HiiHandle,
  UINT16         Class
  )
{
  UINT16  Data16;
  UINT64  DmiBar;

  //
  // Get DMIBAR
  //
  PciSegmentReadBuffer (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, SA_MC_DEV, SA_MC_FUN, R_SA_DMIBAR), sizeof (DmiBar), &DmiBar);
  DmiBar &= ~((UINT64) BIT0);

  //
  // LSTS 9:4 - DMI Link Negotiated Width, 3:0 - Max Link Speed, Gen2/Gen1 Infomation
  //
  Data16 = *(UINT16 *) (UINTN) (DmiBar + 0x8a);

  InitString (
    HiiHandle,
    STRING_TOKEN (STR_DMI_INFO_VALUE),
    L"X%d  Gen%1d",
    ((Data16 >> 4) & 0xf),
    (Data16 & 0xf)
    );
}

EFI_STATUS
EFIAPI
TcssPcieRootPortCallback (
// AMI_OVERRIDE_START >>> For AMI setup style
#if 0
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
#else
  IN AMI_HII_CALLBACK_PARAMETERS          *CallbackValues
#endif
// AMI_OVERRIDE_END <<< For AMI setup style
  )
{
  return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
TcssXhciCallback (
// AMI_OVERRIDE_START >>> For AMI setup style
#if 0
  IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
  IN EFI_BROWSER_ACTION                   Action,
  IN EFI_QUESTION_ID                      KeyValue,
  IN UINT8                                Type,
  IN EFI_IFR_TYPE_VALUE                   *Value,
  OUT EFI_BROWSER_ACTION_REQUEST          *ActionRequest
#else
  IN AMI_HII_CALLBACK_PARAMETERS          *CallbackValues
#endif
// AMI_OVERRIDE_END <<< For AMI setup style
  )
{
  return EFI_SUCCESS;
}
EFI_STATUS
EFIAPI
UpdateVmdInfo (
  EFI_HII_HANDLE HiiHandle
  )
{
  EFI_STRING_ID   StrRef;
  VMD_INFO_HOB    *VmdInfoHob;
  int             i;

  DEBUG ((EFI_D_INFO, "UpdateVmdSetupInfo()\n"));

  VmdInfoHob = (VMD_INFO_HOB *) GetFirstGuidHob (&gVmdInfoHobGuid);
  if (VmdInfoHob == NULL) {
    DEBUG ((EFI_D_INFO, "Vmd Info Hob not found\n"));
    return EFI_NOT_FOUND;
  }

  for (i = 0; i < VMD_MAX_DEVICES; ++i) {
    switch(i) {
      case 0:
        StrRef = STRING_TOKEN (STR_RPA_BDF_VALUE);
        break;
      case 1:
        StrRef = STRING_TOKEN (STR_RPB_BDF_VALUE);
        break;
      case 2:
        StrRef = STRING_TOKEN (STR_RPC_BDF_VALUE);
        break;
      case 3:
        StrRef = STRING_TOKEN (STR_RPD_BDF_VALUE);
        break;
      default:
        StrRef = STRING_TOKEN (STR_RPA_BDF_VALUE);
    }
    if (VmdInfoHob->VmdPortInfo.PortInfo[i].RpDev == SataDevNumber (0)) {
      InitString (
        HiiHandle,
        StrRef,
        L"%s", L"SATA Controller"
        );
    } else {
    InitString (
      HiiHandle,
      StrRef,
      L"%d/%d/%d",
      0,
      VmdInfoHob->VmdPortInfo.PortInfo[i].RpDev,
      VmdInfoHob->VmdPortInfo.PortInfo[i].RpFunc
      );
    }
  }
  return EFI_SUCCESS;
}

// AMI_OVERRIDE_START >>> Created SA setup callback function for some SA features and mistake-proofing.
VOID
InitSaSetupCallback (
  VOID
  )
{
  AmiSetupRegisterCallbackHandler (NB_CRID_KEY, NbSetupCallback);
  AmiSetupRegisterCallbackHandler (NB_APERTURE_SIZE_KEY, NbSetupCallback);
  AmiSetupRegisterCallbackHandler (NB_MAX_TOLUD_KEY, NbSetupCallback);
  AmiSetupRegisterCallbackHandler (NB_ICL_IGD_DVMT50_PREALLOC_KEY, NbSetupCallback);
}
// AMI_OVERRIDE_END <<< Created SA setup callback function for some SA features and mistake-proofing.
