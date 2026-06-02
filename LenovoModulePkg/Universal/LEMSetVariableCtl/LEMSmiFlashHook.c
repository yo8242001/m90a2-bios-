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
// Name:	LEMSmiFlashHook.c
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
VOID SetInRunTimeVariable(BOOLEAN SetOrClear);

//----------------------------------------------------------------------
//Now Only L"Setup" Variable Monitor by this module
//L"LEMIfNowIsInRunTime"(LEMIFNOWISINRUNTIME) can be SetVariable No obstacles
//----------------------------------------------------------------------
 
/**
     Procedure:   LEMSmiFlashRemoveInRunTimeVar
     Description: Before Smi Flash Progress ,Remove InRunTime Variable ,
     
     @param  
     
     @retval    
**/
VOID LEMSmiFlashRemoveInRunTimeVar (VOID)
{
    LEM_DEBUG (( DEBUG_VERBOSE, "\n[LEM] before SmiFlash Remove InRunTime Variable \n"));
	SetInRunTimeVariable(FALSE);
	return;
}
 
/**
     Procedure:   LEMSmiFlashSetInRunTimeVar
     Description: After Smi Flash Progress Done,Add InRunTime Variable again
     
     @param  
     
     @retval    
**/
VOID LEMSmiFlashSetInRunTimeVar (VOID)
{
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] after SmiFlash Add InRunTime Variable \n"));
	SetInRunTimeVariable(TRUE);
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
