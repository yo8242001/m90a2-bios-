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
#include "NVRAMWrapperElink.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN IsNvramRuntime();

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
typedef struct {
    CHAR16 *Name;
    EFI_GUID Guid;
}LEM_VARIABLE_RUNTIME_READ_ONLY_LIST_STRUCT;

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

LEM_VARIABLE_RUNTIME_READ_ONLY_LIST_STRUCT gLemVariableRuntimeReadOnlyList[] = {
    LEM_VARIABLE_RUNTIME_READ_ONLY_LIST
    {L"RtcWakeData",          {0xEC87D643, 0xEBA4, 0x4BB5, 0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9 } },
    {L"NetworkStackVar",      {0xD1405D16, 0x7AFC, 0x4695, { 0xBB, 0x12, 0x41, 0x45, 0x9D, 0x36, 0x95, 0xA2} } },
    {L"UsbSupport",           {0xEC87D643, 0xEBA4, 0x4BB5, 0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9 } },
    {L"SecureBootSetup",      {0x7B59104A, 0xC00D, 0x4158, 0x87, 0xFF, 0xF0, 0x4D, 0x63, 0x96, 0xA9, 0x15 } },
    {NULL,                    {0,0,0,0,0,0,0,0,0,0,0}}
};

/**
    VariableRuntimeReadOnly

    @param CHAR16 *VariableName,
    @param EFI_GUID *VendorGuid,
    @param UINT32 Attributes,
    @param UINTN DataSize,
    @param VOID *Data
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
VariableRuntimeReadOnly(
    IN CHAR16 *VariableName,
    IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes,
    IN UINTN DataSize,
    IN VOID *Data
){
    LEM_VARIABLE_RUNTIME_READ_ONLY_LIST_STRUCT *LemVariableRuntimeReadOnlyItem;
    UINTN                       i = 0;
    
    
    //LEM_DEBUG (( DEBUG_VERBOSE , "  IsNvramRuntime = %x; NotInSmm = %x \n", IsNvramRuntime(),!pSmst));
    if(!(IsNvramRuntime() && !pSmst)) goto Exit;
    
    i = 0;
    while(1){
        LemVariableRuntimeReadOnlyItem = &gLemVariableRuntimeReadOnlyList[i];
        if(LemVariableRuntimeReadOnlyItem->Name == NULL) break;
        
        //LEM_DEBUG (( DEBUG_VERBOSE , "  Name = %S;Guid = %g \n", LemVariableRuntimeReadOnlyItem->Name,LemVariableRuntimeReadOnlyItem->Guid));
        
        if( (!Wcscmp(LemVariableRuntimeReadOnlyItem->Name, VariableName)) &&
            (!MemCmp(VendorGuid, &LemVariableRuntimeReadOnlyItem->Guid, sizeof(EFI_GUID))) )
            return EFI_WRITE_PROTECTED;
        
        i = i + 1;
    }
    
Exit:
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
