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
#include <GenericVar.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN IsNvramRuntime();

EFI_STATUS DxeGetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data
);

EFI_STATUS DxeSetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data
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
    SyncCptVariableHook

    @param CHAR16 *VariableName,
    @param EFI_GUID *VendorGuid,
    @param UINT32 Attributes,
    @param UINTN DataSize,
    @param VOID *Data
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SyncCptVariableHook(
    IN CHAR16 *VariableName,
    IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes,
    IN UINTN DataSize,
    IN VOID *Data
){
    EFI_STATUS  Status = EFI_SUCCESS;
    SETUP_DATA  gSetupData;
    EFI_GUID    gEfiSetupGuid = SETUP_GUID;
    UINTN       Size = 0,ComputraceSize = 0,CptStateSize = 0;
    EFI_GUID    CptGetStateGuid    = COMPUTRACE_GET_STATE_GUID;
    EFI_GUID    ComputraceDataGuid = COMPUTRACE_DATA_GUID;
    COMPUTRACE_GET_STATE    CptGetState;
    COMPUTRACE_DATA         ComputraceData;
    UINT32      CptGetStateAtt=0;
    
    if(!pSmst) goto Exit;
    
    //Check the variable name,L"Setup". if Not L"Setup" ,return
    if( (Wcscmp(VariableName,L"Setup")) ||
        (MemCmp(VendorGuid,&gEfiSetupGuid,sizeof(EFI_GUID))) ||
        (!(Attributes & EFI_VARIABLE_NON_VOLATILE))
      ) {
        goto Exit;
    }
    
    //Get ComputraceAction Org Value
    Size = sizeof(SETUP_DATA);
    Status = DxeGetVariable(L"Setup",&gEfiSetupGuid,NULL,&Size,&gSetupData);
    if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    
    //if no changes,go on SetVariable
    if(((SETUP_DATA*)Data)->ComputraceAction == gSetupData.ComputraceAction) goto Exit;
    
    //if already "Permanently Disabled", can not modify any more
    if(gSetupData.ComputraceAction == 2){
        ((SETUP_DATA*)Data)->ComputraceAction = 2;
        goto Exit;
    }
    
    //User can't disable Computrace function when Computrace is already activated in BIOS level. 
    ComputraceSize = sizeof(COMPUTRACE_DATA);
    Status = DxeGetVariable(L"ComputraceDataFlag",&ComputraceDataGuid,NULL,&ComputraceSize,&ComputraceData);
    if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    if(ComputraceData.Flag == 1){
        ((SETUP_DATA*)Data)->ComputraceAction = 1;
        goto Exit;
    }
    
    //Sync "CptGetState" variable, it will sync "AbtSetup" in AbsoluteDxe.c
    CptStateSize = sizeof(COMPUTRACE_GET_STATE);
    Status = DxeGetVariable(L"CptGetState", &CptGetStateGuid, &CptGetStateAtt, &CptStateSize, &CptGetState);
    if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    CptGetState.GetOptionState = ((SETUP_DATA*)Data)->ComputraceAction;
    Status = DxeSetVariable(L"CptGetState", &CptGetStateGuid, CptGetStateAtt, CptStateSize, &CptGetState);
    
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
