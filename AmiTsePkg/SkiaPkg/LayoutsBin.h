//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**     (C)Copyright 2011 - 2015, American Megatrends, Inc.     **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, 	             **//
//**					Georgia 30093  					         **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		LayoutsBin.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef LAYOUTSBIN_H
#define LAYOUTSBIN_H

#include "Efi.h"


//CTRLDisplayID
//Setup page
#define DisplayID_Page		        0x1000
#define DisplayID_Image		        0x1001
#define DisplayID_Title				0x1002
#define DisplayID_MenuLayout		0x1003
#define DisplayID_MainLayout		0x1004
#define DisplayID_NavigationLayout	0x1005
#define DisplayID_CopyRight			0x1006
#define DisplayID_MainButton		0x1007
#define DisplayID_AdvancedButton	0x1008
#define DisplayID_ChipsetButton	    0x1009
#define DisplayID_BootButton		0x100A
#define DisplayID_SecurityButton	0x100B
#define DisplayID_ExitButton		0x100C
#define DisplayID_BackButton	    0x100d
#define DisplayID_NavLayout_BackButton   0x100E
#define DisplayID_OptimizedDefaults	0x100F
#define DisplayID_PreviousValues	0x1010
#define DisplayID_SaveandExit		0x1011
#define DisplayID_SoftKBD			0x1012
#define DisplayID_DefaultButton     0x1013
//Message box
#define DisplayID_MsgBox_Page		0x1000
#define DisplayID_MsgBox_Image1		0x1001
#define DisplayID_MsgBox_Image2		0x1002
#define DisplayID_MsgBox_Title		0x1003
#define DisplayID_MsgBox_Text		0x1004
#define DisplayID_MsgBox_ButtonYes	0x1005
#define DisplayID_MsgBox_ButtonNo	0x1006
#define DisplayID_MsgBox_ButtonOk	0x1007
#define DisplayID_MsgBox_BGImage	0x1008//Background Image for Message Box
#define DisplayID_MsgBox_ButtonCustom	0x3001//Background Image for Message Box
#define DisplayID_MsgBox_ButtonCustom1	0x3002//Background Image for Message Box
#define DisplayID_MsgBox_Legend	0x3003//Background Image for Message Box
//Front page
#define DisplayID_FP_Page		        0x100
#define DisplayID_FP_Image		        0x101
#define DisplayID_FP_MenuLayout		    0x102
#define DisplayID_FP_CopyRight		    0x103
#define DisplayID_FP_Title		        0x104
#define DisplayID_FP_SetupButton		0x105
#define DisplayID_FP_BootOSButton		0x106
#define DisplayID_FP_ShellButton		0x107
#define DisplayID_FP_BootOptionsButton	0x108
#define DisplayID_FP_BBSMenuButton		0x109

//Boot options page
#define DisplayID_Boot_Page		        0x10000
#define DisplayID_Boot_Image		    0x10001
#define DisplayID_Boot_Back_Button		0x10002
#define DisplayID_Boot_Title		    0x10003
#define DisplayID_Boot_MenuLayout		0x10004
#define DisplayID_Boot_Bootorder_button	0x10005
#define DisplayID_Boot_BootOrder_List	0x10006
#define FPBootOptionHDDID		        0x10007
#define FPBootOptionUSBID		        0x10008
#define FPBootOptionNWID		        0x10009
#define FPBootOptionCDDID		        0x1000A
#define FPBootOptionFDDID		        0x1000B
#define FPBootOptionFIRMWAREID	        0x101F
#define FPBootOptionFILESYSTEMID	    0x1020
#define FPBootOptionBEVID			    0x1021
#define FPBootOptionPCMCIAID		    0x1022
#define FPBootOptionUNKNOWN		        0x1024

//BBS Menu page
#define DisplayID_BBS_Page		        0x10
#define DisplayID_BBS_Image		        0x11
#define DisplayID_BBS_Back_Button		0x12
#define DisplayID_BBS_Title		        0x13
#define DisplayID_BBS_Options_Group		0x16
#define DisplayID_BBS_Option       	    0x17 //Options of group

