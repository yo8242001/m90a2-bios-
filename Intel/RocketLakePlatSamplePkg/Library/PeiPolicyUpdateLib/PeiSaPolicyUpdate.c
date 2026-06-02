/** @file
Do Platform Stage System Agent initialization.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2015 - 2021 Intel Corporation.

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

#include "PeiSaPolicyUpdate.h"
#include <Library/SiPolicyLib.h>
#include <Protocol/GraphicsOutput.h>
#include <IndustryStandard/Bmp.h>
#include <Guid/MemoryTypeInformation.h>
#include <Library/HobLib.h>
#include <CpuPcieHobGen3.h>
#include <CpuPcieHob.h>
#include <Platform.h>
#include <Pi/PiFirmwareFile.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/PeiSaPolicyLib.h>
#include <VmdPeiConfig.h>
#include <CpuPcieConfigGen3.h>
#include <CpuPcieConfig.h>
#include <PciePeiConfig.h>
#include <Library/CpuPcieInfoFruLib.h>
#if FixedPcdGet8(PcdFspModeSelection) == 1
#include <FspsUpd.h>
#endif
#include <TelemetryPeiConfig.h>
#include <PolicyUpdateMacro.h>
#include <Library/GraphicsInfoFruLib.h>
#include <Library/PcdLib.h>
#include <Library/CpuPcieRpLib.h>
#include <Library/BmpSupportLib.h>
#include <Library/PeiGetFvInfoLib.h>
// APTIOV_OVERRIDE_RC_START : SUT can't boot with "Intel Graphics Pei Display Peim" enabled
// EIP#575770
#include <Library/SafeIntLib.h>
// APTIOV_OVERRIDE_RC_END

//@todo Port this table for CPU PCIE
GLOBAL_REMOVE_IF_UNREFERENCED CPU_PCIE_DEVICE_OVERRIDE mCpuPcieDeviceTable[] = {
  { 0 }
};

/**
  UpdatePeiSaPolicy performs SA PEI Policy initialization

  @retval EFI_SUCCESS              The policy is installed and initialized.
**/
EFI_STATUS
EFIAPI
UpdatePeiSaPolicy (
  VOID
  )
{
  EFI_STATUS                      Status;
  EFI_STATUS                      Status2;
  SETUP_DATA                      SetupData;
  EFI_GUID                        FileGuid;
  SA_SETUP                        SaSetup;
  UINTN                           VarSize;
  VOID                            *Buffer;
  UINT32                          Size;
  EFI_PEI_READ_ONLY_VARIABLE2_PPI *VariableServices;
  EFI_BOOT_MODE                   BootMode;
  PCH_SETUP                       PchSetup;
#if FixedPcdGet8(PcdFspModeSelection) == 1
  VOID                            *MemBuffer;
  VOID                            *FspsUpd;
  BMP_IMAGE_HEADER                *BmpHeader;
  UINT64                          BltBufferSize;
#else
  SI_POLICY_PPI                   *SiPolicyPpi;
  GRAPHICS_PEI_CONFIG             *GtConfig;
  GNA_CONFIG                      *GnaConfig;
  HOST_BRIDGE_PEI_CONFIG          *HostBridgePeiConfig;
#if (FixedPcdGetBool (PcdVmdEnable) == 1)
  VMD_PEI_CONFIG                  *VmdPeiConfig;
#endif
  SI_PREMEM_POLICY_PPI            *SiPreMemPolicyPpi;
  CPU_PCIE_CONFIG                 *CpuPcieRpConfig;
  PCIE_PEI_CONFIG                 *PciePeiConfig;
// APTIOV_OVERRIDE_RC_START : SUT can't boot with "Intel Graphics Pei Display Peim" enabled
// EIP#575770
  BMP_IMAGE_HEADER                *BmpHeader;
// APTIOV_OVERRIDE_RC_END
#endif
  CPU_PCIE_HOB                     *CpuPcieHob;
  EFI_PEI_PPI_DESCRIPTOR           *ReadyForGopConfigPpiDesc;
  VOID                             *VbtPtr;
  BOOLEAN                          GraphicsGen9Enable;
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
  UINTN                            MaxPciePorts;
#endif
  UINT8                            Index;
  EFI_GRAPHICS_OUTPUT_BLT_PIXEL    *Blt;
// APTIOV_OVERRIDE_RC_START : SUT can't boot with "Intel Graphics Pei Display Peim" enabled
// EIP#575770
#if 0
  UINTN                            BltSize;
  UINTN                            Height;
  UINTN                            Width;
#else
  UINTN                            BltSize = 0;
  UINTN                            Pages;
  UINTN                            Height = 0;
  UINTN                            Width = 0;
#endif
// APTIOV_OVERRIDE_RC_END
// AMI_OVERRIDE_START >>> For AMI logo
  EFI_GUID                        PeiLogoGuid = {0x52bf7d53, 0x79cf, 0x4555, 0xa5, 0x17, 0x1e, 0x8b, 0xb3, 0x04, 0x23, 0x32};
// AMI_OVERRIDE_END <<< For AMI logo

  DEBUG ((DEBUG_INFO, "Update PeiSaPolicyUpdate Pos-Mem Start\n"));

  Size    = 0;
  Blt     = NULL;
  BltSize = 0;
  Buffer = NULL;
#if FixedPcdGet8(PcdFspModeSelection) == 1
  FspsUpd = NULL;
  MemBuffer = NULL;
  BmpHeader = NULL;
  BltBufferSize = 0;
#else
  GtConfig              = NULL;
  SiPolicyPpi           = NULL;
  GnaConfig             = NULL;
#if (FixedPcdGetBool (PcdVmdEnable) == 1)
  VmdPeiConfig          = NULL;
#endif
  HostBridgePeiConfig   = NULL;
  SiPreMemPolicyPpi     = NULL;
  CpuPcieRpConfig       = NULL;
  PciePeiConfig         = NULL;
#endif

  GraphicsGen9Enable = IsGraphicsGen9();
  if (!IsCpuPcieGen3 ()) {
    CpuPcieHob = NULL;
    CpuPcieHob = (CPU_PCIE_HOB *)GetFirstGuidHob(&gCpuPcieHobGuid);
    if (CpuPcieHob == NULL) {
      DEBUG((DEBUG_ERROR, "CpuPcieHob not found\n"));
      ASSERT(CpuPcieHob == NULL);
    }
  }

#if FixedPcdGet8(PcdFspModeSelection) == 1
  FspsUpd = (FSPS_UPD *) PcdGet32 (PcdFspsUpdDataAddress);
  ASSERT (FspsUpd != NULL);
#else
  Status = PeiServicesLocatePpi (&gSiPreMemPolicyPpiGuid, 0, NULL, (VOID **) &SiPreMemPolicyPpi);
  ASSERT_EFI_ERROR (Status);

  Status = PeiServicesLocatePpi (&gSiPolicyPpiGuid, 0, NULL, (VOID **) &SiPolicyPpi);
  ASSERT_EFI_ERROR (Status);

  Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gGraphicsPeiConfigGuid, (VOID *) &GtConfig);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gGnaConfigGuid, (VOID *) &GnaConfig);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gHostBridgePeiConfigGuid, (VOID *) &HostBridgePeiConfig);
  ASSERT_EFI_ERROR (Status);
  if (IsCpuPcieGen3 ()) {
    Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gSaPciePeiConfigGuid, (VOID *) &PciePeiConfig);
    ASSERT_EFI_ERROR (Status);
  } else {
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
    Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gCpuPcieRpConfigGuid, (VOID *) &CpuPcieRpConfig);
    ASSERT_EFI_ERROR (Status);
