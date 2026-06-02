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
// $Header:\EDK\MiniSetup\LenovoSetupUI\LemMessageBox.c   2013/7/26 16:52:23  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/7/26 16:52:39 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\EDK\MiniSetup\LenovoSetupUI\LemMessageBox.c $
//
// 1. 2013/7/26 16:52:49	DerekLun
 
/**
    Name: XXXXX.c
 
    Description: 
         This file define routine related to MessageBox.c.
    
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include "minisetup.h"
#include <token.h>
#include <ezport.h>
//LEM_D20150211_CZ_HDDErasePercent Start
#include "AutoId.h"
//LEM_D20150211_CZ_HDDErasePercent end
//#include <LEMTseEsa.h>
//#include <Protocol/SimpleTextOut.h>


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
UINTN _CallbackGetValue( MSGBOX_DATA *msgbox );
UINTN _MsgBoxOptSize(CHAR16 *txt);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//BOOLEAN	gMSGBoxFlag = FALSE;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   LenovoEmoduleTemplate
    Description: This function descripte the template formate.

    @param BBS_TABLE *BbsEntry - pointer to a BBS_TABLE entry

    @retval UINT16 - device type of the BBS entry, see LegacyBios.h for actual values
                   BBS_FLOPPY
                   BBS_HARDDISK
                   BBS_CDROM
                   BBS_PCMCIA
                   BBS_USB
                   BBS_EMBED_NETWORK
                   BBS_BEV_DEVICE

**/
 
