//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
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
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMHddSecurity.h>
#include <Protocol\LEMPostFlagProtocol.h>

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
    StoreSetupHiiHandle
        This function will store SetupHiiHandle for future usage.
        
    @param EFI_HII_HANDLE HiiHandle
    @param UINT16 Class
    
    @retval VOID
    
**/
VOID StoreSetupHiiHandle(EFI_HII_HANDLE HiiHandle, UINT16 Class)
{    
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT64  HandleAddr =0;   
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] StoreSetupHiiHandle \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] StoreSetupHiiHandle = %x\n", (UINTN)HiiHandle));
    
    HandleAddr = (UINT64)HiiHandle;
    
//    POST_FLAG_WRITE_MARCO(PostFlagProtocol, SetupHiiHandle, sizeof(EFI_HII_HANDLE),&HiiHandle);
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, SetupHiiHandle, sizeof(UINT64),&HandleAddr);
    
    return;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
