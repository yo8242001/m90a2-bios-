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
// $Header:\EDK\MiniSetup\LenovoSetupUI\LemPopupEdit.c   2013/7/26 16:50:42    DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/7/26 16:50:54  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\EDK\MiniSetup\LenovoSetupUI\LemPopupEdit.c $
//
// 1. 2013/7/26 16:51:07	DerekLun
 
/**
     Name: LemPopupEdit.c
 
     Description: 
          This file define the routine related with popupedit.c.
    
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include "minisetup.h"
#include <LEMTseEsa.h>
#include <Library\OEMEMLib.h>
#include <Library\LnvBeepLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern UINTN gCursorLeft,gCursorTop ; 
EFI_STATUS _CBPopupEdit(VOID *container, VOID *object, VOID *cookie);
extern	UINT8 res ;//= (UINT8)-1;
extern	CALLBACK_VARIABLE  gPopupEditCb ;//= { { CALLBACK_TYPE_VARIABLE, sizeof(CALLBACK_VARIABLE) }, 0,0,0,NULL };
CALLBACK_VARIABLE  gPopupEditCb1 = { { CALLBACK_TYPE_VARIABLE, sizeof(CALLBACK_VARIABLE) }, 0,0,0,NULL };
CALLBACK_VARIABLE  gPopupEditCb2 = { { CALLBACK_TYPE_VARIABLE, sizeof(CALLBACK_VARIABLE) }, 0,0,0,NULL };
CALLBACK_VARIABLE  gPopupEditCb3 = { { CALLBACK_TYPE_VARIABLE, sizeof(CALLBACK_VARIABLE) }, 0,0,0,NULL };
CALLBACK_VARIABLE  gPopupEditCb4 = { { CALLBACK_TYPE_VARIABLE, sizeof(CALLBACK_VARIABLE) }, 0,0,0,NULL };
CALLBACK_VARIABLE  gPopupEditCbDefault = { { CALLBACK_TYPE_VARIABLE, sizeof(CALLBACK_VARIABLE) }, 0,0,0,NULL };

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
    Procedure:  _SinglePopupEditGetDualValue
    Description: function to perform the edit operations on popup

    @param 
    
    @retval  
    
**/
UINTN _SinglePopupEditGetValue( POPUPEDIT_DATA *popupedit0, POPUPEDIT_DATA *popupedit1 )
{
	UINTN count = 0;

	ACTION_DATA *action = gApp->Action;

	gPopupEdit.SetCallback( popupedit0, NULL, _CBPopupEdit, &gPopupEditCb );

	popupedit1->Height = 1;
	gPopupEdit.SetCallback( popupedit1, NULL, _CBPopupEdit, &gPopupEditCb1 );
   	gPopupEdit.SetDimensions((CONTROL_DATA *)popupedit1, popupedit1->Width , popupedit1->Height );

	popupedit0->Border  = TRUE ;
	popupedit0->Style  = POPUP_STYLE_PROMPT;
	popupedit0->Width  = popupedit1->Width + 2;


	popupedit0->Height = popupedit1->Height + 4;
	popupedit0->Top = (UINT16)(gMaxRows - popupedit0->Height) / 2;
	popupedit0->Left = (UINT16)(gMaxCols - popupedit0->Width) / 2;

	popupedit1->Style  = POPUP_STYLE_SINGLE_PASSWORD;//POPUP_STYLE_PASSWORD;
	popupedit1->Left = popupedit0->Left + 1;
    popupedit1->Top =  popupedit0->Top + 3;

	gPopupEdit.SetPosition((CONTROL_DATA *)popupedit1, popupedit1->Left , popupedit1->Top );

	gPopupEdit.Draw( popupedit0 );

    res = (UINT8)-1;

	while ( res == (UINT8)-1 )
	{
		if ( action->Input.Type != ACTION_TYPE_NULL )
			gAction.ClearAction( action );

//-		MouseStop();
		
		gPopupEdit.Draw( popupedit1 );

  		DoRealFlushLines();

//-        MouseRefresh();

		if ( gAction.GetAction( action ) != EFI_SUCCESS )
			continue;

		popupedit1->ControlActive = TRUE ;
		gPopupEdit.HandleAction( popupedit1, action ); 
        if(action->Input.Data.AmiKey.Key.ScanCode == SCAN_ESC)
            return res; //return;             
	}

	return res;
}
 
