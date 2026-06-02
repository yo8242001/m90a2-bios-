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

#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol\AMIPostMgr.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include "LEMPasswordStoreLcl.h"


EFI_STATUS
LenovoPasswordStoreGetVariable(
    IN     CHAR16                      *VariableName,
    IN     EFI_GUID                    *VendorGuid,
    OUT    UINT32                      *Attributes,    OPTIONAL
    IN OUT UINTN                       *DataSize,
    OUT    VOID                        *Data           OPTIONAL
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    LEM_PASSWORD_STORE_PROTOCOL *LnvPasswordStore = NULL;
    AMI_POST_MANAGER_PROTOCOL   *gPostManagerProtocol = NULL;
    TSE_POST_STATUS     PostStatus = TSE_POST_STATUS_BEFORE_POST_SCREEN;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LenovoPasswordStoreGetVariable Dxe start \n" )) ;
    
    Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, (VOID**)&gPostManagerProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gAmiPostManagerProtocolGuid %r \n",Status )) ;
    if(!EFI_ERROR(Status))
    {
        PostStatus = gPostManagerProtocol->GetPostStatus();
        LEM_DEBUG (( DEBUG_VERBOSE , "  PostStatus %x \n",PostStatus )) ;
        if(PostStatus == TSE_POST_STATUS_IN_TSE)
        {
            Status = pBS->LocateProtocol(&gLemPasswordTseStoreProtocolGuid, NULL, (VOID**)&LnvPasswordStore);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gLemPasswordTseStoreProtocolGuid %r \n",Status )) ;
            if(!EFI_ERROR(Status))
            {
                Status = LnvPasswordStore->GetVariable(VariableName, VendorGuid, Attributes, DataSize, Data);
                LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable TSE %r \n",Status )) ;
//                if(!EFI_ERROR(Status))
//                {
                    return Status;
//                }
            }
        }
    }
    
    Status = pRS->GetVariable( VariableName,
                      VendorGuid,
                      Attributes,
                      DataSize,
                      Data );
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable DXE %r \n",Status )) ;
    
    return Status;
}

EFI_STATUS
LenovoPasswordStoreSetVariable(
    IN     CHAR16                      *VariableName,
    IN     EFI_GUID                    *VendorGuid,
    OUT    UINT32                      Attributes,    OPTIONAL
    IN OUT UINTN                       DataSize,
    OUT    VOID                        *Data           OPTIONAL
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    LEM_PASSWORD_STORE_PROTOCOL *LnvPasswordStore = NULL;
    AMI_POST_MANAGER_PROTOCOL   *gPostManagerProtocol = NULL;
    TSE_POST_STATUS     PostStatus = TSE_POST_STATUS_BEFORE_POST_SCREEN;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LenovoPasswordStoreSetVariable Dxe start \n" )) ;
    
    Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, (VOID**)&gPostManagerProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gAmiPostManagerProtocolGuid %r \n",Status )) ;
    if(!EFI_ERROR(Status))
    {
        PostStatus = gPostManagerProtocol->GetPostStatus();
        LEM_DEBUG (( DEBUG_VERBOSE , "  PostStatus %x \n",PostStatus )) ;
        if(PostStatus == TSE_POST_STATUS_IN_TSE)
        {
            Status = pBS->LocateProtocol(&gLemPasswordTseStoreProtocolGuid, NULL, (VOID**)&LnvPasswordStore);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gLemPasswordTseStoreProtocolGuid %r \n",Status )) ;
            if(!EFI_ERROR(Status))
            {
                Status = LnvPasswordStore->SetVariable(VariableName, VendorGuid, Attributes, DataSize, Data);
                LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable TSE %r \n",Status )) ;
//                if(!EFI_ERROR(Status))
//                {
                    return Status;
//                }
            }
        }
    }
    
    Status = pRS->SetVariable( VariableName,
                      VendorGuid,
                      Attributes,
                      DataSize,
                      Data );
    LEM_DEBUG (( DEBUG_VERBOSE , "  SetVariable DXE %r \n",Status )) ;
    
    return Status;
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
