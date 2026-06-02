
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#ifndef BUILD_FOR_ESA
#ifndef __GNUC__
#pragma warning( disable : 4028 )
#endif
#include "TimeStamp.h"
#ifdef TSE_FOR_APTIO_4_50

#include "Token.h"  
#include <Efi.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/EfiOemBadging.h>
#include <Protocol/AMIPostMgr.h>
#include "AMITSEStrTokens.h"
#include <Protocol/FirmwareVolume.h>
#include "AmiLib.h"				//Added for using CONVERT_TO_STRING macro
#include "AmiDxeLib.h"
#include "AMITSEElinks.h"
#include "AutoId.h" //EIP-112628
#include "TseElinks.h"          //EIP106950

VOID *
EfiLibAllocateZeroPool (
  IN  UINTN   AllocationSize
  );
#include <Protocol/EsaTseInterfaces.h>
#else //#ifdef TSE_FOR_APTIO_4_50

#include "minisetup.h"

#endif //#ifdef TSE_FOR_APTIO_4_50

#include "commonoem.h"
#include "LogoLib.h"
#include "mem.h"
#include "HiiLib.h"
#include "PwdLib.h"
#include "boot.h"
#include "bootflow.h"
#include "variable.h"
#include "TseCommon.h"
// Build time file generated from AMITSE_OEM_HEADER_LIST elink.
#include "AMITSEOem.h"	
#include "setupdata.h"	
#if SUPPORT_ESRT
#include "Protocol/AmiReflashProtocol.h"
#endif

#if ACPI_SUPPORT    
#include "AcpiOemElinks.h"
#endif

VOID MouseInit(VOID);
VOID InvalidateStatusInBgrtWrapper ();
VOID MouseDestroy(VOID);
void CheckandDeactivateSoftkbd(); 
void SetDesiredTextMode();
EFI_STATUS InitEsaTseInterfaces (void);
extern VOID *SavePostScreen( UINTN *SizeOfX, UINTN *SizeOfY );
extern VOID RestorePostScreen( VOID *UgaBlt, UINTN SizeOfX, UINTN SizeOfY );
extern void SaveActiveBuffer(void **TempScreenBuffer);
extern void RestoreActiveBuffer(void **TempScreenBuffer);
extern EFI_STATUS TsePopupPwdAuthenticateIDEPwd(VOID *popuppassword, BOOLEAN *AbortUpdate,VOID *data);

#if OVERRIDE_PopupPwdAuthenticateIDEPwd
EFI_STATUS PopupPwdAuthenticateIDEPwd(VOID *popuppassword, BOOLEAN *AbortUpdate,VOID *data)
{
#if SETUP_IDE_SECURITY_SUPPORT
	return TsePopupPwdAuthenticateIDEPwd(popuppassword, AbortUpdate,data);
#else
    return EFI_UNSUPPORTED;
#endif
}
#endif

#if OVERRIDE_TSEIDEPasswordCheck
VOID TSEIDEPasswordCheck()
{
	VOID *UgaBlt = NULL;
	UINTN SizeOfX=0, SizeOfY=0;
	void *TempScreenBuffer = NULL;

#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	UgaBlt = SavePostScreen(&SizeOfX, &SizeOfY);
	//Save the contents of Active buffer so password code can use it
	SaveActiveBuffer(&TempScreenBuffer);
	IDEPasswordCheck();
	//Restore the original active buffer contents
	RestoreActiveBuffer(&TempScreenBuffer);
	RestorePostScreen( UgaBlt, SizeOfX, SizeOfY);
#endif
}
#endif

#if OVERRIDE_TSEIDEPasswordFreezeDevices
VOID TSEIDEPasswordFreezeDevices()
{
#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	 IDEPasswordFreezeDevices();
#endif
}
#endif

#if OVERRIDE_TSEUnlockHDD
VOID TSEUnlockHDD()
{
#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	 UnlockHDD();
#endif
}
#endif

#if OVERRIDE_TSESetHDDPassword
VOID TSESetHDDPassword()
{
#if defined SECURITY_SUPPORT && SECURITY_SUPPORT == 1
	 SetHDDPassword();
#endif
}
#endif
/*
#if OVERRIDE_MainSetupLoopHook
EFI_STATUS MainSetupLoop( VOID );
EFI_STATUS MainSetupLoopHook( VOID )
{
	StopClickEvent();
	return MainSetupLoop();
}
#endif*/
#ifdef BUILD_FOR_ESA
#if OVERRIDE_MainSetupLoopHook
EFI_STATUS MainSetupLoop( VOID );
VOID StopClickEvent(VOID);
EFI_STATUS MainSetupLoopHook( VOID )
{
	StopClickEvent();
	return MainSetupLoop();
}
#endif
#endif
#if OVERRIDE_MainSetupLoopInitHook
VOID MainSetupLoopInit(VOID);
VOID MainSetupLoopInitHook ( VOID )
{
	MainSetupLoopInit();
}
#endif

#if OVERRIDE_UIUpdateCallbackHook
VOID UIUpdateCallback( VOID * Handle, UINT32 OldVariableCount );
VOID UIUpdateCallbackHook( VOID * Handle, UINT32 OldVariableCount )
{
    UIUpdateCallback((VOID*)Handle, OldVariableCount);
}
#endif

 
#if OVERRIDE_ProcessBrowserActionRequestHook
EFI_STATUS ProcessBrowserActionRequest(EFI_BROWSER_ACTION_REQUEST ActionReq);
EFI_STATUS ProcessBrowserActionRequestHook(EFI_BROWSER_ACTION_REQUEST ActionReq)
{
	return ProcessBrowserActionRequest(ActionReq);
}
#endif