//PasswordPopUp
#define DisplayID_Pwd_Page		0x2000
#define DisplayID_Pwd_Image1		0x2001
#define DisplayID_Pwd_Image2		0x2002
#define DisplayID_Pwd_Title		0x2003
#define DisplayID_Pwd_VContainer		0x2004
#define DisplayID_Pwd_BF1		0x2005
#define DisplayID_Old_Pwd_Text		0x2006
#define DisplayID_OldPwd_EditBox		0x2007
#define DisplayID_Pwd_BF2		0x2008
#define DisplayID_New_Pwd_Text		0x2009
#define DisplayID_New_Pwd_EditBox		0x2010
#define DisplayID_Pwd_BF3		0x2011
#define DisplayID_Cnfrm_Pwd_Text		0x2012
#define DisplayID_Cnfrm_Pwd_EditBox		0x2013
#define DisplayID_Pwd_Button1	0x2014
#define DisplayID_Pwd_Button2	0x2015

//ListControlPopUp
#define DisplayID_LisboxPopup_Page		0x4001
#define DisplayID_LisboxPopup_Image1		0x4002
#define DisplayID_LisboxPopup_Image2		0x4003
#define DisplayID_LisboxPopup_Title		0x4004
#define DisplayID_LisboxPopup_ListControl		0x4000
#define DisplayID_LisboxPopup_Button1	0x4005
#define DisplayID_LisboxPopup_Button2	0x4006
#define DisplayID_LisboxPopup_Image3		0x4007
#define DisplayID_LisboxPopup_Help      0x4008
#define DisplayID_LisboxPopup_BF1       0x4009

//ProgressBarPopUp
#define DisplayID_ProgressBar_Page		0x1000
#define DisplayID_ProgressBar_Image1		0x1001
#define DisplayID_ProgressBar_Image2		0x1002
#define DisplayID_ProgressBar_Title		0x1003
#define DisplayID_ProgressBar_Text		0x1004
#define DisplayID_ProgressBar_Text_Percentage		0x1005
#define DisplayID_ProgrssBarControl                 0x1006
#define DisplayID_PostMgr_ProgressBar_BGImage       0x1007
//FileBrowserPopup
#define DisplayID_File_Browser_Page        	0x5000
#define DisplayID_File_Browser_Image1    	0x5001
#define DisplayID_File_Browser_Image2		0x5002
#define DisplayID_File_Browser_Title		0x5003
#define DisplayID_File_Browser_VC		0x5004
#define DisplayID_File_Browser_BF1		0x5005
#define DisplayID_File_Browser_Text1		0x5006
#define DisplayID_File_Browser_Combo1		0x5007
#define DisplayID_File_Browser_BF2		0x5008
#define DisplayID_File_Browser_Text2		0x5009
#define DisplayID_File_Browser_Text3		0x500A
#define DisplayID_File_Browser_ListBox		0x500B
#define DisplayID_File_Browser_BF3		0x500C
#define DisplayID_File_Browser_Text4		0x500D
#define DisplayID_File_Browser_EditBox1		0x500E
#define DisplayID_File_Browser_BF4		0x500F
#define DisplayID_File_Browser_Text5		0x5010
#define DisplayID_File_Browser_Combo2		0x5011
#define DisplayID_File_Browser_Button1		0x5012
#define DisplayID_File_Browser_Button2		0x5013
#define DisplayID_File_Browser_Button3		0x5014
#define DisplayID_File_Browser_EditBox2		0x5015

