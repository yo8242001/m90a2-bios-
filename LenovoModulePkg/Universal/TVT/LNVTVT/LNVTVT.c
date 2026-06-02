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

//*************************************************************************
// $Header:$/Lenovo\OEMEM\LNVTVT\LNVTVT.c $  12/11/27 3:54p Carolgao $
//
// $Revision: 00 $
//
// $Date: 12/01/2010 1:55p $
//*************************************************************************
// Revision History
// ----------------
// $Log: /Lenovo\OEMEM\LNVTVT\LNVTVT.c $
// 2     12/11/27 3:54p  Carolgao
//  [TAG]         LEM_D20121129_CG_PcDoctorSupport
//  [Category]    Improvement
//  [Description] add  for diagnostic reqirement
//
// 1     12/01/2010 1:55p Jakesenwang
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: LNVTVT.c
//
// Description:	
//
//<AMI_FHDR_END>
//*************************************************************************
#include <EFI.h>
#include <AmiLib.h>
#include <Setup.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\SimpleTextOut.h>
#include <Protocol\SimpleTextIn.h>
#include "LNVTVT.h"
//LEM_D20121129_CG_PcDoctorSupport start
#include <token.h>
#if defined UefiDiagnostic_SUPPORT && UefiDiagnostic_SUPPORT==1
#include <OA2RomHoleData.h>
#include <AmiDxeLib.h>
#endif
#include "GenericVar.h"
#include "Library\OEMEMLib.h"
//LEM_D20121129_CG_PcDoctorSupport end
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Library\LEMBoardIdsLib.h>
#include <SetupVariable.h> //EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)++

#define EVT_NOTIFY_SIGNAL 					0x00000200
#define TPL_CALLBACK 	8

TvtKeyActionStruc	gTvtHkAct;

BOOLEAN		gActionKeyDone = FALSE;		// bennie test
BOOLEAN		gEnHK_F12 = FALSE;
BOOLEAN		gF10FunctionKey = FALSE;
BOOLEAN		gCtrlPFunctionKey = FALSE;
BOOLEAN		gEnterSimDone = FALSE;
BOOLEAN     ClearStringFlag = FALSE;
extern BOOLEAN      gF11FunctionKey;
extern BOOLEAN      gEnterFunctionKey;

extern EFI_GUID gPchSetupVariableGuid; //EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)++

VOID DummyEvt(IN EFI_EVENT Event, IN VOID *Context) {}



VOID
RnRGetCmosFlag(UINT8 *pVal)
{
	UINT8	*pCfgAddr = NULL;
//-	UINT8	OldCfgVal;
	UINT8	BankSel = TVT_CMOS_ADDR_PORT;
	UINT8	RnRCmos = CMOS_RNR_OFFSET;
	
	// enable cmos bank 2
//-	pCfgAddr = (UINT8 *)(SB_RCBA + 0x3400);
//-	OldCfgVal = *pCfgAddr;
//-	*pCfgAddr |= 0x04;

	if(RnRCmos >= 0x80)		BankSel = TVT_CMOS_IO_EXT_INDEX;
	IoWrite8(BankSel, RnRCmos);
	*pVal = IoRead8(BankSel+1);
	
//-	*pCfgAddr = OldCfgVal;
	
}

VOID
RnRSetCmosFlag(UINT8 val)
{
	UINT8	*pCfgAddr = NULL;
//-	UINT8	OldCfgVal;
	UINT8	BankSel = TVT_CMOS_ADDR_PORT;
	UINT8	RnRCmos = CMOS_RNR_OFFSET;
	
	// enable cmos bank 2
//-	pCfgAddr = (UINT8 *)(SB_RCBA + 0x3400);
//-	OldCfgVal = *pCfgAddr;
//-	*pCfgAddr |= 0x04;

	if(RnRCmos >= 0x80)		BankSel = TVT_CMOS_IO_EXT_INDEX;
	IoWrite8(BankSel, RnRCmos);
	IoWrite8(BankSel+1, val);

//-	*pCfgAddr = OldCfgVal;
	
}

