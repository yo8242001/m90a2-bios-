//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2021, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbRunSmm.c
    This file contains code for SouthBridge runtime SMM
    protocol

**/

// Module specific Includes
#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <SbCspLib.h>
#include <Sb.h>
#include <Library/AmiChipsetRuntimeServiceLib.h>
#include <Library/AmiSbMiscLib.h>
#include <Protocol/Reset.h>
#include <Protocol/SmmSwDispatch2.h>
#include <Library/S3BootScriptLib.h>
#include <Library/TopSwapLib.h>
#include <SetupVariable.h>
#include <Library/PchInfoLib.h>
#include <Library/CpuPlatformLib.h>
#if defined (PCH_AN_ODD_DETECT_SUPPORT) && PCH_AN_ODD_DETECT_SUPPORT == 1
#include <AmiPchRegsSata.h>
#endif

BOOT_SCRIPT_SB_PCI_REG_SAVE gSataRegistersSave[] = {
  R_SB_SATA_PI             , EfiBootScriptWidthUint8,  0xffffffff, // 0x09
  R_SB_SATA_INTR_LN        , EfiBootScriptWidthUint8,  0xffffffff, // 0x3c
  R_SB_SATA_PMCS           , EfiBootScriptWidthUint16, 0xffffffff, // 0x74
  R_SB_SATA_PCS            , EfiBootScriptWidthUint16, 0xffffffff, 
  R_SB_SATA_PCMD_BAR       , EfiBootScriptWidthUint32, 0xffffffff, // 0x10
  R_SB_SATA_PCNL_BAR       , EfiBootScriptWidthUint32, 0xffffffff, // 0x14
  R_SB_SATA_SCMD_BAR       , EfiBootScriptWidthUint32, 0xffffffff, // 0x18
  R_SB_SATA_SCNL_BAR       , EfiBootScriptWidthUint32, 0xffffffff, // 0x1c
  R_SB_SATA_BM_BASE        , EfiBootScriptWidthUint32, 0xffffffff, // 0x20
  R_SB_SATA_ABAR           , EfiBootScriptWidthUint32, 0xffffffff, // 0x24
  R_SB_SATA_PCICMD         , EfiBootScriptWidthUint8,  0xffffffff, // 0x04
#ifdef FSP_WRAPPER_FLAG
  R_SB_SATA_MAP            , EfiBootScriptWidthUint32,  0xffffffff, // 0x90
  R_SATA_CFG_PCS           , EfiBootScriptWidthUint16,  0xffffffff, // 0x94
  R_SATA_CFG_SATAGC        , EfiBootScriptWidthUint32,  0xffffffff, // 0x9C
#endif
};

EFI_STATUS SaveSbSataScriptTable(VOID)
{
    UINT32                          Data32;
    UINT16                          Data16;
    UINT8                           Data8;
    UINT8                           i;
    UINT64                          Address;

        for (i = 0; i < sizeof(gSataRegistersSave)/ sizeof(BOOT_SCRIPT_SB_PCI_REG_SAVE); i++) {

            Address = SB_SATA_MMIO_REG(gSataRegistersSave[i].Address);

            if (gSataRegistersSave[i].Width == EfiBootScriptWidthUint8) {
                Data8 = MmioRead8(Address);
                S3BootScriptSaveMemWrite(
                        gSataRegistersSave[i].Width,
                        Address,
                        1,
                        &Data8);
            } else if(gSataRegistersSave[i].Width == EfiBootScriptWidthUint16) {
                Data16 = MmioRead16(Address);
                S3BootScriptSaveMemWrite(
                        gSataRegistersSave[i].Width,
                        Address,
                        1,
                        &Data16);
            } else {
                Data32 = MmioRead32(Address);
                S3BootScriptSaveMemWrite(
                        gSataRegistersSave[i].Width,
                        Address,
                        1,
                        &Data32);
            }
        } // end for loop

    return EFI_SUCCESS;
}

