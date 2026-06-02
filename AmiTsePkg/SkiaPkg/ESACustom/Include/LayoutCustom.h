//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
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
// Name:		LayoutCustom.h
//
// Description:	 	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
//---------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------
#ifndef __LAYOUT_CUSTOM__H__
#define __LAYOUT_CUSTOM__H___



//Customization code can use existing view types to override the data handling without changing ESA core code.  
//Support for the new view types is only possible for advanced layout modification.  
#define Custom_View_Type_Base                   0x20000
#define Non_Hii_View_Type_GeneralHelpText       Custom_View_Type_Base + 1
#define Non_Hii_View_Type_Date_PopupPage        Custom_View_Type_Base + 2
#define Non_Hii_View_Type_Month_Value           Custom_View_Type_Base + 3
#define Non_Hii_View_Type_Day_Value             Custom_View_Type_Base + 4
#define Non_Hii_View_Type_Year_Value            Custom_View_Type_Base + 5
#define Non_Hii_View_Type_Date_Button           Custom_View_Type_Base + 6
#define Non_Hii_View_Type_Time_PopupPage        Custom_View_Type_Base + 7
#define Non_Hii_View_Type_Hour_Value            Custom_View_Type_Base + 8
#define Non_Hii_View_Type_Minute_Value          Custom_View_Type_Base + 9
#define Non_Hii_View_Type_Second_Value          Custom_View_Type_Base + 10
#define Non_Hii_View_Type_Time_Button           Custom_View_Type_Base + 11
#define Hii_View_Type_LenovoOrderedList         Custom_View_Type_Base + 12   //Container for the OL in setup
#define Hii_View_Type_MSG_Yes_button            Custom_View_Type_Base + 13
#define Hii_View_Type_MSG_No_button             Custom_View_Type_Base + 14
#define Hii_View_Type_MSG_Ok_button             Custom_View_Type_Base + 15  
#define Hii_View_Type_MSG_Custom_button         Custom_View_Type_Base + 16
#define Hii_View_Type_MSG_Custom_button1        Custom_View_Type_Base + 17    
#define Hii_View_Type_PWD_YES_button            Custom_View_Type_Base + 18
#define Hii_View_Type_PWD_NO_button             Custom_View_Type_Base + 19 
#define Non_Hii_View_Type_Date_Ok_Button        Custom_View_Type_Base + 20
#define Non_Hii_View_Type_Date_Cancel_Button    Custom_View_Type_Base + 21
#define Non_Hii_View_Type_Time_Ok_Button        Custom_View_Type_Base + 22
#define Non_Hii_View_Type_Time_Cancel_Button    Custom_View_Type_Base + 23
#define Non_Hii_View_Type_Date_Title            Custom_View_Type_Base + 24
#define Non_Hii_View_Type_Time_Title            Custom_View_Type_Base + 25
#define Non_Hii_View_Post_Pwd_Help_Line1_Text   Custom_View_Type_Base + 26 //post password
#define Non_Hii_View_Post_Pwd_Help_Line2_Text   Custom_View_Type_Base + 27 //post password
#define Hii_View_Type_BackButton_Dir            Custom_View_Type_Base + 28
#define Hii_View_Type_SubPage_Title             Custom_View_Type_Base + 29
#define Non_Hii_View_Type_MessgeBox_VC          Custom_View_Type_Base + 30
#define Non_Hii_View_Type_MessgeBox_Text        Custom_View_Type_Base + 31
#define Hii_View_Type_LenovoBootSequenceList    Custom_View_Type_Base + 32
#define Non_Hii_View_Type_Post_Pwd_KBL_Text                    Custom_View_Type_Base + 33
#define Non_Hii_View_Type_Post_Pwd_KeyboardLayout_Selection    Custom_View_Type_Base + 34
#define Non_Hii_View_Type_Post_Pwd_Button1                     Custom_View_Type_Base + 35
#define Non_Hii_View_Type_Post_Pwd_Button2                     Custom_View_Type_Base + 36
#define Non_Hii_View_Type_Post_Pwd_Toggle                      Custom_View_Type_Base + 37
#define Non_Hii_View_Type_Setup_ESC_SOFTKBD_Frame              Custom_View_Type_Base + 38
#define Non_Hii_View_Type_Setup_ESC_Button                     Custom_View_Type_Base + 39
#define Non_Hii_View_Type_Setup_SOFTKBD_Button                 Custom_View_Type_Base + 40
#define Non_Hii_View_Type_CustomFrontPage_Page                      Custom_View_Type_Base + 50
#define Non_Hii_View_Type_CustomFrontPage_Exit_Button               Custom_View_Type_Base + 51
#define Non_Hii_View_Type_CustomFrontPage_MoreSettings_Button       Custom_View_Type_Base + 52
#define Non_Hii_View_Type_CustomFrontPage_BiosInfo_CPU_Info           Custom_View_Type_Base + 53
#define Non_Hii_View_Type_CustomFrontPage_BiosInfo_GPU_Info           Custom_View_Type_Base + 54
#define Non_Hii_View_Type_CustomFrontPage_BiosInfo_BIOSVersion_Info   Custom_View_Type_Base + 55
#define Non_Hii_View_Type_CustomFrontPage_BiosInfo_SN_Info            Custom_View_Type_Base + 56
#define Non_Hii_View_Type_CustomFrontPage_Text                      Custom_View_Type_Base + 57
#define Non_Hii_View_Type_CustomFrontPage_PMode_Inte                Custom_View_Type_Base + 58
#define Non_Hii_View_Type_CustomFrontPage_PMode_Perf                Custom_View_Type_Base + 59
#define Non_Hii_View_Type_CustomFrontPage_PMode_Sav                 Custom_View_Type_Base + 60
#define Non_Hii_View_Type_CustomFrontPage_PMode_Full                Custom_View_Type_Base + 61
#define Non_Hii_View_Type_CustomFrontPage_CPU_Selection				Custom_View_Type_Base + 62
#define Non_Hii_View_Type_CustomFrontPage_RAM_Selection				Custom_View_Type_Base + 63
#define Non_Hii_View_Type_CustomFrontPage_LED_Selection				Custom_View_Type_Base + 64
#define Non_Hii_View_Type_CustomFrontPage_BootDevice_OLC            Custom_View_Type_Base + 65
#define Non_Hii_View_Type_CustomFrontPage_BootDevice_LegacyBtn      Custom_View_Type_Base + 66
#define Non_Hii_View_Type_CustomFrontPage_Entry_Button               Custom_View_Type_Base + 67
#define Non_Hii_View_Type_FrontExit_PopupPage                   Custom_View_Type_Base + 80
#define Non_Hii_View_Type_FrontExit_Title                       Custom_View_Type_Base + 81
#define Non_Hii_View_Type_FrontExit_Save_Button                 Custom_View_Type_Base + 82
#define Non_Hii_View_Type_FrontExit_Discard_Button              Custom_View_Type_Base + 83
#define Non_Hii_View_Type_FrontExit_Cancel_Button               Custom_View_Type_Base + 84
#define Non_Hii_View_Type_BackBtn_Gaming                        Custom_View_Type_Base + 90
#define Non_Hii_View_Type_Setup_Pwd_ShowPassword_Text           Custom_View_Type_Base + 100
#define Non_Hii_View_Type_Setup_Pwd_Toggle                      Custom_View_Type_Base + 101
#define Non_Hii_View_Type_Setup_Pwd_Toggle_Text                 Custom_View_Type_Base + 102
#define Non_Hii_View_Type_Setup_Pwd_KBL_Text                    Custom_View_Type_Base + 103
#define Non_Hii_View_Type_Setup_Pwd_KBL_Selection               Custom_View_Type_Base + 104
#define Hii_View_Type_MSG_Custom_button2                        Custom_View_Type_Base + 105