#endif
  }
#if (FixedPcdGetBool (PcdVmdEnable) == 1)
  Status = GetConfigBlock ((VOID *) SiPolicyPpi, &gVmdPeiConfigGuid, (VOID *) &VmdPeiConfig);
  ASSERT_EFI_ERROR(Status);
#endif
#endif

  Status = PeiServicesGetBootMode (&BootMode);
  ASSERT_EFI_ERROR (Status);

  //
  // Locate system configuration variable
  //
  Status = PeiServicesLocatePpi (
             &gEfiPeiReadOnlyVariable2PpiGuid, // GUID
             0,                                // INSTANCE
             NULL,                             // EFI_PEI_PPI_DESCRIPTOR
             (VOID **) &VariableServices       // PPI
             );
  ASSERT_EFI_ERROR (Status);

  VarSize = sizeof (PCH_SETUP);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               L"PchSetup",
                               &gPchSetupVariableGuid,
                               NULL,
                               &VarSize,
                               &PchSetup
                               );
  ASSERT_EFI_ERROR (Status);

  VarSize = sizeof (SETUP_DATA);
  Status = VariableServices->GetVariable (
                               VariableServices,
                               PLATFORM_SETUP_VARIABLE_NAME,
                               &gSetupVariableGuid,
                               NULL,
                               &VarSize,
                               &SetupData
                               );

  VarSize = sizeof (SA_SETUP);
  Status2 = VariableServices->GetVariable(
                                VariableServices,
                                L"SaSetup",
                                &gSaSetupVariableGuid,
                                NULL,
                                &VarSize,
                                &SaSetup
                                );
  ASSERT_EFI_ERROR(Status2);

  if (IsSimicsEnvironment()) {
    SaSetup.PeiGraphicsPeimInit = 0;
  }


  if (!EFI_ERROR (Status)) {
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.PavpEnable,             GtConfig->PavpEnable,          SaSetup.PavpEnable);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.CdClock,                GtConfig->CdClock,             SaSetup.CdClock);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.PeiGraphicsPeimInit,    GtConfig->PeiGraphicsPeimInit, SaSetup.PeiGraphicsPeimInit);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.GtFreqMax,              GtConfig->GtFreqMax,           SaSetup.GtFreqMax);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.DisableTurboGt,         GtConfig->DisableTurboGt,      SaSetup.DisableTurboGt);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.CdynmaxClampEnable,     GtConfig->CdynmaxClampEnable,  SaSetup.CdynmaxClampEnable);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.RC1pFreqEnable,         GtConfig->RC1pFreqEnable,      SaSetup.RC1pFreqEnable);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.SkipCdClockInit,        GtConfig->SkipCdClockInit,     SaSetup.SkipCdClockInit);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.RenderStandby,          GtConfig->RenderStandby,       SaSetup.EnableRenderStandby);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.PmSupport,              GtConfig->PmSupport,           SaSetup.PmSupport);
    if (GraphicsGen9Enable) {
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.ProgramGtChickenBits, GtConfig->ProgramGtChickenBits, (UINT8) (BIT3 | BIT2 | BIT1));
    }

    if (SaSetup.PeiGraphicsPeimInit == 1) {
      Buffer = NULL;

      if (!GraphicsGen9Enable) {
        CopyMem(&FileGuid, PcdGetPtr (PcdIntelGraphicsVbtFileGuid), sizeof(FileGuid));
      } else {
        CopyMem(&FileGuid, PcdGetPtr (PcdCmlVbtFileGuid), sizeof(FileGuid));
      }
      PeiGetSectionFromFv(FileGuid, &Buffer, &Size);
      if (Buffer == NULL) {
        DEBUG((DEBUG_ERROR, "Could not locate VBT\n"));
      }

      if (BootMode == BOOT_ON_S3_RESUME) {
#if FixedPcdGet8(PcdFspModeSelection) == 1
        UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.GraphicsConfigPtr, GtConfig->GraphicsConfigPtr, 0);
#else
        UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.GraphicsConfigPtr, GtConfig->GraphicsConfigPtr, NULL);
