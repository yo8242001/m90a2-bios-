//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**        (C)Copyright 1985-2015, American Megatrends, Inc.    **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**             5555 Oakbrook Pkwy   , Norcross, GA 30071       **//
//**                                                             **//
//**                       Phone: (770)-246-8600                 **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: /Alaska/SOURCE/Modules/AMITSE2_0/AMITSE/Ezport/stylecommon.c $
//
// $Author: Premkumara $
//
// $Revision: 16 $
//
// $Date: 9/17/12 6:24a $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
/** @file stylecommon.c
    Contains generic or default style functions.

**/
//**********************************************************************
#include "minisetup.h"
#include "AutoId.h"
#include <token.h>

//LEM_D20130328_DL_RESOLUTION Start
UINTN StyleGetTextMode_Func( UINTN Rows, UINTN Cols )
{
    EFI_STATUS Status;
    INT32 i,BestMode=0xffff;  //default is invalid
    UINTN ModeRows, ModeCols;
    UINTN   BestRows=0, BestCols=0;

    #ifdef STYLE_OEM_GET_TEXT_MODE
        i = OEMStyleGetTextMode( Rows, Cols );
    #else
        #ifdef STYLE_OVERRIDE_GET_TEXT_MODE
            i = OverRideStyleGetTextMode( Rows, Cols);
        #else
        // Default Implementation
        for ( i = 0; i < gST->ConOut->Mode->MaxMode; i++ )
        {
            Status = gST->ConOut->QueryMode( gST->ConOut, i, &ModeCols, &ModeRows );
            if ( EFI_ERROR( Status ) )
                continue;
            if((ModeCols==Cols) && (ModeRows==Rows))   BestMode=i;

        }

            return  BestMode;
        // return MaxMode if the mode wasn't found
        #endif
    #endif  
    
    return i;
}

UINTN StyleGetTextMode_LEMWrapper( UINTN Rows, UINTN Cols )
{
    UINTN   Mode;
    Mode=StyleGetTextMode_Func(Rows,Cols);
    if(Mode!=0xffff)    return  Mode;
    gMaxRows=24;
    gMaxCols=80;
    //assume all monitor support 80x25
    Mode = StyleGetTextMode_Func(gMaxRows,gMaxCols); //if not support 100x31 , then set default(80x25)

    return  Mode;
}
//LEM_D20130328_DL_RESOLUTION End
/*
UINTN StyleGetTextMode( UINTN Rows, UINTN Cols )
{
    EFI_STATUS Status;
    INT32 i,BestMode;
    UINTN ModeRows, ModeCols;
    UINTN   BestRows=0, BestCols=0;

    #ifdef STYLE_OEM_GET_TEXT_MODE
        i = OEMStyleGetTextMode( Rows, Cols );
    #else
        #ifdef STYLE_OVERRIDE_GET_TEXT_MODE
            i = OverRideStyleGetTextMode( Rows, Cols);
        #else
        // Default Implementation
        for ( i = 0; i < gST->ConOut->Mode->MaxMode; i++ )
        {
            Status = gST->ConOut->QueryMode( gST->ConOut, i, &ModeCols, &ModeRows );
            if ( EFI_ERROR( Status ) )
                continue;



            if ( ( Cols <= ModeCols ) && ( Rows <= ModeRows ) ){
                if((BestRows ==0) && (BestCols ==0)){BestRows =ModeRows; BestCols=ModeCols;BestMode=i;}
                

                if((ModeCols<=BestCols) &&(ModeRows<=BestRows)) {BestRows =ModeRows; BestCols=ModeCols;BestMode=i;}

                //return i;}
            }
        }

            return  BestMode;
        // return MaxMode if the mode wasn't found
        #endif
    #endif  
    
    return i;
}

*/
 
/**
    Procedure:   StyleGetMessageboxColor
    Description: Function to get control Messagebox color 

    @param UINT16 ControlType, UINT8 *Color

    @retval 

**/
EFI_STATUS StyleGetMessageboxColor_LEMWrapper( UINT8 MessageBoxType, UINT8 *Color)
{
    EFI_STATUS Status = EFI_SUCCESS;;   

    if(Color == NULL)
        return Status ;
    
    
    switch ( MessageBoxType )
    {
        case MSGBOX_EX_CATAGORY_HELP:
            *Color = EFI_BACKGROUND_WHITE | EFI_BLUE ;      
            break;

        case MSGBOX_EX_CATAGORY_QUERY:
             *Color = EFI_BACKGROUND_BLUE | EFI_WHITE ; 
             break;

        case MSGBOX_EX_CATAGORY_SUCCESS:
             *Color = EFI_BACKGROUND_GREEN | EFI_WHITE ;    
             break;

        case MSGBOX_EX_CATAGORY_WARNING:
             *Color = EFI_BACKGROUND_RED | EFI_WHITE ;  
             break;

        case MSGBOX_EX_CATAGORY_ERROR:
             *Color = EFI_BACKGROUND_WHITE | EFI_RED ;  
             break;

        case MSGBOX_EX_CATAGORY_PROGRESS:
             *Color = EFI_BACKGROUND_LIGHTGRAY | EFI_WHITE ;    
             break;

        case MSGBOX_EX_CATAGORY_HALT:
             *Color = EFI_BACKGROUND_WHITE | EFI_RED ;      
             break;
        
        case MSGBOX_EX_CATAGORY_NORMAL:
        
        default:
            *Color = EFI_BACKGROUND_WHITE | EFI_BLUE ;  
            
            break;
    }
    

    return Status ;
}

//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**        (C)Copyright 1985-2015, American Megatrends, Inc.    **//
//**                                                             **//
//**                       All Rights Reserved.                  **//
//**                                                             **//
//**             5555 Oakbrook Pkwy   , Norcross, GA 30071       **//
//**                                                             **//
//**                       Phone: (770)-246-8600                 **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
