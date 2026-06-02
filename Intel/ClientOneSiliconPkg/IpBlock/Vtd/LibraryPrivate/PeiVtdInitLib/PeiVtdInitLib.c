/** @file
  This code provides a initialization of intel VT-d (Virtualization Technology for Directed I/O).

@copyright
  INTEL CONFIDENTIAL
  Copyright 1999 - 2020 Intel Corporation.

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

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification Reference:
**/
#include <Uefi/UefiBaseType.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PostCodeLib.h>
#include <Library/HobLib.h>
#include <Library/IoLib.h>
#include <Library/PcdLib.h>
#include <Library/PciSegmentLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/PeiVtdInitLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/PsfLib.h>
#include <Library/BootGuardLib.h>
#include <Library/SaPlatformLib.h>
#include <Library/GraphicsInfoFruLib.h>
#include <Library/VtdInfoLib.h>
#if FixedPcdGetBool(PcdIpuEnable) == 1
#include <Register/IpuRegs.h>
#endif
#include <Register/IgdRegs.h>
#include <Register/VtdRegs.h>
#include <CpuRegs.h>
#include <VtdDataHob.h>
#include <Guid/VtdPmrInfoHob.h>
#include <Library/MemoryAllocationLib.h>
typedef union {
  struct {
    UINT32  Low;
    UINT32  High;
  } Data32;
  UINT64 Data;
} UINT64_STRUCT;

extern EFI_GUID gVtdDataHobGuid;

/**
  Configure VT-d Base and capabilities.

  @param[in]   VTD_CONFIG                 VTD config block from SA Policy PPI

  @retval EFI_SUCCESS     - Vtd initialization complete
  @exception EFI_UNSUPPORTED - Vtd is not enabled by policy
**/
EFI_STATUS
VtdInit (
  IN       VTD_CONFIG                        *Vtd
  )
{
  UINT64         McD0BaseAddress;
  UINTN          MchBar;

  McD0BaseAddress  = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, 0, 0, 0);
  MchBar           = PciSegmentRead32 (McD0BaseAddress + R_SA_MCHBAR) &~BIT0;

#if FixedPcdGetBool(PcdIpuEnable) == 1
  //
  // BIOS need to clear IPU VTDBAR first
  //
  ClearIpuVtdBar (MchBar);
#endif

  //
  // Install VTD Data Hob
  //
  DEBUG ((DEBUG_INFO, "Install VTD DATA HOB\n"));
  InstallVtdDataHob ();

  if ((Vtd->VtdDisable) || (PciSegmentRead32 (McD0BaseAddress + R_SA_MC_CAPID0_A_OFFSET) & BIT23)) {
    DEBUG ((DEBUG_WARN, "VTd disabled or no capability!\n"));
    return EFI_UNSUPPORTED;
  }
  ///
  /// Check SA supports VTD and VTD is enabled in setup menu
  ///
  DEBUG ((DEBUG_INFO, "VTd enabled\n"));

  ///
  /// Enable VTd in PCH
  ///
  PchPsfEnableVtd ();

  ///
  /// Program Remap Engine Base Address
  ///

  ConfigureIgdVtdBar (Vtd, MchBar);
#if FixedPcdGetBool(PcdIpuEnable) == 1
  ConfigureIpuVtdBar (Vtd, MchBar);
#endif
  ConfigureIopVtdBar (Vtd, MchBar);

  return EFI_SUCCESS;
}

#if FixedPcdGetBool(PcdIpuEnable) == 1
/**
  Clear IPU VTD BAR.

  @param[in]   MchBar        MchBar Value
**/
VOID
ClearIpuVtdBar (
  IN  UINTN          MchBar
  )
{
  if (PciSegmentRead16(PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IPU_BUS_NUM, IPU_DEV_NUM, IPU_FUN_NUM, PCI_VENDOR_ID_OFFSET)) != V_SA_DEVICE_ID_INVALID) {
    PciSegmentWrite32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IPU_BUS_NUM, IPU_DEV_NUM, IPU_FUN_NUM, R_VTD_IPU_UBAR), 0);
    PciSegmentWrite32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IPU_BUS_NUM, IPU_DEV_NUM, IPU_FUN_NUM, R_VTD_IPU_LBAR), 0);
    MmioWrite32 (MchBar + R_MCHBAR_VTD2_HIGH_OFFSET, 0);
    MmioWrite32 (MchBar + R_MCHBAR_VTD2_LOW_OFFSET, 0);
  }
}
#endif

