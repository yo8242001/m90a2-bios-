//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdatePeiSaPolicy.c
    This file provides services for SA policy update in PEI PreMem phase.

**/

#include <Efi.h>
#include <Library/DebugLib.h>
#include <AmiCspLib.h>
#include <NbChipsetGuid.h>
#include <MrcInterface.h>
#include <MrcDebugHook.h>
#include <MemInfoHob.h>
#include <SaDataHob.h>
#include <Setup/SaSetup.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/PchInfoLib.h>
#include <Library/NbSystemMemoryConfigLib.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/AmiUpdatePeiPolicyLib.h>
#include <Library/AmiOemUpdatePeiPolicyLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/PcdLib.h>
#include <CachedVariableLib.h>
#include <PolicyUpdateMacro.h>
#include <Register/SaPcieDmiRegs.h>
#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspmUpd.h>
#endif

#define MAX_TOLUD_0_5G       20
#define MAX_TOLUD_0_75G      21

#if FixedPcdGetBool(PcdFspModeSelection) == 0
static EFI_PEI_PPI_DESCRIPTOR gAmiPeiCompelteMrcDesc[] = {
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gAmiPeiAfterMrcGuid, \
      NULL }
};

static EFI_PEI_PPI_DESCRIPTOR gAmiPeiEndOfMrcDesc[] = {
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST), \
      &gAmiPeiEndOfMemDetectGuid, \
      NULL }
};
#endif

//----------------------------------------------------------------------------

/**
    Update Max Tolud of Memory

    @param SetupData - Pointer to setup data

    @retval EFI_SUCCESS

**/
EFI_STATUS
EFIAPI
UpdateMaxTolud(
  IN SA_SETUP    *SaSetup
  )
{
    EFI_STATUS  Status;
    SA_SETUP    SetupDataPtrHob;
    UINTN       VariableSize = sizeof(SA_SETUP);

    Status = GetCachedVariable(L"SaSetup", &gSaSetupVariableGuid, &VariableSize, &SetupDataPtrHob);
    if (EFI_ERROR(Status)) {
        return Status;
    }

    //
    // Update Setup values
    //
    SetupDataPtrHob.MaxTolud = SaSetup->MaxTolud;

    Status = SetCachedVariable(L"SaSetup", &gSaSetupVariableGuid, VariableSize, &SetupDataPtrHob);

    return EFI_SUCCESS;
}

VOID
EFIAPI
GetSetupData (
    IN CONST EFI_PEI_SERVICES     **PeiServices,
    IN OUT SA_SETUP               *SaSetup,
    IN OUT CPU_SETUP              *CpuSetup
    )
{
    EFI_STATUS                      Status;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable2;
    UINTN                           VariableSize;

    Status = (*PeiServices)->LocatePpi (PeiServices,
                                        &gEfiPeiReadOnlyVariable2PpiGuid,
                                        0,
                                        NULL,
                                        (VOID **)&ReadOnlyVariable2
                                        );
    ASSERT_EFI_ERROR (Status);

    VariableSize = sizeof(SA_SETUP);

    Status = ReadOnlyVariable2->GetVariable (
                                  ReadOnlyVariable2,
                                  L"SaSetup",
                                  &gSaSetupVariableGuid,
                                  NULL,
                                  &VariableSize,
                                  SaSetup
                                  );
    ASSERT_EFI_ERROR (Status);
    
    VariableSize = sizeof(CPU_SETUP);
    Status = ReadOnlyVariable2->GetVariable (
                                  ReadOnlyVariable2,
                                  L"CpuSetup",
                                  &gCpuSetupVariableGuid,
                                  NULL,
                                  &VariableSize,
                                  CpuSetup
                                  );
    ASSERT_EFI_ERROR (Status);
}