//DebugMessagesPopUp
#define DisplayID_Dbg_Page                  0x7000
#define DisplayID_Dbg_Background_Image      0x7001
#define DisplayID_Dbg_Panel_Image           0x7002
#define DisplayID_Dbg_Title                 0x7003
#define DisplayID_Dbg_VContainer            0x7004
#define DisplayID_Dbg_HiiFunc_BF            0x7005
#define DisplayID_Dbg_HiiFunc_Text          0x7006
#define DisplayID_Dbg_HiiFunc_CheckBox      0x7007
#define DisplayID_Dbg_HiiCallbacks_BF       0x7008
#define DisplayID_Dbg_HiiCallbacks_Text     0x7009
#define DisplayID_Dbg_HiiCallbacks_CheckBox 0x700a
#define DisplayID_Dbg_HiiNotify_BF          0x700b
#define DisplayID_Dbg_HiiNotify_Text        0x700c
#define DisplayID_HiiNotify_CheckBox        0x700d
#define DisplayID_Dbg_HiiParsing_BF         0x700e
#define DisplayID_Dbg_HiiParsing_Text       0x700f
#define DisplayID_Dbg_HiiParsing_CheckBox   0x7010
#define DisplayID_Dbg_IfrForm_BF            0x7011
#define DisplayID_Dbg_IfrForm_Text          0x7012
#define DisplayID_Dbg_IfrForm_Action        0x7013
#define DisplayID_Dbg_VarCache_BF           0x7014
#define DisplayID_Dbg_VarCache_Text         0x7015
#define DisplayID_Dbg_VarCache_Action       0x7016
#define DisplayID_Dbg_Ifr_Button            0x7017
#define DisplayID_Dbg_Var_Button            0x7018

//POSTPasswordPopUp
#define DisplayID_Post_Pwd_Page		0x6000
#define DisplayID_Post_Pwd_Image1		0x6001
#define DisplayID_Post_Pwd_Image2		0x6002
#define DisplayID_Post_Pwd_Title		0x6003
#define DisplayID_Post_Pwd_EditBox		0x6004
#define DisplayID_Post_Pwd_Label 	0x6005

//InfoBoxPopUp
#define DisplayID_PostMgr_InfoBox_Page                  0x1000
#define DisplayID_PostMgr_InfoBox_Background_Image      0x1001
#define DisplayID_PostMgr_InfoBox_Panel_Image           0x1002
#define DisplayID_PostMgr_InfoBox_Title                 0x1003
#define DisplayID_PostMgr_InfoBox_Text                  0x1004
#define DisplayID_PostMgr_InfoBox_BGImage               0x1005
//InfoBox Node Ids
#define NodeID_PostMgr_InfoBox_Page                     0x70 
#define NodeID_PostMgr_InfoBox_Background_Image         0x71
#define NodeID_PostMgr_InfoBox_Panel_Image              0x72
#define NodeID_PostMgr_InfoBox_Title                    0x73
#define NodeID_PostMgr_InfoBox_Text                     0x74
#define NodeID_PostMgr_InfoBox_BGImage                  0x75
//TextBoxPopUp
#define DisplayID_PostMgr_TextBox_Page                  0x1000
#define DisplayID_PostMgr_TextBox_Background_Image      0x1001
#define DisplayID_PostMgr_TextBox_Panel_Image           0x1002
#define DisplayID_PostMgr_TextBox_Title                 0x1003
#define DisplayID_PostMgr_TextBox_VContainer            0x1004
#define DisplayID_PostMgr_TextBox_BestFit               0x1005
#define DisplayID_PostMgr_TextBox_Label                 0x1006
#define DisplayID_PostMgr_TextBox_Input                 0x1007
#define DisplayID_PostMgr_TextBox_ButtonOk              0x1008
#define DisplayID_PostMgr_TextBox_BGImage               0x1009

//TextBox Node Ids
#define NodeID_PostMgr_TextBox_Page                     0x70 
#define NodeID_PostMgr_TextBox_Background_Image         0x71
#define NodeID_PostMgr_TextBox_Panel_Image              0x72
#define NodeID_PostMgr_TextBox_Title                    0x73
#define NodeID_PostMgr_TextBox_VContainer               0x74
#define NodeID_PostMgr_TextBox_BestFit                  0x75
#define NodeID_PostMgr_TextBox_Label                    0x76
#define NodeID_PostMgr_TextBox_Input                    0x77
#define NodeID_PostMgr_TextBox_ButtonOk                 0x78
#define NodeID_PostMgr_TextBox_BGImage                  0x79