/**
  Clear DMA Protection set by Boot Guard.

  @param[in]   MchBar        MchBar Value
**/
VOID
ClearDmaProtectionSetByBootGuard (
  IN  UINTN          MchBar,
  IN  VTD_CONFIG     *Vtd
  )
{
  UINT32         MsrValue;
  UINT32         VtdBaseAddress3;
  UINT32         AcmPolicySts;

  MsrValue = (UINT32) AsmReadMsr64 (MSR_BOOT_GUARD_SACM_INFO);
  if ((MsrValue & B_BOOT_GUARD_SACM_INFO_NEM_ENABLED) != 0) {
    AcmPolicySts = MmioRead32 (MMIO_ACM_POLICY_STATUS );
    if  ((AcmPolicySts & (BIT29)) && (Vtd->PreBootDmaMask == 0)) {
      //dma protection is enabled
      DEBUG ((DEBUG_INFO, "[Boot Guard]Clear DMA protection set by BTG ACM\n"));
      VtdBaseAddress3 = MmioRead32 (MchBar + R_MCHBAR_VTD3_OFFSET) &~BIT0;
      if (VtdBaseAddress3 > 0) {
        MmioWrite32 ((VtdBaseAddress3 + R_VTD_PMEN_OFFSET) , 0);
        //Read-back
        MmioRead32 (VtdBaseAddress3 + R_VTD_PMEN_OFFSET);
        MmioWrite32 ((VtdBaseAddress3 + R_VTD_PLMBASE_OFFSET), 0);
        MmioWrite32 ((VtdBaseAddress3 + R_VTD_PLMLIMIT_OFFSET), 0);
      } //VtdBaseAddress3 > 0
    } // AcmPolicySts & (BIT29)
  }  //NEM enabled by SACM
}

/**
  Configure IGD VTD BAR.
  @param[in]   VTD_CONFIG       VTD config block from SA Policy PPI
  @param[in]   MchBar           MchBar Value

  @retval EFI_SUCCESS           Function executed successfully
**/
EFI_STATUS
ConfigureIgdVtdBar (
  IN  VTD_CONFIG  *Vtd,
  IN  UINTN       MchBar
  )
{
  UINT32         Data32Or;

  ///
  /// Configure VTD1 BAR
  /// Skip GFXVTBAR if IGD is disabled
  ///
  if ((PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, PCI_VENDOR_ID_OFFSET)) != 0xFFFF) && (!IsDisplayOnlySku())  && (Vtd->VtdIgdEnable == 1)) {
    if (((MmioRead32 (MchBar + R_MCHBAR_VTD1_OFFSET)) & BIT0) == 0) {
      Data32Or = Vtd->BaseAddress[0];
      Data32Or |= 0x1;
      MmioWrite32 (MchBar + R_MCHBAR_VTD1_OFFSET, Data32Or);
      PciSegmentWrite32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, R_SA_VTD_IGD_UBAR), 0);
      PciSegmentWrite32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, R_SA_VTD_IGD_LBAR), Data32Or);
    }
  }

  return EFI_SUCCESS;
}