#ifndef FSP_API_FLAG
/**
  AmiSaDebugHook install Ami End of Mrc Ppi if DisplayDebugNumber is MRC_MEM_INIT_DONE.

  @param[in] GlobalData         - Mrc Global Data
  @param[in] DisplayDebugNumber - the number to display on port 80.

  @retval Nothing.
**/
VOID
AmiSaDebugHook(
  IN VOID       *GlobalData,
  UINT16        DisplayDebugNumber
  )
{
    EFI_STATUS      Status;
    SA_DEBUG_HOOK   DebugHook;

    DebugHook = (SA_DEBUG_HOOK)PcdGet32(PcdAmiOrgSaDebugHook);

    if (DisplayDebugNumber == MRC_MEM_INIT_DONE) {
        Status = PeiServicesInstallPpi(&gAmiPeiEndOfMrcDesc[0]);
        DEBUG((DEBUG_INFO, "AmiSaDebugHook:: Install Ami End of Mrc Ppi.\n"));
        ASSERT_EFI_ERROR(Status);
    }
    DebugHook(GlobalData, DisplayDebugNumber);
}

/**
  AmiSaMrcReturnFromSmc installs Ami Compelete Mrc Ppi.

  @param[in] GlobalData         - Mrc Global Data
  @param[in] MrcStatus          - Mrc status variable
**/
VOID
AmiSaMrcReturnFromSmc (
  IN VOID         *GlobalData,
  IN UINT32       MrcStatus
  )
{
    EFI_STATUS              Status;
    SA_MRC_RETURN_FROM_SMC  MrcReturnFromSmc;

    MrcReturnFromSmc = (SA_MRC_RETURN_FROM_SMC)PcdGet32(PcdAmiOrgSaMrcReturnFromSmc);

    Status = PeiServicesInstallPpi(&gAmiPeiCompelteMrcDesc[0]);
    DEBUG((DEBUG_INFO, "AmiSaMrcReturnFromSmc:: Install Ami Compelete Mrc Ppi.\n"));
    ASSERT_EFI_ERROR (Status);
    MrcReturnFromSmc(GlobalData, MrcStatus);
}
#endif

/**
    Ami override policy function.

    @param PeiServices pointer to PEI services
    @param SiPreMemPolicyPpi pointer to SiPreMem Pet policy

    @retval EFI_STATUS Return EFI status.
**/

VOID
AmiUpdatePeiSaPolicyPreMemInit(
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN SA_SETUP                 *SaSetup,
    IN CPU_SETUP                *CpuSetup,
    IN OUT VOID                 *SiPreMemPolicyPpiPtr
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    VOID                                *FspmUpd;
#if FixedPcdGetBool(PcdFspModeSelection) == 0    
    SI_PREMEM_POLICY_PPI                *SiPreMemPolicyPpi;
#endif
    MEMORY_CONFIGURATION                *MemConfig;
    MEMORY_CONFIG_NO_CRC                *MemConfigNoCrc;
    UINTN                               MemoryCeiling;
    UINT16                              MmioSize;
    HOST_BRIDGE_PREMEM_CONFIG           *HostBridgePreMemConfig;
    SA_MISC_PEI_PREMEM_CONFIG           *MiscPeiPreMemConfig;
#if FixedPcdGetBool(PcdHgEnable) == 1
    HYBRID_GRAPHICS_CONFIG              *HgGpioData;
#endif
    VTD_CONFIG                          *Vtd;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *ReadOnlyVariable2;
    UINTN                               VariableSize;     

    FspmUpd = NULL;
    MemConfig = NULL;
    MemConfigNoCrc = NULL;
    MiscPeiPreMemConfig = NULL;
    MemoryCeiling = 0;
    MmioSize = 0;
    HostBridgePreMemConfig = NULL;
#if FixedPcdGetBool(PcdHgEnable) == 1
    HgGpioData = NULL;
#endif
    Vtd = NULL;

#if FixedPcdGetBool(PcdFspModeSelection) == 1
  FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
  ASSERT (FspmUpd != NULL);
#else
  SiPreMemPolicyPpi = (SI_PREMEM_POLICY_PPI*)SiPreMemPolicyPpiPtr;

  Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gMemoryConfigGuid, (VOID *)&MemConfig);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gMemoryConfigNoCrcGuid, (VOID *)&MemConfigNoCrc);
  ASSERT_EFI_ERROR(Status);

  Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gSaMiscPeiPreMemConfigGuid, (VOID *) &MiscPeiPreMemConfig);
  ASSERT_EFI_ERROR(Status);
  
  Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gHostBridgePeiPreMemConfigGuid, (VOID *)&HostBridgePreMemConfig);
  ASSERT_EFI_ERROR(Status);