#define	PATCH_CLEAR_RNRAP_FLAG		0

#if	PATCH_CLEAR_RNRAP_FLAG
VOID
RnRClearApFlag(IN EFI_EVENT Event, IN VOID *Context)
{
	RnRSetCmosFlag(0);
}
#endif // PATCH_CLEAR_RNRAP_FLAG

RnRClearApFlag(IN EFI_EVENT Event, IN VOID *Context)
{
	RnRSetCmosFlag(0);
}

//LEM_D20121129_CG_PcDoctorSupport start
#if defined UefiDiagnostic_SUPPORT && UefiDiagnostic_SUPPORT==1
BOOLEAN	
RnRSetEnableF10Key(VOID)
{
	EFI_STATUS 		        Status;
	EFI_GUID 		        gSetupGuid	= SETUP_GUID;
	SETUP_DATA		        SetupData;
	UINTN 			        Size = sizeof(SETUP_DATA);
	UINTN                   VariableSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            if(SysManuSetting.reserved3 == 0)
            {
                Status = gRT->GetVariable( L"Setup",
                        &gSetupGuid,
                        NULL,
                        &Size,
                        &SetupData
                        );
                
                return (BOOLEAN)(SetupData.PcDoctorSupport);
            }
        }
    }
    
	return FALSE;
	
}
#endif
//LEM_D20121129_CG_PcDoctorSupport end

BOOLEAN		
RnRDetectApExist()
{
	EFI_STATUS	Status;
	UINT8 		*pCfgAddr = NULL;
	UINTN		VariableSize;
	UINT8		RnRApRam;
	BOOLEAN		bApExist = FALSE;

//-	DEBUG((-1, "RnRDetectApExist"));
 	
	RnRApRam = 0;
	
	VariableSize = sizeof(UINT8);
	Status = gRT->GetVariable(L"RnRAPPresent",
			&gLenovoGlobalVariableGuid,
			NULL,
			&VariableSize,
			&RnRApRam
			);
	if(EFI_ERROR(Status))
	{
		Status = gRT->GetVariable(L"RnRApRam",
				&gLenovoGlobalVariableGuid,
				NULL,
				&VariableSize,
				&RnRApRam
				);
		if(EFI_ERROR(Status)) RnRApRam = 0;
	}
 	
	if(!EFI_ERROR(Status) && (RnRApRam == 0x1)) 
	{
		bApExist = TRUE;
#if	PATCH_CLEAR_RNRAP_FLAG
{
		EFI_EVENT	gEvtReadyToBoot;
		UINT8		u8cmos;	

		RnRGetCmosFlag(&u8cmos);
		if(u8cmos == 0)			
		{
			RnRSetCmosFlag(RnRApRam);
			
			Status = EfiCreateEventReadyToBoot(
					TPL_CALLBACK,
					RnRClearApFlag,
					NULL,
					&gEvtReadyToBoot
					);
		}
}
#endif	//PATCH_CLEAR_RNRAP_FLAG

	}
	else
	{	
		// enable cmos bank 2
		RnRGetCmosFlag(&RnRApRam);
		
		if(RnRApRam == 0x01)	bApExist = TRUE;
	}

	return bApExist;

}

EFI_STATUS
RnRSetEnableF12Key(VOID)
{
	EFI_STATUS 		Status;
	EFI_GUID 		gSetupGuid	= SETUP_GUID;
	SETUP_DATA		SetupData;
	UINTN 			Size = sizeof(SETUP_DATA);
	
	Status = gRT->GetVariable(L"Setup",
		&gSetupGuid,
		NULL,
		&Size,
		&SetupData
	);

	if(!EFI_ERROR(Status) && SetupData.STARTUP_DEVMENUPROMPT)
		gEnHK_F12 = TRUE;

	return	Status;
	
}