#if FixedPcdGetBool(PcdIpuEnable) == 1
/**
  Configure IPU VTD BAR.

  @param[in]   VTD_CONFIG       VTD config block from SA Policy PPI
  @param[in]   MchBar           MchBar Value

  @retval EFI_SUCCESS           Function executed successfully
  @retval EFI_NOT_FOUND         The required PPI could not be located.
**/
EFI_STATUS
ConfigureIpuVtdBar (
  IN  VTD_CONFIG           *Vtd,
  IN  UINTN                MchBar
  )
{
  EFI_STATUS              Status;
  SI_PREMEM_POLICY_PPI    *SiPreMemPolicyPpi;
  UINT32                  Data32Or;
  IPU_PREMEM_CONFIG       *IpuPreMemPolicy;

  ///
  /// Get policy settings through the SaInitConfigBlock PPI
  ///
  Status = PeiServicesLocatePpi (&gSiPreMemPolicyPpiGuid, 0, NULL, (VOID **) &SiPreMemPolicyPpi);
  ASSERT_EFI_ERROR (Status);
  if ((Status != EFI_SUCCESS) || (SiPreMemPolicyPpi == NULL)) {
    return EFI_NOT_FOUND;
  }

  Status = GetConfigBlock((VOID *) SiPreMemPolicyPpi, &gIpuPreMemConfigGuid, (VOID *) &IpuPreMemPolicy);
  ASSERT_EFI_ERROR (Status);
  ///
  /// Configure VTD2 BAR
  /// Skip IPUVTBAR if IPU is disabled
  ///
  if ((PciSegmentRead16(PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IPU_BUS_NUM, IPU_DEV_NUM, IPU_FUN_NUM, PCI_VENDOR_ID_OFFSET)) != V_SA_DEVICE_ID_INVALID) && (IpuPreMemPolicy->IpuEnable == 1) && (Vtd->VtdIpuEnable == 1)) {
    if (((MmioRead32 (MchBar + R_MCHBAR_VTD2_LOW_OFFSET)) & BIT0) == 0) {
      Data32Or = Vtd->BaseAddress[1];
      Data32Or |= 0x1;
      PciSegmentWrite32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IPU_BUS_NUM, IPU_DEV_NUM, IPU_FUN_NUM, R_VTD_IPU_UBAR), 0);
      PciSegmentWrite32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IPU_BUS_NUM, IPU_DEV_NUM, IPU_FUN_NUM, R_VTD_IPU_LBAR), Data32Or);
      MmioWrite32 (MchBar + R_MCHBAR_VTD2_HIGH_OFFSET, 0);
      MmioWrite32 (MchBar + R_MCHBAR_VTD2_LOW_OFFSET, Data32Or);
    }
  }
  return EFI_SUCCESS;
}
#endif

/**
  Configure IOP VTD BAR.

  @param[in]   VTD_CONFIG       VTD config block from SA Policy PPI
  @param[in]   MchBar           MchBar Value

  @retval EFI_SUCCESS           Function executed successfully
**/
EFI_STATUS
ConfigureIopVtdBar (
  IN  VTD_CONFIG  *Vtd,
  IN  UINTN       MchBar
  )
{
  UINT32         Data32Or;

  ///
  /// Configure VTD3 BAR
  ///
  if (Vtd->VtdIopEnable == 1) {
    if (((MmioRead32 (MchBar + R_MCHBAR_VTD3_OFFSET)) & BIT0) == 0) {
      Data32Or = Vtd->BaseAddress[2];
      Data32Or |= 0x1;
      MmioWrite32 (MchBar + R_MCHBAR_VTD3_OFFSET, Data32Or);
    }
  }
  return EFI_SUCCESS;
}

