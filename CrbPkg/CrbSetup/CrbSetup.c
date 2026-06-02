//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CrbSetup.c
    Chipset Reference Board Setup Routines

**/

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Setup.h>

//---------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//---------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//---------------------------------------------------------------------------
// Variable and External Declaration(s)
//---------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)

//---------------------------------------------------------------------------

/**
    Initializes Demo Board Setup String.

    @param HiiHandle - Handle to HII database
    @param Class     - Indicates the setup class

    @retval VOID
**/

VOID InitCrbStrings (
    IN EFI_HII_HANDLE   HiiHandle,
    IN UINT16           Class )
{
    if (Class == ADVANCED_FORM_SET_CLASS) {
        
    }
}
