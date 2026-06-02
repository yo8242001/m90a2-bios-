//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		BootOnlyTseBinCommonOem.c
//
// Description:	contains default implementation of TSE hooks
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>


#ifdef TSE_FOR_APTIO_4_50

#include "Token.h"
#include <Efi.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/EfiOemBadging.h>
#include <Protocol/AMIPostMgr.h>
#include "AMITSEStrTokens.h"
#include "AMITSEElinks.h"
#include <AmiDxeLib.h>
#include "boot.h"
#include "Include/AMIVfr.h"
#include "setupdbg.h"

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
#include "Protocol/AmiKeycode.h"
#else
#ifndef _AMI_EFI_KEY_DATA_
#define _AMI_EFI_KEY_DATA_
typedef struct {
  EFI_INPUT_KEY  Key;
} AMI_EFI_KEY_DATA;
#endif
#endif

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
EFI_GUID gAmiEfiKeycodeProtocolGuid = AMI_EFIKEYCODE_PROTOCOL_GUID;
#endif

VOID *
EfiLibAllocateZeroPool (
  IN  UINTN   AllocationSize
  );
VOID EFIAPI DefaultsEvaluateExpression(EFI_EVENT Event, VOID* Context);
EFI_STATUS EfiLibNamedEventSignal (IN EFI_GUID  *Name );  
BOOLEAN IsDefaultConditionalExpression(VOID);
// {451eac81-7d0d-4b4d-a3d0-1cb3fe1d6666} 
#ifndef TSE_DEFAULTS_EVENT_GUID
#define TSE_DEFAULTS_EVENT_GUID \
{ \
    0x451eac81, 0x7d0d, 0x4b4d, {0xa3, 0xd0, 0x1c, 0xb3, 0xfe, 0x1d, 0x66, 0x66} \
}
#endif
#else //#ifdef TSE_FOR_APTIO_4_50

#include "minisetup.h"
#include "AMITSEElinks.h"
#endif //#ifdef TSE_FOR_APTIO_4_50

#if TSE_CLANG_SUPPORT
CHAR16 *TseHiiGetString( VOID* handle, UINT16 token );
#define HiiGetString TseHiiGetString
#else
CHAR16 *HiiGetString( VOID* handle, UINT16 token );
#endif


#if MINISETUP_MOUSE_SUPPORT
#include "Include/Protocol/MouseProtocol.h"
extern DXE_MOUSE_PROTOCOL *TSEMouse;
#endif
#include "commonoem.h"
#include "LogoLib.h"
#include "mem.h"
#include "HiiLib.h"
#include "PwdLib.h"
#include "bootflow.h"
#include "Protocol/EsaTseInterfaces.h" 
#include "AMITSEOem.h"


#include "variable.h"

// Build time file generated from AMITSE_OEM_HEADER_LIST elink.

#ifndef EFI_DEFAULT_BMP_LOGO_GUID
#define EFI_DEFAULT_BMP_LOGO_GUID \
  {0x7BB28B99,0x61BB,0x11d5,{0x9A,0x5D,0x00,0x90,0x27,0x3F,0xC1,0x4D}}
#endif




extern EFI_BOOT_SERVICES *gBS;
extern EFI_SYSTEM_TABLE *gST;
extern EFI_RUNTIME_SERVICES *gRT;
extern BOOLEAN gEnterSetup;
extern BOOLEAN gEnterBoot;
extern BOOLEAN gQuietBoot;
extern STYLECOLORS  Colors;
extern BOOLEAN GifImageFlag;	//flag to denote the gif animation
VOID ContribBGRTTableToAcpi (BOOLEAN);
extern UINT8 gAddBgrtResolutions;
BOOLEAN CheckforHotKey (AMI_EFI_KEY_DATA);
BOOLEAN CheckAdvShiftState (UINT32 AmiKeyShiftState, UINT32 CondShiftState);
VOID MouseStop(VOID);
VOID MouseRefresh(VOID);
VOID SwitchToPostScreenHook(VOID);// SwitchToPostScreenHook
VOID TSEStringReadLoopExitHook(VOID);
void CheckandDeactivateSoftkbd();

#ifndef KEY_STATE_EXPOSED
#define KEY_STATE_EXPOSED   0x40
#endif
static BOOLEAN gPostScreenMsg = FALSE;				//ProcessConInAvailability needs protection against getting called twice
UINTN	CurrentScreenresolutionX, CurrentScreenresolutionY;
typedef BOOLEAN (OEM_KEY_CALLBACK_CHECK_FN) (  CHAR16 UnicodeChar, UINT16 ScanCode, UINT32 ShiftState, OUT VOID **OemKeyCallbackFn );