/**
  Configure VT-d Base and capabilities for IPs available in PostMem

  @param[in]   VTD_CONFIG                 VTD config block from SA Policy PPI

  @retval EFI_SUCCESS     - Vtd initialization complete
  @exception EFI_UNSUPPORTED - Vtd is not enabled by policy
**/
EFI_STATUS
VtdLateInit (
  IN       VTD_CONFIG                        *Vtd
  )
{
  UINT32              VtdBase;
  BOOLEAN             IpuExisted;
  BOOLEAN             IgdExisted;
  BOOLEAN             VtdIntRemapSupport [VTD_ENGINE_NUMBER];
  VTD_DATA_HOB        *VtdDataHob;
  UINT8               Index;
  UINT64              McD0BaseAddress;
  VTD_PMR_INFO_HOB    *HobPtr;
  UINT64_STRUCT       Touud;
  UINT32              VtdRegOffsetFF0;
  UINTN               MchBar;

  DEBUG ((DEBUG_INFO, "VtdLateInit \n"));

  VtdDataHob       = NULL;
  VtdDataHob = GetFirstGuidHob (&gVtdDataHobGuid);
  if (VtdDataHob == NULL) {
    DEBUG ((DEBUG_WARN, "Failed to retrieve Vt-d Data Hob.! VT-d cannot be enabled!\n"));
    return EFI_UNSUPPORTED;
  }

  IpuExisted                  = FALSE;
  IgdExisted                  = FALSE;

  McD0BaseAddress             = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, 0, 0, 0);
  MchBar                      = PciSegmentRead32 (McD0BaseAddress + R_SA_MCHBAR) &~BIT0;
  //
  // Check whether Vt-d is supported
  //
  if ((PciSegmentRead32 (McD0BaseAddress + R_SA_MC_CAPID0_A_OFFSET) & BIT23)) {
    DEBUG ((DEBUG_WARN, "No VTd capability!\n"));
    return EFI_UNSUPPORTED;
  }
  if (IsBootGuardSupported()) {
    ClearDmaProtectionSetByBootGuard (MchBar, Vtd);
  }

  if (Vtd->VtdDisable){
    DEBUG ((DEBUG_WARN, "VTd disabled!\n"));
    return EFI_UNSUPPORTED;
  }

  ///
  /// Check IGD existed or not
  ///
  if ((PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IGD_BUS_NUM, IGD_DEV_NUM, IGD_FUN_NUM, PCI_VENDOR_ID_OFFSET)) != 0xFFFF) && (!IsDisplayOnlySku())) {
    IgdExisted = TRUE;
  }

#if FixedPcdGetBool(PcdIpuEnable) == 1
  ///
  /// Check IPU existed or not
  ///
  if (PciSegmentRead16(PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, IPU_BUS_NUM, IPU_DEV_NUM, IPU_FUN_NUM, PCI_VENDOR_ID_OFFSET)) != V_SA_DEVICE_ID_INVALID) {
    IpuExisted = TRUE;
  }
#endif

  for (Index = 0; Index < VTD_ENGINE_NUMBER; Index++) {
    //
    // Set InterruptRemappingSupport default to FALSE
    //
    VtdIntRemapSupport[Index] = FALSE;
    VtdBase = ReadVtdBaseAddress (Index);

    ///
    /// skip if the VT bar is 0
    ///
    if (VtdBase == 0) {
      continue;
    }

    if (IsCmlCpu ()) {
      if (Index == 0) {
        MmioWrite32 (VtdBase + 0x100, 0x50A);
      }
      VtdRegOffsetFF0 = MmioRead32 (VtdBase + 0xFF0);
      if ((VtdRegOffsetFF0 & BIT31) != BIT31) {
        DEBUG ((DEBUG_INFO, "Lock bit of this VT engine has not been set.\n"));
        VtdRegOffsetFF0 |= BIT31;
        MmioWrite32 (VtdBase + 0xFF0, VtdRegOffsetFF0);
      }
    }
    ///
    /// Check IR status and update the InterruptRemappingSupport
    ///
    if (MmioRead32 (VtdBase + R_VTD_ECAP_OFFSET) & B_VTD_ECAP_REG_IR) {
      VtdIntRemapSupport[Index] = TRUE;
    }
  }

  //
  // Set IR support default as false
  //
  VtdDataHob->InterruptRemappingSupport = FALSE;
  if (IgdExisted == TRUE && IpuExisted == TRUE) {
    if (VtdIntRemapSupport[0] == TRUE && VtdIntRemapSupport[1] == TRUE && VtdIntRemapSupport[2] == TRUE) {
      VtdDataHob->InterruptRemappingSupport = TRUE;
    }
  } else if (IgdExisted == TRUE && IpuExisted == FALSE) {
    if (VtdIntRemapSupport[0] == TRUE && VtdIntRemapSupport[2] == TRUE) {
      VtdDataHob->InterruptRemappingSupport = TRUE;
    }
  } else if (IgdExisted == FALSE && IpuExisted == TRUE) {
    if (VtdIntRemapSupport[1] == TRUE && VtdIntRemapSupport[2] == TRUE) {
      VtdDataHob->InterruptRemappingSupport = TRUE;
    }
  } else if (IgdExisted == FALSE && IpuExisted == FALSE) {
    if (VtdIntRemapSupport[2] == TRUE) {
      VtdDataHob->InterruptRemappingSupport = TRUE;
    }
  } else {
    if (VtdIntRemapSupport[2] == TRUE) {
      VtdDataHob->InterruptRemappingSupport = TRUE;
    }
  }

  //
  // Build Vtd PMR Hob for Intel VTd driver
  //
  Touud.Data32.Low  = PciSegmentRead32 (McD0BaseAddress + R_SA_TOUUD );
  Touud.Data32.High = PciSegmentRead32 (McD0BaseAddress + R_SA_TOUUD + 4);
  Touud.Data        = Touud.Data & B_SA_TOUUD_TOUUD_MASK;
  DEBUG ((DEBUG_INFO, "Touud.Data  = 0x%016lx\n", Touud.Data));

  HobPtr = BuildGuidHob (
             &gVtdPmrInfoDataHobGuid,
             sizeof(VTD_PMR_INFO_HOB)
             );
  if (HobPtr) {
    HobPtr->ProtectedLowBase = 0;
    HobPtr->ProtectedHighBase = BASE_4GB;
    HobPtr->ProtectedLowLimit = VtdDataHob->DmaBufferBase;
    HobPtr->ProtectedHighLimit = Touud.Data;
  } else {
    ASSERT (HobPtr != NULL);
  }

  return EFI_SUCCESS;
}

