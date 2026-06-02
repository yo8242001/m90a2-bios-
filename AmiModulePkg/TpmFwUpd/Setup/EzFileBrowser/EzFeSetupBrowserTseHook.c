//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************l

#include <AmiDxeLib.h>
#include <Token.h>
#include <Setup.h>
#include <AMITSEOem.h>
#include "AmiTsePkg/Core/em/AMITSE/Inc/HiiLib.h"


VOID EzFileBrowserDecideEnterSetup(VOID)
{
    EFI_STATUS                          Status;
    EFI_GUID                            SetupDataSyncGuid = EZ_FILE_BROWSER_SETUP_PROTOCOL_GUID;
    EZ_FILE_BROWSER_SETUP_PROTOCOL      *EzFileBrowserSetupProtocol;
    UINTN                               Idx;

    DEBUG(( DEBUG_INFO, "Enter EzFileBrowserDecideEnterSetup(...)\n"));

    Status = pBS->LocateProtocol (&SetupDataSyncGuid, NULL, (VOID**)&EzFileBrowserSetupProtocol);
    DEBUG(( DEBUG_INFO, "LocateProtocol EzFileBrowserSetupProtocol:[%r]\n", Status));
    ASSERT_EFI_ERROR(Status);

    *(EzFileBrowserSetupProtocol->FeitemPrivate.gHiiHandle) = gHiiHandle;
    EzFileBrowserSetupProtocol->pTseHiiAddString = HiiAddString;

    // Initial the Default Token Table
    if( NULL != EzFileBrowserSetupProtocol->FeitemPrivate.ppStrTokTable && NULL == *(EzFileBrowserSetupProtocol->FeitemPrivate.ppStrTokTable) ){
        Status = pBS->AllocatePool(EfiBootServicesData, MAX_HII_ADDSTRTOK_COUNT*sizeof(CHAR16), (VOID**)EzFileBrowserSetupProtocol->FeitemPrivate.ppStrTokTable);
        ASSERT_EFI_ERROR(Status);
    }
    for(Idx=0; Idx<MAX_HII_ADDSTRTOK_COUNT; ++Idx){
        (*(EzFileBrowserSetupProtocol->FeitemPrivate.ppStrTokTable))[Idx] = HiiAddString(gHiiHandle, L" ");
        ASSERT( 0 != (*(EzFileBrowserSetupProtocol->FeitemPrivate.ppStrTokTable))[Idx] );
    }
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************l
