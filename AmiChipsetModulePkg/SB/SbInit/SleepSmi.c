//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SleepSmi.c
    Provide functions to register and handle Sleep SMI
    functionality.

**/

#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <Protocol/SmmBase2.h>
#include <Protocol/SmmSxDispatch2.h>
#include <Library/PchInfoLib.h>
#include <Library/AmiSbMiscLib.h>
#include <Library/ReportStatusCodeLib.h>
#include <SbCspLib.h>
#include <Sb.h>

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)
#define PROGRESS_CODE_S3_SUSPEND_START  PcdGet32 (PcdProgressCodeS3SuspendStart)

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)


// Function declarations

#if defined(USB_S5_WAKEUP_SUPPORT) && (USB_S5_WAKEUP_SUPPORT == 1)
/**
    The function enables usb PME.

    @param VOID

    @retval VOID

**/

VOID
UsbSbEnablePme(
    VOID
)
{
    // Clear PME_B0_STS and PME_STS, then Set PME_B0_EN and PME_EN
    WRITE_IO16_PM(R_ACPI_IO_GPE0_STS_127_96, 0xffff);       // 0x6C
    SET_IO16_PM(R_ACPI_IO_GPE0_EN_127_96, BIT13 + BIT11);   // 0x7C
}
#endif

VOID ChipsetSleepWorkaround(
    VOID
);

/**
    This function will be called by EfiSmmSxDispatch when a Sleep
    SMI occurs and the sleep state is S3.

    PI 0.91, 1.0
    @param DispatchHandle   - SMI dispatcher handle
    @param *DispatchContext - Pointer to the dispatch context
        PI 1.1, 1.2
    @param DispatchHandle  - SMI dispatcher handle
    @param *DispatchContext- Points to an optional Sx SMI context
    @param CommBuffer      - Points to the optional communication
        buffer
    @param CommBufferSize  - Points to the size of the optional

    @retval EFI_STATUS if the new SMM PI is applied.

    @note  This function does not need to put the system to sleep.  This is
              handled by PutToSleep.

**/

EFI_STATUS
EFIAPI
S3SleepSmiOccurred(
	IN EFI_HANDLE       DispatchHandle,
	IN CONST VOID       *DispatchContext OPTIONAL,
	IN OUT VOID         *CommBuffer OPTIONAL,
	IN OUT UINTN        *CommBufferSize OPTIONAL
)
{
    DEBUG ((EFI_D_ERROR, "S3SleepSmiOccurred in SleepSmi\n"));
    REPORT_STATUS_CODE (EFI_PROGRESS_CODE, PROGRESS_CODE_S3_SUSPEND_START);
    return EFI_SUCCESS;
}


/**
    This function will be called by EfiSmmSxDispatch when a Sleep
    SMI occurs and the sleep state is S4.

    PI 0.91, 1.0
    @param DispatchHandle   - SMI dispatcher handle
    @param *DispatchContext - Pointer to the dispatch context
        PI 1.1, 1.2
    @param DispatchHandle  - SMI dispatcher handle
    @param *DispatchContext- Points to an optional Sx SMI context
    @param CommBuffer      - Points to the optional communication
        buffer
    @param CommBufferSize  - Points to the size of the optional
        communication buffer

    @retval EFI_STATUS if the new SMM PI is applied.

    @note  This function does not need to put the system to sleep.  This is
              handled by PutToSleep.

**/

EFI_STATUS
EFIAPI
S4SleepSmiOccurred(
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL
)
{
    return EFI_SUCCESS;
}

/**
    This function will be called by EfiSmmSxDispatch when a Sleep
    SMI occurs and the sleep state is S1.

    PI 0.91, 1.0
    @param DispatchHandle   - SMI dispatcher handle
    @param *DispatchContext - Pointer to the dispatch context
        PI 1.1, 1.2
    @param DispatchHandle  - SMI dispatcher handle
    @param *DispatchContext- Points to an optional Sx SMI context
    @param CommBuffer      - Points to the optional communication
        buffer
    @param CommBufferSize  - Points to the size of the optional
        communication buffer

    @retval EFI_STATUS if the new SMM PI is applied.

    @note  This function does not need to put the system to sleep.  This is
              handled by PutToSleep.

**/

