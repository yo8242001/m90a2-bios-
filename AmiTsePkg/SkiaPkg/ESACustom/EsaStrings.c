//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2019, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		EsaStrings.c
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

// For the string compatibility with binary builds
#include "Token.h"
#include "AMITSEStrTokens.h"
#include "LayoutsBin.h"
#include "GraphicsLibBin.h"
#include "AMITSEOem.h"

#include "MsgBoxElinks.h"
#if ESA_CUSTOM_SUPPORT
#include "DatePopupPageElinks.h"
#include "TimePopupPageElinks.h"
#include "ESACustom\LayoutsBin\PostMenuPageElinks.h"
#include "CustomFrontPageElinks.h"
#include "FrontExitPopupPageElinks.h"
#endif


extern EFI_STATUS MsgBoxOkCallbackHook(VOID *ControlHandle);
extern EFI_STATUS MsgBoxCancelCallbackHook(VOID *ControlHandle);
#if ESA_CUSTOM_SUPPORT
extern EFI_STATUS DatePopupPageEscCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPageOkCallback(VOID *ControlHandle);
extern EFI_STATUS DatePopupPageCancelCallback(VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_MonthPlusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_MonthMinusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_MonthValueBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_DayPlusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_DayMinusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_DayValueBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_YearPlusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_YearMinusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS DatePopupPage_YearValueBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPageEscCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPageOkCallback(VOID *ControlHandle);
extern EFI_STATUS TimePopupPageCancelCallback(VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_HourPlusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_HourMinusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_HourValueBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_MinutePlusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_MinuteMinusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_MinuteValueBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_SecondPlusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_SecondMinusBtnCallback (VOID *ControlHandle);
extern EFI_STATUS TimePopupPage_SecondValueBtnCallback (VOID *ControlHandle);
extern EFI_STATUS PostPasswordPopupPageOkCallback (VOID *ControlHandle);
extern EFI_STATUS PostPasswordPopupPageCancelCallback (VOID *ControlHandle);
extern EFI_STATUS CustomFrontPageEscCallback (VOID *ControlHandle);
extern EFI_STATUS CustomFrontPage_ExitBtnCallback(VOID *ControlHandle);
extern EFI_STATUS CustomFrontPage_MoreSettingsBtnCallback(VOID *ControlHandle);
extern EFI_STATUS CustomFrontPage_LegacyBtnCallback(VOID *ControlHandle);
extern EFI_STATUS FrontExitPopupPageEscCallback (VOID *ControlHandle);
extern EFI_STATUS FrontExitPopupPageSaveCallback(VOID *ControlHandle);
extern EFI_STATUS FrontExitPopupPageDiscardCallback(VOID *ControlHandle);
extern EFI_STATUS FrontExitPopupPageCancelCallback(VOID *ControlHandle);
#endif

#if ESA_CUSTOM_SUPPORT
ESA_CONTROL_NODE gCustomMsgBoxElinkNodes[ ] = {MESSAGE_BOX_NODE_LIST };
UINTN gCustomMsgBoxNodeCount = sizeof(gCustomMsgBoxElinkNodes) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE  gPostMenuPageNodeList[] = { POST_MENU_PAGE_NODE_LIST };
UINTN gNode_Count = sizeof(gPostMenuPageNodeList) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE  gPostMenu1962PageNodeList[] = { POST_MENU_1962_PAGE_NODE_LIST };
UINTN g1962Node_Count = sizeof(gPostMenu1962PageNodeList) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE  gPostMenuPageInSetupNodeList[] = { POST_MENU_PAGE_INSETUP_NODE_LIST };
UINTN gNodeInSetup_Count = sizeof(gPostMenuPageInSetupNodeList) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE gDatePopupPageElinkNodes[ ] = {DATE_POPUPPAGE_NODE_LIST};
UINTN gDatePopupPageTreeNodeCount = sizeof(gDatePopupPageElinkNodes) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE gTimePopupPageElinkNodes[ ] = {TIME_POPUPPAGE_NODE_LIST};
UINTN gTimePopupPageTreeNodeCount = sizeof(gTimePopupPageElinkNodes) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE gCustomFrontPageElinkNodes[ ] = {CUSTOM_FRONTPAGE_NODE_LIST};
UINTN gCustomFrontPageTreeNodeCount = sizeof(gCustomFrontPageElinkNodes) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE gFrontExitPopupPageElinkNodes[ ] = {FRONT_EXIT_POPUPPAGE_NODE_LIST};
UINTN gFrontExitPopupPageTreeNodeCount = sizeof(gFrontExitPopupPageElinkNodes) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE  gPostF12BAMenuPageNodeList[] = { POST_F12_BA_MENU_PAGE_NODE_LIST };
UINTN gPostF12BAMenuPageNode_Count = sizeof(gPostF12BAMenuPageNodeList) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE  gPostF12AppMenuPageNodeList[] = { POST_F12_APP_MENU_PAGE_NODE_LIST };
UINTN gPostF12AppMenuPageNode_Count = sizeof(gPostF12AppMenuPageNodeList) / sizeof (ESA_CONTROL_NODE);

ESA_CONTROL_NODE  gPostErrorMsgPageNodeList[] = { POST_MENU_POST_ERROR_MSG_PAGE_NODE_LIST };
UINTN gPostErrorMsgPageNode_Count = sizeof(gPostErrorMsgPageNodeList) / sizeof (ESA_CONTROL_NODE);
#endif

//GraphicsLib.cpp
UINT16 gStrID_STR_COPYRIGHT                 = STRING_TOKEN(STR_COPYRIGHT);

//SetupDataManagement.cpp
UINT16 gStrID_STR_ERROR                     = STRING_TOKEN(STR_ERROR);
UINT16 gStrID_STR_ERROR_INPUT               = STRING_TOKEN(STR_ERROR_INPUT);
UINT16 gStrID_STR_WARNING                   = STRING_TOKEN(STR_WARNING);
UINT16 gStrID_STR_TSE_CACHE_CHANGE_WARNING  = STRING_TOKEN(STR_TSE_CACHE_CHANGE_WARNING);

//SetupPageTree.cpp
UINT16 gStrID_STR_FLOPPY_DISK_ORDER             = STRING_TOKEN(STR_FLOPPY_DISK_ORDER);
UINT16 gStrID_STR_HARD_DISK_ORDER               = STRING_TOKEN(STR_HARD_DISK_ORDER);
UINT16 gStrID_STR_CDROM_ORDER                   = STRING_TOKEN(STR_CDROM_ORDER);
UINT16 gStrID_STR_PCMCIA_ORDER                  = STRING_TOKEN(STR_PCMCIA_ORDER);
UINT16 gStrID_STR_USB_ORDER                     = STRING_TOKEN(STR_USB_ORDER);
UINT16 gStrID_STR_NETWORK_ORDER                 = STRING_TOKEN(STR_NETWORK_ORDER);
UINT16 gStrID_STR_BEV_ORDER                     = STRING_TOKEN(STR_BEV_ORDER);
UINT16 gStrID_STR_NON_DEVICE_GROUP              = STRING_TOKEN(STR_NON_DEVICE_GROUP);
UINT16 gStrID_STR_DISK_DEVICE_GROUP             = STRING_TOKEN(STR_DISK_DEVICE_GROUP);
UINT16 gStrID_STR_VIDEO_DEVICE_GROUP            = STRING_TOKEN(STR_VIDEO_DEVICE_GROUP);
UINT16 gStrID_STR_NETWORK_DEVICE_GROUP          = STRING_TOKEN(STR_NETWORK_DEVICE_GROUP);
UINT16 gStrID_STR_INPUT_DEVICE_GROUP            = STRING_TOKEN(STR_INPUT_DEVICE_GROUP);
UINT16 gStrID_STR_ONBOARD_DEVICE_GROUP          = STRING_TOKEN(STR_ONBOARD_DEVICE_GROUP);
UINT16 gStrID_STR_OTHER_DEVICE_GROUP            = STRING_TOKEN(STR_OTHER_DEVICE_GROUP);
UINT16 gStrID_STR_DEVICE_GROUP_HELP             = STRING_TOKEN(STR_DEVICE_GROUP_HELP);

//GraphicDataMgmt.cpp
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_ESA_EMPTY                     = STRING_TOKEN(STR_ESA_EMPTY);
UINT16 gStrID_STR_ESA_DATETIME_BRACKET1         = STRING_TOKEN(STR_ESA_DATETIME_BRACKET1);
UINT16 gStrID_STR_ESA_DATETIME_BRACKET2         = STRING_TOKEN(STR_ESA_DATETIME_BRACKET2);
#endif

//FileBrowserMgr.cpp
UINT16 gStrID_STR_ALL_FILES                     = STRING_TOKEN(STR_ALL_FILES);
UINT16 gStrID_STR_EFI_FILES                     = STRING_TOKEN(STR_EFI_FILES);
UINT16 gStrID_STR_XML_FILES                     = STRING_TOKEN(STR_XML_FILES);
UINT16 gStrID_STR_LIB_FILES                     = STRING_TOKEN(STR_LIB_FILES);

//CustomPostMgr.cpp
UINT16 gStrID_STR_FILE_PATH                 = STRING_TOKEN(STR_FILE_PATH);
UINT16 gStrID_STR_DRIVER_PATH               = STRING_TOKEN(STR_DRIVER_PATH);
UINT16 gStrID_STR_FILE_SYSTEM               = STRING_TOKEN(STR_FILE_SYSTEM);
UINT16 gStrID_STR_ADD_BOOT_OPTION_EMPTY     = STRING_TOKEN(STR_ADD_BOOT_OPTION_EMPTY);
UINT16 gStrID_STR_ADD_DRIVER_OPTION_EMPTY   = STRING_TOKEN(STR_ADD_DRIVER_OPTION_EMPTY);
UINT16 gStrID_STR_CTRL_YES                  = STRING_TOKEN(STR_CTRL_YES);
UINT16 gStrID_STR_CTRL_NO                   = STRING_TOKEN(STR_CTRL_NO);
UINT16 gStrID_STR_MSGBOX_PROGRESS_TITLE     = STRING_TOKEN(STR_MSGBOX_PROGRESS_TITLE);
UINT16 gStrID_STR_MSGBOX_PROGRESS_TEXT      = STRING_TOKEN(STR_MSGBOX_PROGRESS_TEXT);
UINT16 gStrID_STR_CLOSE                     = STRING_TOKEN(STR_CLOSE);
UINT16 gStrID_STR_CTRL_OK                   = STRING_TOKEN(STR_CTRL_OK);
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_STARTUP_PAGE_PAUSE        = STRING_TOKEN(STR_STARTUP_PAGE_PAUSE);
UINT16 gStrID_STR_STARTUP_PAGE_REMAINING_SEC = STRING_TOKEN(STR_STARTUP_PAGE_REMAINING_SEC);
UINT16 gStrID_STR_STARTUP_PAGE_CONTINUE     = STRING_TOKEN(STR_STARTUP_PAGE_CONTINUE);
UINT16 gStrID_STR_ESA_CUSTOM_GENERAL_HELP_KEYS_MSG = STRING_TOKEN(STR_ESA_CUSTOM_GENERAL_HELP_KEYS_MSG);
UINT16 gStrID_STR_ESA_CUSTOM_GENERAL_HELP_TEXT_MSG = STRING_TOKEN(STR_ESA_CUSTOM_GENERAL_HELP_TEXT_MSG);
UINT16 gStrID_STR_ESA_CTRL_CONTINUE         = STRING_TOKEN(STR_ESA_CTRL_CONTINUE);
UINT16 gStrID_STR_POSTERROR_PAUSESTR        = STRING_TOKEN(STR_POSTERROR_PAUSESTR);
UINT16 gStrID_STR_ESA_PROGRESSBAR_PROCESS   = STRING_TOKEN(STR_ESA_PROGRESSBAR_PROCESS); //EIP604406 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0330. ++

#endif

#if LenovoTSE_SUPPORT
UINT16 gStrID_STR_HDP_USER                  = STRING_TOKEN(STR_CTRL_USER_OEM);//STRING_TOKEN(STR_HDP_USER);
UINT16 gStrID_STR_HDP_USER_MASTER           = STRING_TOKEN(STR_CTRL_MASTER_OEM);//STRING_TOKEN(STR_HDP_USER_MASTER);
UINT16 gStrID_STR_HDP_CANCEL                = STRING_TOKEN(STR_CTRL_CANCEL_OEM);
UINT16 gStrID_STR_CTRL_UHDP_OEM             = STRING_TOKEN(STR_CTRL_UHDP_OEM);
UINT16 gStrID_STR_CTRL_MHDP_OEM             = STRING_TOKEN(STR_CTRL_MHDP_OEM);
UINT16 gStrID_STR_CTRL_ANVP_OEM             = STRING_TOKEN(STR_CTRL_ANVP_OEM);
UINT16 gStrID_STR_CTRL_UNVP_OEM             = STRING_TOKEN(STR_CTRL_UNVP_OEM);
UINT16 gStrID_STR_NVMEP_ADMIN				= STRING_TOKEN(STR_CTRL_ADMIN_OEM);//STRING_TOKEN(STR_HDP_USER);
UINT16 gStrID_STR_NVMEP_ADMIN_USER			= STRING_TOKEN(STR_CTRL_ADMIN_USER_OEM);//STRING_TOKEN(STR_HDP_USER_MASTER);
#endif

//TDS UI
UINT16 gStrID_STR_INTEL_TDS_SHUTDOWN        = STRING_TOKEN(STR_TDS_SHUTDOWN);
UINT16 gStrID_STR_INTEL_TDS_CONTINUE        = STRING_TOKEN(STR_TDS_CONTINUE);

//CustomMessagebox.cpp
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_ERROR_OLD_PSWD              = STRING_TOKEN(STR_ERROR_OLD_PSWD);
UINT16 gStrID_STR_ESA_GENERAL_HELP            = STRING_TOKEN(STR_ESA_GENERAL_HELP);
UINT16 gStrID_STR_ESA_GENERAL_HELP_MSG        = STRING_TOKEN(STR_ESA_GENERAL_HELP_MSG);
UINT16 gStrID_STR_ESA_CUSTOM_GENERAL_HELP_MSG = STRING_TOKEN(STR_ESA_CUSTOM_GENERAL_HELP_MSG);
#endif

//CustomPostPasswordMgr.cpp
UINT16 gStrID_STR_NO_FILES                    = STRING_TOKEN(STR_NO_FILES);
UINT16 gStrID_STR_PASSWORD_PROMPT             = STRING_TOKEN(STR_PASSWORD_PROMPT);
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_SETUP_WARNING               = STRING_TOKEN(STR_SETUP_WARNING);
UINT16 gStrID_STR_CHECK_FAIL_PSWD             = STRING_TOKEN(STR_CHECK_FAIL_PSWD);
UINT16 gStrID_STR_LEM_FATAL_ERROR             = STRING_TOKEN(STR_LEM_FATAL_ERROR);
UINT16 gStrID_STR_POST_PASSWORD_POWERON_LABEL = STRING_TOKEN(STR_POST_PASSWORD_POWERON_LABEL);
UINT16 gStrID_STR_POST_PASSWORD_POWERON_TITLE = STRING_TOKEN(STR_POST_PASSWORD_POWERON_TITLE);
UINT16 gStrID_STR_POST_PASSWORD_ADMIN_LABEL   = STRING_TOKEN(STR_POST_PASSWORD_ADMIN_LABEL);
UINT16 gStrID_STR_POST_PASSWORD_ADMIN_TITLE   = STRING_TOKEN(STR_POST_PASSWORD_ADMIN_TITLE);
UINT16 gStrID_STR_POST_PASSWORD_TITLE2        = STRING_TOKEN(STR_POST_PASSWORD_TITLE2);
UINT16 gStrID_STR_POST_PASSWORD_TIP1_HOTKEY   = STRING_TOKEN(STR_POST_PASSWORD_TIP1_HOTKEY);
UINT16 gStrID_STR_POST_PASSWORD_TIP1_TEXT     = STRING_TOKEN(STR_POST_PASSWORD_TIP1_TEXT);
UINT16 gStrID_STR_POST_PASSWORD_TIP2_HOTKEY   = STRING_TOKEN(STR_POST_PASSWORD_TIP2_HOTKEY);
UINT16 gStrID_STR_POST_PASSWORD_TIP2_TEXT     = STRING_TOKEN(STR_POST_PASSWORD_TIP2_TEXT);
UINT16 gStrID_STR_POST_PASSWORD_TOGGLE_TEXT_ON     = STRING_TOKEN(STR_POST_PWD_PAGE_TOGGLE_ON);
UINT16 gStrID_STR_POST_PASSWORD_TOGGLE_TEXT_OFF    = STRING_TOKEN(STR_POST_PWD_PAGE_TOGGLE_OFF);
UINT16 gStrID_STR_POST_PASSWORD_PROMPT             = STRING_TOKEN(STR_POST_PASSWORD_PROMPT);
#endif

//CustomTimeControl.cpp
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_TIME_COLON_SYMBOL           = STRING_TOKEN(STR_TIME_COLON_SYMBOL);
UINT16 gStrID_STR_TIME_HOUR_PROMPT            = STRING_TOKEN(STR_TIME_HOUR_PROMPT);
UINT16 gStrID_STR_TIME_MINUTE_PROMPT            = STRING_TOKEN(STR_TIME_MINUTE_PROMPT);
#endif

//LenovoOrderedListPage.cpp
//LenovoBootSequenceListPage.cpp
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_PRIMARY_BOOT_ORDER_EX_ESA   = STRING_TOKEN(STR_PRIMARY_BOOT_ORDER_EX_ESA);
UINT16 gStrID_STR_ERROR_BOOT_ORDER_EX_ESA     = STRING_TOKEN(STR_ERROR_BOOT_ORDER_EX_ESA);
UINT16 gStrID_STR_AUTOMATIC_BOOT_ORDER_EX_ESA = STRING_TOKEN(STR_AUTOMATIC_BOOT_ORDER_EX_ESA);
UINT16 gStrID_STR_MANUFACTURE_BOOT_ORDER_EX_ESA = STRING_TOKEN(STR_MANUFACTURE_BOOT_ORDER_EX_ESA);
UINT16 gStrID_STR_DISABLED_BOOT_ORDER_EX_ESA  = STRING_TOKEN(STR_DISABLED_BOOT_ORDER_EX_ESA);
#endif

//LemEsaPasswordMgr.cpp
#if LEM_TSEESA_SUPPORT
UINT16 gStrID_STR_SET_USER_PASSWORD             = STRING_TOKEN(STR_SET_USER_PASSWORD);
UINT16 gStrID_STR_SET_MASTER_PASSWORD           = STRING_TOKEN(STR_SET_MASTER_PASSWORD);
UINT16 gStrID_STR_SET_ADMIN_PASSWORD           = STRING_TOKEN(STR_SET_ADMIN_PASSWORD);
#endif
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_TOGGLE_ON     = STRING_TOKEN(STR_TOGGLE_ON);
UINT16 gStrID_STR_TOGGLE_OFF    = STRING_TOKEN(STR_TOGGLE_OFF);
#endif

//LemEsaMsg.cpp
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_ESA_CTRL_YES                  = STRING_TOKEN(STR_ESA_CTRL_YES);
UINT16 gStrID_STR_ESA_CTRL_NO                   = STRING_TOKEN(STR_ESA_CTRL_NO);
#endif

#if LEM_TSEESA_SUPPORT
UINT16 gStrID_STR_SETUP_NOTICE                  = STRING_TOKEN(STR_SETUP_NOTICE);
UINT16 gStrID_STR_SETUP_CONFIRMATION            = STRING_TOKEN(STR_SETUP_CONFIRMATION);
UINT16 gStrID_STR_CHANGE_USER_MASTER_MSG        = STRING_TOKEN(STR_CHANGE_USER_MASTER_MSG);
UINT16 gStrID_STR_SELECT_USER_MASTER_MSG        = STRING_TOKEN(STR_SELECT_USER_MASTER_MSG);
UINT16 gStrID_STR_HD_FROZEN_WARNING_MSG         = STRING_TOKEN(STR_HD_FROZEN_WARNING_MSG);
UINT16 gStrID_STR_SET_PASSWORD_FAIL             = STRING_TOKEN(STR_SET_PASSWORD_FAIL);
UINT16 gStrID_STR_REQ_MASTER_DISABLE_PSWD       = STRING_TOKEN(STR_REQ_MASTER_DISABLE_PSWD);
UINT16 gStrID_STR_SET_UHDP_THEN_MSG             = STRING_TOKEN(STR_SET_UHDP_THEN_MSG);
UINT16 gStrID_STR_SET_MHDP_FIRST_MSG            = STRING_TOKEN(STR_SET_MHDP_FIRST_MSG);
UINT16 gStrID_STR_SAVE_UHDP_MHDP_MSG            = STRING_TOKEN(STR_SAVE_UHDP_MHDP_MSG);
UINT16 gStrID_STR_CLEAR_POP_WARNING             = STRING_TOKEN(STR_CLEAR_POP_WARNING);
UINT16 gStrID_STR_HDP_ERASE_WARNING             = STRING_TOKEN(STR_HDP_ERASE_WARNING);
UINT16 gStrID_STR_MAKE_EFFECT                   = STRING_TOKEN(STR_MAKE_EFFECT);
UINT16 gStrID_STR_ERASE_CONFIRM                 = STRING_TOKEN(STR_ERASE_CONFIRM);
UINT16 gStrID_STR_MHDP_CHANGE_BY_POP_WARNING    = STRING_TOKEN(STR_MHDP_CHANGE_BY_POP_WARNING);
UINT16 gStrID_STR_UHDP_CLEAR_BY_POP_WARNING     = STRING_TOKEN(STR_UHDP_CLEAR_BY_POP_WARNING);
UINT16 gStrID_STR_COMFIRM_OLD_PSWD              = STRING_TOKEN(STR_COMFIRM_OLD_PSWD);
UINT16 gStrID_STR_HDP_NEW_PSWD                  = STRING_TOKEN(STR_HDP_NEW_PSWD);
UINT16 gStrID_STR_HDP_CONFIRM_NEW_PSWD          = STRING_TOKEN(STR_HDP_CONFIRM_NEW_PSWD);
UINT16 gStrID_STR_SUPER_PASSWORD_PROMPT         = STRING_TOKEN(STR_SUPER_PASSWORD_PROMPT);
UINT16 gStrID_STR_ADMIN_PASSWORD_PROMPT         = STRING_TOKEN(STR_ADMIN_PASSWORD_PROMPT);
UINT16 gStrID_STR_USER_PASSWORD_PROMPT          = STRING_TOKEN(STR_USER_PASSWORD_PROMPT);
UINT16 gStrID_STR_MHDP_ERASE_INPUT_PASSWORD     = STRING_TOKEN(STR_MHDP_ERASE_INPUT_PASSWORD);
UINT16 gStrID_STR_UHDP_ERASE_INPUT_PASSWORD     = STRING_TOKEN(STR_UHDP_ERASE_INPUT_PASSWORD);
UINT16 gStrID_STR_SYSTEM_PASSWORD_PROMPT        = STRING_TOKEN(STR_SYSTEM_PASSWORD_PROMPT);
#endif
#if ErrorLogSetupPage_SUPPORT
UINT16 gStrID_STR_CLEAR_ELOG_T                  = STRING_TOKEN(STR_CLEAR_ELOG_T);
#endif

//CustomDateControl.cpp
#if ESA_CUSTOM_SUPPORT
UINT16 gStrID_STR_DAYS_OF_WEEK_MON              = STRING_TOKEN(STR_DAYS_OF_WEEK_MON);
UINT16 gStrID_STR_DAYS_OF_WEEK_TUE              = STRING_TOKEN(STR_DAYS_OF_WEEK_TUE);
UINT16 gStrID_STR_DAYS_OF_WEEK_WED              = STRING_TOKEN(STR_DAYS_OF_WEEK_WED);
UINT16 gStrID_STR_DAYS_OF_WEEK_THU              = STRING_TOKEN(STR_DAYS_OF_WEEK_THU);
UINT16 gStrID_STR_DAYS_OF_WEEK_FRI              = STRING_TOKEN(STR_DAYS_OF_WEEK_FRI);
UINT16 gStrID_STR_DAYS_OF_WEEK_SAT              = STRING_TOKEN(STR_DAYS_OF_WEEK_SAT);
UINT16 gStrID_STR_DAYS_OF_WEEK_SUN              = STRING_TOKEN(STR_DAYS_OF_WEEK_SUN);
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
