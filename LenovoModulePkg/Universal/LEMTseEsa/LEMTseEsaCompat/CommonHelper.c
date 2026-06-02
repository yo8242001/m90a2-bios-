//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**        (C)Copyright 1985-2015, American Megatrends, Inc.    **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**             5555 Oakbrook Pkwy   , Norcross, GA 30071       **//
//**                                                             **//
//**                     Phone: (770)-246-8600                   **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: /Alaska/BIN/Modules/AMITSE2_0/AMITSE/CommonHelper.c $
//
// $Author: Arunsb $
//
// $Revision: 97 $
//
// $Date: 5/29/12 3:15a $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
/** @file CommonHelper.c
    This file is Helper file for Boot only TSE module
    This functions may be overridden by Other Advanced TSE module.

**/
#include "minisetup.h"
#include <token.h>


#if OVERRIDE_SetMessageBoxProgressType
MSGBOX_EX_CATAGORY SetMessageBoxProgressType (void)
{
    //LEM_D20140703_CZ_RedWord Start
    //-return MSGBOX_EX_CATAGORY_NORMAL;
    return MSGBOX_EX_CATAGORY_ERROR;
    //LEM_D20140703_CZ_RedWord End
}
#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