/**
    Procedure:    RnRPostManagerHandshake
    Description:  This function is the handshake function to syrma feature
        
    @param[in] 
    
    @retval VOID
    
**/
EFI_STATUS 
RnRPostManagerHandshake (VOID)
{
	EFI_GUID 		gSetupGuid	= SETUP_GUID;
	EFI_GUID  		gEfiRnREvtGuid  	= EFI_RNR_EVENT_GUID;

	SETUP_DATA		SetupData;
	EFI_STATUS 		Status;
	UINTN 			Size = 0;
	EFI_EVENT	  	SigEvent;
	TvtKeyActionStruc	*pHkAct = &gTvtHkAct;
	UINT8			u8F10Flag;
    EFI_GUID        gEfiGlobalVariableGuid = EFI_GLOBAL_VARIABLE;
    LEM_POST_FLAG_PROTOCOL    *PostFlagProtocol = NULL;
    BOOLEAN                     BoardIdNEC = FALSE;

//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
    PCH_SETUP   PchData;
    UINTN       PchVariableSize;
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
    
//-	DEBUG((1, "RnRPostManagerHandshake"));

	Size = sizeof(SETUP_DATA);
	Status = gRT->GetVariable(L"Setup",
			&gSetupGuid,
			NULL,
			&Size,
			&SetupData
			);
	if(EFI_ERROR(Status))	return	Status;

//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
	PchVariableSize = sizeof(PCH_SETUP);
    Status = gRT->GetVariable(L"PchSetup",
            &gPchSetupVariableGuid,
            NULL,
            &PchVariableSize,
            &PchData
            );
    if(EFI_ERROR(Status))   return  Status;
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
	
	// 0.  init TvtHkAction and Set the variable
	gBS->SetMem(pHkAct, sizeof(TvtKeyActionStruc),0);

    Status = gBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
	
    BoardIdNEC = IsNecBoardId();
    
	if(BoardIdNEC){
        // F2 for Enter Setup : gEnterSetup
        pHkAct->KeyF2.EnHK = TRUE;
        pHkAct->KeyF2.pFnKey = (UINT8 *)&gEnterSetup;
	}else{
	    // F1 for Enter Setup : gEnterSetup
	    pHkAct->KeyF1.EnHK = TRUE;
	    pHkAct->KeyF1.pFnKey = (UINT8 *)&gEnterSetup;
	}

//[ADD]LEM_D20121129_CG_PcDoctorSupport start
#if defined UefiDiagnostic_SUPPORT && UefiDiagnostic_SUPPORT==1
    // F10 for diagnostic hardware
    if(RnRSetEnableF10Key())
    {
        pHkAct->KeyF10.EnHK = TRUE;
		pHkAct->KeyF10.pFnKey = (UINT8 *)&gF10FunctionKey;        
    }
#endif
//[ADD]LEM_D20121129_CG_PcDoctorSupport end

	// F11 for RnR : gF11FunctionKey
	if(RnRDetectApExist())	// bennie (20100830)
	{
		pHkAct->KeyF11.EnHK = TRUE;
		pHkAct->KeyF11.pFnKey = (UINT8 *)&gF11FunctionKey;
	}

	// F12 for Bootflow: gBootFlow (UINT32)
	if(gEnHK_F12)
	{
		pHkAct->KeyF12.EnHK = TRUE;
		pHkAct->KeyF12.pFnKey = (UINT8 *)&gBootFlow;
	}

//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
    if(SetupData.IntelMebxEnter)
    {
        if(PchData.PchLan == 1)
        {
          pHkAct->KeyCtrlP.EnHK = TRUE;
          pHkAct->KeyCtrlP.pFnKey = (UINT8 *)&gCtrlPFunctionKey;
        } else {
          pHkAct->KeyCtrlP.EnHK = FALSE;
          pHkAct->KeyCtrlP.pFnKey = FALSE;
        }
    }
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
    
#if 0/*Will use hool to get item valud , as has no unified item name*/
#if defined MEBX_SUPPORT && MEBX_SUPPORT == 1	
	// Ctrl-P for ME: in CMOS
	if(SetupData.ExecuteMEBx)		//Q20100726_ZDF
	{
		pHkAct->KeyCtrlP.EnHK = TRUE;
		pHkAct->KeyCtrlP.pFnKey = (UINT8 *)&gCtrlPFunctionKey;
	}
#endif //MEBX_SUPPORT
#endif
	
	// Enter for SIM : gEnterFunctionKey
	if(!(SetupData.STARTUP_OPTKEYDISPSTYLE))
	{
		pHkAct->KeyEnter.EnHK = TRUE;	// normal
		pHkAct->KeyEnter.pFnKey = (UINT8 *)&gEnterFunctionKey;
	}

#if defined(ELABEL_SUPPORT) && (ELABEL_SUPPORT == 1)
    {
        pHkAct->KeyElabel.EnHK = TRUE;
        pHkAct->KeyElabel.pFnKey = (UINT8 *)&gBootFlow;
    }
#endif
    
//-	DEBUG((1, "TvtHkAction:%m", pHkAct, sizeof(TvtKeyActionStruc)));
	
	// set to the variable for late use
	Status = gRT->SetVariable(
				L"TvtHkAction",
				&gLenovoGlobalVariableGuid,
				EFI_VARIABLE_BOOTSERVICE_ACCESS,
				sizeof(TvtKeyActionStruc),
				pHkAct
				);
	if(EFI_ERROR(Status))	return	Status;
	
#if	(SyrmaSwSmi_SUPPORT && BOOTDEV_21_SUPPORT)
{
	UINT32		BootDeviceSel;
	UINT32		u32var;
	
	Size = sizeof(UINT32);
	Status = gRT->GetVariable(L"BootDeviceSel",&gLenovoGlobalVariableGuid, NULL, &Size, &BootDeviceSel);
	
	if(!EFI_ERROR(Status))
	{
		// clear the boot device select flag: set as 0
		u32var = 0;
		Status = gRT->SetVariable(
					L"BootDeviceSel",
					&gLenovoGlobalVariableGuid,
					EFI_VARIABLE_BOOTSERVICE_ACCESS|EFI_VARIABLE_RUNTIME_ACCESS|EFI_VARIABLE_NON_VOLATILE, 
					sizeof(UINT32), 
					&u32var
					);

#if	(LenovoPKG_SUPPORT && CMP_SUPPORT)
{
		UINT8		CmpSmileReq=0;	
		Size = sizeof(UINT8);
		EFI_GUID gLenovoGlobalVariableGuid = LENOVO_GLOBAL_VARIABLE_GUID;
		
		Status = gRT->GetVariable(L"CmpSmileReq", &gLenovoGlobalVariableGuid, NULL, &Size, &CmpSmileReq);
		if(!EFI_ERROR(Status) && (CmpSmileReq == 1))	BootDeviceSel = 0;	// set to 0 to skip syrma boot device select
}	
#endif	//(LenovoPKG_SUPPORT && CMP_SUPPORT)

		switch(BootDeviceSel)
		{
			case 0:			// normal boot
				break;
					
			case 1:			// Enter Setup
				gEnterSetup = TRUE;
				break;
				
			case 2:			// Enter function of ThinkVantage button (RnR)
				if(pHkAct->KeyEnter.EnHK)	gEnterFunctionKey = TRUE;
				break;
				
			case 3:			// F11 key function
				if(pHkAct->KeyF11.EnHK)		gF11FunctionKey = TRUE;
			break;
				
			case 4:			// F12 key function
				if(pHkAct->KeyF12.EnHK)		gBootFlow = BOOT_FLOW_CONDITION_BBS_POPUP;
				break;

			default:		// boot f12 device list boot

				break;
		}
	}
}
#endif	//(SyrmaSwSmi_SUPPORT && BOOTDEV_21_SUPPORT)

	if(!gEnterSimDone && pHkAct->KeyEnter.EnHK && (*(pHkAct->KeyEnter.pFnKey)))
	{
		// signal event to do the SIM display, only enter key pressed
		gEnterSimDone = TRUE;
		gQuietBoot = FALSE;
		Status = gBS->CreateEventEx(
					EVT_NOTIFY_SIGNAL,
					TPL_CALLBACK,
					DummyEvt,
					NULL,
					&gEfiRnREvtGuid,
					&SigEvent);

		gBS->SignalEvent(SigEvent);			
		gBS->CloseEvent(SigEvent);		
	}

	// do some special thing, such as ME hotkey should write to cmos
	if(!EFI_ERROR(Status))
	{
		// add ctrl-p key
		if(pHkAct->KeyCtrlP.EnHK && (*(pHkAct->KeyCtrlP.pFnKey)))
		{
			IoWrite8(TVT_CMOS_ADDR_PORT, 0xf2);
			IoWrite8(TVT_CMOS_DATA_PORT, 0x33);
		}
		
		// add F10 key
		if(pHkAct->KeyF10.EnHK && (*(pHkAct->KeyF10.pFnKey)))
		{
			u8F10Flag = 0x55;
			Status = gRT->SetVariable(
				L"pcdoctorflag",
				&gLenovoGlobalVariableGuid,
				EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
				sizeof(UINT8),
				&u8F10Flag
				);
		}
	}
	
	if(gQuietBoot)
	{
		// logo show
		RnRAddMessageOnLogo(TRUE);
	}
	
	//CheckForKey stopped,clear string
    ClearStringFlag = TRUE;
    RnRAddMessageOnLogo(FALSE);
	
	return Status;
	
}
//===========================================================