#if OVERRIDE_FixMergePagesExtraHook
VOID FixMergePagesExtraHook (VOID *gPages, VOID *tempPages)
{

}
#endif

#if OVERRIDE_PageRemoveHook
void PageRemoveHook (UINTN PageIndex, void *pageInfo, void *PageHandle, UINT16 PageFormID)
{
	
}
#endif

#if OVERRIDE_ProcessPackNotificationHook
EFI_STATUS ProcessPackNotification (void);
EFI_STATUS ProcessPackNotificationHook (void)
{
	return ProcessPackNotification ();
}
#endif

#if OVERRIDE_ESAInitFvHook
EFI_STATUS InstallEsaInterfacesForTse (void);
EFI_STATUS ESAInitFvHook (void)
{
//	InstallEsaInterfacesForTse ();
	return EFI_SUCCESS;
}
#endif

#if (OVERRIDE_UefiBootFailHook && TSE_BUILD <= 0x1264)
VOID UefiBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if ((EFI_SECURITY_VIOLATION == Status) || (EFI_ACCESS_DENIED == Status))
	{
		MouseInit();
		CheckandDeactivateSoftkbd ();

		SetDesiredTextMode();	
		Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_CUSTOM,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
		InvalidateStatusInBgrtWrapper ();
		MouseDestroy(); 
		if(Title) //For MemoryLeak Fix
		{
			MemFreePointer((VOID **)&Title);
			Title = NULL;
		}
		if(Message) //For MemoryLeak Fix
		{
			MemFreePointer((VOID **)&Message);
			Message = NULL;
		}
	} 
}
#endif


#if (OVERRIDE_LegacyBootFailHook && TSE_BUILD <= 0x1264)
VOID LegacyBootFailHook (EFI_STATUS Status)
{
	UINT8 	Sel;
	UINT16 	OptionToken = STR_CTRL_OK;
    CHAR16	*Title = NULL;
    CHAR16	*Message = NULL;
	AMI_POST_MGR_KEY Key;

	if(EFI_SECURITY_VIOLATION == Status)
	{
		MouseInit();
		CheckandDeactivateSoftkbd ();
		
		SetDesiredTextMode();		
	   Title = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_VIOLATION));
		Message = HiiGetString (gHiiHandle, STRING_TOKEN (STR_SECBOOT_INV_SIGN));
		ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
		PostManagerDisplayMsgBoxEx (
			Title,
			Message,
			NULL,
			MSGBOX_EX_CATAGORY_ERROR,
			MSGBOX_TYPE_CUSTOM,
			&OptionToken,
			1,
			NULL,
			0,
			&Sel,
			&Key
			);
		MouseDestroy(); 
		if(Title) //For MemoryLeak Fix
		{
			MemFreePointer((VOID **)&Title);
			Title = NULL;
		}
		if(Message) //For MemoryLeak Fix
		{
			MemFreePointer((VOID **)&Message);
			Message = NULL;
		}
	} 
}
#endif

#if OVERRIDE_PopupPwdHandleActionOverRide
EFI_STATUS _PopupPasswordHandleAction( VOID *popuppassword, VOID *Data);
EFI_STATUS 	PopupPwdHandleActionOverRide(VOID *popuppassword, VOID *Data)
{
	return _PopupPasswordHandleAction(popuppassword, Data);
}
#endif

/**
    Description:
        Save the Global Variable
   
    @param 
        VOID
    @retval
        VOID
**/
#if OVERRIDE_SaveSetupGobalDataHook
VOID SaveSetupGobalDataHook(VOID)
{
    //Save The Setup Global Data    
}
#endif

/**
    Description:
        Restore the Global Variable
   
    @param 
        VOID
    @retval
        VOID
**/
#if OVERRIDE_RestoreSetupGobalDataHook
VOID RestoreSetupGobalDataHook(VOID)
{
    //Restore the Setup Global Data
}
#endif

#if OVERRIDE_GetCurrentSetupPageID
EFI_STATUS GetCurrentSetupPageID( UINT16 *PageID )
{
    if(PageID)
        *PageID = 0;
    return EFI_UNSUPPORTED;
}
#endif
#endif

#if !TSE_FOR_EDKII_SUPPORT && ESA_GUI_DRIVER_SUPPORT
#if !defined(MDE_PKG_VERSION) ||  (MDE_PKG_VERSION < 10)
VOID EfiStrCpy(IN CHAR16 *Destination, IN CHAR16 *Source);
UINTN EfiStrLen (IN CHAR16   *String);
EFI_STATUS EFIAPI StrCpyS (
  OUT CHAR16       *Destination,
  IN  UINTN        DestMax,
  IN  CONST CHAR16 *Source
  )
{  
    if(DestMax <  EfiStrLen((CHAR16 *)Source))
    {
        MemCpy(Destination,(VOID*)Source,(DestMax * sizeof(CHAR16)));
        Destination[DestMax] =L'\0';
    }
    else
        EfiStrCpy(Destination,(CHAR16 *)Source);

    return EFI_SUCCESS;
}
#endif
#endif

VOID HandleGetScreenBuffer(VOID *app, VOID *hotkey, VOID *cookie )
{
    return;
}

//[ASP_MOD] + support CTRL+Q to switch performance mode >>>
VOID HandleComboKeyCtrlQ(VOID *app, VOID *hotkey, VOID *cookie )
{
    return;
}
//[ASP_MOD] + <<<
