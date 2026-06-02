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
#include <Protocol\PasswordEncodeProtocol.h>


EFI_STATUS
LenovoPasswordGetVariable(
    IN     CHAR16                      *VariableName,
    IN     EFI_GUID                    *VendorGuid,
    OUT    UINT32                      *Attributes,    OPTIONAL
    IN OUT UINTN                       *DataSize,
    OUT    VOID                        *Data           OPTIONAL
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *LnvPasswordEncode = NULL;
    AMI_POST_MANAGER_PROTOCOL   *gPostManagerProtocol = NULL;
    TSE_POST_STATUS     PostStatus = TSE_POST_STATUS_BEFORE_POST_SCREEN;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LenovoPasswordGetVariable Dxe start \n" )) ;
    
    Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, (VOID**)&gPostManagerProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gAmiPostManagerProtocolGuid %r \n",Status )) ;
    if(!EFI_ERROR(Status))
    {
        PostStatus = gPostManagerProtocol->GetPostStatus();
        LEM_DEBUG (( DEBUG_VERBOSE , "  PostStatus %x \n",PostStatus )) ;
        if(PostStatus == TSE_POST_STATUS_IN_TSE)
        {
            Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeTseProtocolGuid, NULL, (VOID**)&LnvPasswordEncode);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Locate gEfiLenovoPasswordEncodeTseProtocolGuid %r \n",Status )) ;
            if(!EFI_ERROR(Status))
            {
                Status = LnvPasswordEncode->GetVariable(VariableName, VendorGuid, Attributes, DataSize, Data);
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