//Node ID
//Messagebox
#define MSGBOX_PAGE                 0x3E
#define MSGBOX_IMAGE1               0x3F
#define MSGBOX_IMAGE2               0x40
#define MSG_BOX_TITLE               0x41
#define MSG_BOX_DISPLAY_TEXT        0x42
#define MSG_BOX_BUTTON_YES_TEXT        0x43
#define MSG_BOX_BUTTON_NO_TEXT        0x44
#define MSG_BOX_BUTTON_OK_TEXT        0x45
#define MSGBOX_BG_IMAGE				0X46//back ground Image for MessageBox
#define MSG_BOX_BUTTON_CUSTOM_NODE_ID				0X101
#define MSG_BOX_BUTTON_CUSTOM_NODE_ID1				0X102
#define MSGBOX_LEGEND_TEXT				0X103
//Password Node Ids
//PasswordPopUp
#define PWD_PAGE		0x18
#define PWD_IMAGE1		0x19
#define PWD_IMAGE2		0x1A
#define PWD_TITLE		0x1B
#define PWD_VC	0x1C
#define PWD_BF1		0x1D
#define PWD_OLD_TXT	0x1E
#define PWD_OLD_EDITBOX		0x1F
#define PWD_BF2		0x20
#define PWD_NEW_TXT		0x21
#define PWD_NEW_EDITBOX		0x22
#define PWD_BF3		0x23
#define PWD_CNFRM_TEXT		0x24
#define PWD_CNFRM_EDITBOX		0x25
#define PWD_BUTTON1_TEXT	0x26
#define PWD_BUTTON2_TEXT	0x27

//ListControlPopUp
#define LIST_BOX_PAGE		0x11
#define LIST_BOX__IMAGE1		0x12
#define  LIST_BOX__IMAGE2	0x13
#define LIST_BOX_TITLE		0x14
#define LIST_BOX_CONTROL		0x15
#define LIST_BOX_BUTTON1	0x16
#define LIST_BOX_BUTTON2	0x17
#define  LIST_BOX_IMAGE3	0x67
#define LIST_BOX_HELP     0x68
#define LIST_BOX_BF1     0x69
//progress bar
#define PROGRESS_BAR_PAGE              0x45
#define PROGRESS_BAR_IMAGE1              0x46
#define PROGRESS_BAR_IMAGE2              0x47
#define PROGRESS_BAR_TITLE              0x48
#define PROGRESS_BAR_DISPLAY_TEXT       0x49
#define PROGRESS_BAR_DISPLAY_PERCENT    0x4A
#define PROGRESS_BAR_DISPLAY_PROGRESS    0x4B
#define PROGRESS_BGIMAGE                 0x4C
//Setup page
#define NodeID_Page		            0x0
#define NodeID_Image		        0x1
#define NodeID_BackButton		    0x2
#define NodeID_Title			    0x3
#define NodeID_MenuLayout		    0x4
#define NodeID_NavigationLayout	    0x5
#define NodeID_PreviousValues	    0x6
#define NodeID_OptimizedDefaults    0x7
#define NodeID_NavLayoutBackButton	0x8
#define NodeID_SoftKBD			    0x9
#define NodeID_SaveandExit		    0xA
#define NodeID_MainLayout		    0xB
#define NodeID_DefaultButton       	0xC
#define NodeID_CopyRight			0xD

//Front page
#define NodeID_FP_Page		        0x28
#define NodeID_FP_Image		        0x29
#define NodeID_FP_MenuLayout		0x2A
#define NodeID_FP_CopyRight		    0x2B
#define NodeID_FP_Title		        0x2C
#define NodeID_FP_SetupButton		0x2D
#define NodeID_FP_BootOSButton		0x2E
#define NodeID_FP_ShellButton		0x2F
#define NodeID_FP_BootOptionsButton	0x30
#define NodeID_FP_BBSMenuButton		0x31

//Boot options page
#define NodeID_Boot_Page		        0x32
#define NodeID_Boot_Image		        0x33
#define NodeID_Boot_Back_Button		    0x34
#define NodeID_Boot_Title		        0x35
#define NodeID_Boot_MenuLayout		    0x36
#define NodeID_Boot_Bootorder_button	0x37
#define NodeID_Boot_BootOrder_List		0x38