EFI_STATUS
EFIAPI
S5SleepSmiOccurred(
    IN EFI_HANDLE       DispatchHandle,
    IN CONST VOID       *DispatchContext OPTIONAL,
    IN OUT VOID         *CommBuffer OPTIONAL,
    IN OUT UINTN        *CommBufferSize OPTIONAL
)
{
#if defined(USB_S5_WAKEUP_SUPPORT) && (USB_S5_WAKEUP_SUPPORT == 1)
    UsbSbEnablePme();
#endif

#if defined (SB_S5_CLEAR_PME_B0_STS_SUPPORT) && (SB_S5_CLEAR_PME_B0_STS_SUPPORT == 1)
    // Clear PME_B0_STS bit for xHCI controller enter D3 in OS
    // OS/driver enable the PME_B0 bit when xHCI controller enter D3
    // But after xHCI controller return to D0, PME_B0_STS bit does not be cleared.
    WRITE_IO16_PM(R_ACPI_IO_GPE0_STS_127_96, B_ACPI_IO_GPE0_STS_127_96_PME_B0);
#endif

    return EFI_SUCCESS;
}


/**
    This function executes chipset workaround that is needed.  It is
    necessary for the system to go to S3 - S5.

    @param VOID

    @retval VOID
**/
VOID ChipsetSleepWorkaround(
    VOID
)
{
    ClearMeWakeSts();
}

/** @file
    Install Sleep SMI Handlers for south bridge.

    @param ImageHandle  - Image handle
    @param *SystemTable - Pointer to the system table

    @retval EFI_STATUS
**/

EFI_STATUS InSmmFunction (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      hS3Smi;
    EFI_HANDLE                      hS4Smi;
    EFI_HANDLE                      hS5Smi;
    EFI_SMM_SX_DISPATCH2_PROTOCOL   *SxDispatch;
    EFI_SMM_SX_REGISTER_CONTEXT     S3DispatchContext = {SxS3, SxEntry};
    EFI_SMM_SX_REGISTER_CONTEXT     S4DispatchContext = {SxS4, SxEntry};
    EFI_SMM_SX_REGISTER_CONTEXT     S5DispatchContext = {SxS5, SxEntry};

    Status = InitAmiSmmLib( ImageHandle, SystemTable );
    if (EFI_ERROR(Status)) return Status;
    Status = pSmst->SmmLocateProtocol( &gEfiSmmSxDispatch2ProtocolGuid , \
                                       NULL, \
                                       (VOID **)&SxDispatch );

    if (EFI_ERROR(Status)) return Status;

    // Register Sleep SMI Handlers
    Status = SxDispatch->Register( SxDispatch, \
                                   S3SleepSmiOccurred, \
                                   &S3DispatchContext, \
                                   &hS3Smi );
    if (EFI_ERROR(Status)) return Status;

    Status = SxDispatch->Register( SxDispatch, \
                                   S4SleepSmiOccurred, \
                                   &S4DispatchContext, \
                                   &hS4Smi );
    if (EFI_ERROR(Status)) return Status;

    Status = SxDispatch->Register( SxDispatch, \
                                   S5SleepSmiOccurred, \
                                   &S5DispatchContext, \
                                   &hS5Smi );
    return Status;
}
/**
    This function Registers Sleep SMI functionality.

    @param ImageHandle Handle for this FFS image
    @param SystemTable Pointer to the system table

    @retval EFI_STATUS
**/
EFI_STATUS EFIAPI InitSleepSmi(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    return InitSmmHandler( ImageHandle, SystemTable, InSmmFunction, NULL );
}

