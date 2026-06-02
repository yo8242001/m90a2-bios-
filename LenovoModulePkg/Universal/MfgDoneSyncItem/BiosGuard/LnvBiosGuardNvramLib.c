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
#include <Setup.h>
#include <OA2RomHoleData.h>


#ifndef RomHoleReplaceOA2VarName
#define RomHoleReplaceOA2VarName L"RomHoleReplaceOA2Var"
#endif
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
EFI_STATUS DxeGetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data
);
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
    SyncMFGDone2BiosGuard

    @param CHAR16 *VariableName,
    @param EFI_GUID *VendorGuid,
    @param UINT32 Attributes,
    @param UINTN DataSize,
    @param VOID *Data
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SyncMFGDone2BiosGuard(
    IN CHAR16 *VariableName,
    IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes,
    IN UINTN DataSize,
    IN VOID *Data
){
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_GUID            gSetupGuid = SETUP_GUID;
    SETUP_DATA          *SetupData;
    UINTN               VarSize = 0;
    LE_SLP20_ROMHOLE_DATA   OA2Data;
    UINT8               MtpCheckssBit5 = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SyncMFGDone2BiosGuard entry \n"));
    
    if( (!Wcscmp(L"Setup", VariableName)) &&
        (!MemCmp(VendorGuid, &gSetupGuid, sizeof(EFI_GUID))) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  Setup variable \n"));
        SetupData = (SETUP_DATA *)Data;
        
        VarSize = sizeof(LE_SLP20_ROMHOLE_DATA);
        Status = DxeGetVariable(RomHoleReplaceOA2VarName, &gLenovoGlobalVariableGuid, NULL, &VarSize, &OA2Data);
        LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable RomHoleReplaceOA2Var %r \n",Status));
        //if not found, the first power on, Mtp Bit5 not set
        if(Status == EFI_NOT_FOUND) MtpCheckssBit5 = 0;
        if(!EFI_ERROR(Status))
        {
            if( OA2Data.SysManuSettingWord.MFGDone ) MtpCheckssBit5 = 1;
        }
        
        if( MtpCheckssBit5 != SetupData->BiosGuard)
        {
            if( MtpCheckssBit5 ) SetupData->BiosGuard = 1;
            else SetupData->BiosGuard = 0;
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  update BiosGuard to %x \n",SetupData->BiosGuard));
        }
    }
    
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
