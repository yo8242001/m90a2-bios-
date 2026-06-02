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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExStyleOverriding.c
//
// $Revision:1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\ExBootSequence\ExStyleOverriding.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExStyleOverriding.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <Setup.h>
#include "minisetup.h"
#include <setupdata.h>
#include <build\autoid.h>
#include <GenericVar.h>
#include <minisetupext.h>
#include "ExOrderedList.h"
#include "ExBootSequenceCommon.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
/**
    Procedure: OEMStyleFrameHandleKey
    Description: Function to handle action key

    @param FRAME_DATA *frame, EFI_INPUT_KEY Key

    @retval  EFI_STATUS
    
**/
EFI_STATUS 
OEMStyleFrameHandleKey( FRAME_DATA *frame, EFI_INPUT_KEY Key)
{
    EFI_STATUS Status = EFI_UNSUPPORTED;
    UINT8 sel = 0 ;
     PAGE_DATA *Page ;
    UINT16 Index = 0;
    CONTROL_DATA *control=NULL ;
    CHAR16 *text1 = NULL, *legend = NULL, *OldPassword=NULL, *NewPassword=NULL, *ConfirmPassword=NULL ;
    UINT16  PageFormID ;
    BOOLEAN  CompleteRedraw = FALSE;
    

    Page = gApp->PageList[gApp->CurrentPage];
    PageFormID = Page->PageData.PageFormID ;

    if ( frame->ControlCount == 0 )
        return Status;

    if(frame->CurrentControl == FRAME_NONE_FOCUSED) frame->CurrentControl = 0;

    control = frame->ControlList[frame->CurrentControl];

    //Active Sub Page being displayed?
    if(Page->PageData.PageParentID > 0 )
    {
        if(CompleteRedraw==TRUE)
        {
            gApp->CompleteRedraw = CompleteRedraw;
            gApp->OnRedraw = SUBMENU_COMPLETE_REDRAW;
            Status = EFI_SUCCESS;
        }
    } 
    return Status ;
}
 
/**
    Procedure: OEMStyleInit
    Description:Function to initialize style

    @param  

    @retval   
    
**/
VOID 
OEMStyleInit(VOID)
{
    UINT16 i=0;

    for(i = 0; gTseControlMap[i].ControlType != CONTROL_TYPE_NULL; i++) {
        
        if(gTseControlMap[i].ControlType == CONTROL_TYPE_ORDERED_LIST) {
            gTseControlMap[i].ControlMethods = (CONTROL_METHODS*)&gExOrderedList;
            break ;
        }
    }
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
