//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2015, American Megatrends, Inc.        **//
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
// $Archive: /Alaska/SOURCE/Modules/AMITSE2_0/AMITSE/BootOnly/buffer.c $
//
// $Author: Rajashakerg $
//
// $Revision: 8 $
//
// $Date: 1/18/12 4:55a $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

/** @file buffer.c
    This file contains code to manage buffers

**/

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "ezport.h"
#include "AUTOID.h"

UINTN StyleGetStdMaxRows(VOID);
UINTN StyleGetStdMaxCols(VOID);
 
/**
    Procedure:   SetDesiredTextMode
    Description: function to set the test mode

    @param  

    @retval 

**/
//This routine override from buffer.c

void SetDesiredTextMode_LEMWrapper()
{
    EFI_STATUS Status;

    if(gST->ConOut==NULL)
        return;
/*  
    gMaxRows = LEM_POST_TEXT_RESOLUTION_Y;
    gMaxCols = LEM_POST_TEXT_RESOLUTION_X;
*/  
    Status = gST->ConOut->Reset( gST->ConOut, FALSE );
    Status = gST->ConOut->SetMode( gST->ConOut, StyleGetTextMode( gMaxRows, gMaxCols ) );

    if ( EFI_ERROR( Status ) )
    {
        gMaxRows = StyleGetStdMaxRows(); 
        gMaxCols = StyleGetStdMaxCols();
        gST->ConOut->SetMode( gST->ConOut, 0 );
    }
    //LEM_D20120424_JW_DisableCursor >>>
    gST->ConOut->EnableCursor( gST->ConOut, FALSE );
    //LEM_D20120424_JW_DisableCursor <<<
    
    return;
}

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
