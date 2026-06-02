//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
 
/** @file EsaCppHelper.cpp

contains the dummy functions. which is used when softkbd is disabled to resolved build error.


**/


#include "Token.h"
#include <Efi.h>
extern "C" {
#include <Library/PcdLib.h>
#include "efi_mem_leak_check.h"
//To avoid variable declaration error with TSE1259 and ESA above 41
#if TSE_BUILD == 0x1259
EFI_HANDLE 	*gReconnectPageHandles =(EFI_HANDLE *)NULL;
#endif
}

//[AMIASP_MOD]* >>>
//#if !SoftkbdMgr_SUPPORT
#if !SoftkbdMgrBin_SUPPORT
//[AMIASP_MOD]* <<<
class IView;
IView*  SoftkbdView = (IView*)NULL;
BOOLEAN gIsSoftKbdActiveThroughIcon = FALSE;

extern "C" EFI_STATUS _GuiSoftkbdCallback (void *);
/**

This is a Dummy Function. This is used by EditBox.cpp.
 Actual Definition is present in SoftkbdMgr.cpp. This dummy will be used when Softkbd is disabled to resolved build error.Return EFI_SUCCESS 
 if successfully return.

@param UINT8

@retval EFI_STATUS

**/
EFI_STATUS EditControlSoftkbdInit(UINT8 SoftKbdType)
{
	return EFI_SUCCESS;
}
/**

This is a Dummy Function.This is used by EditBox.cpp.
 Actual Definition is present in SoftkbdMgr.cpp. This dummy will be used when Softkbd is disabled to resolved build error.Return EFI_SUCCESS 
 if successfully return.


@param VOID


@retval EFI_STATUS


**/
EFI_STATUS EditControlSoftkbdExit()
{
	return EFI_SUCCESS;
}
/**

This is a Dummy Function.This is used by EditBox.cpp.
This dummy will be used when Softkbd is disabled to resolved build error.Return 0
 if successfully return.


@param VOID


@retval UINT8


**/
UINT8 Get_EditSoftkbdType()
{
	return 0;
}
/**

This is a Dummy Function.This is used by EditBox.cpp.
 Actual Definition is present in SoftkbdMgr.cpp. This dummy will be used when Softkbd is disabled to resolved build error.Return FALSE(0)
 if successfully return.


@param VOID


@retval BOOLEAN


**/
BOOLEAN Is_MouseDown_OnSoftKbdDragArea()
{
	return FALSE;
}
/**

This is a Dummy Function. This Function is used by PageViewMgr.cpp.
 Actual Definition is present in SoftkbdMgr.cpp. This dummy will be used when Softkbd is disabled to resolved build error.


@param VOID


@retval VOID


**/
void DeactivateSoftkbd()
{
	
}
/**

This is a Dummy Function.This is Function is used by GraphicLib.cpp.
Actual Definition is present in SoftkbdMgr.cpp. This dummy will be used when Softkbd is disabled to resolved build error.


@param VOID


@retval VOID


**/

void DestroySoftkbd()
{
	
}
/**

This is a Dummy Function.Actual Definition is present in SoftkbdMgr.cpp.
 This dummy will be used when Softkbd is disabled to resolved build error.Return FALSE(0)
 if successfully return.


@param int


@retval BOOLEAN


**/
BOOLEAN IsMouseOverSoftkbd(int X, int Y)
{
	return FALSE;
}
/**

 This is a Dummy Function.Actual Definition is present in SoftkbdMgr.cpp.
  This dummy will be used when Softkbd is disabled to resolved build error.


@param VOID


@retval VOID


**/
void ProcessSoftKbd()
{
	
}
/**

This is a Dummy Function.This is Function is used by PageViewMgr.cpp file.Actual Definition is present in SoftkbdMgr.cpp.
 This dummy will be used when Softkbd is disabled to resolved build error.Return EFI_SUCCESS 
 if successfully return.


@param VOID*


@retval EFI_STATUS


**/
EFI_STATUS _GuiSoftkbdCallback (VOID *ControlHandle )
{
	return EFI_SUCCESS;
}
#endif

UINT8 EsaGetResetType()
{
#ifdef _PCD_TOKEN_AmiTsePcdResetType
        return PcdGet8(AmiTsePcdResetType);
#else
        return EfiResetCold;
#endif
}
BOOLEAN IsEfiMemLeakCheckNewDelete()
{
#if EFI_MEM_LEAK_CHECK_NEW_DELETE 
	return TRUE;
#else
	return FALSE;
#endif
}
//*****************************************************************************
//*****************************************************************************
//**                                                                  		 **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.				 **
//**                                                                  		 **
//**                       All Rights Reserved.                       		 **
//**                                                                  		 **
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093 			 **
//**                                                                  		 **
//**                       Phone: (770)-246-8600                      		 **
//**                                                                  		 **
//*****************************************************************************
//*****************************************************************************