/**
    Procedure:  _PopupEditGetDualValue
    Description: function to perform the edit operations on popup

    @param 
    
    @retval  
    
**/
UINTN _PopupEditGetDualValue( POPUPEDIT_DATA *popupedit0, POPUPEDIT_DATA *popupedit1, POPUPEDIT_DATA *popupedit2 )
{
	UINTN count = 0;
	EFI_STATUS  Status;
	EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *LenovoPasswordEncodeProtocol = NULL;

	ACTION_DATA *action = gApp->Action;
	
	Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, \
                        NULL, \
                        (VOID **)&LenovoPasswordEncodeProtocol);
    if(EFI_ERROR(Status)) {
        return  Status;
    }

	gPopupEdit.SetCallback( popupedit0, NULL, _CBPopupEdit, &gPopupEditCb );

	popupedit1->Height = 2;
	popupedit2->Height = 2;
	gPopupEdit.SetCallback( popupedit1, NULL, _CBPopupEdit, &gPopupEditCb1 );
   	gPopupEdit.SetDimensions( (CONTROL_DATA *)popupedit1, popupedit1->Width , popupedit1->Height );

	gPopupEdit.SetCallback( popupedit2, NULL, _CBPopupEdit, &gPopupEditCb2 );
   	gPopupEdit.SetDimensions( (CONTROL_DATA *)popupedit2, popupedit2->Width , popupedit2->Height );

	popupedit0->Border  = TRUE ;
	popupedit0->Style  = POPUP_STYLE_PROMPT;
	popupedit0->Width  = popupedit1->Width + 2;

	popupedit0->Height = popupedit1->Height + popupedit2->Height + 4;
	popupedit0->Top = (UINT16)(gMaxRows - popupedit0->Height) / 2;
	popupedit0->Left = (UINT16)(gMaxCols - popupedit0->Width) / 2;

	popupedit1->Style  = POPUP_STYLE_PASSWORD;
	popupedit1->Left = popupedit0->Left + 1;
    popupedit1->Top =  popupedit0->Top + 3;

	popupedit2->Style  = POPUP_STYLE_PASSWORD;
	popupedit2->Left = popupedit1->Left;
    popupedit2->Top = popupedit1->Top + popupedit1->Height;

	gPopupEdit.SetPosition( (CONTROL_DATA *)popupedit1, popupedit1->Left , popupedit1->Top );
	gPopupEdit.SetPosition( (CONTROL_DATA *)popupedit2, popupedit2->Left, popupedit2->Top );

	gPopupEdit.Draw( popupedit0 );

NotDoneYet:

    res = (UINT8)-1;

	while ( res == (UINT8)-1 )
	{
		if ( action->Input.Type != ACTION_TYPE_NULL )
			gAction.ClearAction( action );

//-		MouseStop();
		
		gPopupEdit.Draw( popupedit1 );
		gPopupEdit.Draw( popupedit2 );
		
//LEM_D20140613_IG_EIP170631 Start		
		MouseStop();
//LEM_D20140613_IG_EIP170631 End

  		DoRealFlushLines();

//LEM_D20140613_IG_EIP170631 Start
        MouseRefresh();
//LEM_D20140613_IG_EIP170631 End

		if ( gAction.GetAction( action ) != EFI_SUCCESS )
			continue;

		if(count < 1)
		{		
			popupedit1->ControlActive = TRUE ;
			popupedit2->ControlActive = FALSE ;
			gPopupEdit.HandleAction( popupedit1, action ); 
            if(action->Input.Data.AmiKey.Key.ScanCode == SCAN_ESC)
                return res; //return;             
		}
		else
		{
		    popupedit2->ControlActive = TRUE ;
			popupedit1->ControlActive = FALSE ;
			gPopupEdit.HandleAction( popupedit2, action );
            if(action->Input.Data.AmiKey.Key.ScanCode == SCAN_ESC)
	                return res; //return;        
		}
	}
	
	// 5. Special Behavior of Lenovo Password. Strong password support check.
    if(count < 1) {
        Status = LenovoPasswordEncodeProtocol->EfiLenovoStrongPasswordCheck(\
                                    popupedit1->Text,
                                    EfiStrLen(popupedit1->Text));
        // if password check failed, prompt error message to the user.
        if(Status == EFI_UNSUPPORTED) {
            LemPswSetupMessagebox(SET_STRONG_PASSWORD_FAIL_MSGBOX);
            // clear the currently entered password
            pBS->SetMem(popupedit1->Text,EfiStrLen(popupedit1->Text)*sizeof(CHAR16),0);
            goto NotDoneYet;
        }
    }
    // New password input meets the Strong password requirement.
    // get the confirmation password.
    count+=1;
    if(count<2)	goto NotDoneYet ;

	return res;
}
 