#if FixedPcdGetBool(PcdHgEnable) == 1
  Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gHybridGraphicsConfigGuid, (VOID *)&HgGpioData);
  ASSERT_EFI_ERROR(Status);
#endif

  Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gVtdConfigGuid, (VOID *)&Vtd);
  ASSERT_EFI_ERROR(Status);
#endif

#ifndef AMI_CRB_EC_SUPPORT_FLAG
  //
  // Update Memory Down Information. If project unsupport MRC_MEMORY_DOWN_SUPPORT, this function just return success.
  //
  Status = NbMemoryConfigurationUpdate (MiscPeiPreMemConfig, MemConfigNoCrc, FspmUpd);
  ASSERT_EFI_ERROR (Status);
#endif

#if defined MEMORY_CHANNEL_INTERLEAVED_OVERRIDE && MEMORY_CHANNEL_INTERLEAVED_OVERRIDE == 1
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.DqPinsInterleaved, MemConfig->DqPinsInterleaved, MEMORY_CHANNEL_INTERLEAVED);
#endif

#if FixedPcdGetBool(PcdFspModeSelection) == 0 
  PcdSet32S(PcdAmiOrgSaDebugHook, (UINT32)MemConfigNoCrc->SaCall.DebugHook);
  MemConfigNoCrc->SaCall.DebugHook = &AmiSaDebugHook;
  PcdSet32S(PcdAmiOrgSaMrcReturnFromSmc, (UINT32)MemConfigNoCrc->SaCall.MrcReturnFromSmc);
  MemConfigNoCrc->SaCall.MrcReturnFromSmc = &AmiSaMrcReturnFromSmc;