#if defined (PCH_AN_ODD_DETECT_SUPPORT) && PCH_AN_ODD_DETECT_SUPPORT == 1
VOID
SaveSbAnOddScriptTable(
    VOID
  )
{
    UINT8                           SaveIndex8;
    UINT32                          SaveData32;
    
    MmioWrite8 (SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A0), R_SATA_CFG_SIR_90);
    SaveData32 = MmioRead32(SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A4));
    SaveIndex8 = R_SATA_CFG_SIR_90;
    S3BootScriptSaveMemWrite(
                      EfiBootScriptWidthUint32,
                      SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A0),
                      1,
                      &SaveIndex8); 
    S3BootScriptSaveMemWrite(
                      EfiBootScriptWidthUint32,
                      SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A4),
                      1,
                      &SaveData32);

    MmioWrite8 (SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A0), R_SATA_CFG_SIR_80);
    SaveData32 = MmioRead32(SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A4));
    SaveIndex8 = R_SATA_CFG_SIR_80;
    S3BootScriptSaveMemWrite(
                      EfiBootScriptWidthUint32,
                      SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A0),
                      1,
                      &SaveIndex8); 
    S3BootScriptSaveMemWrite(
                      EfiBootScriptWidthUint32,
                      SB_SATA_MMIO_REG(R_SATA_CFG_SIR_A4),
                      1,
                      &SaveData32);
      
}
#endif

/**
  This function save Sb script table in ReadToBoot event

  @param DispatchHandle  - SMI dispatcher handle
  @param *DispatchContext- Points to an optional S/W SMI context
  @param CommBuffer      - Points to the optional communication
      buffer
  @param CommBufferSize  - Points to the size of the optional
      communication buffer

  @retval EFI_STATUS if the new SMM PI is applied.

**/

