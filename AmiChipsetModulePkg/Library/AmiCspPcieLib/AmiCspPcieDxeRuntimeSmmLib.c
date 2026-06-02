//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCspPcieDxeRuntimeSmmLib.c
    Chipset Pci Express Library implementation for DXE RUNTIME and SMM phase.

*/

#include <Uefi.h>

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

// GUID Definition(s)

// Protocol/Ppi Definition(s)

// External Declaration(s)
UINTN
GetPciExpressAddress (
 IN UINTN Address
 );
 

// Function Definition(s)

//---------------------------------------------------------------------------

//Generic PCIE Library porting hooks

/**
  Gets the base address of PCI Express.
  
  This internal functions retrieves PCI Express Base Address via GetPciExpressAddress().
  
  @return          The base address of PCI Express.

**/
UINTN
CspGetPciExpressBaseAddress (
  VOID
  )
{
#ifdef FSP_FLAG
  return (UINTN) PcdGet64 (PcdSiPciExpressBaseAddress);
#else
  return (UINTN) PcdGet64 (PcdPciExpressBaseAddress);
#endif
}

