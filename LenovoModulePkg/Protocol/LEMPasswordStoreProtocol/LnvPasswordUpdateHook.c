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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Library\OEMEMLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN IsNvramRuntime();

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
    LnvPasswordUpdateHook

    @param CHAR16 *VariableName,
    @param EFI_GUID *VendorGuid,
    @param UINT32 Attributes,
    @param UINTN DataSize,
    @param VOID *Data
    
    @retval EFI_UNSUPPORTED
    
**/
EFI_STATUS
LnvPasswordUpdateHook(
    IN CHAR16 *VariableName,
    IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes,
    IN UINTN DataSize,
    IN VOID *Data
){
    UINTN           i = 0;
    EFI_GUID        AmiTseSetupguid = AMITSESETUP_GUID;
    UINT16          ZeroPassword[SETUP_PASSWORD_LENGTH];
    AMITSESETUP     *AmiTseSetup = NULL;
    UINT8           PswUpd = 0; //not modify the default value
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LnvPasswordUpdateHook start \n"));
    
    //in Runtime && SMI
    if(IsNvramRuntime() && !pSmst)
    {
        if( (!Wcscmp(VariableName, L"AMITSESetup")) &&
            (!MemCmp(VendorGuid, &AmiTseSetupguid, sizeof(EFI_GUID))) &&
            (DataSize == sizeof(AMITSESETUP))
          )
        {
            AmiTseSetup = (AMITSESETUP *)Data;
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  is AMITSESetup \n"));
            
            if(MemCmp( (VOID*)AmiTseSetup->AdminPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
            if(MemCmp( (VOID*)AmiTseSetup->UserPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
#if LEM_SMP_SUPPORT
            if(MemCmp( (VOID*)AmiTseSetup->SystemPassword, (VOID*)ZeroPassword, sizeof(ZeroPassword) )) PswUpd = 1;
#endif
        }
    }
    
    if(PswUpd)
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  SetVariable Update Password \n"));
        LEMEfiLibNamedEventSignal(&gLenovoPasswordUpdateGuid);
    }
    
//return EFI_UNSUPPORTED, keep NVRAM module process 
    return EFI_UNSUPPORTED;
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
