//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************


#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include <LEMHddSecurity.h>
#include <Protocol\LEMPostFlagProtocol.h>

VOID KeepTSEHiiHandle(VOID)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_GUID                gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT64                  HandleAddr = 0;   
    //UINT32                TSEHiiHandle;
    //EFI_HII_HANDLE        gHiiHandle;

    //LEM_DEBUG (( DEBUG_VERBOSE, "[0]KeepTSEHiiHandle\n");
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return ;
    
    HandleAddr = (UINT64)gHiiHandle;
        
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, TSEHiiHandle, sizeof(UINT64),&HandleAddr);
    
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
