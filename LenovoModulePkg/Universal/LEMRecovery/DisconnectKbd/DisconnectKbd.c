//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include <AMIVfr.h>
#include <Protocol/SimpleTextIn.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Disconnect gEfiSimpleTextInProtocolGuid controller

    @param 
    
    @retval VOID
    
**/
VOID DisConnectConsoleIn()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           HandleCount = 0;
    EFI_HANDLE                      *HandleBuffer = NULL;
    UINTN                           Index = 0;
    
    
    //disconnect all SimpleTextIn controller ...
    Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiSimpleTextInProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LocateHandleBuffer %r HandleCount %x \n" ,Status ,HandleCount )) ;
    if (!EFI_ERROR (Status)) {
        for (Index = 0; Index < HandleCount; Index++) {
            Status = pBS->DisconnectController (HandleBuffer[Index], NULL, NULL);
        }
        
        if(HandleBuffer) pBS->FreePool (HandleBuffer);
    }
    
    return;
}

/**
    Disconnect Kbd main

    @param EFI_EVENT        Event
    @param VOID             *Context
    
    @retval VOID
    
**/
VOID
DisconnectKbd(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_BOOT_MODE                   EfiBootMode = GetBootMode();
    
    
    if(Event) pBS->CloseEvent(Event);
    
    if(EfiBootMode != BOOT_ON_FLASH_UPDATE && EfiBootMode != BOOT_IN_RECOVERY_MODE) return;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] DisConnectConsoleIn start \n" )) ;
    DisConnectConsoleIn();
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] DisConnectConsoleIn end \n" )) ;
    
    return;
}

/**
    Disconnect Kbd Entry Point

    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
DisconnectKbdEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_EVENT                       gEvent = NULL;
    VOID                            *gRegistration = NULL;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = RegisterProtocolCallback(
            &gAmiTseSetupEnterGuid,
            DisconnectKbd,
            NULL,
            &gEvent,
            &gRegistration
         );
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