extern OEM_KEY_CALLBACK_CHECK_FN OEM_KEY_CALLBACK_FN EndOfOemCallbackList;
OEM_KEY_CALLBACK_CHECK_FN * OemKeyCheckFnList[] = {  OEM_KEY_CALLBACK_FN NULL };
extern BOOT_FLOW	*gBootFlowTable;
extern VOID MouseInit(VOID);
extern VOID EFIAPI CheckForKeyHook( EFI_EVENT Event, VOID *Context );
//extern EFI_GUID EsaInterfacesForTseProtocolGuid;

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	DrawQuietBootLogo
//
// Description:	This function is the generic implementation of
//              drawing quiet boot logo. This function is available
//              as an ELINK.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS SetNativeResFromEdid (VOID);
VOID DrawQuietBootLogo(VOID)
{
    EFI_STATUS 	Status;
    BOOLEAN 	LogoToDo = TRUE;
    EFI_OEM_BADGING_PROTOCOL *Badging = NULL;
    UINT32 		Instance = 0;
    EFI_BADGING_FORMAT Format;
    UINT8 		*ImageData = NULL;
    UINTN 		ImageSize = 0;
    EFI_BADGING_DISPLAY_ATTRIBUTE Attribute;
    INTN 		CoordinateX = 0;
    INTN 		CoordinateY = 0;
    EFI_GUID 	LogoFile = EFI_DEFAULT_BMP_LOGO_GUID;
    UINTN 		Width, Height;
    BOOLEAN 	AdjustSize = TRUE;
	UINTN		NoOfHandles = 0;
	EFI_HANDLE 	*Handles;
	UINTN		HandleIndex = 0;
	BOOLEAN		AddBgrtToAcpi = TRUE;
#if	SETUP_PRINT_EVAL_MSG
	CHAR16 *EvalText = NULL;
#endif
	
	// Draw the Logo
#if TSE_SUPPORT_NATIVE_RESOLUTION
	SetNativeResFromEdid ();		
#endif
	Status = GetGraphicsBitMapFromFV( &LogoFile, (VOID**)&ImageData, &ImageSize );
	MouseStop();// Stopping the mouse before drawing the Quiet boot logo. 
  	if ( !EFI_ERROR(Status) )
	{
        //No need for initializing CoordinateX and CoordinateY
        //because image will be cenetered and they will be ignored
        //anyways
        Attribute = EfiBadgingDisplayAttributeCenter;
		gAddBgrtResolutions = 1;
        Status = DrawImage( 
                        ImageData,
                        ImageSize,
                        (CO_ORD_ATTRIBUTE)Attribute,
                        CoordinateX,
                        CoordinateY,
                        AdjustSize,
                        &Width,
                        &Height
                        );
        AdjustSize = FALSE;
		if (EFI_SUCCESS != Status)
		{
			AddBgrtToAcpi = FALSE;			// Not Adding BGRT table to ACPI
		}
        //In case of gif animation not to clear the image data
        if (!GifImageFlag)
//cppcheck-suppress autovarInvalidDeallocation
	        MemFreePointer((VOID **)&ImageData);
	}

    //Locate Badging protocol Handles
	Status = gBS->LocateHandleBuffer(ByProtocol,&gEfiOEMBadgingProtocolGuid,NULL,&NoOfHandles,&Handles);

	if (!EFI_ERROR (Status))
	{
		if (!gAddBgrtResolutions)		//To support oem logo module. If logo.ffs not present from TSE then this wiil set the gAddBgrtResolutions.
		{
			gAddBgrtResolutions = 1;
		}

		// for each badging protocol
		for(HandleIndex=0; HandleIndex<NoOfHandles;HandleIndex++)
		{
			Badging = NULL;
			Instance = 0;
			gBS->HandleProtocol(Handles[HandleIndex],&gEfiOEMBadgingProtocolGuid,(VOID**)&Badging);
			if(Badging != NULL)
				LogoToDo = TRUE;

		    //Draw all Logo obtained from Badging protocol or FV
			while ( LogoToDo )
		    {
	            Status = Badging->GetImage (
	                            Badging,
	                            &Instance,
	                            &Format,
	                            &ImageData,
	                            &ImageSize,
	                            &Attribute,
	                            (UINTN*)&CoordinateX,
	                            (UINTN*)&CoordinateY
	                            );
	            if(EFI_ERROR (Status))
	            {
	                LogoToDo = FALSE;
	                break;
	            }
		        Status = DrawImage( 
		                        ImageData,
		                        ImageSize,
		                        (CO_ORD_ATTRIBUTE)Attribute,
		                        CoordinateX,
		                        CoordinateY,
		                        AdjustSize,
		                        &Width,
		                        &Height
		                        );
				if (EFI_SUCCESS != Status)			//Not Adding BGRT table to ACPI
				{
					AddBgrtToAcpi = FALSE;
				}
		        AdjustSize = FALSE;
		
	        //In case of gif animation not to clear the image data
	        if(!GifImageFlag)
//cppcheck-suppress autovarInvalidDeallocation
		        MemFreePointer((VOID **)&ImageData);
			}
	  	}
		if(NoOfHandles)
			gBS->FreePool(Handles);
	}
	gAddBgrtResolutions = 0;
	if (TRUE == AddBgrtToAcpi)
	{
		ContribBGRTTableToAcpi (GifImageFlag);
	}
	MouseInit();// Refreshing the mouse after drawing the Quiet boot logo.
	
	GetScreenResolution(&CurrentScreenresolutionX, &CurrentScreenresolutionY); // Getting QuietBoot resolution
	Status = gBS->LocateProtocol(&gEsaInterfacesForTseProtocolGuid, NULL,(void**) &gEsaInterfaceForTSE);
	if(!Status)
	{
		Status = gEsaInterfaceForTSE->EsaTseSetGetVariables (CURRSCREENRES_X, 1, 0, (UINTN*)&CurrentScreenresolutionX);
		Status = gEsaInterfaceForTSE->EsaTseSetGetVariables (CURRSCREENRES_Y, 1, 0, (UINTN*)&CurrentScreenresolutionY);
	}
	
#if	SETUP_PRINT_EVAL_MSG
    EvalText = HiiGetString( gHiiHandle, STRING_TOKEN(STR_EVAL_MSG));
    if ( EvalText != NULL ){
        EFI_GUID       AmiPostManagerProtocolGuid =  AMI_POST_MANAGER_PROTOCOL_GUID;
        AMI_POST_MANAGER_PROTOCOL    *AmiPostMgr = NULL;
        EFI_UGA_PIXEL ForeGround = {0xFF,0xFF,0xFF,0};
        EFI_UGA_PIXEL BackGround = {0,0,0,0};
            
        Status = gBS->LocateProtocol( (EFI_GUID *)&AmiPostManagerProtocolGuid,
                                                         (void*)NULL,
                                                         (void**)&AmiPostMgr );
        
        if (!EFI_ERROR (Status)) {
            AmiPostMgr->DisplayQuietBootMessage(EvalText, 0, 0, CA_AttributeLeftTop,
                                                    ForeGround, BackGround
                                                    );
        }
    }
//cppcheck-suppress autovarInvalidDeallocation
    MemFreePointer((VOID **) &EvalText);  
#endif

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ProcessConInAvailability
//
// Description:	This function is a hook called when TSE determines
//              that console is available. This function is available
//              as ELINK. In the generic implementation boot password
//              is prompted in this function.
//
// Input:		VOID
//
// Output:		BOOLEAN. Should return TRUE if the screen was used to
//              ask password; FALSE if the screen was not used to ask
//              password.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS InitEsaTseInterfaces (void);		
extern ESA_INTERFACES_FOR_TSE	*gEsaInterfaceForTSE;
extern UINTN gPostStatus;
extern EFI_GUID	gEsaInterfacesForTseProtocolGuid;
extern BOOLEAN GifImageFlag;    //flag to denote the gif animation
extern VOID StartGIFTimer();
extern VOID StopGIFTimer();
BOOLEAN ProcessConInAvailability(VOID)
{
	UINTN NoOfRetries;
	UINT32 PasswordInstalled = AMI_PASSWORD_NONE;
	UINTN Index;
	EFI_INPUT_KEY Key;
	BOOLEAN bScreenUsed = FALSE;
	EFI_TPL OldTpl;
#if SETUP_PRINT_EVAL_MSG || SETUP_PRINT_ENTER_SETUP_MSG
	CHAR16 *text = NULL;
#endif
	
	if (!gPostScreenMsg)							//ProcessConInAvailability needs protection against getting called twice
	{
#if SETUP_PRINT_EVAL_MSG
    //Print evaluation message here
    	text = HiiGetString( gHiiHandle, STRING_TOKEN(STR_EVAL_MSG));
    	if ( text != NULL )
			PostManagerDisplayPostMessage(text);
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer( (VOID **)&text );
#endif
#if SETUP_PRINT_ENTER_SETUP_MSG // new token to control Setup enter message display
		text = HiiGetString( gHiiHandle, STRING_TOKEN(STR_DEL_ENTER_SETUP) );
		if ( text != NULL )
			PostManagerDisplayPostMessage(text);
//cppcheck-suppress autovarInvalidDeallocation
		MemFreePointer( (VOID **)&text );
#endif
		gPostScreenMsg = TRUE;
	}
	
	// if gPasswordType is not AMI_PASSWORD_NONE, Already got the Password.
	// Don't Ask for Password if it is already entered. 
	if ( gPasswordType == AMI_PASSWORD_NONE )
	{	
		PasswordInstalled = PasswordCheckInstalled();
		NoOfRetries = 3;
		if(CheckSystemPasswordPolicy(PasswordInstalled))
		{
	    
	    	UINT32		PasswordType = 0;
	    	EFI_STATUS Status = EFI_SUCCESS;
	        bScreenUsed = TRUE;
	        
	        Status =	InitEsaTseInterfaces ();
			  
	        OldTpl = gBS->RaiseTPL (TPL_HIGH_LEVEL);
			gBS->RestoreTPL (TPL_APPLICATION);
 
	        if (!EFI_ERROR (Status))
			{	
				if(GifImageFlag)
    				StopGIFTimer();
					
	            CheckForKeyHook( (EFI_EVENT)NULL, NULL );
	    		PasswordType = gEsaInterfaceForTSE->CheckSystemPassword (AMI_PASSWORD_NONE, &NoOfRetries, NULL);
	    		gPasswordType = PasswordType; // setting the gPasswordType in Esa Boot Only.
	    		if(AMI_PASSWORD_NONE != PasswordType)
	    		    MouseInit();    		
	    	}
	    	else
	    	{
	    		PasswordType = CheckSystemPassword( AMI_PASSWORD_NONE, &NoOfRetries, NULL);
	    	}
	       
	        if(AMI_PASSWORD_NONE == PasswordType)
	        {
	            while(1)
	            {
	                //Patch
	                //Ctl-Alt-Del is not recognized by core unless a
	                //ReadKeyStroke is issued
	                gBS->WaitForEvent( 1, gST->ConIn->WaitForKey, &Index );
	                gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
	            }
            }
			gBS->RaiseTPL (TPL_HIGH_LEVEL);
			gBS->RestoreTPL (OldTpl);
			if(GifImageFlag)
		   		StartGIFTimer();

        }
    }
    return bScreenUsed;
}

VOID UpdatePasswordType(VOID)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINT32 PasswordInstalled = AMI_PASSWORD_NONE;
    
    Status =    InitEsaTseInterfaces ();
    if (!EFI_ERROR (Status))
#if TSE_BUILD > 0x1271  //For the backward compatibility checking for TSE build version, since EsaPasswordType wont be available in older version
        gEsaInterfaceForTSE->EsaTseSetGetVariables (EsaPasswordType, 0, 0, (UINTN *)&PasswordInstalled);
#else                   // In the case of older version using the enum value 14 directly.
        gEsaInterfaceForTSE->EsaTseSetGetVariables (14, 0, 0, (UINTN *)&PasswordInstalled);
#endif
    
    if(PasswordInstalled)
        gPasswordType = PasswordInstalled;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ProcessEnterSetup
//
// Description:	This function is a hook called when TSE determines
//              that SETUP utility has to be displayed. This function
//              is available as ELINK. In the generic implementation
//              setup password is prompted in this function.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ProcessEnterSetup(VOID)
{
    UINTN NoOfRetries;
    UINT32 PasswordInstalled = AMI_PASSWORD_NONE;
    UINTN Index;
    EFI_INPUT_KEY Key;

    if ( gPasswordType == AMI_PASSWORD_NONE )
    {

      	PasswordInstalled = PasswordCheckInstalled();

        if ( !( PasswordInstalled & AMI_PASSWORD_ADMIN ) )
        {
            SetPasswordType( AMI_PASSWORD_ADMIN );
        }
        else
        {
	    	EFI_STATUS Status = EFI_SUCCESS;
	    	UINT32		PasswordType = 0;

            NoOfRetries = 3;

            Status =	InitEsaTseInterfaces ();
    	
	    	if (!EFI_ERROR (Status))
	    	{
	    		PasswordType = gEsaInterfaceForTSE->CheckSystemPassword (AMI_PASSWORD_USER, &NoOfRetries, NULL);
				gPasswordType = PasswordType; // setting the gPasswordType in Esa Boot Only.
	    	}
	    	else
	    	{
	    		PasswordType = CheckSystemPassword (AMI_PASSWORD_USER, &NoOfRetries, NULL);
	    	}
            if(AMI_PASSWORD_NONE == PasswordType)
            {
                while(1)
                {
                    //Patch
                    //Ctl-Alt-Del is not recognized by core unless a
                    //ReadKeyStroke is issued
                    gBS->WaitForEvent( 1, gST->ConIn->WaitForKey, &Index );
                    gST->ConIn->ReadKeyStroke( gST->ConIn, &Key );
                }
            }
        }
    }
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ProcessEnterSetup
//
// Description:	This function is a hook called when TSE determines
//              that it has to load the boot options in the boot
//              order. This function is available as ELINK. In the
//              generic implementation this function is empty. OEM
//              may decide to prompt for boot password in this
//              function.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ProcessProceedToBoot(VOID)
{
    if(IsDefaultConditionalExpression())
    {
        EFI_GUID gDefaultsEvaluateExpressionGuid = TSE_DEFAULTS_EVENT_GUID;
       EfiLibNamedEventSignal(&gDefaultsEvaluateExpressionGuid); 
    }
}

#ifdef TSE_FOR_APTIO_4_50
// Definitions of keys are different in Alaska and Tiano. So for
// Alaska define Tiano key definitions.

#define CharIsUpper(c) ((c >= L'A') && (c <= L'Z'))
#define CharIsLower(c) ((c >= L'a') && (c <= L'z'))
#define CharIsAlpha(c) (CharIsUpper(c) || CharIsLower(c)) 
#define CharIsNumeric(c) ((c >= L'0') && (c <= L'9'))

#define CHAR_NULL             0x0000
#define CHAR_BACKSPACE        0x0008
#define CHAR_TAB              0x0009
#define CHAR_LINEFEED         0x000A
#define CHAR_CARRIAGE_RETURN  0x000D

#endif

typedef struct {
	UINT8 CtrlAction;
	CHAR16 UnicodeChar;
	UINT16 ScanCode;
	UINT32 KeyShiftState;
}	USER_CONTROL_KEY_DATA;

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	GetKeySelection
//
// Description: Function to validate the selected key based the key data.
//
// Input:		UserCtrlKeyData: User initialized data for the key 
//					Key: Key provided by SimpleTextIn protocol
//					KeyCodeProtocolSupport: flag to verify KeyShiftState.
//
// Output:		TRUE/FALSE
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN GetKeySelection(USER_CONTROL_KEY_DATA UserCtrlKeyData, AMI_EFI_KEY_DATA AmiKey, BOOLEAN KeyCodeProtocolSupport)
{

	if (KeyCodeProtocolSupport)
	{ 
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
		/// validate the key including KeyShiftState.
		if ((TSE_CHECK_SHIFTSTATE(AmiKey.KeyState.KeyShiftState, UserCtrlKeyData.KeyShiftState) )&&
			(AmiKey.Key.UnicodeChar == UserCtrlKeyData.UnicodeChar ) && 
			(AmiKey.Key.ScanCode == UserCtrlKeyData.ScanCode ) )
		{
			return 1;
		}
#endif
	}
	/// validate the key without KeyShiftState
	else if( (AmiKey.Key.UnicodeChar == UserCtrlKeyData.UnicodeChar ) && 
		 		(AmiKey.Key.ScanCode == UserCtrlKeyData.ScanCode ) )
	{
		return 1;		
	}
	return 0;	

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	MapControlKeys
//
// Description:	This function is a hook called inside setup utility
//              to determine the action to be taken for a particular
//              key press. This function is available as ELINK. OEMs
//              may choose to have a different action or a different
//              key. With this function OEMs can change key mappings
//              for the controls in the setup utility. Post hot keys
//              and Setup utility hot keys are out of this functions
//              scope.
//
// Input:		Key: Key provided by SimpleTextIn protocol
//
// Output:		CONTROL_ACTION: enumeration defined in commonoem.h.
//              Input EFI_INPUT_KEY has to mapped to one of the
//              enumerations in CONTROL_ACTION.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
USER_CONTROL_KEY_DATA	gUserCtrlKeyData[]= { CONTROL_KEY_MAP_LIST };
CONTROL_ACTION MapControlKeys(AMI_EFI_KEY_DATA key)
{
	UINT8 CtrlCnt=0;
	UINT32 UserCtrlKeyCount=0;
	UserCtrlKeyCount = ( sizeof(gUserCtrlKeyData) / sizeof(USER_CONTROL_KEY_DATA));


#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
	///To get the selected key data with shiftstate using Keycode protocol. 
	for( CtrlCnt=0; CtrlCnt<UserCtrlKeyCount; CtrlCnt++ )
	{
		if( GetKeySelection (gUserCtrlKeyData[CtrlCnt], key, 1) )		
		{
	        return gUserCtrlKeyData[CtrlCnt].CtrlAction;
		}
	}
#else
    ///To get the selected key data without shiftstate 
	for( CtrlCnt=0; CtrlCnt<UserCtrlKeyCount; CtrlCnt++ )
	{
		if( GetKeySelection (gUserCtrlKeyData[CtrlCnt], key, 0) )		
		{
	        return gUserCtrlKeyData[CtrlCnt].CtrlAction;
		}
	}
#endif    

	
 	if( CharIsAlpha(key.Key.UnicodeChar) ) 
        return ControlActionAlpha;
	if( CharIsNumeric(key.Key.UnicodeChar) )
        return ControlActionNumeric;

    return ControlActionUnknown;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SupportOSIndication
//
// Description:	Adds OSIndication support
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
#define EFI_OS_INDICATIONS_BOOT_TO_FW_UI	0x0000000000000001
VOID SupportOSIndication (VOID)
{
	EFI_STATUS 	Status = EFI_SUCCESS;
	EFI_GUID 	EfiGlobalVariableGuid = EFI_GLOBAL_VARIABLE;
	UINT64 		OsIndicationsSupported = EFI_OS_INDICATIONS_BOOT_TO_FW_UI;
	UINT64 		OsIndications = 0;
	UINTN 		DataSize = sizeof (UINT64);
	UINT32 		Attributes = 0;
	UINT32      OsIndicationsSupportAttributes = EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
	UINT32 		BootFlow = BOOT_FLOW_CONDITION_FIRST_BOOT;
	EFI_GUID 	BootFlowGuid = BOOT_FLOW_VARIABLE_GUID;
	
	Status = pRS->GetVariable (L"OsIndicationsSupported",
						&EfiGlobalVariableGuid,
						&(OsIndicationsSupportAttributes),
						&DataSize,
						(VOID *)&OsIndicationsSupported);
	if(!EFI_ERROR (Status) && DataSize)
	{
		OsIndicationsSupported = OsIndicationsSupported|EFI_OS_INDICATIONS_BOOT_TO_FW_UI;
	}
	Status = pRS->SetVariable (L"OsIndicationsSupported", &EfiGlobalVariableGuid, OsIndicationsSupportAttributes, DataSize, (VOID *)&OsIndicationsSupported);
	if (!EFI_ERROR (Status))
	{
		DataSize = sizeof (UINT64);
		Status = pRS->GetVariable (L"OsIndications", &EfiGlobalVariableGuid, &Attributes, &DataSize, (VOID *)&OsIndications);
		if (!EFI_ERROR (Status))
		{
			if (OsIndications & EFI_OS_INDICATIONS_BOOT_TO_FW_UI)
			{
				Status = pRS->SetVariable (L"BootFlow", 
								&BootFlowGuid, 
								EFI_VARIABLE_BOOTSERVICE_ACCESS,
								sizeof (BootFlow),
								&BootFlow);
				OsIndications = OsIndications & (~EFI_OS_INDICATIONS_BOOT_TO_FW_UI);
				Status = pRS->SetVariable (L"OsIndications", &EfiGlobalVariableGuid, Attributes, DataSize, (VOID *)&OsIndications);
			}
		}
	}
}

VOID SetPostScreenScrollArea(UINTN TopRow, UINTN TopCol, UINTN BottomRow, UINTN BottomCol);
VOID ConfigPostScrollArea(VOID)
{
	UINTN X[]= TSE_POSTSCREEN_SCROLL_AREA;
	SetPostScreenScrollArea(X[0],X[1],X[2],X[3]);
}

#if TSE_BUILD_AS_APPLICATION
extern UINTN 		gArgCount;
extern 	CHAR16 	**gArgv;
UINTN atoi_base (CHAR16 *string, UINT8 base);
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	MinisetupDriverEntryHook
//
// Description:	This function is a hook called at the end of TSE
//              driver entry. This function is available as ELINK.
//              In the generic implementation TSE installs Key
//              monitoring protocol. OEMs may choose to do additional
//              logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID StyleOverRideComponent(VOID);
extern UINT16 gDbgPrint;
VOID MinisetupDriverEntryHook(VOID)
{
#if TSE_DEBUG_MESSAGES
    EFI_STATUS 	Status;
    EFI_GUID    guidDbgPrint = TSE_DEBUG_MESSAGES_GUID; 
    UINTN dbgVarSize = sizeof(gDbgPrint); 
    UINT16 FeatureBit ;
    
#endif

#if SETUP_SUPPORT_KEY_MONITORING
    InstallKeyMonProtocol();
#endif
	StyleOverRideComponent();
	ConfigPostScrollArea();

#if TSE_DEBUG_MESSAGES
           
    Status = pRS->GetVariable(
		L"TseDebugPrint",
		&guidDbgPrint,
		NULL,
		&dbgVarSize,
		&FeatureBit) ;

    if(!EFI_ERROR( Status ) )
		gDbgPrint = FeatureBit ;
#if TSE_BUILD_AS_APPLICATION
    if (1 == gArgCount)
    {
	    gDbgPrint = 0;
    }
    else
    {
	    gDbgPrint = (UINT16)atoi_base (gArgv [1], 10);
    }
#endif    
#endif
#if OSIndication_SUPPORT
	SupportOSIndication ();
#endif
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	PostManagerHandShakeHook
//
// Description:	This function is a hook called at the begining of the
//              PostManagerHandShake protocol function. This function
//              is available as ELINK. In the generic implementation
//              TSE gets keys from key monitor filter. OEMs may choose
//              to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID PostManagerHandShakeHook(VOID)
{
#if SETUP_SUPPORT_KEY_MONITORING
    GetKeysFromKeyMonFilter();
#endif
}
    
extern UINT32 gBootFlow;
extern EFI_GUID _gBootFlowGuid;

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	PrintEnterBBSPopupMessage
//
// Description: Displays STR_ACK_BBS_POPUP message in screen	
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID PrintEnterBBSPopupMessage ()
{
    if(gEnterBoot != TRUE) // Print the "Entering Boot" message only once
    {
#if SETUP_PRINT_ENTER_BBSPOPUP_MSG
        CHAR16 *text = NULL;

        //Print Entering Boot Menu here
        text = HiiGetString( gHiiHandle, STRING_TOKEN(STR_ACK_BBS_POPUP) );
        if ( text != NULL )
            PostManagerDisplayPostMessage(text);
//cppcheck-suppress autovarInvalidDeallocation
        MemFreePointer( (VOID **)&text );
#endif
        gEnterBoot = TRUE;
    }
}

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
BOOLEAN CheckOEMKey(AMI_EFI_KEY_DATA* AmiKey, UINT16 UnicodeCharSDL, UINT16 ScanCodeSDL,
                EFI_KEY EfiKeySDL, UINT32 ShiftStateSDL, EFI_KEY_TOGGLE_STATE ToggleStateSDL)
{
    BOOLEAN bRet = FALSE;
    BOOLEAN bKeyMatch = FALSE;
    BOOLEAN bShiftStateMatch = FALSE;
    BOOLEAN bToggleStateMatch = FALSE;
    
     if ( ( ((AmiKey->Key.UnicodeChar == UnicodeCharSDL)&&(UnicodeCharSDL != 0))
		|| ((AmiKey->Key.ScanCode == ScanCodeSDL)&&(ScanCodeSDL!=0)) )
        ^((AmiKey->EfiKey == EfiKeySDL)&&(EfiKeySDL != 0)) )    
        bKeyMatch = TRUE;

    if (AmiKey->KeyState.KeyShiftState & SHIFT_STATE_VALID)
    {
        bShiftStateMatch = CheckAdvShiftState(AmiKey->KeyState.KeyShiftState, ShiftStateSDL);   
  
    }
    //find if the toggle key is valid and matching
    if (!(ToggleStateSDL & TOGGLE_STATE_VALID))//we don't have to check
        bToggleStateMatch = TRUE; 
    else if (AmiKey->KeyState.KeyToggleState & TOGGLE_STATE_VALID)
    {
        if( ((AmiKey->KeyState.KeyToggleState &(~TOGGLE_STATE_VALID)) & ToggleStateSDL)
            || ((AmiKey->KeyState.KeyToggleState == TOGGLE_STATE_VALID) 
                  && (ToggleStateSDL == TOGGLE_STATE_VALID)) )
            bToggleStateMatch = TRUE;
    }
    
    bRet = (bKeyMatch && bShiftStateMatch && bToggleStateMatch) ? TRUE : FALSE;

    return bRet;   
}
#else
BOOLEAN CheckOEMKey(AMI_EFI_KEY_DATA* AmiKey, UINT16 UnicodeCharSDL, UINT16 ScanCodeSDL)
{
    if ( ( AmiKey->Key.UnicodeChar == UnicodeCharSDL ) 
        && ( AmiKey->Key.ScanCode == ScanCodeSDL ) )
        return TRUE;
    else 
        return FALSE;
}
#endif

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	PrintEnterSetupMessage
//
// Description: Displays STR_ACK_ENTER_SETUP message in screen	
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
void PrintEnterSetupMessage()
{
   	if(gEnterSetup != TRUE) // To print the "Entering setup" message only once
	{
#if SETUP_PRINT_ENTER_SETUP_MSG	//new token to control Setup enter message display
		CHAR16 *text = NULL;

	        //Print Entering setup here
		text = HiiGetString( gHiiHandle, STRING_TOKEN(STR_ACK_ENTER_SETUP) );
		if ( text != NULL )
				PostManagerDisplayPostMessage(text);
//cppcheck-suppress autovarInvalidDeallocation
	    		MemFreePointer( (VOID **)&text );
#endif
		gEnterSetup = TRUE;
	}
}



//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CheckOEMKeyCallback
//
// Description:	This function to check OEMKey is consumed by any of the modules that
//				has child elink to OEM_KEY_CALLBACK_LIST. If it wants to handle the key
//				It can return success and callback funciton. The callback function will be 
//				called in Bootflowentry.
//
// Input:		AMI_EFI_KEY_DATA
//
// Output:		BOOLEAN 
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

BOOLEAN CheckOEMKeyCallback(AMI_EFI_KEY_DATA* AmiKey)
{
	UINT32 ShiftState = 0;
	VOID *CallbackFunction=NULL;
	UINTN i;
	BOOT_FLOW *bootFlowPtr;

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
	ShiftState = AmiKey->KeyState.KeyShiftState;
#endif
	for( i=0;OemKeyCheckFnList[i];i++)
	{
		if(OemKeyCheckFnList[i](AmiKey->Key.UnicodeChar, AmiKey->Key.ScanCode, ShiftState, &CallbackFunction))
		{
			// OEMKey Claimed 
			if(CallbackFunction != NULL)
			{
				bootFlowPtr = gBootFlowTable;
				for ( bootFlowPtr = gBootFlowTable;
					bootFlowPtr->Condition != BOOT_FLOW_CONDITION_NULL; bootFlowPtr++ )
				{
					if(bootFlowPtr->Condition == BOOT_FLOW_CONDITION_OEM_KEY_CALLBACK)
					{
						// Update the OEM Key Callback function.
						bootFlowPtr->CallbackFunction = (BOOT_FLOW_CALLBACK)(UINTN)CallbackFunction;
						return TRUE;
					}
				}
			}
		}
	}

	return FALSE;
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CheckForKey
//
// Description:	This function is a hook called to perform specific
//              action for a POST hot key. This function is called
//              periodically. This function is available as ELINK.
//
// Input:		Event: Timer event.
//              Context: Event context; always NULL
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID CheckForKey (EFI_EVENT Event, VOID *Context)
{
	EFI_STATUS Status;
    AMI_EFI_KEY_DATA AmiKey;

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
	AMI_EFI_KEY_DATA KeyFlush;
	EFI_STATUS StatusFlush;
    AMI_EFIKEYCODE_PROTOCOL *pKeyCodeProtocol;

    Status = gBS->HandleProtocol(gST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
        if (EFI_ERROR(Status)) return;
#endif  

	if ( gST->ConIn == NULL )
		return;

    if ( gEnterSetup || gBootFlow )
	{
        return;
	}
	do
	{
#if SETUP_SUPPORT_KEY_MONITORING
        if(gLegacyKeys)
        {
            if(gLegacyKeys & SETUP_ENTRY_KEY_BIT)
                PrintEnterSetupMessage();
#if SETUP_BBS_POPUP_ENABLE
            else if (gLegacyKeys & POPUP_ENTRY_KEY_BIT) {
                PrintEnterBBSPopupMessage ();
                gBootFlow = BOOT_FLOW_CONDITION_BBS_POPUP;
            }
#endif
#if SETUP_OEM_KEY1_ENABLE
            else if (gLegacyKeys & OEM_KEY1_BIT)
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY1;
#endif
#if SETUP_OEM_KEY2_ENABLE
            else if (gLegacyKeys & OEM_KEY2_BIT)
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY2;
#endif
#if SETUP_OEM_KEY3_ENABLE
            else if (gLegacyKeys & OEM_KEY3_BIT)
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY3;
#endif
#if SETUP_OEM_KEY4_ENABLE
            else if (gLegacyKeys & OEM_KEY4_BIT)
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY4;
#endif
         }
#endif
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
		Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, &AmiKey );

        // If it Partial Key make the Status as Error to ignore 
        // the Partial Key.
		if((AmiKey.KeyState.KeyToggleState & KEY_STATE_EXPOSED) ==  KEY_STATE_EXPOSED)			// Ignoring Partial keys
			if( (!EFI_ERROR( Status )) && (AmiKey.Key.ScanCode==0) && (AmiKey.Key.UnicodeChar==0))
				Status = EFI_NOT_READY;

		if ( ! EFI_ERROR( Status ) )
		{
			do
			{
				StatusFlush = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, &KeyFlush );
                // If it Partial Key make the Status as Error to ignore 
                // the Partial Key.
				if((KeyFlush.KeyState.KeyToggleState & KEY_STATE_EXPOSED) ==  KEY_STATE_EXPOSED)			// Ignoring Partial keys
					if( (!EFI_ERROR( Status )) && (KeyFlush.Key.ScanCode==0) && (KeyFlush.Key.UnicodeChar==0))
						break;
			} while ( ! EFI_ERROR( StatusFlush ) );
	}

#else
         Status = gST->ConIn->ReadKeyStroke( gST->ConIn, &AmiKey.Key );
#endif

		if ( ! EFI_ERROR( Status ))
		{
			if(
				( (SETUP_ENTRY_UNICODE	== AmiKey.Key.UnicodeChar)
				&&(SETUP_ENTRY_SCAN	== AmiKey.Key.ScanCode)
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
				&& (CheckAdvShiftState (AmiKey.KeyState.KeyShiftState, SETUP_ENTRY_SHIFT_STATE))
#endif
				)
#if SETUP_ALT_ENTRY_ENABLE 
				|| ( (SETUP_ALT_ENTRY_UNICODE == AmiKey.Key.UnicodeChar)
				&&  (SETUP_ALT_ENTRY_SCAN == AmiKey.Key.ScanCode)
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL				
				&& (CheckAdvShiftState(AmiKey.KeyState.KeyShiftState, SETUP_ALT_ENTRY_SHIFT_STATE))
#endif	    
				)
#endif   
	           )
			{
				CheckandDeactivateSoftkbd();// Check and Deactivate if softkbd present
				PrintEnterSetupMessage();
			}

#if SETUP_BBS_POPUP_ENABLE
	        else if ( (AmiKey.Key.UnicodeChar == POPUP_MENU_ENTRY_UNICODE) 
             && (AmiKey.Key.ScanCode == POPUP_MENU_ENTRY_SCAN)
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
#ifdef POPUP_MENU_ENTRY_SHIFT_STATE
			 && (CheckAdvShiftState (AmiKey.KeyState.KeyShiftState, POPUP_MENU_ENTRY_SHIFT_STATE))
#endif
#endif
			)
			{
				CheckandDeactivateSoftkbd();// Check and Deactivate if softkbd present
				PrintEnterBBSPopupMessage ();
				gBootFlow = BOOT_FLOW_CONDITION_BBS_POPUP;
			}
#endif

	        else if (CheckforHotKey (AmiKey))       // checking for hot boot keys
            {
                gBootFlow = BOOT_FLOW_HOTKEY_BOOT;
            } 


#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
#if SETUP_OEM_KEY1_ENABLE
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY1_UNICODE, SETUP_OEM_KEY1_SCAN,
                     SETUP_OEM_KEY1_EFIKEY, SETUP_OEM_KEY1_SHIFT, SETUP_OEM_KEY1_TOGGLE))
   				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY1;
#endif

#if SETUP_OEM_KEY2_ENABLE
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY2_UNICODE, SETUP_OEM_KEY2_SCAN,
                     SETUP_OEM_KEY2_EFIKEY, SETUP_OEM_KEY2_SHIFT, SETUP_OEM_KEY2_TOGGLE))
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY2;
#endif

#if SETUP_OEM_KEY3_ENABLE
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY3_UNICODE, SETUP_OEM_KEY3_SCAN,
                     SETUP_OEM_KEY3_EFIKEY, SETUP_OEM_KEY3_SHIFT, SETUP_OEM_KEY3_TOGGLE))
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY3;
#endif

#if SETUP_OEM_KEY4_ENABLE
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY4_UNICODE, SETUP_OEM_KEY4_SCAN,
                     SETUP_OEM_KEY4_EFIKEY, SETUP_OEM_KEY4_SHIFT, SETUP_OEM_KEY4_TOGGLE))
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY4;
#endif

