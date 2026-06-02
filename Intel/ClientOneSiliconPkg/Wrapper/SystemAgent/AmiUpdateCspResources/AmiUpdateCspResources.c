//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**             5555 Oakbrook Pkwy, Norcross, GA 30093               **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

#include <AmiDxeLib.h>
#include <Library/AmiSdlLib.h>

#include <Token.h>
#include <Library/UefiBootServicesTableLib.h>

extern EFI_GUID gAmiCspFwtsRunTimeSvcProtocolGuid;

EFI_STATUS
EFIAPI
AmiUpdateCspResourcesEntryPoint (
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
  )
{
    EFI_STATUS              Status = EFI_UNSUPPORTED;
    EFI_HANDLE              Handle;

    // Init AmiLib
    InitAmiLib(ImageHandle, SystemTable);

    //Reserve CSP MMIO and IO reported in AMI_SDL_PCI_DATA.CspResCount trough GCD services.
    //If we here gSdlPciData must be initialized get
    DEBUG((DEBUG_INFO," HB: Reserve CSP Resources( ImageHandle=0x%X)\n", ImageHandle));
    DEBUG((DEBUG_INFO,"---------------------------------------------------------------------\n"));

    //Init Lib globals...
    Status = AmiSdlInitBoardInfo();
    DEBUG((DEBUG_INFO," AmiSdlInitBoardInfo() = %r\n", Status));
    ASSERT_EFI_ERROR (Status);

    Status = AmiSdlReserveCspResources(ImageHandle);

    DEBUG((DEBUG_INFO,"---------------------------------------------------------------------\n"));
    DEBUG((DEBUG_INFO," HB: Reserve CSP Resources Status=%r\n",Status));
    ASSERT_EFI_ERROR (Status);

    // This protocol is for notify protocol use.
    Handle = NULL;
    Status = gBS->InstallMultipleProtocolInterfaces (
                    &Handle, \
                    &gAmiCspFwtsRunTimeSvcProtocolGuid, \
                    NULL, \
                    NULL
                    );

    return Status;
}


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**             5555 Oakbrook Pkwy, Norcross, GA 30093               **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
