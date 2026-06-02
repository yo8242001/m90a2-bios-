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
//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	LEMSetVariableCtlHook.c
//
// Note:    
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Protocol\SmmServiceProtocol.h>

#include <LEMSetVariableCtl.h>

BOOLEAN
IfIsInLenovoSmi(
	VOID
)
{
    EFI_STATUS  Status = EFI_NOT_FOUND;
    
    GET_SET_IN_LENOVO_SMI_PROTOCOL   *mGetSetInLenovoSmiProtocol = NULL;
    EFI_GUID    gEfiIsInLenovoSmiProtocolGuid = EFI_IS_IN_LENOVO_SMI_PROTOCOL_GUID;    
	BOOLEAN		*InLenovoSmi = NULL;

	Status = pSmst->SmmLocateProtocol(&gEfiIsInLenovoSmiProtocolGuid, NULL, &mGetSetInLenovoSmiProtocol);

	if(EFI_ERROR(Status) || !mGetSetInLenovoSmiProtocol){
		return FALSE;	//if NULL
	}

	mGetSetInLenovoSmiProtocol->GetInLenovoSmi(InLenovoSmi);

	return (BOOLEAN)(*InLenovoSmi);
}
 
/**
     Procedure:   LenovoVariableControl_GetVariable
     Description: Hook to SetVariableHook
     
     @param  IN CHAR16 *VariableName, 
             IN EFI_GUID *VendorGuid,
             OUT UINT32 *Attributes OPTIONAL,
             IN OUT UINTN *DataSize, 
             OUT VOID *Data
     
     @retval  EFI_STATUS 
**/
EFI_STATUS
LenovoVariableControl_GetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, OUT VOID *Data
)
{
	return EFI_UNSUPPORTED;
}
 
/**
     Procedure:   LenovoVariableControl_SetVariable
     Description: Hook to SetVariableHook
     
     @param  IN CHAR16 *VariableName, 
             IN EFI_GUID *VendorGuid,
             OUT UINT32 *Attributes 
             IN OUT UINTN *DataSize, 
             OUT VOID *Data
     
     @retval  EFI_STATUS 
**/
EFI_STATUS
LenovoVariableControl_SetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data
)
{	
#if defined CSM_SUPPORT && CSM_SUPPORT == 1    
	EFI_STATUS	Status = EFI_SUCCESS;

	SETUP_DATA	gSetupData;
	EFI_GUID    gEfiSetupGuid = SETUP_GUID;
    UINTN   	Size = 0;

	UINT8		OrgCsmSupport = 0;
    UINT32  	BootMode = BOOT_WITH_FULL_CONFIGURATION;
    EFI_GUID 	guidBootFlow = BOOT_FLOW_VARIABLE_GUID;
	BOOLEAN		SwitchToRuntime = FALSE;

    //Check if is in Rumtime?
    Size = sizeof(BOOLEAN);
    DxeGetVariable(LEMIFNOWISINRUNTIME, &gEfiSetupGuid, NULL, &Size, &SwitchToRuntime);
//    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] IsInRunTime %x\n",SwitchToRuntime));
    if(!SwitchToRuntime)// In DXE Phase
        return EFI_UNSUPPORTED;
    
	Size = sizeof(UINT32);
	DxeGetVariable(L"RecoveyMode", &guidBootFlow, NULL, &Size,&BootMode);
	//if Recovery or Capsule mode ,skip the function
	if ((BootMode == BOOT_ON_FLASH_UPDATE) || (BootMode == BOOT_IN_RECOVERY_MODE))
    	return EFI_UNSUPPORTED;
    
	if(pSmst){
		//If in Lenovo SMI, go on SetVariable
		if(IfIsInLenovoSmi()){
			return EFI_UNSUPPORTED;
		}
	}

    //Check the variable name,L"Setup".	if Not L"Setup" ,return
	if( (Wcscmp(VariableName,L"Setup")) ||
        (MemCmp(VendorGuid,&gEfiSetupGuid,sizeof(EFI_GUID))) ||
        (!(Attributes & EFI_VARIABLE_NON_VOLATILE))
      ) {
        return EFI_UNSUPPORTED;
	}

	//Get CsmSupport Org Value
	Size = sizeof(SETUP_DATA);
	Status = DxeGetVariable(L"Setup",&gEfiSetupGuid,NULL,&Size,&gSetupData);
	if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;
	OrgCsmSupport = gSetupData.CsmSupport;
	
	//Rollback CsmSupport value if be modify when Not in LENOVO SMI Or in Runtime
	if(OrgCsmSupport != ((SETUP_DATA *)Data)->CsmSupport){
    	if(SwitchToRuntime || (pSmst&& !IfIsInLenovoSmi())){
			((SETUP_DATA *)Data)->CsmSupport = OrgCsmSupport;
		}
	}
#endif
	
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