#else // if no TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
#if SETUP_OEM_KEY1_ENABLE
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY1_UNICODE, SETUP_OEM_KEY1_SCAN))
    				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY1;
#endif

#if SETUP_OEM_KEY2_ENABLE
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY2_UNICODE, SETUP_OEM_KEY2_SCAN))
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY2;
#endif

#if SETUP_OEM_KEY3_ENABLE 
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY3_UNICODE, SETUP_OEM_KEY3_SCAN))
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY3;
#endif

#if SETUP_OEM_KEY4_ENABLE
			else if (CheckOEMKey(&AmiKey, SETUP_OEM_KEY4_UNICODE, SETUP_OEM_KEY4_SCAN))
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY4;
#endif
#endif
			else if (CheckOEMKeyCallback(&AmiKey) )
				gBootFlow = BOOT_FLOW_CONDITION_OEM_KEY_CALLBACK;
#ifndef STANDALONE_APPLICATION
			else if ( ( AmiKey.Key.UnicodeChar == SETUP_TOGGLE_KEY_UNICODE ) 
                && ( AmiKey.Key.ScanCode == SETUP_TOGGLE_KEY_SCANCODE) )
			{
				if ( gQuietBoot )
				{
					gQuietBoot = FALSE;
					MouseStop();// Stopping the mouse before cleanuplogo when TAB key pressed
					CleanUpLogo();
					SwitchToPostScreenHook();// SwitchToPostScreenHook
					InitPostScreen();
				}
			}
