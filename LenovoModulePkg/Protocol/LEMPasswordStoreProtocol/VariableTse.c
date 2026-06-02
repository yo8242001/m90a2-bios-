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
#include <Protocol\LEMPasswordStoreProtocol.h>
#include "LEMPasswordStoreLcl.h"


#ifdef TSE_FOR_APTIO_4_50
extern BOOLEAN gBrowserCallbackEnabled;
#else
BOOLEAN gBrowserCallbackEnabled = FALSE;
#endif //#ifndef TSE_FOR_APTIO_4_50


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
    BOOLEAN             tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;    //backup
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LenovoPasswordStoreGetVariable Tse start \n" )) ;
    
    gBrowserCallbackEnabled = TRUE;
    Status = HiiLibGetBrowserData (DataSize, Data, VendorGuid, VariableName);
    LEM_DEBUG (( DEBUG_VERBOSE , "  HiiLibSetBrowserData %r \n",Status )) ;
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;    //restore
    if(!EFI_ERROR(Status))
    {
        return Status;
    }
    
    //error
    LEM_DEBUG (( DEBUG_VERBOSE , "  Error!!! LenovoPasswordStoreGetVariable Tse function fail \n" )) ;
    return EFI_UNSUPPORTED;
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
    BOOLEAN             tmpBrowserCallbackEnabled = gBrowserCallbackEnabled;    //backup
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LenovoPasswordStoreSetVariable Tse start \n" )) ;
    
    gBrowserCallbackEnabled = TRUE;
    Status = HiiLibSetBrowserData (DataSize, Data, VendorGuid, VariableName);
    LEM_DEBUG (( DEBUG_VERBOSE , "  HiiLibSetBrowserData %r \n",Status )) ;
    gBrowserCallbackEnabled = tmpBrowserCallbackEnabled;    //restore
    if(!EFI_ERROR(Status))
    {
        return Status;
    }
    
    //error
    LEM_DEBUG (( DEBUG_VERBOSE , "  Error!!! LenovoPasswordStoreSetVariable Tse function fail \n" )) ;
    return EFI_UNSUPPORTED;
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
