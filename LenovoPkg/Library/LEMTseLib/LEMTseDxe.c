//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file LEMTseDxe.c
    This file contains implementation of LEM Tse Library

*/

//======================================================================
// Module specific Includes
#include <Token.h>
#include <Uefi.h>
#include <AmiLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Setup.h>


/**
  Get Setup Mode Select
  It is instance used during POST phase.
  0: TSE MODE
  1: ESA MODE
  
  @return UINT8
**/
UINT8
GetSetupModeSelect (
    VOID
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    SETUP_DATA          *pSetupData = (SETUP_DATA*)NULL;
    EFI_GUID            SetupGuid = SETUP_GUID;
    UINTN               SetupDataSize = sizeof(SETUP_DATA);
    UINT8               SetupModeSelect = 0;
    
    
    LEM_DEBUG ((DEBUG_VERBOSE, "GetSetupModeSelect entry \n"));
    
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
    if(gST == NULL) return SetupModeSelect;
    
    Status = gBS->AllocatePool(EfiBootServicesData, SetupDataSize,  &pSetupData);
    if(EFI_ERROR(Status)) return SetupModeSelect;
    
    Status = gST->RuntimeServices->GetVariable( L"Setup",
                     &SetupGuid, NULL, &SetupDataSize,(VOID *)pSetupData
                     );
    if(!EFI_ERROR(Status))
    {
        SetupModeSelect = pSetupData->TseEsaSwitch;
    }
    
    if(pSetupData){
        gBS->FreePool(pSetupData);
        pSetupData = (SETUP_DATA*)NULL;
    }
#endif
    
    return SetupModeSelect;
}