EFI_STATUS 
EFIAPI
SaveSbScriptTable (
  IN EFI_HANDLE       DispatchHandle,
  IN CONST VOID       *DispatchContext OPTIONAL,
  IN OUT VOID         *CommBuffer OPTIONAL,
  IN OUT UINTN        *CommBufferSize OPTIONAL
  )
{
  UINT8       Data8;
  UINT32      index;
  UINT32      Data32;
  UINT32      SpiRegister[] = { R_SPI_MEM_SFDP0_VSCC0,
                                R_SPI_MEM_SFDP1_VSCC1
                              };
  UINT32      SmiEn;
  UINT16      Pm1Sts;
  UINTN       SpiBar0;
  UINT16      DevPsfBase;
  EFI_STATUS  Status;
  ME_SETUP    MeSetup;
  UINTN       Size;

  DevPsfBase = 0;

  // Most of SATA registers are initialized in PchSata.c and write bootscript in ConfigurePchSataOnEndOfDxe().
  // So skip saving Sata and ABAR S3 reg.
  SaveSbSataScriptTable();

#if defined (PCH_AN_ODD_DETECT_SUPPORT) && PCH_AN_ODD_DETECT_SUPPORT == 1
  SaveSbAnOddScriptTable();
#endif

  //
  // Save SPI Registers for S3 resume usage
  //
  SpiBar0 = MMIO_READ32(SB_SPI_MMIO_REG(R_SPI_CFG_BAR0)) & (~B_SPI_CFG_BAR0_MASK);
  DEBUG ((DEBUG_INFO, "Prepare save SPI register for S3 resume usage... SPIBar:%x\n", SpiBar0));  

  for (index = 0; index < (sizeof (SpiRegister)/sizeof (UINT32)); index++) {
    Data32 = MMIO_READ32(SpiBar0 + SpiRegister[index]);
    S3BootScriptSaveMemWrite (
      S3BootScriptWidthUint32,
      (UINTN) (SpiBar0 + SpiRegister[index]),
      1,
      &Data32
      );
  }

  DEBUG ((DEBUG_INFO, "Prepare save ACPI IO base register for S3 resume usage...\n"));
  // [EIP120623]>
  Data8 = IoRead8 (ACPI_BASE_ADDRESS + R_ACPI_IO_PM1_CNT);   //0x04
  Data8 |= B_ACPI_IO_PM1_CNT_SCI_EN;
  S3BootScriptSaveIoWrite (
    S3BootScriptWidthUint8,
    (UINTN) (ACPI_BASE_ADDRESS + R_ACPI_IO_PM1_CNT),
    1,
    &Data8
    );
  // <[EIP120623]

  SmiEn = IoRead32 (ACPI_BASE_ADDRESS + R_ACPI_IO_SMI_EN);   //0x30
#if DIS_SW_SMI_TIMER_BEFORE_OS
  SmiEn &= ~B_ACPI_IO_SMI_EN_SWSMI_TMR;
#endif
#if defined EMUL6064_SUPPORT && EMUL6064_SUPPORT == 1
  SmiEn &= ~B_ACPI_IO_SMI_EN_LEGACY_USB;
#endif
  S3BootScriptSaveIoWrite (
    S3BootScriptWidthUint32,
    (UINTN) (ACPI_BASE_ADDRESS + R_ACPI_IO_SMI_EN),
    1,
    &SmiEn
    );

  // Clear bus master status bit on S3 resume
  Pm1Sts = B_ACPI_IO_PM1_STS_BM;
  S3BootScriptSaveIoWrite (
    S3BootScriptWidthUint16,
    (UINTN) (ACPI_BASE_ADDRESS + R_ACPI_IO_PM1_STS),
    1,
    &Pm1Sts
    );

  Size = sizeof (ME_SETUP);
  Status = pRS->GetVariable(L"MeSetup", &gMeSetupVariableGuid, NULL, &Size, &MeSetup);
  DEBUG ((DEBUG_INFO, "Get MeSetup Status : %r\n", Status));

  if ((MeSetup.Amt == 0) && (!EFI_ERROR (Status))) {  
    if (IsPchLp ()) {
      DevPsfBase = R_VER2_PCH_LP_PSF1_PCR_T0_SHDW_KT_REG_BASE;
    }

    if (DevPsfBase != 0) {
      Data32 = MmioRead32 (PCH_PCR_ADDRESS(PID_PSF1, DevPsfBase + R_PCH_PSFX_PCR_T0_SHDW_PCIEN));
      S3BootScriptSaveMemWrite(
        EfiBootScriptWidthUint32,
        PCH_PCR_ADDRESS(PID_PSF1, DevPsfBase + R_PCH_PSFX_PCR_T0_SHDW_PCIEN),
        1,
        &Data32
        );
    }
  }

#if SB_SWSMI_WRITE_TO_BOOTSCRIPT
  // Generate an ACPI Enable SMI when S3 resuming.
  Data8 = SW_SMI_ACPI_ENABLE;

  S3BootScriptSaveIoWrite (
    S3BootScriptWidthUint8,
    (UINTN) SW_SMI_IO_ADDRESS,
    1,
    &Data8
    );
#endif

  return EFI_SUCCESS;
}

/**
  This function is for set TopSwap bit
  
  @param DispatchHandle  - SMI dispatcher handle
  @param *DispatchContext- Points to an optional S/W SMI context
  @param CommBuffer      - Points to the optional communication
      buffer
  @param CommBufferSize  - Points to the size of the optional
      communication buffer
  
  @retval     EFI_SUCCESS       TopSwap set successfully
  @retval     EFI_DEVICE_ERROR  SBI command error

**/
EFI_STATUS 
EFIAPI
SbSetTopSwap (
  IN EFI_HANDLE       DispatchHandle,
  IN CONST VOID       *DispatchContext OPTIONAL,
  IN OUT VOID         *CommBuffer OPTIONAL,
  IN OUT UINTN        *CommBufferSize OPTIONAL 
  )
{
    return TopSwapSet(TRUE);
}

