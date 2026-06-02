//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  @brief Dynamic Debug Setup Header file.

  The file contains definitions of Dynamic debug database Setup variable, formset Guid, class and constants.
**/

#ifndef _DYNAMIC_DEBUG_DYNAMIC_SETUP_H
#define _DYNAMIC_DEBUG_DYNAMIC_SETUP_H

#include "Token.h"
#include <Include/DynamicDebugDatabase.h>

// Dynamic Debug Setup Variable Name
#define DYNAMIC_DEBUG_VARIABEL_NAME     L"DynamicDebug"

// Dynamic Debug Form set Guid
#define DYNAMIC_DEBUG_FORM_SET_GUID\
  { 0x9dda447b, 0x91bc, 0x4b12, {0x9b, 0x67, 0x55, 0xe4, 0xbb, 0xc3, 0x92, 0xf3} }
// {9dda447b-91bc-4b12-9b67-55e4bbc392f3} 

// Dynamic Debug Form set class and Var store ID
#define DYNAMIC_DEBUG_FORM_SET_CLASS            0xE1
#define DYNAMIC_DEBUG_VARSTORE_ID               0xFE00

// Form IDs for Dynamic Debug Main Form, IA32 and X64 User and all module
#define DYNAMIC_DEBUG_MAIN_FORM_ID                  0x1
#define DD_CONFIG_PEI_ALL_FORM_ID                  0x2
#define DD_CONFIG_PEI_USER_FORM_ID                 0x3
#define DD_CONFIG_DXE_ALL_FORM_ID                   0x4
#define DD_CONFIG_DXE_USER_FORM_ID                  0x5

// Label numbers for Dynamic Debug IA32 and X64 User and all module
#define DD_CONFIG_PEI_ALL_FORM_LABEL_START             0x2000
#define DD_CONFIG_PEI_ALL_FORM_LABEL_END               0x2001
#define DD_CONFIG_PEI_USER_FORM_LABEL_START            0x3000
#define DD_CONFIG_PEI_USER_FORM_LABEL_END              0x3001
#define DD_CONFIG_DXE_ALL_FORM_LABEL_START              0x4000
#define DD_CONFIG_DXE_ALL_FORM_LABEL_END                0x4001
#define DD_CONFIG_DXE_USER_FORM_LABEL_START             0x5000
#define DD_CONFIG_DXE_USER_FORM_LABEL_END               0x5001

// Question IDs for IA32 and X64 entries
#define DD_PEI_START_QUESTION_ID                       0x1000
#define DD_PEI_END_QUESTION_ID                         0x1FFF
#define DD_DXE_START_QUESTION_ID                        0x2000
#define DD_DXE_END_QUESTION_ID                          0x2FFF

// Module View support definitions:
// All - Show all the modules to 
#define MODULE_VIEW_ALL                         0x0
#define MODULE_VIEW_USER                        0x1

#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
