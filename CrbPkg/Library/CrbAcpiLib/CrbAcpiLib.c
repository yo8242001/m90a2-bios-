//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CrbAcpiLib.c
    This file contains 2 eLinks for CRB ACPI Enabled/Disabled 
    event(s).

**/

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------

#include <Token.h>
#include <AmiDxeLib.h>
#include <Protocol/SmmSwDispatch2.h>
#define CRB_SMM_SW_DISPATCH_CONTEXT  EFI_SMM_SW_REGISTER_CONTEXT


//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)

//----------------------------------------------------------------------------

/**
    This routine will be called when ACPI enabled.

    @param DispatchHandle Handle to the Dispatcher
    @param DispatchContext SW SMM dispatcher context

    @retval VOID

    @note  Porting if needed.
**/

VOID CRBAcpiEnabled (
    IN EFI_HANDLE                   DispatchHandle,
    IN CRB_SMM_SW_DISPATCH_CONTEXT  *DispatchContext )
{
}

/**
    This routine will be called when ACPI disabled.

    @param DispatchHandle Handle to the Dispatcher
    @param DispatchContext SW SMM dispatcher context

    @retval VOID

    @note  Porting if needed.
**/

VOID CRBAcpiDisabled (
    IN EFI_HANDLE                   DispatchHandle,
    IN CRB_SMM_SW_DISPATCH_CONTEXT  *DispatchContext )
{
}