#endif

  if (!EFI_ERROR(Status)) {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.PwdwnIdleCounter, MemConfig->PwdwnIdleCounter, SaSetup->PwdwnIdleCounter);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SpdProfileSelected, MemConfig->SpdProfileSelected, (CpuSetup->OverclockingSupport == 0) ? 0 : SaSetup->SpdProfileSelected);;
      //
      // If Maximum TOLUD set to Dynamic assignment in BIOS setup,
      // then set TOLUD/TOLM based on largest MMIO length of graphic controllers
      //
      if (SaSetup->MaxTolud != MAX_TOLUD_DYNAMIC) {
        Status = (*PeiServices)->LocatePpi (PeiServices,
                                              &gEfiPeiReadOnlyVariable2PpiGuid,
                                              0,
                                              NULL,
                                              (VOID **)&ReadOnlyVariable2
                                              );
        ASSERT_EFI_ERROR (Status);

        VariableSize = sizeof(UINT32);
        Status = ReadOnlyVariable2->GetVariable(
                                         ReadOnlyVariable2,
                                         L"MemCeil.",
                                         &gAmiChipsetVariableGuid,
                                         NULL,
                                         &VariableSize,
                                         &MemoryCeiling);
        DEBUG((DEBUG_INFO, "Get MemCeil. Status = %r, MemoryCeiling = %8x\n", Status, MemoryCeiling));

        if(!EFI_ERROR(Status)) {
          // Update MaxTolud of SaSetup
          if(MemoryCeiling >= 0xE0000000) {
              SaSetup->MaxTolud = MAX_TOLUD_3_5G;
          } else if(MemoryCeiling >= 0xD0000000) {
              SaSetup->MaxTolud = MAX_TOLUD_3_25G;
          } else if(MemoryCeiling >= 0xC0000000) {
              SaSetup->MaxTolud = MAX_TOLUD_3G;
          } else if(MemoryCeiling >= 0xB0000000) {
              SaSetup->MaxTolud = MAX_TOLUD_2_75G;
          } else if(MemoryCeiling >= 0xA0000000) {
              SaSetup->MaxTolud = MAX_TOLUD_2_5G;
          } else if(MemoryCeiling >= 0x90000000) {
              SaSetup->MaxTolud = MAX_TOLUD_2_25G;
          } else if(MemoryCeiling >= 0x80000000) {
              SaSetup->MaxTolud = MAX_TOLUD_2G;
          } else if(MemoryCeiling >= 0x70000000) {
              SaSetup->MaxTolud = MAX_TOLUD_1_75G;
          } else if(MemoryCeiling >= 0x60000000) {
              SaSetup->MaxTolud = MAX_TOLUD_1_5G;
          } else if(MemoryCeiling >= 0x50000000) {
              SaSetup->MaxTolud = MAX_TOLUD_1_25G;
          } else if(MemoryCeiling >= 0x40000000) {
              SaSetup->MaxTolud = MAX_TOLUD_1G;
          } else if(MemoryCeiling >= 0x30000000) {
              SaSetup->MaxTolud = MAX_TOLUD_0_75G;
          } else if(MemoryCeiling <= 0x20000000) {
              SaSetup->MaxTolud = MAX_TOLUD_0_5G;
          }
          DEBUG((DEBUG_INFO, "Update MaxTolud by MemCeil. MaxTolud = %x\n", SaSetup->MaxTolud));
          UpdateMaxTolud (SaSetup);
        }
      }

      //
      // Based on BIOS setup to determine maximum top of memory size below 4G, and reserved for MMIO
      //
      switch (SaSetup->MaxTolud) {
        case MAX_TOLUD_0_5G:
          MmioSize = 0xE00;
          break;

        case MAX_TOLUD_0_75G:
          MmioSize = 0xD00;
          break;

        case MAX_TOLUD_1G:
          MmioSize = 0xC00;
          break;

        case MAX_TOLUD_1_25G:
          MmioSize = 0xB00;
          break;

        case MAX_TOLUD_1_5G:
          MmioSize = 0xA00;
          break;

        case MAX_TOLUD_1_75G:
          MmioSize = 0x900;
          break;

        case MAX_TOLUD_2G:
          MmioSize = 0x800;
          break;

        case MAX_TOLUD_2_25G:
          MmioSize = 0x700;
          break;

        case MAX_TOLUD_2_5G:
          MmioSize = 0x600;
          break;

        case MAX_TOLUD_2_75G:
          MmioSize = 0x500;
          break;

        case MAX_TOLUD_3G:
          MmioSize = 0x400;
          break;

        case MAX_TOLUD_3_25G:
          MmioSize = 0x300;
          break;

        case MAX_TOLUD_3_5G:
          MmioSize = 0x200;
          break;

        case MAX_TOLUD_DYNAMIC:
        default:
          MmioSize = 0;
          break;
      }

      if((MmioSize == 0x200) && (SaSetup->MaxTolud != 0)){
        MmioSize += 0x100;
      }
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MmioSize, HostBridgePreMemConfig->MmioSize, MmioSize);
  }

#if defined(TPV_SUPPORT) && (TPV_SUPPORT == 1) && (FixedPcdGetBool(PcdHgEnable) == 1)
  UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie0Gpio[20], HgGpioData->SaRtd3Pcie0Gpio.GpioSupport, SG_PCIE0_GPIO_SUPPORT);
  UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie1Gpio[20], HgGpioData->SaRtd3Pcie1Gpio.GpioSupport, SG_PCIE1_GPIO_SUPPORT);
  UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie2Gpio[20], HgGpioData->SaRtd3Pcie2Gpio.GpioSupport, SG_PCIE2_GPIO_SUPPORT);