/**
    Procedure:  _DoDualPopupEdit
    Description: function to perform the edit operations on popup

    @param POPUP_PASSWORD_DATA PopupPassword, UINT16 Title, CHAR16 **Text
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS _DoDualPopupEdit( POPUP_PASSWORD_DATA PopupPassword, UINT16 MainTitle, UINT16 Title1, CHAR16 **Text, UINT16 Title2, CHAR16 **Text2)
{
    static UINT8 gIFRPopupEdit[50];
	EFI_STATUS Status= EFI_SUCCESS;

	UINT8 retValue = (UINT8)-1;

	POPUPEDIT_DATA *popupedit0 = NULL;
	POPUPEDIT_DATA *popupedit1 = NULL;
	POPUPEDIT_DATA *popupedit2 = NULL;

	CONTROL_INFO dummy0;
	CONTROL_INFO dummy1;
	CONTROL_INFO dummy2;

	Status = gPopupEdit.Create( &popupedit0 );
	if ( EFI_ERROR( Status ) )
		return Status;

	Status = gPopupEdit.Create( &popupedit1 );
	if ( EFI_ERROR( Status ) )
		return Status;

	Status = gPopupEdit.Create( &popupedit2 );
	if ( EFI_ERROR( Status ) )
		return Status;

	MemSet( &dummy0, sizeof(dummy0), 0 );
	dummy0.ControlHandle = INVALID_HANDLE;//PopupPassword.ControlData.ControlHandle;
    MemCopy( &gIFRPopupEdit, (VOID*)PopupPassword.ControlData.ControlPtr, \
                   UefiGetIfrLength(PopupPassword.ControlData.ControlPtr) );
	UefiSetPromptField ((VOID*)&gIFRPopupEdit, MainTitle);

//	UefiSetPromptField ((VOID*)&gIFRPopupEdit, UefiGetPromptField(PopupPassword.ControlData.ControlPtr));
	dummy0.ControlPtr = (VOID *)&gIFRPopupEdit;
	dummy0.ControlFlags.ControlVisible = TRUE;

    gPopupEdit.SetText(popupedit0,*Text);
	Status = gPopupEdit.Initialize( popupedit0, &dummy0 );
	if ( EFI_ERROR( Status ) )
		goto Done;

	MemSet( &dummy1, sizeof(dummy1), 0 );
	dummy1.ControlHandle = INVALID_HANDLE;
    MemCopy( &gIFRPopupEdit, (VOID*)PopupPassword.ControlData.ControlPtr, \
                    UefiGetIfrLength(PopupPassword.ControlData.ControlPtr));
	UefiSetPromptField ((VOID*)&gIFRPopupEdit, Title1);
	dummy1.ControlPtr = (VOID *)&gIFRPopupEdit;
	dummy1.ControlFlags.ControlVisible = TRUE;
   
    gPopupEdit.SetText(popupedit1,*Text);
	Status = gPopupEdit.Initialize( popupedit1, &dummy1 );
	if ( EFI_ERROR( Status ) )
		goto Done;

	MemSet( &dummy2, sizeof(dummy2), 0 );
	dummy2.ControlHandle = INVALID_HANDLE;
    MemCopy( &gIFRPopupEdit, (VOID*)PopupPassword.ControlData.ControlPtr, \
                    UefiGetIfrLength(PopupPassword.ControlData.ControlPtr));
    UefiSetPromptField ((VOID*)&gIFRPopupEdit, Title2);
	dummy2.ControlPtr = (VOID *)&gIFRPopupEdit;
	dummy2.ControlFlags.ControlVisible = TRUE;
   
    gPopupEdit.SetText(popupedit2,*Text2);
	Status = gPopupEdit.Initialize( popupedit2, &dummy2 );
	if ( EFI_ERROR( Status ) )
		goto Done;
	
	gPopupEdit.SetType( popupedit0, POPUPEDIT_TYPE_STRING );
	gPopupEdit.SetType( popupedit1, POPUPEDIT_TYPE_PASSWORD );
	gPopupEdit.SetType( popupedit2, POPUPEDIT_TYPE_PASSWORD );

	retValue = (UINT8)_PopupEditGetDualValue( popupedit0,  popupedit1, popupedit2 );

	if(retValue ==0)
	{
		// string changed, save to nvram or do whatever needs to be done
	    MemFreePointer( (VOID **)Text );
		MemFreePointer( (VOID **)Text2 );

	    *Text = EfiLibAllocateZeroPool( (gPopupEditCb1.Length+1) * sizeof(CHAR16) );
		*Text2 = EfiLibAllocateZeroPool( (gPopupEditCb2.Length+1) * sizeof(CHAR16) );
	     if ( Text == NULL || Text2 == NULL)
		return EFI_OUT_OF_RESOURCES;

	    EfiStrCpy( *Text, gPopupEditCb1.Data );			
		EfiStrCpy( *Text2, gPopupEditCb2.Data );
					
	}
	else
		Status = EFI_ABORTED;  //Press ESC
Done:
	gPopupEdit.Destroy( popupedit0, TRUE );
	gPopupEdit.Destroy( popupedit1, TRUE );
	gPopupEdit.Destroy( popupedit2, TRUE );
	return Status;
}
 
/**
    Procedure:  _DoSinglePopupEdit
    Description: function to perform the edit operations on popup

    @param POPUP_PASSWORD_DATA PopupPassword, UINT16 Title, CHAR16 **Text
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS _DoSinglePopupEdit( POPUP_PASSWORD_DATA PopupPassword, UINT16 MainTitle, UINT16 Title1, CHAR16 **Text)
{
    static UINT8 gIFRPopupEdit[50];
	EFI_STATUS Status= EFI_SUCCESS;

	UINT8 retValue = (UINT8)-1;

	POPUPEDIT_DATA *popupedit0 = NULL;
	POPUPEDIT_DATA *popupedit1 = NULL;

	CONTROL_INFO dummy0;
	CONTROL_INFO dummy1;


	Status = gPopupEdit.Create( &popupedit0 );
	if ( EFI_ERROR( Status ) )
		return Status;

	Status = gPopupEdit.Create( &popupedit1 );
	if ( EFI_ERROR( Status ) )
		return Status;

	MemSet( &dummy0, sizeof(dummy0), 0 );
	dummy0.ControlHandle = INVALID_HANDLE;//PopupPassword.ControlData.ControlHandle;
    MemCopy( &gIFRPopupEdit, (VOID*)PopupPassword.ControlData.ControlPtr, \
                   UefiGetIfrLength(PopupPassword.ControlData.ControlPtr) );
	UefiSetPromptField ((VOID*)&gIFRPopupEdit, MainTitle);

//	UefiSetPromptField ((VOID*)&gIFRPopupEdit, UefiGetPromptField(PopupPassword.ControlData.ControlPtr));
	dummy0.ControlPtr = (VOID *)&gIFRPopupEdit;
	dummy0.ControlFlags.ControlVisible = TRUE;

    gPopupEdit.SetText(popupedit0,*Text);
	Status = gPopupEdit.Initialize( popupedit0, &dummy0 );
	if ( EFI_ERROR( Status ) )
		goto Done;

	MemSet( &dummy1, sizeof(dummy1), 0 );
	dummy1.ControlHandle = INVALID_HANDLE;
    MemCopy( &gIFRPopupEdit, (VOID*)PopupPassword.ControlData.ControlPtr, \
                    UefiGetIfrLength(PopupPassword.ControlData.ControlPtr));
	UefiSetPromptField ((VOID*)&gIFRPopupEdit, Title1);
	dummy1.ControlPtr = (VOID *)&gIFRPopupEdit;
	dummy1.ControlFlags.ControlVisible = TRUE;
   
    gPopupEdit.SetText(popupedit1,*Text);
	Status = gPopupEdit.Initialize( popupedit1, &dummy1 );
	if ( EFI_ERROR( Status ) )
		goto Done;

	gPopupEdit.SetType( popupedit0, POPUPEDIT_TYPE_STRING );
	gPopupEdit.SetType( popupedit1, POPUPEDIT_TYPE_PASSWORD );

	retValue = (UINT8)_SinglePopupEditGetValue( popupedit0,  popupedit1 );

	if(retValue ==0)
	{
		// string changed, save to nvram or do whatever needs to be done
	    MemFreePointer( (VOID **)Text );

	    *Text = EfiLibAllocateZeroPool( (gPopupEditCb1.Length+1) * sizeof(CHAR16) );
	     if ( Text == NULL)  return EFI_OUT_OF_RESOURCES;

	    EfiStrCpy( *Text, gPopupEditCb1.Data );			
	}
	else
		Status = EFI_UNSUPPORTED;
Done:
	gPopupEdit.Destroy( popupedit0, TRUE );
	gPopupEdit.Destroy( popupedit1, TRUE );
	return Status;
}

/**
    This function is the hook call the appropriate InvalidActions function.
    OEMs may choose to do additional logic here.

    @param VOID

    @retval VOID

**/
VOID LEMInvalidActionHook(VOID)
{
    /// Call the Invalid action function (Ex: Beep )
    LemBeep(NULL,1,2,50000);

}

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