// Copy Color Array from bdsboard.c
//==========================================================
//Graphic Console Tables
//==========================================================

const EFI_UGA_PIXEL ColorArray[] = {			
	{ GC_COLOR_BLACK       ,    0}, // case EFI_BLACK: 		// case EFI_BACKGROUND_BLACK >> 4
	{ GC_COLOR_BLUE        ,    0}, // case EFI_BLUE : 		// case EFI_BACKGROUND_BLUE >> 4
	{ GC_COLOR_GREEN       ,    0}, // case EFI_GREEN : 	// case EFI_BACKGROUND_GREEN >> 4
	{ GC_COLOR_CYAN        ,    0}, // case EFI_CYAN : 		// case EFI_BACKGROUND_CYAN >> 4
	{ GC_COLOR_RED         ,	0}, // case EFI_RED : 		// case EFI_BACKGROUND_RED >> 4
	{ GC_COLOR_MAGENTA     ,	0}, // case EFI_MAGENTA : 	// case EFI_BACKGROUND_MAGENTA >> 4
	{ GC_COLOR_BROWN       ,	0}, // case EFI_BROWN : 	// case EFI_BACKGROUND_BROWN >> 4
	{ GC_COLOR_LIGHTGRAY   ,	0}, // case EFI_LIGHTGRAY : // case EFI_BACKGROUND_LIGHTGRAY >> 4
	{ GC_COLOR_DARKGRAY    ,	0}, // case EFI_DARKGRAY : 
	{ GC_COLOR_LIGHTBLUE   ,	0}, // case EFI_LIGHTBLUE : 
	{ GC_COLOR_LIGHTGREEN  ,	0}, // case EFI_LIGHTGREEN : 
	{ GC_COLOR_LIGHTCYAN   ,	0}, // case EFI_LIGHTCYAN : 
	{ GC_COLOR_LIGHTRED    ,	0}, // case EFI_LIGHTRED : 
	{ GC_COLOR_LIGHTMAGENTA,	0}, // case EFI_LIGHTMAGENTA : 
	{ GC_COLOR_YELLOW      ,	0}, // case EFI_YELLOW : 
	{ GC_COLOR_WHITE       ,	0}  // case EFI_WHITE : 
}; 