/**
  This function is for clear TopSwap bit
  
  @param DispatchHandle  - SMI dispatcher handle
  @param *DispatchContext- Points to an optional S/W SMI context
  @param CommBuffer      - Points to the optional communication
      buffer
  @param CommBufferSize  - Points to the size of the optional
      communication buffer
  
  @retval     EFI_SUCCESS       TopSwap set successfully
  @retval     EFI_DEVICE_ERROR  SBI command error

**/
EFI_STATUS 
EFIAPI
SbClearTopSwap (
  IN EFI_HANDLE       DispatchHandle,
  IN CONST VOID       *DispatchContext OPTIONAL,
  IN OUT VOID         *CommBuffer OPTIONAL,
  IN OUT UINTN        *CommBufferSize OPTIONAL 
  )
{
    DEBUG((DEBUG_INFO, "SbClearTopSwap\n"));
    return TopSwapSet(FALSE);
}

/**
  Submit runtime services both SMM and runtime.

  @param ImageHandle Image handle
  @param SystemTable Pointer to the system table

  @retval Return Status based on errors that occurred while waiting for
      time to expire.

**/
EFI_STATUS
SbRuntimeServiceInit(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_SMM_SW_DISPATCH2_PROTOCOL   *SwDispatch = NULL;
    EFI_HANDLE                      Handle = NULL;
    EFI_HANDLE                      Handle1;
    EFI_HANDLE                      Handle2;
    EFI_SMM_SW_REGISTER_CONTEXT     SwContext = {SW_SMI_SCRIPT_TABLE_SAVE};
    EFI_SMM_SW_REGISTER_CONTEXT     SwContext1;
    EFI_SMM_SW_REGISTER_CONTEXT     SwContext2;

    DEBUG((DEBUG_INFO, "SbRunSmm - SbRuntimeServiceInit\n"));
    pRS->ResetSystem    = (EFI_RESET_SYSTEM)AmiChipsetResetSystem;
    pRS->GetTime        = AmiChipsetGetTime;
    pRS->SetTime        = AmiChipsetSetTime;
    pRS->GetWakeupTime  = AmiChipsetGetWakeupTime;
    pRS->SetWakeupTime  = AmiChipsetSetWakeupTime;

    Status = pSmst->SmmLocateProtocol (&gEfiSmmSwDispatch2ProtocolGuid, NULL, (VOID **)&SwDispatch);
    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR (Status);
        return Status;
    }

    Status = SwDispatch->Register (SwDispatch, SaveSbScriptTable, &SwContext, &Handle);
    ASSERT_EFI_ERROR (Status);

    if (IsBiosGuardEnabled() == FALSE) {
        Handle1 = NULL;
        Handle2 = NULL;

        SwContext1.SwSmiInputValue = SW_SMI_SET_TOP_SWAP;
        SwContext2.SwSmiInputValue = SW_SMI_CLEAR_TOP_SWAP;

        Status = SwDispatch->Register (SwDispatch, SbSetTopSwap, &SwContext1, &Handle1);
        ASSERT_EFI_ERROR (Status);

        Status = SwDispatch->Register (SwDispatch, SbClearTopSwap, &SwContext2, &Handle2);
        ASSERT_EFI_ERROR (Status);
    }

    return EFI_SUCCESS;
}

/**
  This function is the entry point for this SMM. This function
  installs the runtime services related to SB in SMM.

  @param ImageHandle Image handle
  @param SystemTable Pointer to the system table

  @retval Return Status based on errors that occurred while waiting for
      time to expire.

**/
EFI_STATUS
EFIAPI
SbRuntimeSmmInitEntryPoint (
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
  )
{
  InitAmiLib(ImageHandle, SystemTable);

  return InitSmmHandler(ImageHandle, SystemTable, SbRuntimeServiceInit, NULL);
}