/**
    Procedure:   _MsgBoxDrawOpts
    Description: Function to Draw Message box options

    @param MSGBOX_DATA *msgbox

    @retval 

**/
VOID _MsgBoxDrawOpts_LEMWrapper(MSGBOX_DATA *msgbox)
{
	UINT16 Index, W = 0;
	CHAR16 Line[MAX_COLS] ,*txt;
	UINTN printLength, pos ;
//LEM_D20150211_CZ_HDDErasePercent Start
#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT	 
	EFI_BOOT_MODE  BootMode;
	PAGE_DATA *Page ;
	UINT16    PageFormID = 0;
//LEM_D20160322_CZ_FraPassWordOversize Start	
	CHAR8  *language = NULL;
	UINT8  Currentfra = 0;
	UINTN  Size=0;
//LEM_D20160322_CZ_FraPassWordOversize End	
#endif
//LEM_D20150211_CZ_HDDErasePercent End	

	if ( msgbox->MsgBoxType != MSGBOX_TYPE_NULL )
	{ 
		for ( Index = 1; Index < msgbox->Width -1 ; Index++ )
			Line[Index] = BOXDRAW_HORIZONTAL;

		Line[0] = BOXDRAW_VERTICAL_RIGHT;
		Line[Index] = BOXDRAW_VERTICAL_LEFT;
		Line[Index+1] = 0x0;
//LEM_D20150211_CZ_HDDErasePercent Start
#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT
		BootMode = GetBootMode();
		if(gApp != NULL){
		    Page = gApp->PageList[gApp->CurrentPage];
		    PageFormID = Page->PageData.PageFormID;
		}
		if(BootMode == BOOT_IN_RECOVERY_MODE || BootMode == BOOT_ON_FLASH_UPDATE
#if defined HdpEraseUnit_SUPPORT && HdpEraseUnit_SUPPORT == 1				
				||( (PageFormID == HDP_ERASE_UNIT_FORM_ID) &&((msgbox->MsgBoxType & MSGBOX_TYPE_MASK) == MSGBOX_TYPE_PROGRESS ))				    
#endif
				)
			DrawString( msgbox->Left, msgbox->Top + msgbox->Height - 3, Line ); 
		else 
			DrawString( msgbox->Left, msgbox->Top + 2, Line );
#else		
//LEM_D20150211_CZ_HDDErasePercent End

		DrawString( msgbox->Left, msgbox->Top + msgbox->Height - 3, Line );

//LEM_D20150211_CZ_HDDErasePercent Start
#endif
//LEM_D20150211_CZ_HDDErasePercent End
		// draw the buttons
		switch ( msgbox->MsgBoxType & MSGBOX_TYPE_MASK )
		{

			case MSGBOX_TYPE_YESNO:
				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_YES));
				if (NULL == txt){
					break;
				}
				W = ( msgbox->Width)/2 ;   //MSGBOX_TYPE_YESNO type having 2 buttons si dividing message box width as two parts 
				msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );
				if((msgbox->Button1Len > (UINT16)(W-2)) )  // For avoiding string overlap with PopUp borders
                {
                    txt[HiiFindStrPrintBoundary(txt, W-2)] = L'\0';
                    msgbox->Button1Len =(UINT8) (TestPrintLength( txt ) / (NG_SIZE));
                }
				DrawStringWithAttribute((UINTN) (msgbox->Left + (W-msgbox->Button1Len)/2) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK|EFI_WHITE : msgbox->BGColor|msgbox->FGColor)));
				MemFreePointer( (VOID **)&txt);

				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_NO));
				if (NULL == txt){
					break;
				}

				msgbox->Button2Len = (UINT8)_MsgBoxOptSize(txt );
				pos = (UINTN) (msgbox->Left + W ) ;
				if((msgbox->Button2Len > (UINT16)(W-2)) )  // For avoiding string overlap with PopUp borders
				{
				    txt[HiiFindStrPrintBoundary(txt, W-2)] = L'\0';
				    msgbox->Button2Len = (UINT8)(TestPrintLength( txt ) / (NG_SIZE));
				}
				DrawStringWithAttribute((UINTN)(pos + (W-msgbox->Button2Len)/2) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK|EFI_WHITE : msgbox->BGColor|msgbox->FGColor)));
				MemFreePointer( (VOID **)&txt);

				break;
			case MSGBOX_TYPE_OKCANCEL:
				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_OK));
				if (NULL == txt){
					break;
				}
				W = ( msgbox->Width)/2 ;
				msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );
				if((msgbox->Button1Len > (UINT16)(W-2)) )  // For avoiding string overlap with PopUp borders
				{
				    txt[HiiFindStrPrintBoundary(txt, W-2)] = L'\0';
				    msgbox->Button1Len = (UINT8)(TestPrintLength( txt ) / (NG_SIZE));
				}
				DrawStringWithAttribute((UINTN) (msgbox->Left + (W-msgbox->Button1Len)/2) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK|EFI_WHITE : msgbox->BGColor|msgbox->FGColor)));
				MemFreePointer( (VOID **)&txt);

				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_CANCEL));
				if (NULL == txt){
					break;
				}
				msgbox->Button2Len = (UINT8)_MsgBoxOptSize(txt );
				pos = (UINTN) (msgbox->Left + W ) ;
				if((msgbox->Button2Len > (UINT16)(W-2)) )  // For avoiding string overlap with PopUp borders
				{
				    txt[HiiFindStrPrintBoundary(txt, W-2)] = L'\0';
				    msgbox->Button2Len = (UINT8)(TestPrintLength( txt ) / (NG_SIZE));
				}
				DrawStringWithAttribute((UINTN) (pos + (W-msgbox->Button2Len)/2) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK|EFI_WHITE : msgbox->BGColor|msgbox->FGColor)));
				MemFreePointer( (VOID **)&txt);
				break;
			
			case MSGBOX_TYPE_CUSTOM:
			case MSGBOX_TYPE_HII_POP:

				if ( (msgbox->OptionCount != 0) && (msgbox->PtrTokens != NULL ))
				{ 
					W = ( msgbox->Width)/(msgbox->OptionCount) ;


					for ( Index = 0; Index < msgbox->OptionCount ; Index++ )
					{
						txt =  HiiGetString( msgbox->ControlData.ControlHandle, msgbox->PtrTokens[Index]);
						if (NULL == txt){
							break;
						}
						pos = (UINTN) (msgbox->Left + (Index * W) ) ;

						printLength = (TestPrintLength( txt ) / (NG_SIZE));
						
						if( printLength > (UINT16)(W-2))  // For avoiding string overlap with PopUp borders 
						{
						    txt[HiiFindStrPrintBoundary(txt, W-2)] = L'\0';
						    printLength = (TestPrintLength( txt ) / (NG_SIZE));
						}
								
						DrawStringWithAttribute(pos + (W-printLength)/2 , (UINTN)(msgbox->Top + msgbox->Height -2 ), txt, (UINT8) (((msgbox->MsgboxSel==Index)? EFI_BACKGROUND_BLACK|EFI_WHITE : msgbox->BGColor|msgbox->FGColor)));
						MemFreePointer( (VOID **)&txt);
					}
				}

				break;
						
			case MSGBOX_TYPE_PROGRESS:
				//Draw the progress bar based on percent complete, for example

				//----------------------- Title ------------------------//
				//							//									
				// 	Message Body will be printerd here		//
				//							//
				//------------------------------------------------------//
				// ##################### 10% ####			// <--- This section is where to use DrawStringWithAttribute 
				//--------------------- Legend -------------------------//

				{
					CHAR16 Box[2] = {0};
					CHAR16 PercentStr[5] = {0};
					UINT16 ChrIdx=msgbox->Left;
					UINT16 ProgPos=0;
					
					Index = 0;
					//symbol character to show during progress update
					Box[0] = (CHAR16)BLOCKELEMENT_FULL_BLOCK ; //L'#';
					Box[1] = (CHAR16)L'\0';
				

					//max percentage should be 100
					if( msgbox->Percent > 100) {
						msgbox->Percent = 100;
					}

					//percentage to update on the progress bar
					if( msgbox->Percent / 100)
					{
						PercentStr[Index++] = (CHAR16)(msgbox->Percent / 100) + L'0';
						PercentStr[Index++] = (CHAR16)((msgbox->Percent % 100) / 10) + L'0';

					}
					if( (msgbox->Percent % 100) / 10)
						PercentStr[Index++] = (CHAR16)((msgbox->Percent % 100) / 10) + L'0';

					PercentStr[Index++] =  (CHAR16)((msgbox->Percent % 100) % 10) + L'0';
					PercentStr[Index] = L'%';
		///Removed the logic due to instability with variable progress box width and hardcoded to increment progress for every 2%
					/*// some sample logic to fill the progress bar symbol character properly without hard coded values...
					/ProgPos = msgbox->Width - 2;
					while ( ProgPos < 100 )
					{
						if ( 100  % ProgPos != 0){
							if ( 99  % ProgPos != 0){
								if ( 98  % ProgPos != 0) {
									ProgPos--;
								}
								else
								break;// Progress bar now can show the 100% status 
							}
							else
								break;
						}
						else
							break;
					}

					ProgPos = 100/ProgPos;*/
					ProgPos =2;
					//Fill progress bar for the given percentage
					//For 0% also, progress box is updated. Hence corrected the loop.
					for( Index = 1; Index <= msgbox->Percent; Index++ ) {
						//fill the symbol character based on the segment value for the given percentage
						if( ( msgbox->Percent != 0 ) && ( Index % ProgPos == 0 ) && (ChrIdx < msgbox->Left+msgbox->Width-2) )
							DrawStringWithAttribute((UINTN) ++ChrIdx, (UINTN)(msgbox->Top + msgbox->Height - 2), Box, (UINT8) msgbox->BGColor|EFI_CYAN/*| msgbox->FGColor*/);
					}

					//Logic is not required as the case is covered in above for loop
					/*if( msgbox->Percent == 100 ) {
						//to fill the progress bar completely for the box width in case of 100 percentage.
						for( ; (ChrIdx - msgbox->Left) < (msgbox->Width - 2); )
							DrawStringWithAttribute((UINTN) ++ChrIdx, (UINTN)(msgbox->Top + msgbox->Height - 2), Box, (UINT8) msgbox->BGColor|EFI_CYAN| msgbox->FGColor);
					}*/

					//draw percentage string on the progress bar
					DrawStringWithAttribute( msgbox->Left + msgbox->Width / 2 -	EfiStrLen(PercentStr)/2, msgbox->Top + msgbox->Height - 3,PercentStr, (UINT8) /*msgbox->BGColor|EFI_RED */msgbox->BGColor | msgbox->FGColor);

					//Draw the given legend if it is valid
					if(msgbox->Legend)
						  DrawStringWithAttribute( msgbox->Left + msgbox->Width / 2 -	EfiStrLen(msgbox->Legend)/2, msgbox->Top + msgbox->Height - 1,msgbox->Legend, (UINT8) msgbox->BGColor | msgbox->FGColor);
				}

				break;