EFI_STATUS	
RnRAddMessageOnLogo(BOOLEAN isAction)
{
    EFI_STATUS	Status = EFI_SUCCESS;
    CHAR16 		*Message=NULL;
    INTN 		CoOrdX=16,CoOrdYClear = 16;
    
    static      CoOrdY = 16;
    
    //QuietBoot F1/F11/F12/Enter Hotkey message
    //only needs to be displayed once
    static      BOOLEAN F1QuietBootMsgDisplayed = FALSE;
    static      BOOLEAN F11QuietBootMsgDisplayed = FALSE;
    static      BOOLEAN F12QuietBootMsgDisplayed = FALSE;
    static      BOOLEAN EnterQuietBootMsgDisplayed = FALSE;
    
    CO_ORD_ATTRIBUTE Attribute = CA_AttributeLeftBottom; 
	SETUP_DATA		SetupData;
	EFI_GUID 		gSetupGuid	= SETUP_GUID;
    UINTN       	VariableSize;//=sizeof(SETUP_DATA);
    UINT8           LogoIndex = LogoIndexDefaultLogo;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
//LEM_Customized_PostLogo_MOD >>
    VariableSize = sizeof(SETUP_DATA);
    Status = gRT->GetVariable(L"Setup",
            &gSetupGuid,
            NULL,
            &VariableSize,
            &SetupData
            );
    if(EFI_ERROR(Status))   return  EFI_ABORTED;
    
    if(SetupData.OEM_LOGO_FEATURE_SUPPORT == 0x01 && SetupData.OEM_LOGO_SUPPORT != 0x00) return EFI_SUCCESS;//Display Logo as User/Slideshow disable RnRAddMessageOnLogo

//LEM_Customized_PostLogo_MOD <<
    Status = gBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if (!EFI_ERROR (Status))
    {
        POST_FLAG_READ_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
        if(LogoIndex == LogoIndexRomholeLogo) return EFI_SUCCESS;// image is romhole logo
    }

// here add some string display on the leftdown of the lenovo logo
// there are 3 type now
// 1. To interrupt normal startup, press Enter
// 2. Entering Setup...
// 3. Entering Boot Menu...
// notes: F11 key not deal because dont know show what
//-	DEBUG((1, "RnRAddMessageOnLogo: gQuietBoot=%x",gQuietBoot));
	RnRDetectApExist();	// PatchF11 bennie add (20100830)
	
	if(!isAction)
	{
		// deal if hotkey has pressed or CheckForKey has been stopped
		if(gEnterSetup || gEnterFunctionKey ||	gBootFlow ||
			(RnRDetectApExist() && gF11FunctionKey || ClearStringFlag))
		{
			Message =L"                                                                            ";
			PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdYClear,Attribute,ColorArray[7],ColorArray[0]);
			CoOrdYClear += 16;
			PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdYClear,Attribute,ColorArray[7],ColorArray[0]);
			gActionKeyDone = TRUE;
			return	EFI_SUCCESS;
		}