#endif
      } else {
#if FixedPcdGet8(PcdFspModeSelection) == 1
        ((FSPS_UPD *) FspsUpd)->FspsConfig.GraphicsConfigPtr = (UINT32) Buffer;
        DEBUG ((DEBUG_INFO, "Vbt Pointer from PeiGetSectionFromFv is 0x%x\n", ((FSPS_UPD *) FspsUpd)->FspsConfig.GraphicsConfigPtr));
#else
        GtConfig->GraphicsConfigPtr = Buffer;
        DEBUG ((DEBUG_INFO, "Vbt Pointer from PeiGetSectionFromFv is 0x%x\n", GtConfig->GraphicsConfigPtr));
#endif
      }
      DEBUG ((DEBUG_INFO, "Vbt Size from PeiGetSectionFromFv is 0x%x\n", Size));
      GET_POLICY ((VOID *) ((FSPS_UPD *) FspsUpd)->FspsConfig.GraphicsConfigPtr, GtConfig->GraphicsConfigPtr, VbtPtr);

      Buffer = NULL;
// AMI_OVERRIDE_START >>> For AMI logo
    if (SaSetup.PeiGraphicsPeimInit == 1) {
#if 0
      PeiGetSectionFromFv (gTianoLogoGuid, &Buffer, &Size);
#else
	  PeiGetSectionFromFv(PeiLogoGuid, &Buffer, &Size);	
#endif
	} else {
	  Buffer = NULL;
	}