#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT == 1
            case MSGBOX_TYPE_USERMASTER:
//LEM_D20160322_CZ_FraPassWordOversize Start			
        	                language = VarGetNvramName( L"PlatformLang", &gEfiGlobalVariableGuid, NULL, &Size );
        	                
        	                if(!Strcmp(language,  "fr-FR")) Currentfra = 1;
//LEM_D20160322_CZ_FraPassWordOversize End							
				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_USER_OEM));
//LEM_D20101231_MOUSE_03 >>>
				msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );
//LEM_D20101231_MOUSE_03 <<<
//LEM_D20160322_CZ_FraPassWordOversize Start
				if(Currentfra)
				    DrawStringWithAttribute((UINTN) (msgbox->Left + msgbox->Width/3 -12) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==0)?EFI_WHITE:msgbox->FGColor )));
				else
//LEM_D20160322_CZ_FraPassWordOversize End				
				    DrawStringWithAttribute((UINTN) (msgbox->Left + msgbox->Width/3 -12) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==0)?EFI_WHITE:msgbox->FGColor ))); //EIP577869* 
				MemFreePointer( (VOID **)&txt);

				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_MASTER_OEM));
//LEM_D20101231_MOUSE_03 >>>
				msgbox->Button2Len = (UINT8)_MsgBoxOptSize(txt );