#if defined(SG_PCIE0_GPIO_SUPPORT) && (SG_PCIE0_GPIO_SUPPORT == 1)
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie0Gpio[0], HgGpioData->SaRtd3Pcie0Gpio.HoldRst.ExpanderNo, EXPANDER_dGPU_HOLD_RST);
    UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie0Gpio[4], HgGpioData->SaRtd3Pcie0Gpio.HoldRst.GpioNo, GPIO_dGPU_HOLD_RST);
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie0Gpio[1], HgGpioData->SaRtd3Pcie0Gpio.HoldRst.Active, ACTIVE_dGPU_HOLD_RST);

    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie0Gpio[8], HgGpioData->SaRtd3Pcie0Gpio.PwrEnable.ExpanderNo, EXPANDER_dGPU_PWR_EN);
    UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie0Gpio[9], HgGpioData->SaRtd3Pcie0Gpio.PwrEnable.GpioNo, GPIO_dGPU_PWR_EN);
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie0Gpio[12], HgGpioData->SaRtd3Pcie0Gpio.PwrEnable.Active, ACTIVE_dGPU_PWR_EN);
#endif //SG_PCIE0_GPIO_SUPPORT) && (SG_PCIE0_GPIO_SUPPORT == 1)

#if defined(SG_PCIE1_GPIO_SUPPORT) && (SG_PCIE1_GPIO_SUPPORT == 1)
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie1Gpio[0], HgGpioData->SaRtd3Pcie1Gpio.HoldRst.ExpanderNo, EXPANDER_dGPU_HOLD_RST);
    UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie1Gpio[4], HgGpioData->SaRtd3Pcie1Gpio.HoldRst.GpioNo, GPIO_dGPU_HOLD_RST);
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie1Gpio[1], HgGpioData->SaRtd3Pcie1Gpio.HoldRst.Active, ACTIVE_dGPU_HOLD_RST);

    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie1Gpio[8], HgGpioData->SaRtd3Pcie1Gpio.PwrEnable.ExpanderNo, EXPANDER_dGPU_PWR_EN);
    UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie1Gpio[9], HgGpioData->SaRtd3Pcie1Gpio.PwrEnable.GpioNo, GPIO_dGPU_PWR_EN);
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie1Gpio[12], HgGpioData->SaRtd3Pcie1Gpio.PwrEnable.Active, ACTIVE_dGPU_PWR_EN);
#endif //defined(SG_PCIE1_GPIO_SUPPORT) && (SG_PCIE1_GPIO_SUPPORT == 1)

#if defined(SG_PCIE2_GPIO_SUPPORT) && (SG_PCIE2_GPIO_SUPPORT == 1)
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie2Gpio[0], HgGpioData->SaRtd3Pcie2Gpio.HoldRst.ExpanderNo, EXPANDER_dGPU_HOLD_RST);
    UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie2Gpio[4], HgGpioData->SaRtd3Pcie2Gpio.HoldRst.GpioNo, GPIO_dGPU_HOLD_RST);
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie2Gpio[1], HgGpioData->SaRtd3Pcie2Gpio.HoldRst.Active, ACTIVE_dGPU_HOLD_RST);

    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie2Gpio[8], HgGpioData->SaRtd3Pcie2Gpio.PwrEnable.ExpanderNo, EXPANDER_dGPU_PWR_EN);
    UPDATE_POLICY (*(UINT32 *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie2Gpio[9], HgGpioData->SaRtd3Pcie2Gpio.PwrEnable.GpioNo, GPIO_dGPU_PWR_EN);
    UPDATE_POLICY (*(UINT8  *)&((FSPM_UPD *) FspmUpd)->FspmConfig.SaRtd3Pcie2Gpio[12], HgGpioData->SaRtd3Pcie2Gpio.PwrEnable.Active, ACTIVE_dGPU_PWR_EN);
#endif //defined(SG_PCIE2_GPIO_SUPPORT) && (SG_PCIE2_GPIO_SUPPORT == 1)
#endif //defined(TPV_SUPPORT) && (TPV_SUPPORT == 1) && (FixedPcdGetBool(PcdHgEnable) == 1)

#if defined(INTEL_MMA_SUPPORT) && (INTEL_MMA_SUPPORT == 1)
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SaGv, MemConfig->SaGv, 0x0);
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.MrcFastBoot, MemConfig->MrcFastBoot, 0x0);
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.BdatEnable, MiscPeiPreMemConfig->BdatEnable, BDAT_ENABLE);
#endif // #if defined(INTEL_MMA_SUPPORT) && (INTEL_MMA_SUPPORT == 1)

  // if VT-d is enabled, passed VT-d base address by token, it used for customerization. (VT-d disable, base address is 0.)
