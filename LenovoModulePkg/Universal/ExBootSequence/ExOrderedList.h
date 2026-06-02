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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExOrderedList.h $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExOrderedList.h $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExOrderedList.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _EXORDEREDLIST_H_
#define _EXORDEREDLIST_H_

//----------------------------------------------------------------------
// Include Files
//----------------------------------------------------------------------
#include "Efi.h" 
#include "control.h"

//----------------------------------------------------------------------
// Macro/Type/Structure Definition
//----------------------------------------------------------------------
#define EXPRIMAYR_BOOT_SEQUENCE_MODE 0X10

typedef struct _EXPTRTOKENS {
    UINT16 Option;  
    UINT64 Value;
} EXPTRTOKENS;

#define EXORDEREDLIST_MEMBER_VARIABLES \
    VOID *ScreenBuf; \
    VOID *ExOrderedListHandle; \
    UINT16 BlockAStart; \
    UINT16 BlockBStart; \
    UINT16 BlockCStart; \
    UINT16 FirstItemSel; \
    UINT16 LastItemSel; \
    UINT16 ItemCount; \
    UINT16 FirstVisibleSel; \
    UINT16 LastVisibleSel; \
    UINT16 CurrentSel; \
    UINT32 WantedSel; \
    EXPTRTOKENS *ExPtrTokens; \
    UINT8 SelBGColor; \
    UINT8 NotSelFGColor; \
    UINT8 SelFGColor; \
    UINT8 SubFGColor;\
    UINT8 ScrollBarFGColor;\
    UINT8 ScrollBarBGColor;\
    UINT16 CurrentVisibleItem; \
    UINT16 FirstVisibleItem; \
    UINT16 LastVisibleItem; \
    UINT16 TotalVisibleItem; 
   

#define EXORDEREDLIST_METHOD_FUNCTIONS
//typedef struct _EXORDEREDLIST_METHODS EXORDEREDLIST_METHODS;

typedef struct _EXORDEREDLIST_METHODS {
    
    OBJECT_METHOD_FUNCTIONS
    CONTROL_METHOD_FUNCTIONS
    EXORDEREDLIST_METHOD_FUNCTIONS
    
} EXORDEREDLIST_METHODS;

typedef struct _EXORDEREDLIST_DATA {
    
    EXORDEREDLIST_METHODS *Methods;

    OBJECT_MEMBER_VARIABLES
    CONTROL_MEMBER_VARIABLES
    EXORDEREDLIST_MEMBER_VARIABLES

} EXORDEREDLIST_DATA;


extern EXORDEREDLIST_METHODS gExOrderedList;

// Object Methods
EFI_STATUS ExOrderedListCreate(VOID **Object);
EFI_STATUS ExOrderedListDestroy(VOID *Object, BOOLEAN FreeMem);
EFI_STATUS ExOrderedListInitialize(VOID *Object, VOID *Data);
EFI_STATUS ExOrderedListDraw(VOID *Object);
EFI_STATUS ExOrderedListHandleAction(VOID *Object, ACTION_DATA *Data);
EFI_STATUS ExOrderedListSetCallback(VOID *Object, VOID *Container, OBJECT_CALLBACK Callback, VOID *Cookie);

// Control Methods
EFI_STATUS ExOrderedListSetFocus(VOID *Object, BOOLEAN Focus);
EFI_STATUS ExOrderedListSetPosition(VOID *Object, UINT16 Left, UINT16 Top);
EFI_STATUS ExOrderedListSetDimensions(VOID *Object, UINT16 Width, UINT16 Height);
EFI_STATUS ExOrderedListSetAttributes(VOID *Object, UINT8 FGColor, UINT8 BGColor);
EFI_STATUS ExOrderedListGetControlHeight(VOID *Object, VOID* Frame, UINT16 *Height);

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