//LEM_D20101231_MOUSE_03 <<<
//LEM_D20160322_CZ_FraPassWordOversize Start
				if(Currentfra)
				    DrawStringWithAttribute((UINTN)( msgbox->Left + 2*(msgbox->Width/3) -12) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==1)?EFI_WHITE:msgbox->FGColor )));
				else
//LEM_D20160322_CZ_FraPassWordOversize End
				    DrawStringWithAttribute((UINTN)( msgbox->Left + 2*(msgbox->Width/3) -12) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==1)?EFI_WHITE:msgbox->FGColor ))); //EIP577869*
				MemFreePointer( (VOID **)&txt);
				break;

//EIP577869 update OpalPasswordSupport minimum patch >>+
            case MSGBOX_TYPE_ADMINUSER:
                language = VarGetNvramName( L"PlatformLang", &gEfiGlobalVariableGuid, NULL, &Size );
                            
                if(!Strcmp(language,  "fr-FR")) Currentfra = 1;
                txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_USER_OEM));

                msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );
                if(Currentfra)
                    DrawStringWithAttribute((UINTN) (msgbox->Left + msgbox->Width/3 -12) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==0)?EFI_WHITE:msgbox->FGColor )));
                else
                    DrawStringWithAttribute((UINTN) (msgbox->Left + msgbox->Width/3 -12) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==0)?EFI_WHITE:msgbox->FGColor )));
                MemFreePointer( (VOID **)&txt);

                txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_ADMIN_USER_OEM));

                msgbox->Button2Len = (UINT8)_MsgBoxOptSize(txt );

                if(Currentfra)
                    DrawStringWithAttribute((UINTN)( msgbox->Left + 2*(msgbox->Width/3) -12) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==1)?EFI_WHITE:msgbox->FGColor )));
                else

                    DrawStringWithAttribute((UINTN)( msgbox->Left + 2*(msgbox->Width/3) -12) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==1)?EFI_WHITE:msgbox->FGColor )));
                MemFreePointer( (VOID **)&txt);
                break;
//EIP577869 update OpalPasswordSupport minimum patch <<+
            case MSGBOX_TYPE_UHDPMHDP:
				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_UHDP_OEM));
//LEM_D20101231_MOUSE_03 >>>
				msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );
//LEM_D20101231_MOUSE_03 <<<
				DrawStringWithAttribute((UINTN) (msgbox->Left + msgbox->Width/3 - 6) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==0)?EFI_WHITE:msgbox->FGColor )));
				MemFreePointer( (VOID **)&txt);

				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_MHDP_OEM));
//LEM_D20101231_MOUSE_03 >>>
				msgbox->Button2Len = (UINT8)_MsgBoxOptSize(txt );
//LEM_D20101231_MOUSE_03 <<<
//EIP577869 update OpalPasswordSupport minimum patch >>+
				DrawStringWithAttribute((UINTN)( msgbox->Left + 2*(msgbox->Width/3) - 6) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==1)?EFI_WHITE:msgbox->FGColor )));
				MemFreePointer( (VOID **)&txt);
				break;
				
            case MSGBOX_TYPE_ANVPUNVP:
                txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_ANVP_OEM));

                msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );

                DrawStringWithAttribute((UINTN) (msgbox->Left + msgbox->Width/3 - 6) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==0)?EFI_WHITE:msgbox->FGColor )));
                MemFreePointer( (VOID **)&txt);

                txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_UNVP_OEM));

                msgbox->Button2Len = (UINT8)_MsgBoxOptSize(txt );
//EIP577869 update OpalPasswordSupport minimum patch <<+
                DrawStringWithAttribute((UINTN)( msgbox->Left + 2*(msgbox->Width/3) - 6) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==1)?EFI_WHITE:msgbox->FGColor )));
                MemFreePointer( (VOID **)&txt);
                break;
				