// Display IDs to be used with new controls
// Since used in ESA_HII_CONTROL_MAP, new display IDs should be defined as TOKENs
#define GUICtrlDisplayID_CUSTOMBASE             0x20000
#define DisplayID_TitleImage                    GUICtrlDisplayID_CUSTOMBASE + 1
#define DisplayID_LogoImage                     GUICtrlDisplayID_CUSTOMBASE + 2
#define DisplayID_VerticalSeparator             GUICtrlDisplayID_CUSTOMBASE + 3
#define DisplayID_HorizontalSeparator           GUICtrlDisplayID_CUSTOMBASE + 4
#define DisplayID_HelpHelpKey                   GUICtrlDisplayID_CUSTOMBASE + 5
#define DisplayID_HelpHelpText                  GUICtrlDisplayID_CUSTOMBASE + 6
#define DisplayID_HelpSelectItemKey             GUICtrlDisplayID_CUSTOMBASE + 7
#define DisplayID_HelpSelectItemText            GUICtrlDisplayID_CUSTOMBASE + 8
#define DisplayID_HelpChangeValueKey            GUICtrlDisplayID_CUSTOMBASE + 9
#define DisplayID_HelpChangeValueText           GUICtrlDisplayID_CUSTOMBASE + 10
#define DisplayID_HelpDefaultsKey               GUICtrlDisplayID_CUSTOMBASE + 11
#define DisplayID_HelpDefaultsText              GUICtrlDisplayID_CUSTOMBASE + 12
#define DisplayID_HelpExitKey                   GUICtrlDisplayID_CUSTOMBASE + 13
#define DisplayID_HelpExitText                  GUICtrlDisplayID_CUSTOMBASE + 14
#define DisplayID_HelpSelectMenuKey             GUICtrlDisplayID_CUSTOMBASE + 15
#define DisplayID_HelpSelectMenuText            GUICtrlDisplayID_CUSTOMBASE + 16
#define DisplayID_HelpSelectSubMenuKey          GUICtrlDisplayID_CUSTOMBASE + 17
#define DisplayID_HelpSelectSubMenuText         GUICtrlDisplayID_CUSTOMBASE + 18
#define DisplayID_HelpSaveExitKey               GUICtrlDisplayID_CUSTOMBASE + 19
#define DisplayID_HelpSaveExitText              GUICtrlDisplayID_CUSTOMBASE + 20
#define DisplayID_PowerButton                   GUICtrlDisplayID_CUSTOMBASE + 21
#define GUICtrlDisplayID_MainPage_Normal                    GUICtrlDisplayID_CUSTOMBASE + 22
#define GUICtrlDisplayID_MainPage_TextLabel                 GUICtrlDisplayID_CUSTOMBASE + 23
#define GUICtrlDisplayID_MainPage_Help                      GUICtrlDisplayID_CUSTOMBASE + 24
#define GUICtrlDisplayID_MainPage_Value                     GUICtrlDisplayID_CUSTOMBASE + 25
#define GUICtrlDisplayID_MainPage_TextValue                 GUICtrlDisplayID_CUSTOMBASE + 26
#define GUICtrlDisplayID_MainPage_checkbox_label            GUICtrlDisplayID_CUSTOMBASE + 27
#define GUICtrlDisplayID_MainPage_ComboControl_label        GUICtrlDisplayID_CUSTOMBASE + 28
#define GUICtrlDisplayID_MainPage_Order_List                GUICtrlDisplayID_CUSTOMBASE + 29
#define GUICtrlDisplayID_MainPage_OrderList_label           GUICtrlDisplayID_CUSTOMBASE + 30
#define DisplayID_MsgBox_Image3                             GUICtrlDisplayID_CUSTOMBASE + 31
#define DisplayID_MsgBox_Image4                             GUICtrlDisplayID_CUSTOMBASE + 32
#define DisplayID_MsgBox_Image5                             GUICtrlDisplayID_CUSTOMBASE + 33
#define GUICtrlDisplayID_DateTimePromptLabel                GUICtrlDisplayID_CUSTOMBASE + 34
#define GUICtrlDisplayID_DateTime_Help                      GUICtrlDisplayID_CUSTOMBASE + 35
#define GUICtrlDisplayID_CustomDateControl                  GUICtrlDisplayID_CUSTOMBASE + 36
#define DisplayID_Date_PopupPage                            GUICtrlDisplayID_CUSTOMBASE + 37
#define DisplayID_Date_PopupPage_BG                         GUICtrlDisplayID_CUSTOMBASE + 38
#define DisplayID_Date_BG_Shadow                            GUICtrlDisplayID_CUSTOMBASE + 39
#define DisplayID_Date_MsgBox                               GUICtrlDisplayID_CUSTOMBASE + 40
#define DisplayID_Date_Title                                GUICtrlDisplayID_CUSTOMBASE + 41
#define DisplayID_Date_Month_Plus                           GUICtrlDisplayID_CUSTOMBASE + 42
#define DisplayID_Date_Month_Minus                          GUICtrlDisplayID_CUSTOMBASE + 43
#define DisplayID_Date_MonthVal                             GUICtrlDisplayID_CUSTOMBASE + 44
#define DisplayID_Date_Day_Plus                             GUICtrlDisplayID_CUSTOMBASE + 45
#define DisplayID_Date_Day_Minus                            GUICtrlDisplayID_CUSTOMBASE + 46
#define DisplayID_Date_DayVal                               GUICtrlDisplayID_CUSTOMBASE + 47
#define DisplayID_Date_Year_Plus                            GUICtrlDisplayID_CUSTOMBASE + 48
#define DisplayID_Date_Year_Minus                           GUICtrlDisplayID_CUSTOMBASE + 49
#define DisplayID_Date_YearVal                              GUICtrlDisplayID_CUSTOMBASE + 50
#define DisplayID_Date_ButtonOk                             GUICtrlDisplayID_CUSTOMBASE + 51
#define DisplayID_Date_ButtonCancel                         GUICtrlDisplayID_CUSTOMBASE + 52
#define GUICtrlDisplayID_CustomComboControl                 GUICtrlDisplayID_CUSTOMBASE + 53
#define DisplayID_CustomMainButton                          GUICtrlDisplayID_CUSTOMBASE + 54                    
#define DisplayID_CustomAdvancedButton                      GUICtrlDisplayID_CUSTOMBASE + 55
#define DisplayID_CustomChipsetButton                       GUICtrlDisplayID_CUSTOMBASE + 56
#define DisplayID_CustomPowerButton                         GUICtrlDisplayID_CUSTOMBASE + 57
#define DisplayID_CustomBootButton                          GUICtrlDisplayID_CUSTOMBASE + 58
#define DisplayID_CustomSecurityButton                      GUICtrlDisplayID_CUSTOMBASE + 59
#define DisplayID_CustomExitButton                          GUICtrlDisplayID_CUSTOMBASE + 60
#define GUICtrlDisplayID_CustomTimeControl                  GUICtrlDisplayID_CUSTOMBASE + 61
#define DisplayID_Time_PopupPage                            GUICtrlDisplayID_CUSTOMBASE + 62
#define DisplayID_Time_PopupPage_BG                         GUICtrlDisplayID_CUSTOMBASE + 63
#define DisplayID_Time_BG_Shadow                            GUICtrlDisplayID_CUSTOMBASE + 64
#define DisplayID_Time_MsgBox                               GUICtrlDisplayID_CUSTOMBASE + 65
#define DisplayID_Time_Title                                GUICtrlDisplayID_CUSTOMBASE + 66
#define DisplayID_Time_Hour_Plus                            GUICtrlDisplayID_CUSTOMBASE + 67
#define DisplayID_Time_Hour_Minus                           GUICtrlDisplayID_CUSTOMBASE + 68
#define DisplayID_Time_HourVal                              GUICtrlDisplayID_CUSTOMBASE + 69
#define DisplayID_Time_Minute_Plus                          GUICtrlDisplayID_CUSTOMBASE + 70
#define DisplayID_Time_Minute_Minus                         GUICtrlDisplayID_CUSTOMBASE + 71
#define DisplayID_Time_MinuteVal                            GUICtrlDisplayID_CUSTOMBASE + 72
#define DisplayID_Time_Second_Plus                          GUICtrlDisplayID_CUSTOMBASE + 73
#define DisplayID_Time_Second_Minus                         GUICtrlDisplayID_CUSTOMBASE + 74
#define DisplayID_Time_SecondVal                            GUICtrlDisplayID_CUSTOMBASE + 75
#define DisplayID_Time_ButtonOk                             GUICtrlDisplayID_CUSTOMBASE + 76
#define DisplayID_Time_ButtonCancel                         GUICtrlDisplayID_CUSTOMBASE + 77
#define DisplayID_LenovoOrderedList_Page                    GUICtrlDisplayID_CUSTOMBASE + 78    //Container for the Ordered list  in setup
#define DisplayID_PostMenu_Image                            GUICtrlDisplayID_CUSTOMBASE + 79
#define DisplayID_CustomBestFitFocus                        GUICtrlDisplayID_CUSTOMBASE + 80
#define DisplayID_Post_Pwd_Image3                           GUICtrlDisplayID_CUSTOMBASE + 81 //post password
#define DisplayID_Post_Pwd_Image4                           GUICtrlDisplayID_CUSTOMBASE + 82 //post password
#define DisplayID_Post_Pwd_Image5                           GUICtrlDisplayID_CUSTOMBASE + 83 //post password
#define DisplayID_Post_Pwd_Title2                           GUICtrlDisplayID_CUSTOMBASE + 84 //post password
#define DisplayID_Post_Pwd_EditBox2                         GUICtrlDisplayID_CUSTOMBASE + 85 //post password
#define DisplayID_Post_Pwd_Tip1_HotKey                      GUICtrlDisplayID_CUSTOMBASE + 86 //post password
#define DisplayID_Post_Pwd_Tip1_Text                        GUICtrlDisplayID_CUSTOMBASE + 87 //post password
#define DisplayID_Post_Pwd_Tip2_HotKey                      GUICtrlDisplayID_CUSTOMBASE + 88 //post password
#define DisplayID_Post_Pwd_Tip2_Text                        GUICtrlDisplayID_CUSTOMBASE + 89 //post password
#define DisplayID_MsgBox_Image6                             GUICtrlDisplayID_CUSTOMBASE + 90
#define DisplayID_MsgBox_Image7                             GUICtrlDisplayID_CUSTOMBASE + 91
#define DisplayID_MsgBox_ErrorText                          GUICtrlDisplayID_CUSTOMBASE + 92
#define DisplayID_SubmenuBestFitFocus                       GUICtrlDisplayID_CUSTOMBASE + 93
#define GUICtrlDisplayID_Image_Submenu                      GUICtrlDisplayID_CUSTOMBASE + 94
#define GUICtrlDisplayID_Submenu_Help                       GUICtrlDisplayID_CUSTOMBASE + 95
#define DisplayID_Post_Pwd_Separator                        GUICtrlDisplayID_CUSTOMBASE + 96
#define DisplayID_PostMgr_Image3                            GUICtrlDisplayID_CUSTOMBASE + 97
#define DisplayID_MsgBox_Text2                              GUICtrlDisplayID_CUSTOMBASE + 98
#define DisplayID_Pwd_Image3                                GUICtrlDisplayID_CUSTOMBASE + 99
#define DisplayID_TitleImage2                               GUICtrlDisplayID_CUSTOMBASE + 100
#define DisplayID_Post_Pwd_Help_Line1_Text                  GUICtrlDisplayID_CUSTOMBASE + 101 //post password
#define DisplayID_Post_Pwd_Help_Line2_Text                  GUICtrlDisplayID_CUSTOMBASE + 102 //post password
#define DisplayID_Post_Pwd_Separator2                       GUICtrlDisplayID_CUSTOMBASE + 103
#define DisplayID_Pwd_Separator                             GUICtrlDisplayID_CUSTOMBASE + 104
#define GUICtrlDisplayID_BackButton_Dir                     GUICtrlDisplayID_CUSTOMBASE + 105
#define GUICtrlDisplayID_SubPage_Title                      GUICtrlDisplayID_CUSTOMBASE + 106
#define DisplayID_MessgeBox_VC                              GUICtrlDisplayID_CUSTOMBASE + 107
#define DisplayID_LenovoBootSequenceList_Page               GUICtrlDisplayID_CUSTOMBASE + 108
#define DisplayID_TitleImage_WS                             GUICtrlDisplayID_CUSTOMBASE + 109
#define DisplayID_Post_Pwd_KeyboardLayout_Selection         GUICtrlDisplayID_CUSTOMBASE + 110
#define DisplayID_Post_Pwd_ShowPassword                     GUICtrlDisplayID_CUSTOMBASE + 111
#define DisplayID_Post_Pwd_KB_Layout                        GUICtrlDisplayID_CUSTOMBASE + 112
#define DisplayID_Post_Pwd_Button1                          GUICtrlDisplayID_CUSTOMBASE + 113
#define DisplayID_Post_Pwd_Button2                          GUICtrlDisplayID_CUSTOMBASE + 114
#define DisplayID_Post_Pwd_Toggle                           GUICtrlDisplayID_CUSTOMBASE + 115
#define DisplayID_Post_Pwd_Toggle_Text                      GUICtrlDisplayID_CUSTOMBASE + 116
#define GUICtrlDisplayID_EditboxLabel                       GUICtrlDisplayID_CUSTOMBASE + 117
#define DisplayID_Setup_ESC_SOFTKBD_Frame                   GUICtrlDisplayID_CUSTOMBASE + 118
#define DisplayID_Setup_ESC_Button                          GUICtrlDisplayID_CUSTOMBASE + 119
#define DisplayID_Setup_SOFTKBD_Button                      GUICtrlDisplayID_CUSTOMBASE + 120
#define DisplayID_CustomFrontPage_Page                      GUICtrlDisplayID_CUSTOMBASE + 130
#define DisplayID_CustomFrontPage_BG                        GUICtrlDisplayID_CUSTOMBASE + 131
#define DisplayID_CustomFrontPage_Logo                      GUICtrlDisplayID_CUSTOMBASE + 132
#define DisplayID_CustomFrontPage_BtnExit                   GUICtrlDisplayID_CUSTOMBASE + 133
#define DisplayID_CustomFrontPage_BtnMoreSettings           GUICtrlDisplayID_CUSTOMBASE + 134
#define DisplayID_CustomFrontPage_MoreSettings_Button       GUICtrlDisplayID_CUSTOMBASE + 135
#define DisplayID_CustomFrontPage_BiosInfo_CPU_Image          GUICtrlDisplayID_CUSTOMBASE + 136
#define DisplayID_CustomFrontPage_BiosInfo_CPU_Info           GUICtrlDisplayID_CUSTOMBASE + 137
#define DisplayID_CustomFrontPage_BiosInfo_GPU_Image          GUICtrlDisplayID_CUSTOMBASE + 138
#define DisplayID_CustomFrontPage_BiosInfo_GPU_Info           GUICtrlDisplayID_CUSTOMBASE + 139
#define DisplayID_CustomFrontPage_BiosInfo_BIOSVersion_Image  GUICtrlDisplayID_CUSTOMBASE + 140
#define DisplayID_CustomFrontPage_BiosInfo_BIOSVersion_Info   GUICtrlDisplayID_CUSTOMBASE + 141
#define DisplayID_CustomFrontPage_BiosInfo_SN_Image           GUICtrlDisplayID_CUSTOMBASE + 142
#define DisplayID_CustomFrontPage_BiosInfo_SN_Info            GUICtrlDisplayID_CUSTOMBASE + 143
#define DisplayID_CustomFrontPage_Legend1_Title             GUICtrlDisplayID_CUSTOMBASE + 144
#define DisplayID_CustomFrontPage_Legend1_Content           GUICtrlDisplayID_CUSTOMBASE + 145
#define DisplayID_CustomFrontPage_Legend2_Title             GUICtrlDisplayID_CUSTOMBASE + 146
#define DisplayID_CustomFrontPage_Legend2_Content           GUICtrlDisplayID_CUSTOMBASE + 147
#define DisplayID_CustomFrontPage_Legend3_Title             GUICtrlDisplayID_CUSTOMBASE + 148
#define DisplayID_CustomFrontPage_Legend3_Content           GUICtrlDisplayID_CUSTOMBASE + 149
#define DisplayID_CustomFrontPage_PMode_Title               GUICtrlDisplayID_CUSTOMBASE + 150
#define DisplayID_CustomFrontPage_PMode_Intelligent         GUICtrlDisplayID_CUSTOMBASE + 151
#define DisplayID_CustomFrontPage_PMode_Perform             GUICtrlDisplayID_CUSTOMBASE + 152
#define DisplayID_CustomFrontPage_PMode_Saving              GUICtrlDisplayID_CUSTOMBASE + 153
#define DisplayID_CustomFrontPage_PMode_Full                GUICtrlDisplayID_CUSTOMBASE + 154
#define DisplayID_CustomFrontPage_CPU_Title					GUICtrlDisplayID_CUSTOMBASE + 155
#define DisplayID_CustomFrontPage_CPU_Selection				GUICtrlDisplayID_CUSTOMBASE + 156
#define DisplayID_CustomFrontPage_RAM_Title					GUICtrlDisplayID_CUSTOMBASE + 157
#define DisplayID_CustomFrontPage_RAM_Selection				GUICtrlDisplayID_CUSTOMBASE + 158
#define DisplayID_CustomFrontPage_LED_Title					GUICtrlDisplayID_CUSTOMBASE + 159
#define DisplayID_CustomFrontPage_LED_Selection				GUICtrlDisplayID_CUSTOMBASE + 160
#define DisplayID_CustomFrontPage_BootDevice_Title          GUICtrlDisplayID_CUSTOMBASE + 161
#define DisplayID_CustomFrontPage_BootDevice_OLC            GUICtrlDisplayID_CUSTOMBASE + 162
#define DisplayID_CustomFrontPage_BootDevice_LegacyBtn      GUICtrlDisplayID_CUSTOMBASE + 163
#define DisplayID_CustomFrontPage_BtnEntry                  GUICtrlDisplayID_CUSTOMBASE + 164
#define DisplayID_FrontExit_PopupPage                       GUICtrlDisplayID_CUSTOMBASE + 170
#define DisplayID_FrontExit_PopupPage_BG                    GUICtrlDisplayID_CUSTOMBASE + 171
#define DisplayID_FrontExit_MsgBox                          GUICtrlDisplayID_CUSTOMBASE + 172
#define DisplayID_FrontExit_Title                           GUICtrlDisplayID_CUSTOMBASE + 173
#define DisplayID_FrontExit_ButtonSave                      GUICtrlDisplayID_CUSTOMBASE + 174
#define DisplayID_FrontExit_ButtonDiscard                   GUICtrlDisplayID_CUSTOMBASE + 175
#define DisplayID_FrontExit_ButtonCancel                    GUICtrlDisplayID_CUSTOMBASE + 176
#define DisplayID_BackBtn_Gaming                            GUICtrlDisplayID_CUSTOMBASE + 180
#define DisplayID_LogoImage_Gaming                          GUICtrlDisplayID_CUSTOMBASE + 181
#define DisplayID_HelpExitText_Gaming                       GUICtrlDisplayID_CUSTOMBASE + 182
#define DisplayID_CustomFrontPage_PMode_CtrlQString         GUICtrlDisplayID_CUSTOMBASE + 183
#define DisplayID_Setup_Pwd_ShowPassword_Text               GUICtrlDisplayID_CUSTOMBASE + 190
#define DisplayID_Setup_Pwd_Toggle                          GUICtrlDisplayID_CUSTOMBASE + 191
#define DisplayID_Setup_Pwd_Toggle_Text                     GUICtrlDisplayID_CUSTOMBASE + 192
#define DisplayID_Setup_Pwd_KBL_Text                        GUICtrlDisplayID_CUSTOMBASE + 193
#define DisplayID_Setup_Pwd_KBL_Selection                   GUICtrlDisplayID_CUSTOMBASE + 194
#define DisplayID_TitleImage_EDGE                           GUICtrlDisplayID_CUSTOMBASE + 195
#define DisplayID_MsgBox_Separator                          GUICtrlDisplayID_CUSTOMBASE + 196
#define DisplayID_MsgBox_ButtonCustom2                      GUICtrlDisplayID_CUSTOMBASE + 197
#define DisplayID_TitleImage_ODM                            GUICtrlDisplayID_CUSTOMBASE + 198
#define DisplayID_LogoImage_ODM                             GUICtrlDisplayID_CUSTOMBASE + 199
#define DisplayID_CustomFrontPage_Logo_ODM                  GUICtrlDisplayID_CUSTOMBASE + 200


