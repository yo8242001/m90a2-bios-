//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesTableLib.h>
#include <Library/PcdLib.h>

// Produced Protocols

// Consumed Protocols

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)

VOID
CallSetupDriver(
    VOID
)
{
    EFI_HANDLE        FwVolHandle;
    UINT32            Size;
    CONST VOID        *FirmwareVolumeHeader;

    if (PcdGetEx8(&gCrbPkgTokenSpaceGuid, PcdFvNetworkbePublishedFlag) == 0x1) return;

    Size = FV_NETWORK_SIZE;
    FirmwareVolumeHeader = (VOID *)(UINTN)FV_NETWORK_BASE_ADDRESS;

    DEBUG((DEBUG_INFO, "CallSetupDriver START\n"));
    PcdSetEx8S(&gCrbPkgTokenSpaceGuid, PcdFvNetworkbePublishedFlag, 0x1);

    gDS->ProcessFirmwareVolume(
            FirmwareVolumeHeader,
            (UINTN)Size,
            &FwVolHandle
            );

    gDS->Dispatch();

}