//LEM_Customized_PostLogo_MOD >>
		/*VariableSize = sizeof(SETUP_DATA);
		Status = gRT->GetVariable(L"Setup",
				&gSetupGuid,
				NULL,
				&VariableSize,
				&SetupData
				);
		if(EFI_ERROR(Status))	return  EFI_ABORTED;*/
//LEM_Customized_PostLogo_MOD <<
		if(SetupData.STARTUP_OPTKEYDISP)
		{
			if(SetupData.STARTUP_OPTKEYDISPSTYLE)	// legacy
			{

				if(RnRDetectApExist())
				{
				    //LEM_D20140916_F11OptionKey Start
				    /*
					Message =L"Press F11 to diagnose hardware or recover your system";  
					PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
					PostManagerDisplayQuietBootMessage(L"Fbb", CoOrdX+6*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);
					CoOrdY += 16;
					*/
				    if(!F11QuietBootMsgDisplayed){
				        Message = L"Press ";
	                    PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
	                    PostManagerDisplayQuietBootMessage(L"F11", CoOrdX+6*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);
	                    PostManagerDisplayQuietBootMessage(L"to diagnose hardware or recover your system",CoOrdX+10*8,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);    
	                    CoOrdY += 16;
	                    
	                    F11QuietBootMsgDisplayed = TRUE;
				    }
					//LEM_D20140916_F11OptionKey End
				}
				
				if(SetupData.STARTUP_DEVMENUPROMPT)	// Enabled
				{/*
					Message = L"Press F1 to enter Setup, F12 to display Boot Menu";
					PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
					PostManagerDisplayQuietBootMessage(L"F1", CoOrdX+6*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);
					PostManagerDisplayQuietBootMessage(L"F12", CoOrdX+25*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);                        
				*/
				    if(!F1QuietBootMsgDisplayed && !F12QuietBootMsgDisplayed){
				        Message = L"Press ";
	                    PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
	                    PostManagerDisplayQuietBootMessage(L"F1", CoOrdX+6*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);
	                    PostManagerDisplayQuietBootMessage(L"to enter Setup,",CoOrdX+9*8,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
	                    PostManagerDisplayQuietBootMessage(L"F12", CoOrdX+25*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);                        
	                    PostManagerDisplayQuietBootMessage(L"to display Boot Menu", CoOrdX+29*8,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);                        
	                    CoOrdY += 16;
	                    
	                    F1QuietBootMsgDisplayed = TRUE;
	                    F12QuietBootMsgDisplayed = TRUE;
				    }
				}
				else	// disable
				{
				    /*
					Message =L"Press F1 to enter Setup";  
					PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
					PostManagerDisplayQuietBootMessage(L"F1", CoOrdX+48,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);
					*/
                    //Message =L"Press F1 to enter Setup";  
				    if(!F1QuietBootMsgDisplayed){
				        Message =L"Press "; 
	                    PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
	                    PostManagerDisplayQuietBootMessage(L"F1", CoOrdX+6*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);
	                    PostManagerDisplayQuietBootMessage(L"to enter Setup",CoOrdX+9*8,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
	                    CoOrdY += 16;
	                    
	                    F1QuietBootMsgDisplayed = TRUE;
				    }
				}
			}
			else	// normal
			{
			    if(!EnterQuietBootMsgDisplayed){
			        Message =L"To interrupt normal startup, press Enter";  
	                PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
	                PostManagerDisplayQuietBootMessage(L"Enter", CoOrdX+35*8,CoOrdY,Attribute,ColorArray[15],ColorArray[0]);
	                CoOrdY += 16;
	                
	                EnterQuietBootMsgDisplayed = TRUE;
			    }
			}
		}	
	}
	else	// is hotkey pressed action infomation
	{
		if(gEnterSetup == TRUE)
		{
			Message =L"Entering Setup...                                 ";  
			PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
		}
		else if(gBootFlow == BOOT_FLOW_CONDITION_BBS_POPUP)
		{
			Message =L"Entering Boot Menu...                             ";  
			PostManagerDisplayQuietBootMessage(Message,CoOrdX,CoOrdY,Attribute,ColorArray[7],ColorArray[0]);
		}
		
	}
	
	return	EFI_SUCCESS;
	
}

