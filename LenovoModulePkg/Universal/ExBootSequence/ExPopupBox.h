//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
// $Header:\LenovoPkg\Universal\ExBootSequence\ExPopupBox.h $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExPopupBox.h $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExPopupBox.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _EXPOPUPBOX_H_
#define _EXPOPUPBOX_H_

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include "Efi.h"  
#include "popup.h"

//----------------------------------------------------------------------
// Macro/Type/Structure Definition
//----------------------------------------------------------------------
#define LENOVO_ERROR_MESSAGE_BOX 10

typedef struct _EXPOPUPBOX_TEMPLATE {
    UINT16 ItemToken;
    AMI_POST_MGR_KEY Key;
    POSTMENU_FUNCTION Callback;
    VOID *CallbackContext; 
    UINT8 Attribute;
    UINT16 Index;
} EXPOPUPBOX_TEMPLATE;

#define EXPOPUPBOX_MEMBER_VARIABLES \
    VOID *ScreenBuf; \
    VOID *ListHandle; \
    UINT16 Sel; \
    UINT16 FirstVisibleSel; \
    UINT16 LastVisibleSel ; \
    UINT16 ItemCount; \
    UINT16 *PtrTokens; \
    EXPOPUPBOX_TEMPLATE *PtrItems; \
    BOOLEAN UseScrollbar; \
    UINT16 QuitPopupLoop; \
    UINT16 HiddenItemCount;

#define EXPOPUPBOX_METHODS_FUNCTIONS 

typedef struct _EXPOPUPBOX_METHODS {
    
    OBJECT_METHOD_FUNCTIONS
    CONTROL_METHOD_FUNCTIONS
    EXPOPUPBOX_METHODS_FUNCTIONS
    
} EXPOPUPBOX_METHODS;

typedef struct _EXPOPUPBOX_DATA {
    
    EXPOPUPBOX_METHODS *Methods;
    
    OBJECT_MEMBER_VARIABLES
    CONTROL_MEMBER_VARIABLES
    POPUP_MEMBER_VARIABLES
    EXPOPUPBOX_MEMBER_VARIABLES

} EXPOPUPBOX_DATA;

typedef struct _EXPOPUPBOX_SUMMARY_DATA {
    
    UINT16 TitleToken;
    UINT16 ItemCount;
    EXPOPUPBOX_TEMPLATE *PtrItems;
    UINT16 Help1Token;
    UINT16 Help2Token;
    UINT16 Help3Token;
    CONTROL_INFO *pControlData;
    UINT16 HiddenItemCount;
} EXPOPUPBOX_SUMMARY_DATA;

//Object Methods
EFI_STATUS ExPopupBoxCreate(VOID **Object);
EFI_STATUS ExPopupBoxDestroy(VOID *Object, BOOLEAN FreeMem);
EFI_STATUS ExPopupBoxInitialize(VOID *Object, VOID *Data);
EFI_STATUS ExPopupBoxDraw(VOID *Object);
EFI_STATUS ExPopupBoxHandleAction(VOID *Object, ACTION_DATA *Data);
EFI_STATUS ExPopupBoxSetCallback(VOID *Object, OBJECT_DATA *Container, OBJECT_CALLBACK Callback, VOID *Cookie);

// Control Methods
EFI_STATUS ExPopupBoxSetFocus(VOID *Object, BOOLEAN Focus);
EFI_STATUS ExPopupBoxSetPosition(VOID *Object, UINT16 Left, UINT16 Top);
EFI_STATUS ExPopupBoxSetDimensions(VOID *Object, UINT16 Width, UINT16 Height);
EFI_STATUS ExPopupBoxSetAttributes(VOID *Object, UINT8 FGColor, UINT8 BGColor);
EFI_STATUS ExPopupBoxGetControlHeight(VOID *Object,VOID *Frame, UINT16 *Height);

extern EXPOPUPBOX_METHODS gExPopupBox;

#endif
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
