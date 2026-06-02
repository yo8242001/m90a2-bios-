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

//******************************************************************************
// $Header:\Universal\OemTSE\OemTSE.c   2012/12/21 15:05:12    DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/21 15:07:44  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\OemTSE\OemTSE.c  $
//
// 1. 2012/12/21 15:08:17	DerekLun
//   Initial Version.
 
/**
    Name: OemTSE.c
 
    Description: 
     This file will include all the generic routine which will be used by TSE,
     This file has no relation with function layer.   

**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "ezport.h"
#include "AUTOID.h"
#include "GenericVar.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//BOOLEAN SaveAndReset( VOID );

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
    Procedure:   ReadSpecialVariable
    Description: This functin will read the variable from TSE memory buffer ,because
                 variable which is defined by OEM can't be found.

    @param  
    IN  EFI_GUID *VarGuid, 
    IN  CHAR16 *VarName,
    IN  UINT16 VariSize, 
    IN  VOID* Data

    @retval 

**/
VOID
ReadSpecialVariable(
	IN	EFI_GUID *VarGuid, 
	IN	CHAR16 *VarName,
	IN	UINT16 VariSize, 
	IN	VOID* Data
)
{

	UINT32 i;
	NVRAM_VARIABLE *nvPtr;
    VARIABLE_INFO *varInfo = NULL;	
	UINTN	NameSize = sizeof(VarName);


	nvPtr = gVariableList;
	for(i=0; i<gVariables->VariableCount; i++,nvPtr++) {
		varInfo = VarGetVariableInfoIndex(i);
		if( EfiCompareGuid(VarGuid,&(varInfo->VariableGuid)) &&
            !MemCmp((UINT8*)(varInfo->VariableName),(UINT8*)(VarName),NameSize) &&
            nvPtr->Size == VariSize) {
			

            MemCopy((void*)Data, (void *)(nvPtr->Buffer), nvPtr->Size);

            break;
        }
	}

    return;
}

/**
    Procedure:   WriteSpecialVariable
    Description: This function will write a variable which is in TSE buffer.
    
    @param  IN EFI_GUID *VarGuid, IN CHAR16 *VarName,IN UINT16 VariSize, IN VOID* Data

    @retval 

**/
VOID
WriteSpecialVariable(
	IN	EFI_GUID *VarGuid, 
	IN	CHAR16 *VarName,
	IN	UINT16 VariSize, 
	IN	VOID* Data
)
{

	UINT32 i;
	NVRAM_VARIABLE *nvPtr;
    VARIABLE_INFO *varInfo = NULL;	
	UINTN	NameSize = sizeof(VarName);


	nvPtr = gVariableList;
	for(i=0; i<gVariables->VariableCount; i++,nvPtr++) {
		varInfo = VarGetVariableInfoIndex(i);
		if( EfiCompareGuid(VarGuid,&(varInfo->VariableGuid)) &&
            !MemCmp((UINT8*)(varInfo->VariableName),(UINT8*)(VarName),NameSize) &&
            nvPtr->Size == VariSize) {
            MemCopy((void *)(nvPtr->Buffer), (void*)Data, nvPtr->Size);
            break;
        }
	}

    return;
}


/**
    Procedure:   HandleSaveResetKey
    Description: Function to handle Save and Exit Hotkey action
    
    @param  APPLICATION_DATA *app, HOTKEY_DATA *hotkey, VOID *cookie

    @retval 

**/
/*
VOID HandleSaveResetKey( APPLICATION_DATA *app, HOTKEY_DATA *hotkey, VOID *cookie )
{
    app->Quit = SaveAndReset();
}

//LEM_D201500714_FL_EIP226860 Start
VOID HandleResetSysKey( APPLICATION_DATA *app, HOTKEY_DATA *hotkey, VOID *cookie )
{
    app->Quit = ResetSys();
}
*/
//LEM_D201500714_FL_EIP226860 End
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