//BBS Menu page
#define NodeID_BBS_Page		            0x39
#define NodeID_BBS_Image		        0x3A
#define NodeID_BBS_Back_Button		    0x3B
#define NodeID_BBS_Title		        0x3C
#define NodeID_BBS_Options_Group		0x3D



//FileBrowserPopup Node ID
#define NodeID_File_Browser_Page        	0x51
#define NodeID_File_Browser_Image1    	0x52
#define NodeID_File_Browser_Image2		0x53
#define NodeID_File_Browser_Title			0x54
#define NodeID_File_Browser_VC			0x55
#define NodeID_File_Browser_BF1			0x56
#define NodeID_File_Browser_Text1		0x57
#define NodeID_File_Browser_Combo1	0x58
#define NodeID_File_Browser_BF2			0x59
#define NodeID_File_Browser_Text2		0x5A
#define NodeID_File_Browser_Text3		0x5B
#define NodeID_File_Browser_ListBox		0x5C
#define NodeID_File_Browser_BF3			0x5D
#define NodeID_File_Browser_Text4		0x5E
#define NodeID_File_Browser_EditBox1		0x5F
#define NodeID_File_Browser_BF4			0x60
#define NodeID_File_Browser_Text5		0x61
#define NodeID_File_Browser_Combo2		0x62
#define NodeID_File_Browser_Button1		0x63
#define NodeID_File_Browser_Button2		0x64
#define NodeID_File_Browser_Button3		0x65
#define NodeID_File_Browser_EditBox2		0x66


//DebugMessages Node Ids
#define NodeID_Dbg_Page                     0x70 
#define NodeID_Dbg_Background_Image         0x71
#define NodeID_Dbg_Panel_Image              0x72
#define NodeID_Dbg_Title                    0x73
#define NodeID_Dbg_VContainer               0x74

#define NodeID_Dbg_HiiFunc_BF               0x75
#define NodeID_Dbg_HiiFunc_Text             0x76
#define NodeID_Dbg_HiiFunc_CheckBox         0x77

#define NodeID_Dbg_HiiCallbacks_BF          0x78
#define NodeID_Dbg_HiiCallbacks_Text        0x79
#define NodeID_Dbg_HiiCallbacks_CheckBox    0x7a

#define NodeID_Dbg_HiiNotify_BF             0x7b
#define NodeID_Dbg_HiiNotify_Text           0x7c
#define NodeID_HiiNotify_CheckBox           0x7d

#define NodeID_Dbg_HiiParsing_BF            0x7e
#define NodeID_Dbg_HiiParsing_Text          0x7f
#define NodeID_Dbg_HiiParsing_CheckBox      0x80

#define NodeID_Dbg_IfrForm_BF               0x81
#define NodeID_Dbg_IfrForm_Text             0x82
#define NodeID_Dbg_IfrForm_Action           0x83

#define NodeID_Dbg_VarCache_BF              0x84
#define NodeID_Dbg_VarCache_Text            0x85
#define NodeID_Dbg_VarCache_Action          0x86

//POSTPasswordPopUp
#define NodeID_Post_Pwd_Page		0x4C
#define NodeID_Post_Pwd_Image1		0x4D
#define NodeID_Post_Pwd_Image2		0x4E
#define NodeID_Post_Pwd_Title		0x4F
#define NodeID_Post_Pwd_EditBox		0x50
#define NodeID_Post_Pwd_Label        0x87


typedef
EFI_STATUS
(EFIAPI *ESA_CALLBACK) (
	VOID *
	);


typedef struct _ESA_CONTROL_NODE ESA_CONTROL_NODE;
struct _ESA_CONTROL_NODE{
	ESA_CALLBACK	CallBackFunction;
	UINT16				StringID;
	UINT32				GUIValueType;	
	UINT32				GUICtrlViewType;    
	UINT32				CTRLpaterntID;	
	UINT32              CTRLnodeID;
	UINT32				CTRLDisplayID;
};
#endif
