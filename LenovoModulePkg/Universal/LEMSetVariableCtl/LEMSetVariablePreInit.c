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
// Name:	LEMSetVariablePreInit.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <Efi.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\VariableWrite.h>
#include "LEMSetVariableCtl.h"
 
/**
     Procedure:   SetRecoveryModeVar
     Description:  
     
     @param  
     
     @retval  
**/
VOID SetRecoveryModeVar(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_GUID    guidBootFlow = BOOT_FLOW_VARIABLE_GUID;
    UINT32      Recovery_Mode = GetBootMode();
    
    pRS->SetVariable(L"RecoveyMode", &guidBootFlow, EFI_VARIABLE_BOOTSERVICE_ACCESS, sizeof(UINT32), &Recovery_Mode);
//    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]SetVariablePreInit BootMode = %x\n",Recovery_Mode));
    
    return;
}
 
/**
     Procedure:   ClearSetVariableFlagEntry
     Description:  DXE Entry Point for ClearSetVariableFlagEntry Driver.
     
     @param  EFI_HANDLE          - ImageHandle
     @param  EFI_SYSTEM_TABLE*   - SystemTable
     
     @retval  EFI_STATUS
**/
EFI_STATUS
LEMSetVariablePreInitEntry (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
)
{
    EFI_STATUS		Status = EFI_SUCCESS;
	EFI_GUID 		gVariableWriteProtocolGuid = EFI_VARIABLE_WRITE_ARCH_PROTOCOL_GUID;
    EFI_EVENT   	Event;
	VOID        	*pRegistration;
    EFI_EVENT       RecoveryEvent;
    VOID            *RecoverypRegistration;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    
    //PERF_START (NULL,"LEMSetVariablePreInit", NULL, 0);
    
	//Set LemIsNotInRunTimeNow when RS->SetVariable Ready
    //this module will triger every SetVariable function,
    Status = RegisterProtocolCallback(
        	&gVariableWriteProtocolGuid,
        	LemIsNotInRunTimeNow,
        	NULL, &Event, &pRegistration
    );
    
    //SetVariable L"RecoveyMode" when RS->SetVariable ready
    Status = RegisterProtocolCallback(
            &gVariableWriteProtocolGuid,
            SetRecoveryModeVar,
            NULL, &RecoveryEvent, &RecoverypRegistration
    );
	
    //PERF_END (NULL,"LEMSetVariablePreInit", NULL, 0);
	return EFI_SUCCESS;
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
