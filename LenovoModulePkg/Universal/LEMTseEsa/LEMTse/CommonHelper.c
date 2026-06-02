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
 
/**
    Procedure:   GetAMITSEVariableLocal
    Description: function to get the local NvRam variable

    @param  AMITSESETUP **mSysConf, UINT8 **setup, UINTN *VarSize

    @retval TRUE/FALSE

**/
#if OVERRIDE_GetAMITSEVariable
VOID GetAMITSEVariable(VOID **mSysConf, UINT8 **setup, UINTN *VarSize)
//VOID GetAMITSEVariableLocal(AMITSESETUP **mSysConf, UINT8 **setup, UINTN *VarSize)
{
//LEM_20130204_LL_Recovery-start
  //- *mSysConf = VarGetVariable( VARIABLE_ID_AMITSESETUP, VarSize );
  //- if ( ( *mSysConf == NULL ) || ( *VarSize != sizeof(AMITSESETUP) ) )
//LEM_20130204_LL_Recovery-End 
    (AMITSESETUP*)*mSysConf = VarGetNvram( VARIABLE_ID_AMITSESETUP, VarSize );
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