//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. >>				
			    case MSGBOX_TYPE_TDS_CONTINUESHUTDOWN:
                //LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] MSGBOX_TYPE_TDS_CONTINUESHUTDOWN entry\n"));
				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_TDS_SHUTDOWN));
				msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );
				DrawStringWithAttribute((UINTN) (msgbox->Left + msgbox->Width/3 - 6) , (UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==0)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==0)?EFI_WHITE:msgbox->FGColor )));
				MemFreePointer( (VOID **)&txt);

				txt =  HiiGetString( msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_TDS_CONTINUE));
				msgbox->Button2Len = (UINT8)_MsgBoxOptSize(txt );
				
				DrawStringWithAttribute((UINTN)( msgbox->Left + 2*(msgbox->Width/3) - 6) ,(UINTN)(msgbox->Top + msgbox->Height -2), txt, (UINT8) (((msgbox->MsgboxSel==1)? EFI_BACKGROUND_BLACK: msgbox->BGColor) | ((msgbox->MsgboxSel==1)?EFI_WHITE:msgbox->FGColor )));
				MemFreePointer( (VOID **)&txt);
				break;
//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. <<
				
			case MSGBOX_TYPE_CONTINUE :
	
#endif //#if ((LenovoTSE_SUPPORT)&&(HddSecurity_SUPPORT))				

			case MSGBOX_TYPE_OK:

			default:
			    
             #if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT == 1
                if( (msgbox->MsgBoxType & MSGBOX_TYPE_MASK) == MSGBOX_TYPE_CONTINUE)
                    txt =  HiiGetString(msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_CONTINUE));
                else
             #endif
				txt =  HiiGetString(msgbox->ControlData.ControlHandle, STRING_TOKEN(STR_CTRL_OK));
				if (NULL == txt){
					break;
				}

				msgbox->Button1Len = (UINT8)_MsgBoxOptSize(txt );
				msgbox->Button2Len = 0;
				#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT == 1
    				DrawStringWithAttribute( msgbox->Left + (msgbox->Width - EfiStrLen(txt)) /2  , msgbox->Top + msgbox->Height -2, txt, EFI_BACKGROUND_BLACK|EFI_WHITE );
				#else
			    DrawStringWithAttribute( msgbox->Left + (msgbox->Width - msgbox->Button1Len)/2  , msgbox->Top + msgbox->Height -2, txt, EFI_BACKGROUND_BLACK|EFI_WHITE );
				#endif
				MemFreePointer( (VOID **)&txt);
				break;
		} 

		FlushLines( msgbox->Top + msgbox->Height -3, msgbox->Top + msgbox->Height);
	} 

}
 
/**
    Procedure:   CallbackShowMessageBox
    Description: Callback function to Display the message box

    @param UINTN data, UINT8 type, ...

    @retval 

**/
/*
UINT8 LEMCallbackShowMessageBox( UINTN data, UINT8 type, ...)
{

	EFI_STATUS Status = EFI_SUCCESS;
	UINT8 retValue = (UINT8)-1;
	MSGBOX_DATA *msgbox = NULL;
	
	CONTROL_INFO dummy;

	gMSGBoxFlag = TRUE;


	Status = gMsgBox.Create( &msgbox );
	if ( EFI_ERROR( Status ) )
		return retValue;

	//Get the MsgBox Catagory from arg list.
	{
		va_list	ArgList = va_start(ArgList, type);
		MSGBOX_EX_CATAGORY MsgBoxcatagory = va_arg(ArgList,MSGBOX_EX_CATAGORY);
		va_end(ArgList);

		msgbox->MsgBoxCatagory = MsgBoxcatagory; 
	}
    
	MemSet( &dummy, sizeof(dummy), 0 );
	dummy.ControlHandle = (VOID*)(UINTN)INVALID_HANDLE;
	dummy.ControlPtr = (VOID*)data;
	dummy.ControlFlags.ControlVisible = TRUE;

	Status = gMsgBox.Initialize( msgbox, &dummy );
	if ( EFI_ERROR( Status ) )
		goto Done;

   //Adjust the box height..
	msgbox->Height += 1;
	
	gMsgBox.SetType( msgbox, type );
		
	retValue = (UINT8)_CallbackGetValue( msgbox );

Done:
	gMSGBoxFlag = FALSE;

	gMsgBox.Destroy( msgbox, TRUE );

	return retValue;
}
*/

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