//LEM_D20110214_TVT01 >>>
VOID TSERnRAddMessageOnLogoHook()
{
	if(!gActionKeyDone && gQuietBoot)
	{
		if(gF11FunctionKey || gEnterSetup || gEnterFunctionKey || (gBootFlow && gEnHK_F12))
			RnRAddMessageOnLogo(FALSE);
	}
}
//<<< LEM_D20110214_TVT01 


EFI_STATUS
RnRShowShortcutKeyInfo()
{
	EFI_STATUS Status = EFI_SUCCESS;

//	DEBUG((-1, "RnRShowShortcutKeyInfo"));

	
	if( IsLEMManufacturingMode() ) 
	{
		if(RnRDetectApExist())	// bennie(20100830)
		{
			DrawStringWithAttribute(
					0,
					gMaxRows -1,
					L"Press F11 to diagnose hardware or recover your system                       ",
					EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY
					);
			DrawStringWithAttribute( 6, gMaxRows - 1, L"F11", EFI_BACKGROUND_BLACK | EFI_WHITE);
			POSTFlushLines( gMaxRows-1, gMaxRows -1 );
		}
		
		else
			Status = EFI_ABORTED;
	}
	return	Status;
}

/**
    DrawOptionKeysMessage
        
    @param 
    
    @retval VOID
    
**/
VOID DrawOptionKeysMessage(VOID)
{
    if(!gActionKeyDone && gQuietBoot)
        RnRAddMessageOnLogo(FALSE);
}


//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009 Lenovo Group		           **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**										    **
//*************************************************************************
//*************************************************************************