#define CtrlNodeID_CUSTOMBASE		            0x20000
#define NodeID_TitleImage                       CtrlNodeID_CUSTOMBASE + 1
#define NodeID_LogoImage                        CtrlNodeID_CUSTOMBASE + 2
#define NodeID_VerticalSeparator                CtrlNodeID_CUSTOMBASE + 3
#define NodeID_HorizontalSeparator              CtrlNodeID_CUSTOMBASE + 4
#define NodeID_HelpHelpKey                      CtrlNodeID_CUSTOMBASE + 5
#define NodeID_HelpHelpText                     CtrlNodeID_CUSTOMBASE + 6
#define NodeID_HelpSelectItemKey                CtrlNodeID_CUSTOMBASE + 7
#define NodeID_HelpSelectItemText               CtrlNodeID_CUSTOMBASE + 8
#define NodeID_HelpChangeValueKey               CtrlNodeID_CUSTOMBASE + 9
#define NodeID_HelpChangeValueText              CtrlNodeID_CUSTOMBASE + 10
#define NodeID_HelpDefaultsKey                  CtrlNodeID_CUSTOMBASE + 11
#define NodeID_HelpDefaultsText                 CtrlNodeID_CUSTOMBASE + 12
#define NodeID_HelpExitKey                      CtrlNodeID_CUSTOMBASE + 13
#define NodeID_HelpExitText                     CtrlNodeID_CUSTOMBASE + 14
#define NodeID_HelpSelectMenuKey                CtrlNodeID_CUSTOMBASE + 15
#define NodeID_HelpSelectMenuText               CtrlNodeID_CUSTOMBASE + 16
#define NodeID_HelpSelectSubMenuKey             CtrlNodeID_CUSTOMBASE + 17
#define NodeID_HelpSelectSubMenuText            CtrlNodeID_CUSTOMBASE + 18
#define NodeID_HelpSaveExitKey                  CtrlNodeID_CUSTOMBASE + 19
#define NodeID_HelpSaveExitText                 CtrlNodeID_CUSTOMBASE + 20
#define NodeID_MsgBox_Image3                    CtrlNodeID_CUSTOMBASE + 21
#define NodeID_MsgBox_Image4                    CtrlNodeID_CUSTOMBASE + 22
#define NodeID_MsgBox_Image5                    CtrlNodeID_CUSTOMBASE + 23
#define NodeID_Date_PopupPage                   CtrlNodeID_CUSTOMBASE + 24
#define NodeID_Date_PopupPage_BG                CtrlNodeID_CUSTOMBASE + 25
#define NodeID_Date_BG_Shadow                   CtrlNodeID_CUSTOMBASE + 26
#define NodeID_Date_MsgBox                      CtrlNodeID_CUSTOMBASE + 27
#define NodeID_Date_PopupPage_Title             CtrlNodeID_CUSTOMBASE + 28
#define NodeID_Date_Month_Plus                  CtrlNodeID_CUSTOMBASE + 29
#define NodeID_Date_Month_Minus                 CtrlNodeID_CUSTOMBASE + 30
#define NodeID_Date_MonthVal                    CtrlNodeID_CUSTOMBASE + 31
#define NodeID_Date_Day_Plus                    CtrlNodeID_CUSTOMBASE + 32
#define NodeID_Date_Day_Minus                   CtrlNodeID_CUSTOMBASE + 33
#define NodeID_Date_DayVal                      CtrlNodeID_CUSTOMBASE + 34
#define NodeID_Date_Year_Plus                   CtrlNodeID_CUSTOMBASE + 35
#define NodeID_Date_Year_Minus                  CtrlNodeID_CUSTOMBASE + 36
#define NodeID_Date_YearVal                     CtrlNodeID_CUSTOMBASE + 37
#define NodeID_Date_PopupPage_Ok                CtrlNodeID_CUSTOMBASE + 38
#define NodeID_Date_PopupPage_Cancel            CtrlNodeID_CUSTOMBASE + 39
#define NodeID_Time_PopupPage                   CtrlNodeID_CUSTOMBASE + 40
#define NodeID_Time_PopupPage_BG                CtrlNodeID_CUSTOMBASE + 41
#define NodeID_Time_BG_Shadow                   CtrlNodeID_CUSTOMBASE + 42
#define NodeID_Time_MsgBox                      CtrlNodeID_CUSTOMBASE + 43
#define NodeID_Time_PopupPage_Title             CtrlNodeID_CUSTOMBASE + 44
#define NodeID_Time_Hour_Plus                   CtrlNodeID_CUSTOMBASE + 45
#define NodeID_Time_Hour_Minus                  CtrlNodeID_CUSTOMBASE + 46
#define NodeID_Time_HourVal                     CtrlNodeID_CUSTOMBASE + 47
#define NodeID_Time_Minute_Plus                 CtrlNodeID_CUSTOMBASE + 48
#define NodeID_Time_Minute_Minus                CtrlNodeID_CUSTOMBASE + 49
#define NodeID_Time_MinuteVal                   CtrlNodeID_CUSTOMBASE + 50
#define NodeID_Time_Second_Plus                 CtrlNodeID_CUSTOMBASE + 51
#define NodeID_Time_Second_Minus                CtrlNodeID_CUSTOMBASE + 52
#define NodeID_Time_SecondVal                   CtrlNodeID_CUSTOMBASE + 53
#define NodeID_Time_PopupPage_Ok                CtrlNodeID_CUSTOMBASE + 54
#define NodeID_Time_PopupPage_Cancel            CtrlNodeID_CUSTOMBASE + 55
#define NodeID_Post_Pwd_Image3                  CtrlNodeID_CUSTOMBASE + 56 //post password
#define NodeID_Post_Pwd_Image4                  CtrlNodeID_CUSTOMBASE + 57 //post password
#define NodeID_Post_Pwd_Image5                  CtrlNodeID_CUSTOMBASE + 58 //post password
#define NodeID_Post_Pwd_Title2                  CtrlNodeID_CUSTOMBASE + 59 //post password
#define NodeID_Post_Pwd_EditBox2                CtrlNodeID_CUSTOMBASE + 60 //post password
#define NodeID_Post_Pwd_Tip1_HotKey             CtrlNodeID_CUSTOMBASE + 61 //post password
#define NodeID_Post_Pwd_Tip1_Text               CtrlNodeID_CUSTOMBASE + 62 //post password
#define NodeID_Post_Pwd_Tip2_HotKey             CtrlNodeID_CUSTOMBASE + 63 //post password
#define NodeID_Post_Pwd_Tip2_Text               CtrlNodeID_CUSTOMBASE + 64 //post password
#define NodeID_MsgBox_Image6                    CtrlNodeID_CUSTOMBASE + 65
#define NodeID_MsgBox_Image7                    CtrlNodeID_CUSTOMBASE + 66
#define NodeID_MsgBox_ErrorText                 CtrlNodeID_CUSTOMBASE + 67
#define NodeID_Post_Pwd_Separator               CtrlNodeID_CUSTOMBASE + 68
#define NodeID_PostMgr_InfoBox_Image3           CtrlNodeID_CUSTOMBASE + 69
#define NodeID_ProgressBar_Image3               CtrlNodeID_CUSTOMBASE + 70
#define NodeID_PostMgr_TextBox_Image3           CtrlNodeID_CUSTOMBASE + 71
#define MSG_BOX_DISPLAY_TEXT2                   CtrlNodeID_CUSTOMBASE + 72
#define NodeID_Pwd_Image3                       CtrlNodeID_CUSTOMBASE + 73
#define NodeID_TitleImage2                      CtrlNodeID_CUSTOMBASE + 74
#define NodeID_Post_Pwd_Help_Line1_Text         CtrlNodeID_CUSTOMBASE + 75 //post password
#define NodeID_Post_Pwd_Help_Line2_Text         CtrlNodeID_CUSTOMBASE + 76 //post password
#define NodeID_Post_Pwd_Separator2              CtrlNodeID_CUSTOMBASE + 77
#define NodeID_Pwd_Separator                    CtrlNodeID_CUSTOMBASE + 78
#define NodeID_MessgeBox_VC                     CtrlNodeID_CUSTOMBASE + 79
#define NodeID_TitleImage_WS                    CtrlNodeID_CUSTOMBASE + 80
#define NodeID_Post_Pwd_KeyboardLayout_Selection    CtrlNodeID_CUSTOMBASE + 81
#define NodeID_Post_Pwd_ShowPassword                CtrlNodeID_CUSTOMBASE + 82
#define NodeID_Post_Pwd_KB_Layout                   CtrlNodeID_CUSTOMBASE + 83
#define NodeID_Post_Pwd_Button1                     CtrlNodeID_CUSTOMBASE + 84
#define NodeID_Post_Pwd_Button2                     CtrlNodeID_CUSTOMBASE + 85
#define NodeID_Post_Pwd_Toggle                      CtrlNodeID_CUSTOMBASE + 86
#define NodeID_Post_Pwd_Toggle_Text                 CtrlNodeID_CUSTOMBASE + 87
#define NodeID_Setup_ESC_SOFTKBD_Frame              CtrlNodeID_CUSTOMBASE + 88
#define NodeID_Setup_ESC_Button                     CtrlNodeID_CUSTOMBASE + 89
#define NodeID_Setup_SOFTKBD_Button                 CtrlNodeID_CUSTOMBASE + 90
#define NodeID_CustomFrontPage_Page                 CtrlNodeID_CUSTOMBASE + 100
#define NodeID_CustomFrontPage_BG                   CtrlNodeID_CUSTOMBASE + 101
#define NodeID_CustomFrontPage_Logo                 CtrlNodeID_CUSTOMBASE + 102
#define NodeID_CustomFrontPage_BtnExit              CtrlNodeID_CUSTOMBASE + 103
#define NodeID_CustomFrontPage_BtnMoreSettings      CtrlNodeID_CUSTOMBASE + 104
#define NodeID_CustomFrontPage_BiosInfo_CPU_Image          CtrlNodeID_CUSTOMBASE + 105
#define NodeID_CustomFrontPage_BiosInfo_CPU_Info           CtrlNodeID_CUSTOMBASE + 106
#define NodeID_CustomFrontPage_BiosInfo_GPU_Image          CtrlNodeID_CUSTOMBASE + 107
#define NodeID_CustomFrontPage_BiosInfo_GPU_Info           CtrlNodeID_CUSTOMBASE + 108
#define NodeID_CustomFrontPage_BiosInfo_BIOSVersion_Image  CtrlNodeID_CUSTOMBASE + 109
#define NodeID_CustomFrontPage_BiosInfo_BIOSVersion_Info   CtrlNodeID_CUSTOMBASE + 110
#define NodeID_CustomFrontPage_BiosInfo_SN_Image           CtrlNodeID_CUSTOMBASE + 111
#define NodeID_CustomFrontPage_BiosInfo_SN_Info            CtrlNodeID_CUSTOMBASE + 112
#define NodeID_CustomFrontPage_Legend1_Title        CtrlNodeID_CUSTOMBASE + 113
#define NodeID_CustomFrontPage_Legend1_Content      CtrlNodeID_CUSTOMBASE + 114
#define NodeID_CustomFrontPage_Legend2_Title        CtrlNodeID_CUSTOMBASE + 115
#define NodeID_CustomFrontPage_Legend2_Content      CtrlNodeID_CUSTOMBASE + 116
#define NodeID_CustomFrontPage_Legend3_Title        CtrlNodeID_CUSTOMBASE + 117
#define NodeID_CustomFrontPage_Legend3_Content      CtrlNodeID_CUSTOMBASE + 118
#define NodeID_CustomFrontPage_PMode_Title          CtrlNodeID_CUSTOMBASE + 119
#define NodeID_CustomFrontPage_PMode_Intelligent    CtrlNodeID_CUSTOMBASE + 120
#define NodeID_CustomFrontPage_PMode_Perform        CtrlNodeID_CUSTOMBASE + 122
#define NodeID_CustomFrontPage_PMode_Saving         CtrlNodeID_CUSTOMBASE + 123
#define NodeID_CustomFrontPage_PMode_Full           CtrlNodeID_CUSTOMBASE + 124
#define NodeID_CustomFrontPage_CPU_Title			CtrlNodeID_CUSTOMBASE + 125
#define NodeID_CustomFrontPage_CPU_Selection		CtrlNodeID_CUSTOMBASE + 126
#define NodeID_CustomFrontPage_RAM_Title			CtrlNodeID_CUSTOMBASE + 127
#define NodeID_CustomFrontPage_RAM_Selection		CtrlNodeID_CUSTOMBASE + 128
#define NodeID_CustomFrontPage_LED_Title			CtrlNodeID_CUSTOMBASE + 129
#define NodeID_CustomFrontPage_LED_Selection		CtrlNodeID_CUSTOMBASE + 130
#define NodeID_CustomFrontPage_BootDevice_Title     CtrlNodeID_CUSTOMBASE + 131
#define NodeID_CustomFrontPage_BootDevice_OLC       CtrlNodeID_CUSTOMBASE + 132
#define NodeID_CustomFrontPage_BootDevice_LegacyBtn CtrlNodeID_CUSTOMBASE + 133
#define NodeID_CustomFrontPage_BtnEntry             CtrlNodeID_CUSTOMBASE + 134
#define NodeID_FrontExit_PopupPage                  CtrlNodeID_CUSTOMBASE + 140
#define NodeID_FrontExit_PopupPage_BG               CtrlNodeID_CUSTOMBASE + 141
#define NodeID_FrontExit_MsgBox                     CtrlNodeID_CUSTOMBASE + 142
#define NodeID_FrontExit_PopupPage_Title            CtrlNodeID_CUSTOMBASE + 143
#define NodeID_FrontExit_PopupPage_ButtonSave       CtrlNodeID_CUSTOMBASE + 144
#define NodeID_FrontExit_PopupPage_ButtonDiscard    CtrlNodeID_CUSTOMBASE + 145
#define NodeID_FrontExit_PopupPage_ButtonCancel     CtrlNodeID_CUSTOMBASE + 146
#define NodeID_BackBtn_Gaming                       CtrlNodeID_CUSTOMBASE + 150
#define NodeID_LogoImage_Gaming                     CtrlNodeID_CUSTOMBASE + 151
#define NodeID_HelpExitText_Gaming                  CtrlNodeID_CUSTOMBASE + 152
#define NodeID_CustomFrontPage_PMode_CtrlQString    CtrlNodeID_CUSTOMBASE + 153
#define NodeID_Setup_Pwd_ShowPassword_Text          CtrlNodeID_CUSTOMBASE + 160
#define NodeID_Setup_Pwd_Toggle                     CtrlNodeID_CUSTOMBASE + 161
#define NodeID_Setup_Pwd_Toggle_Text                CtrlNodeID_CUSTOMBASE + 162
#define NodeID_Setup_Pwd_KBL_Text                   CtrlNodeID_CUSTOMBASE + 163
#define NodeID_Setup_Pwd_KBL_Selection              CtrlNodeID_CUSTOMBASE + 164
#define NodeID_TitleImage_EDGE                      CtrlNodeID_CUSTOMBASE + 165
#define MSGBOX_SEPARATOR                            CtrlNodeID_CUSTOMBASE + 166
#define MSGBOX_BUTTON_CUSTOM_NODE_ID2				CtrlNodeID_CUSTOMBASE + 167
#define NodeID_TitleImage_ODM                       CtrlNodeID_CUSTOMBASE + 168
#define NodeID_LogoImage_ODM                        CtrlNodeID_CUSTOMBASE + 169
#define NodeID_CustomFrontPage_Logo_ODM             CtrlNodeID_CUSTOMBASE + 170


#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif //__LAYOUT_CUSTOM__H__
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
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