/**
  Installs VTD Data Hob

  @retval EFI_SUCCESS           The HOB was successfully created.
  @retval EFI_OUT_OF_RESOURCES  There is no additional space for HOB creation.
**/
EFI_STATUS
InstallVtdDataHob (
  VOID
  )
{
  EFI_STATUS                  Status;
  VTD_DATA_HOB                *VtdDataHob;

  ///
  /// Create HOB for VTD Data
  ///
  Status = PeiServicesCreateHob (
             EFI_HOB_TYPE_GUID_EXTENSION,
             sizeof (VTD_DATA_HOB),
             (VOID **) &VtdDataHob
             );
  ASSERT_EFI_ERROR (Status);
  ///
  /// Initialize default HOB data
  ///
  VtdDataHob->EfiHobGuidType.Name = gVtdDataHobGuid;
  DEBUG ((DEBUG_INFO, "VtdDataHob->EfiHobGuidType.Name: %g\n", &VtdDataHob->EfiHobGuidType.Name));
  ZeroMem (&(VtdDataHob->VtdDisable), sizeof (VTD_DATA_HOB) - sizeof (EFI_HOB_GUID_TYPE));

  DEBUG ((DEBUG_INFO, "VtdDataHob @ %X\n", VtdDataHob));
  DEBUG ((DEBUG_INFO, "VtdDataHobSize - HobHeader: %X\n", sizeof (VTD_DATA_HOB) - sizeof (EFI_HOB_GUID_TYPE)));
  DEBUG ((DEBUG_INFO, "VtdDataHobSize: %X\n", sizeof (VTD_DATA_HOB)));

  return Status;
}

/**
  Update Vtd Hob in PostMem

  @param[in]  Vtd    Instance of VTD_CONFIG

  @retval EFI_SUCCESS
**/
EFI_STATUS
UpdateVtdHobPostMem (
  IN       VTD_CONFIG                  *Vtd
)
{
  VTD_DATA_HOB                *VtdDataHob;

  UINT8                       Index;

  ///
  /// Locate and update VTD Hob Data
  ///
  VtdDataHob = (VTD_DATA_HOB *) GetFirstGuidHob (&gVtdDataHobGuid);
  if (VtdDataHob != NULL) {
    VtdDataHob->VtdDisable = (BOOLEAN)Vtd->VtdDisable;
    for (Index = 0; Index < VTD_ENGINE_NUMBER; Index++) {
      VtdDataHob->BaseAddress[Index] = Vtd->BaseAddress[Index];
    }
    VtdDataHob->X2ApicOptOut = (BOOLEAN)Vtd->X2ApicOptOut;
    VtdDataHob->DmaControlGuarantee = (BOOLEAN)Vtd->DmaControlGuarantee;
  }
  return EFI_SUCCESS;
}