#if FixedPcdGetBool(PcdFspModeSelection) == 1
  if (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdDisable == 1) {
#else
  if (Vtd->VtdDisable == 1) {
#endif
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdBaseAddress[0], Vtd->BaseAddress[0], 0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdBaseAddress[1], Vtd->BaseAddress[1], 0);
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdBaseAddress[2], Vtd->BaseAddress[2], 0);
  } else {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdBaseAddress[0], Vtd->BaseAddress[0], NB_VTD_BASE_ADDRESS);
#if FixedPcdGetBool(PcdIpuEnable) == 1      
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdBaseAddress[1], Vtd->BaseAddress[1], (NB_VTD_BASE_ADDRESS + 0x2000));
#endif      
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.VtdBaseAddress[2], Vtd->BaseAddress[2], (NB_VTD_BASE_ADDRESS + 0x1000));
  }
}


/**
    This function performs SA PEI MEM Platform Policy initialization.

    @param SiPreMemPolicyPpiPtr - The SA Pre Mem Platform Policy PPI instance

    @retval EFI_SUCCESS

**/
EFI_STATUS
EFIAPI
AmiUpdatePeiSaPolicyPreMem (
  IN OUT  VOID          *SiPreMemPolicyPpiPtr
  )
/*++

Routine Description:

  This function performs SA PEI Platform Prememory Policy initialization.

Arguments:

  SiPreMemPolicyPpiPtr     The SA Platform Policy PPI instance

Returns:

  EFI_SUCCESS             The PPI is installed and initialized.
  EFI ERRORS              The PPI is not successfully installed.
  EFI_OUT_OF_RESOURCES    Do not have enough resources to initialize the driver

--*/
{
  EFI_STATUS                          Status;
  CONST EFI_PEI_SERVICES              **PeiServices;
  VOID                                *FspmUpd = NULL;
  SI_PREMEM_POLICY_PPI                *SiPreMemPolicyPpi;
  SA_SETUP                            SaSetup;
  CPU_SETUP                           CpuSetup;
  UINT16                              BoardId;

  DEBUG((DEBUG_INFO, "AmiUpdatePeiSaPolicyPreMem Start.\n"));
#if FixedPcdGetBool(PcdFspModeSelection) == 1
  FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
  ASSERT (FspmUpd != NULL);
#endif

  PeiServices = GetPeiServicesTablePointer ();

  Status = AmiGetBoardInfo(&BoardId);
  ASSERT_EFI_ERROR(Status);

  GetSetupData(PeiServices, &SaSetup, &CpuSetup);

  SiPreMemPolicyPpi = (SI_PREMEM_POLICY_PPI*)SiPreMemPolicyPpiPtr;

  AmiUpdatePeiSaPolicyPreMemInit(PeiServices, &SaSetup, &CpuSetup, SiPreMemPolicyPpiPtr);

  AmiOemUpdatePeiSaPolicyPreMem(PeiServices, SiPreMemPolicyPpi, FspmUpd, BoardId);

  DEBUG((DEBUG_INFO, "AmiUpdatePeiSaPolicyPreMem end.\n"));

  return EFI_SUCCESS;
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
