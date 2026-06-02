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
// Name:	LEMSetVariableCtlCommon.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <Efi.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "LEMSetVariableCtl.h"

BOOLEAN *WhetherIsInLemSmiNow;

/**
     Procedure:   Set_IS_IN_LENOVO_SMI
     Description: Set 1 when enter LENOVO SMI ,and 0 when exit from LENOVO SMI
     
     @param  IN BOOLEAN IsInLenovoSmi
     
     @retval  EFI_STATUS
**/
EFI_STATUS
Set_IS_IN_LENOVO_SMI(
    IN BOOLEAN IsInLenovoSmi
)
{
    *WhetherIsInLemSmiNow = IsInLenovoSmi;
//    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]Set In Lenovo SMI %x\n",*WhetherIsInLemSmiNow));

    return EFI_SUCCESS;
}
 
/**
     Procedure:   Get_IS_IN_LENOVO_SMI
     Description: Get whether in LENOVO SMI Status
     
     @param  IN OUT BOOLEAN *IsInLenovoSmi
     
     @retval  EFI_STATUS
**/
EFI_STATUS
Get_IS_IN_LENOVO_SMI(
    IN OUT BOOLEAN *IsInLenovoSmi
)
{
    *IsInLenovoSmi = *WhetherIsInLemSmiNow;
//    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM]Get In Lenovo SMI %x\n",*IsInLenovoSmi));
    
    return EFI_SUCCESS;
}
 
/**
     Procedure:   SetInRunTimeVariable
     Description: Set Var LEMIFNOWISINRUNTIME
     
     @param  SetOrClear
                  TRUE: Set   FALSE: Clear
     
     @retval   
**/
VOID SetInRunTimeVariable(BOOLEAN SetOrClear)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	EFI_GUID 	gSetupGuid = SETUP_GUID;
	BOOLEAN		IsInRunTimeNow = FALSE;

	if(SetOrClear) IsInRunTimeNow = TRUE;   //Set
	else IsInRunTimeNow = FALSE;            //Clear

	Status = pRS->SetVariable(
	            LEMIFNOWISINRUNTIME,
				&gSetupGuid,
				EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
				sizeof(BOOLEAN), &IsInRunTimeNow
	);
	LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetVariable IsInRunTimeNow %r,IsInRunTimeNow %x\n",Status,IsInRunTimeNow));

	return;
}
 
/**
     Procedure:   LemIsInRunTimeNow
     Description: Event to Set in Runtime Var
     
     @param  IN EFI_EVENT    Event,
             IN VOID         *Context
     
     @retval   
**/
VOID LemIsInRunTimeNow(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetInRunTimeVariable entry..\n"));
    SetInRunTimeVariable(TRUE);
    
	return;
}
 
/**
     Procedure:   LemIsInRunTimeNow
     Description: Event to Set NOT in Runtime Var
     
     @param  IN EFI_EVENT    Event,
             IN VOID         *Context
     
     @retval   
**/
VOID LemIsNotInRunTimeNow(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RemoveInRunTimeVariable entry..\n"));
    SetInRunTimeVariable(FALSE);
    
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