// AMI_OVERRIDE_END <<<	For AMI logo
      if (Buffer == NULL) {
        DEBUG ((DEBUG_WARN, "Could not locate Logo\n"));
      }
#if FixedPcdGet8(PcdFspModeSelection) == 1
      ((FSPS_UPD *) FspsUpd)->FspsConfig.LogoPtr  = (UINT32) Buffer;
      ((FSPS_UPD *) FspsUpd)->FspsConfig.LogoSize = Size;
      DEBUG ((DEBUG_INFO, "LogoPtr from PeiGetSectionFromFv is 0x%x\n", ((FSPS_UPD *) FspsUpd)->FspsConfig.LogoPtr));
      DEBUG ((DEBUG_INFO, "LogoSize from PeiGetSectionFromFv is 0x%x\n", ((FSPS_UPD *) FspsUpd)->FspsConfig.LogoSize));
#else
      GtConfig->LogoPtr  = Buffer;
      GtConfig->LogoSize = Size;
      DEBUG ((DEBUG_INFO, "LogoPtr from PeiGetSectionFromFv is 0x%x\n", GtConfig->LogoPtr));
      DEBUG ((DEBUG_INFO, "LogoSize from PeiGetSectionFromFv is 0x%x\n", GtConfig->LogoSize));
#endif

      //
      // Install ReadyForGopConfig PPI to trigger PEI phase GopConfig callback.
      //
      ReadyForGopConfigPpiDesc = (EFI_PEI_PPI_DESCRIPTOR *) AllocateZeroPool (sizeof (EFI_PEI_PPI_DESCRIPTOR));
      if (ReadyForGopConfigPpiDesc == NULL) {
        ASSERT (FALSE);
        return EFI_OUT_OF_RESOURCES;
      }
      ReadyForGopConfigPpiDesc->Flags = EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST;
      ReadyForGopConfigPpiDesc->Guid  = &gReadyForGopConfigPpiGuid;
      ReadyForGopConfigPpiDesc->Ppi   = VbtPtr;
      Status = PeiServicesInstallPpi (ReadyForGopConfigPpiDesc);
    }

    // APTIOV_OVERRIDE_RC_START : SUT can't boot with "Intel Graphics Pei Display Peim" enabled
    // EIP#575770
    if (Buffer != NULL) {
        BmpHeader = (BMP_IMAGE_HEADER *) Buffer;
        if (BmpHeader->CharB == 'B' && BmpHeader->CharM == 'M') {
          Status = SafeUint32Mult (BmpHeader->PixelWidth, BmpHeader->PixelHeight, &BltSize);
          if (EFI_ERROR(Status)) {
            DEBUG ((DEBUG_ERROR, "Blt Buffer Size overflow.\n"));
            ASSERT_EFI_ERROR (Status);
            return Status;
          }
          Status = SafeUint32Mult (BltSize, sizeof (EFI_GRAPHICS_OUTPUT_BLT_PIXEL), &BltSize);
          if (EFI_ERROR(Status)) {
            DEBUG ((DEBUG_ERROR, "Blt Buffer Size overflow.\n"));
            ASSERT_EFI_ERROR (Status);
            return Status;
          }
          Pages = EFI_SIZE_TO_PAGES(BltSize);
          Blt = (VOID *) AllocatePages (Pages);
        } else {
          DEBUG ((DEBUG_ERROR, "Wrong Bmp Image Header.\n"));
          ASSERT (FALSE);
          return Status;
        }
    }
    // APTIOV_OVERRIDE_RC_END
          
    Status = TranslateBmpToGopBlt (
              Buffer,
              Size,
              &Blt,
              &BltSize,
              &Height,
              &Width
              );

    if (Status == EFI_BUFFER_TOO_SMALL) {
// APTIOV_OVERRIDE_RC_START : SUT can't boot with "Intel Graphics Pei Display Peim" enabled
// EIP#575770
#if 0
      Blt = NULL;
#else
      FreePages(Blt, Pages);
      Pages = EFI_SIZE_TO_PAGES(BltSize);
      Blt = (VOID *) AllocatePages (Pages);
#endif
// APTIOV_OVERRIDE_RC_END
      Status = TranslateBmpToGopBlt (
                Buffer,
                Size,
                &Blt,
                &BltSize,
                &Height,
                &Width
                );
      if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_ERROR, "TranslateBmpToGopBlt, Status = %r\n", Status));