#endif
		}
	} while ( ! EFI_ERROR( Status ) );

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	BeforeLegacyBootLaunch
//
// Description:	This function is a hook called before launching
//              legacy boot option. This function is available as
//              ELINK. In the generic implementation this function is
//              empty. OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID BeforeLegacyBootLaunch(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	AfterLegacyBootLaunch
//
// Description:	This function is a hook called after launching
//              legacy boot option. This function is available as
//              ELINK. In the generic implementation this function is
//              empty. OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID AfterLegacyBootLaunch(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	BeforeEfiBootLaunch
//
// Description:	This function is a hook called before launching EFI
//              boot option. This function is available as ELINK. In
//              the generic implementation this function is empty.
//              OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID StopClickEvent(VOID);
VOID MouseDestroy(VOID);
VOID BeforeEfiBootLaunch(VOID)
{
	StopClickEvent();// Mouse and SoftKbd does not work after displaying "No option to boot to" in POST
	MouseDestroy();

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	AfterEfiBootLaunch
//
// Description:	This function is a hook called after launching EFI
//              boot option. This function is available as ELINK. In
//              the generic implementation this function is empty.
//              OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID AfterEfiBootLaunch(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SavedConfigChanges
//
// Description:	This function is a hook called after setup utility
//              saves changes based on user input. This function is
//              available as ELINK. In the generic implementation
//              this function is empty. OEMs may choose to do
//              additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID SavedConfigChanges(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LoadedConfigDefaults
//
// Description:	This function is a hook called after setup utility
//              loaded config defaults based on user input. This
//              function is available as ELINK. In the generic
//              implementation this function is empty. OEMs may
//              choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID LoadedConfigDefaults(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	TimeOutLoopHook
//
// Description:	This function is a hook called in every iteration
//              (not every second) while TSE is waiting for POST time
//              out. This function is available as ELINK. In the generic
//              implementation this function is empty. OEMs may
//              choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID TimeOutLoopHook(VOID)
{
}


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	PasswordEncode
//
// Description:	This function is a hook called when user entered
//              password has to be encoded. This function is
//              available as ELINK. OEMs may choose to use different
//              encryption logic here.
//
// Input:		Password : Password array to be encrypted. Encryped
//              password is returned in the same array.
//              MaxSize : Max size of Password
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
/*VOID PasswordEncodeLocal (CHAR16 *, UINTN);
VOID PasswordEncode (CHAR16 *Password, UINTN MaxSize)
{
   PasswordEncodeLocal (Password, MaxSize);
}*/

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SetControlColors
//
// Description:	This function is a hook called when colour of a
//              control has to be decided. This function is available
//              as ELINK. OEMs may choose to use different colour
//              combination.
//
// Input:		BGColor: Back ground colour
//              FGColor: Fore ground colour
//              SecBGColor: Secondary back ground colour used for
//              time, date and menu
//              SecFGColor: Secondary fore ground colour used for
//              time, date and menu
//              SelBGColor: Selected back ground colour
//              SelFGColor: Selected fore ground colour
//              NSelBGColor: Not selected back ground colour
//              NSelFGColor: Not selected fore ground colour
//              LabelBGColor: Label back ground colour
//              LabelFGColor: Label fore ground colour
//              NSelLabelFGColor: Not selected label fore ground
//              EditBGColor: Edit box back ground
//              EditFGColor: Edit box fore ground
//              PopupFGColor: Popup fore ground
//              PopupBGColor: Popup back ground
//
// Output:		EFI_STATUS: always EFI_SUCCESS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS SetControlColors(UINT8 *BGColor, UINT8 *FGColor, UINT8 *SecBGColor, UINT8 *SecFGColor, 
								 UINT8 *SelBGColor, UINT8 *SelFGColor, UINT8 *NSelBGColor, UINT8 *NSelFGColor,
								 UINT8 *LabelBGColor, UINT8 *LabelFGColor,UINT8 *NSelLabelFGColor, UINT8 *EditBGColor, UINT8 *EditFGColor,
								 UINT8 *PopupFGColor, UINT8 *PopupBGColor)
{
	return EFI_SUCCESS;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	InvalidActionHook
//
// Description:	This function is the hook call the appropriate InvalidActions function.
//				OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID InvalidActionHook(VOID)
{
	/// Call the Invalid action function (Ex: Beep )
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LoadedUserDefaults
//
// Description:	This function is a hook called after setup utility
//              loaded user defaults based on user input. This
//              function is available as ELINK. In the generic
//              implementation this function is empty. OEMs may
//              choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID LoadedUserDefaults(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LoadedBuildDefaults
//
// Description:	This function is a hook called after setup utility
//              loaded Oem defaults based on user input. This
//              function is available as ELINK. In the generic
//              implementation this function is empty. OEMs may
//              choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID LoadedBuildDefaults(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LoadedPreviousValues
//
// Description:	This function is a hook called after setup utility
//              loaded previously saved values based on user input. This
//              function is available as ELINK. In the generic
//              implementation this function is empty. OEMs may
//              choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID LoadedPreviousValues(VOID)
{
	//UpdateControlStatus(TRUE);
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SetupConfigModified
//
// Description:	This function is a hook called after some control 
//				modified in the setup utility by user. This
//              function is available as ELINK. In the generic
//              implementation this function is empty. OEMs may
//              choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID SetupConfigModified(VOID)
{
	//UpdateControlStatus(TRUE);
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	PageItemFocus
//
// Description:	This function is a hook called whenever a user navigates to a new page causing a complete page redraw.
//				This function is available as ELINK. OEMs may use this hook to set item focus. 
//				The default behavior sets focus to the previously focused page item. 
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID PageItemFocus(VOID)
{
///  	StylePageItemFocus();
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SubPageItemFocus
//
// Description:	This function is a hook called whenever a user returns (or navigates back) from a submenu page causing a complete page redraw.
//				This function is available as ELINK. OEMs may use this hook to set item focus. 
//				The default behavior sets focus to the previously focused page item. 
//
// Input:		VOID
//				
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID SubPageItemFocus(VOID)
{
/// 	StyleSubPageItemFocus();
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	LoadSetupDefaults
//
// Description:	This function is a hook called when user loads the manufacturing
//              or optimal defaults. This function is
//              available as ELINK. OEMs may override the function and  
//              decide the policy.
//
// Input:		defaults : (NVRAM_VARIABLE *)optimal or manufacturing
//              data : Messagebox
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID LoadSetupDefaults (VOID *defaults, UINTN data )
{

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SetupConfigModified
//
// Description:	This function is a hook called after some control 
//				modified in the setup utility by user. This
//              function is available as ELINK. In the generic
//              implementation this function is empty. OEMs may
//              choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID PreSystemResetHook(VOID)
{
	///to have the oem customizations just before resetting
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	MapControlMouseAction
//
// Description:	This function is a hook called inside setup utility
//              to determine the action to be taken for a particular
//              Mouse Click. This function is available as ELINK. OEMs
//              may choose to have a different action or a different
//              mouse click. 
//
// Input:		MOUSE_INFO *pMouseInfo
//
// Output:		CONTROL_ACTION: enumeration defined in commonoem.h.
//              Input EFI_INPUT_KEY has to mapped to one of the
//              enumerations in CONTROL_ACTION.
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
CONTROL_ACTION MapControlMouseAction(VOID *pMouseInfo)
{
    return ControlActionUnknown;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ProcessProceedToBootNow
//
// Description:	This function is a hook called when Boots from 
//				BBS popup or Bootoverride page. 
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ProcessProceedToBootNow(VOID)
{
    if(IsDefaultConditionalExpression())
    {
        EFI_GUID gDefaultsEvaluateExpressionGuid = TSE_DEFAULTS_EVENT_GUID;
        EfiLibNamedEventSignal(&gDefaultsEvaluateExpressionGuid); 
    }
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ProcessConOutAvailable
//
// Description:	This function is a hook called when TSE determines
//              that console out is available. This function is available
//              as ELINK. 
//
// Input:		VOID
//
// Output:		VOID	
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ProcessConOutAvailable(VOID)
{
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	ProcessUIInitHook
//
// Description:	This function is a hook called just before creating
//		the setup application for oem customizations. This function is
// 		available as ELINK. In the generic implementation this function
//		is empty. OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID ProcessUIInitHook(VOID)
{

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	AfterInitPostScreen
//
// Description:	This function is a hook called After post screen is initilzed.
//      This function is available as ELINK. In the generic implementation this function
//		is empty. OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID AfterInitPostScreen(VOID)
{

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	CheckForClick
//
// Description:	This function is a hook called to perform specific
//              action for a POST hot key. This function is called
//              periodically. This function is available as ELINK.
//
// Input:		Event: Timer event.
//              Context: Event context; always NULL
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
BOOLEAN TSEMouseIgnoreMouseActionHook(VOID);
VOID TSEStringReadLoopEntryHook(VOID);
VOID StopClickEvent(VOID);
VOID CheckForClick (EFI_EVENT Event, VOID *Context)
{
#if MINISETUP_MOUSE_SUPPORT
	INT32 Button_Status=0;
	
	if(TSEMouseIgnoreMouseActionHook())
	{
		return;// Check for softkbd, if present return
	}
     if(TSEMouse!=NULL)
     {
	    TSEMouse->MousePoll(TSEMouse);
	  	TSEMouse->GetButtonStatus(TSEMouse,&Button_Status);
		if(((Button_Status == TSEMOUSE_RIGHT_CLICK)||(Button_Status == TSEMOUSE_LEFT_DCLICK)||(Button_Status == TSEMOUSE_LEFT_CLICK))&&(!TSEMouseIgnoreMouseActionHook()))
		{
			TSEStringReadLoopEntryHook();
			StopClickEvent();
		}

     }
#endif

}

// SwitchToPostScreenHook Start
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SwitchToPostScreen
//
// Description:	This function is a hook called during SwitchToPostScreen post.
//      				This function is available as ELINK. In the generic implementation this function
//						is empty. OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID SwitchToPostScreen(VOID)
{

}
//SwitchToPostScreenHook Ends

BOOLEAN IsTseBuild()
{
    BOOLEAN   TseBuildStatus = TRUE;
#ifndef BUILD_FOR_ESA
    TseBuildStatus = TRUE;
#else
    TseBuildStatus = FALSE;
#endif
    return TseBuildStatus;
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	SetupEntryHook
//
// Description:	This function is a hook called during SetupEntryHook post.
//      				This function is available as ELINK. In the generic implementation this function
//						is empty. OEMs may choose to do additional logic here.
//
// Input:		VOID
//
// Output:		VOID
//
//---------------
BOOLEAN DefaultEntryStatus()
{
	return FALSE;
}
////////////////////ESA BootOnly porting starts///////////////////////
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	OemKey1Hook
//
// Description:	This function is a hook called when user activates
//              configurable post hot key 1. This function is
//              available as ELINK. Generic implementation is empty.
//              OEMs may choose to use different logic here.
//
// Input:		bootFlowPtr: Boot flow entry that triggered this call
//
// Output:		always EFI_SUCCESS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS	OemKey1Hook ( BOOT_FLOW *bootFlowPtr )
{
	EFI_STATUS Status = EFI_SUCCESS;
	//
	// TODO:: Add hook

	return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	OemKey2Hook
//
// Description:	This function is a hook called when user activates
//              configurable post hot key 2. This function is
//              available as ELINK. Generic implementation is empty.
//              OEMs may choose to use different logic here.
//
// Input:		bootFlowPtr: Boot flow entry that triggered this call
//
// Output:		always EFI_SUCCESS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS	OemKey2Hook ( BOOT_FLOW *bootFlowPtr )
{
	EFI_STATUS Status = EFI_SUCCESS;
	//
	// TODO:: Add hook

	return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	OemKey3Hook
//
// Description:	This function is a hook called when user activates
//              configurable post hot key 3. This function is
//              available as ELINK. Generic implementation is empty.
//              OEMs may choose to use different logic here.
//
// Input:		bootFlowPtr: Boot flow entry that triggered this call
//
// Output:		always EFI_SUCCESS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS	OemKey3Hook ( BOOT_FLOW *bootFlowPtr )
{
	EFI_STATUS Status = EFI_SUCCESS;
	//
	// TODO:: Add hook

	return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:	OemKey4Hook
//
// Description:	This function is a hook called when user activates
//              configurable post hot key 4. This function is
//              available as ELINK. Generic implementation is empty.
//              OEMs may choose to use different logic here.
//
// Input:		bootFlowPtr: Boot flow entry that triggered this call
//
// Output:		always EFI_SUCCESS
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS	OemKey4Hook ( BOOT_FLOW *bootFlowPtr )
{
	EFI_STATUS Status = EFI_SUCCESS;
	//
	// TODO:: Add hook

	return Status;
}

/**
    This function is used to set the value from the NVRAM

    @param EFI_HANDLE , CHAR16*, EFI_GUID*, UINT32, UINTN, VOID*   

    @retval EFI_STATUS
                        Return EFI_INVALID_PARAMETER, if either VariableName or VariableGuid is NULL or 
                            the requested variable is present more than once the VariableHandle is NULL.
                        Return EFI_NOT_FOUND,  if the variable name and guid not matched.
                        Return EFI_SUCCESS, if VariableIndex is found for the variable requested. And VarGetValue is Success.
                        
   .
**/
EFI_STATUS TSEGetValueWrapper( EFI_HANDLE VariableHandle,CHAR16 *VariableName, EFI_GUID *VariableGuid, UINT32 offset, UINTN size, VOID *buffer )
{
		return EFI_UNSUPPORTED;   
}

/**
    This function is used to get the value from the NVRAM

    @param EFI_HANDLE , CHAR16*, EFI_GUID*, UINT32, UINTN, VOID*   

    @retval EFI_STATUS
                        Return EFI_INVALID_PARAMETER, if either VariableName or VariableGuid is NULL or 
                            the requested variable is present more than once the VariableHandle is NULL.
                        Return EFI_NOT_FOUND,  if the variable name and guid not matched.
                        Return EFI_SUCCESS, if VariableIndex is found for the variable requested. And VarGetValue is Success.
                        
   .
**/
EFI_STATUS TSESetValueWrapper( EFI_HANDLE VariableHandle,CHAR16 *VariableName, EFI_GUID *VariableGuid, UINT32 offset, UINTN size, VOID *buffer )
{
		return EFI_UNSUPPORTED;   
}


////////////////////ESA BootOnly porting ends///////////////////////