// APTIOV_OVERRIDE_RC_START : SUT can't boot with "Intel Graphics Pei Display Peim" enabled
// EIP#575770
        FreePages(Blt, Pages);
// APTIOV_OVERRIDE_RC_END
        ASSERT_EFI_ERROR (Status);
        return Status;
      }
    }

    //
    // Initialize Blt, BltSize, LogoPixel Height and Width
    //
#if FixedPcdGet8(PcdFspModeSelection) == 1
    ((FSPS_UPD *) FspsUpd)->FspsConfig.BltBufferAddress = (UINT32) Blt;
#else
    GtConfig->BltBufferAddress = Blt;
#endif
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.BltBufferSize,   GtConfig->BltBufferSize,  BltSize);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.LogoPixelHeight, GtConfig->LogoPixelHeight, Height);
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.LogoPixelWidth,  GtConfig->LogoPixelWidth,  Width);
    //
    // Initialize GNA Configuration
    //
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.GnaEnable, GnaConfig->GnaEnable,   SaSetup.GnaEnable);
    //
    // Initialize Misc SA Configuration
    //
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.EdramTestMode, HostBridgePeiConfig->EdramTestMode, SaSetup.EdramTestMode);
    //
    // Intel(R) Dynamic Tuning Technology might need SA thermal device to be enabled.
    //
    if ((SetupData.EnableDptf == 1) && (SetupData.EnableSaDevice == 1)) {
      SaSetup.SaDevice4 = 1;
    }
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.Device4Enable, HostBridgePeiConfig->Device4Enable, SaSetup.SaDevice4);
  }

#if (FixedPcdGetBool (PcdVmdEnable) == 1)
  //
  // VMD related settings from setup variable
  //
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdEnable,      VmdPeiConfig->VmdEnable,      SaSetup.VmdEnable);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdPortA,       VmdPeiConfig->VmdPortAEnable, SaSetup.VmdPortA);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdPortB,       VmdPeiConfig->VmdPortBEnable, SaSetup.VmdPortB);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdPortC,       VmdPeiConfig->VmdPortCEnable, SaSetup.VmdPortC);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdPortD,       VmdPeiConfig->VmdPortDEnable, SaSetup.VmdPortD);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdCfgBarSize,  VmdPeiConfig->VmdCfgBarSize,  SaSetup.VmdCfgBarSize);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdCfgBarAttr,  VmdPeiConfig->VmdCfgBarAttr,  SaSetup.VmdCfgBarAttr);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdMemBarSize1, VmdPeiConfig->VmdMemBarSize1, SaSetup.VmdMemBarSize1);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdMemBar1Attr, VmdPeiConfig->VmdMemBar1Attr, SaSetup.VmdMemBar1Attr);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdMemBarSize2, VmdPeiConfig->VmdMemBarSize2, SaSetup.VmdMemBarSize2);
  UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.VmdMemBar2Attr, VmdPeiConfig->VmdMemBar2Attr, SaSetup.VmdMemBar2Attr);
#endif

  if (IsCpuPcieGen3 ()) {
    UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.DmiAspm, PciePeiConfig->DmiAspm, SaSetup.Gen3DmiAspm);
    for (Index = 0; Index < SA_PEG_MAX_FUN; Index++) {
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.PegDeEmphasis[Index], PciePeiConfig->PegDeEmphasis[Index], SaSetup.Gen3PegDeEmphasis[Index]);
    }
    for (Index = 0; Index < SA_PEG_MAX_FUN; Index++) {
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.PegSlotPowerLimitScale[Index], PciePeiConfig->PegSlotPowerLimitScale[Index], SaSetup.Gen3PegSlotPowerLimitScale[Index]);
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.PegSlotPowerLimitValue[Index], PciePeiConfig->PegSlotPowerLimitValue[Index], SaSetup.Gen3PegSlotPowerLimitValue[Index]);
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.PegPhysicalSlotNumber[Index],  PciePeiConfig->PegPhysicalSlotNumber[Index],  SaSetup.Gen3PegPhysicalSlotNumber[Index]);
    }
  } else {
    //
    // PCI express config
    //
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieFiaProgramming, CpuPcieRpConfig->FiaProgramming, SaSetup.PcieFiaProgramming);
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieClockGating, CpuPcieRpConfig->ClockGating, SaSetup.PcieRootPortClockGating);
    if (SaSetup.PcieComplianceTestMode == 1) {
      DEBUG ((DEBUG_INFO , "Compliance Test Mode is enabled!!! Disabling PCI Express PowerGating\n"));
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.CpuPciePowerGating,                             CpuPcieRpConfig->PowerGating,                                                 0);
    } else {
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.CpuPciePowerGating,                             CpuPcieRpConfig->PowerGating,                                                 SaSetup.PcieRootPortPowerGating);
    }
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieComplianceTestMode, CpuPcieRpConfig->PcieCommonConfig.ComplianceTestMode, SaSetup.PcieComplianceTestMode);
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpFunctionSwap, CpuPcieRpConfig->PcieCommonConfig.RpFunctionSwap, SaSetup.RpFunctionSwap);
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieDeviceOverrideTablePtr, CpuPcieRpConfig->PcieDeviceOverrideTablePtr, (UINT32)mCpuPcieDeviceTable);
    UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieSlotSelection, CpuPcieRpConfig->SlotSelection, SaSetup.PcieSlotSelection);
    MaxPciePorts = GetMaxCpuPciePortNum();
    for (Index = 0; Index < MaxPciePorts; Index++) {
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpMaxPayload[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.MaxPayload, CpuPcieMaxPayload256);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpPhysicalSlotNumber[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.PhysicalSlotNumber, (UINT8)Index);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpAspm[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.Aspm, SaSetup.PcieRootPortAspm[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpL1Substates[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.L1Substates, SaSetup.PcieRootPortL1SubStates[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpGen3EqPh3Method[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.Gen3EqPh3Method, SaSetup.PcieRootPortEqPh3Method[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpAcsEnabled[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.AcsEnabled, SaSetup.PcieRootPortACS[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpPtmEnabled[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.PtmEnabled, SaSetup.PcieRootPortPTM[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpDpcEnabled[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.DpcEnabled, SaSetup.PcieRootPortDPC[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpDpcExtensionsEnabled[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.RpDpcExtensionsEnabled, SaSetup.PcieRootPortEDPC[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpVcEnabled[Index], CpuPcieRpConfig->RootPort[Index].VcEnabled, SaSetup.PcieRootPortVC[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpMultiVcEnabled[Index], CpuPcieRpConfig->RootPort[Index].MultiVcEnabled, SaSetup.PcieRootPortMultiVc[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpPeerToPeerMode[Index], CpuPcieRpConfig->RootPort[Index].PeerToPeer, SaSetup.CpuPcieRootPortPeerToPeerMode[Index]);
      UPDATE_POLICY (((FSPS_UPD *) FspsUpd)->FspsConfig.CpuPcieFomsCp[Index], CpuPcieRpConfig->RootPort[Index].FomsCp, SaSetup.CpuPcieFomsCp[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpSlotImplemented[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.SlotImplemented, SaSetup.PcieRootPortSI[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpPmSci[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.PmSci, SaSetup.PcieRootPortPMCE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpHotPlug[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.HotPlug, SaSetup.PcieRootPortHPE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpAdvancedErrorReporting[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.AdvancedErrorReporting, SaSetup.PcieRootPortAER[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpUnsupportedRequestReport[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.UnsupportedRequestReport, SaSetup.PcieRootPortURE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpFatalErrorReport[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.FatalErrorReport, SaSetup.PcieRootPortFEE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpNoFatalErrorReport[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.NoFatalErrorReport, SaSetup.PcieRootPortNFE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpCorrectableErrorReport[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.CorrectableErrorReport, SaSetup.PcieRootPortCEE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpSystemErrorOnFatalError[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.SystemErrorOnFatalError, SaSetup.PcieRootPortSFE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpSystemErrorOnNonFatalError[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.SystemErrorOnNonFatalError, SaSetup.PcieRootPortSNE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpSystemErrorOnCorrectableError[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.SystemErrorOnCorrectableError, SaSetup.PcieRootPortSCE[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpTransmitterHalfSwing[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.TransmitterHalfSwing, SaSetup.PcieRootPortTHS[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpGen3Uptp[Index], CpuPcieRpConfig->RootPort[Index].Gen3Uptp, SaSetup.PcieRootPortGen3Uptp[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpGen3Dptp[Index], CpuPcieRpConfig->RootPort[Index].Gen3Dptp, SaSetup.PcieRootPortGen3Dptp[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpGen4Uptp[Index], CpuPcieRpConfig->RootPort[Index].Gen4Uptp, SaSetup.PcieRootPortGen4Uptp[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpGen4Dptp[Index], CpuPcieRpConfig->RootPort[Index].Gen4Dptp, SaSetup.PcieRootPortGen4Dptp[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpDetectTimeoutMs[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.DetectTimeoutMs, SaSetup.PcieDetectTimeoutMs[Index]);
    }

    for (Index = 0; Index < SA_PEG_MAX_LANE; ++Index) {
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieEqPh3LaneParamCm[Index], CpuPcieRpConfig->EqPh3LaneParam[Index].Cm, SaSetup.PcieLaneCm[Index]);
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieEqPh3LaneParamCp[Index], CpuPcieRpConfig->EqPh3LaneParam[Index].Cp, SaSetup.PcieLaneCp[Index]);
    }
#endif

    for (Index = 0; Index < GetMaxCpuPciePortNum(); Index++) {
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpLtrConfigLock[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.PcieRpLtrConfig.LtrConfigLock, SaSetup.CpuPcieLtrConfigLock[Index]);
#endif
#if FixedPcdGet8(PcdFspModeSelection) == 1
      ((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpLtrMaxSnoopLatency[Index] = 0x1003;
      ((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpLtrMaxNoSnoopLatency[Index] = 0x1003;
#endif
#if FixedPcdGetBool(PcdCpuPcieEnable) == 1
      UPDATE_POLICY (((FSPS_UPD *)FspsUpd)->FspsConfig.CpuPcieRpLtrEnable[Index], CpuPcieRpConfig->RootPort[Index].PcieRpCommonConfig.LtrEnable, SaSetup.CpuPcieLtrEnable[Index]);
#endif
    }
  }
  if (SaSetup.PcieResizableBarSupport) {
    PcdSetBoolS (PcdPcieResizableBarSupport, TRUE);
  }
  return EFI_SUCCESS;
}
