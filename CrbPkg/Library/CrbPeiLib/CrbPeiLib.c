//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CrbLib.c
    This file contains Chipset Reference Board related code that
    is needed for PEI stage. 
    To avoid code duplication this file is made as a library and
    linked both in PEI CRB FFS.

**/

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
// Produced Protocols

// Consumed Protocols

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

#if defined CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT && CRB_AMI_GET_PEI_MEMORY_INFO_SUPPORT
#include <Pei.h>
#include <Pi/PiHob.h>
#include <Library/DebugLib.h>
#include <Library/AmiCmosLib.h>
#include <Core/Pei/PeiMain.h>

EFI_STATUS
DumpPeiMemoryInS3(
  IN EFI_PEI_SERVICES   **PeiServices, 
  IN UINT8              CheckPoint
)
{

    if (CheckPoint == 0xE3) { /// Before exit S3, 80 port will be 0xe3
       EFI_PHYSICAL_ADDRESS       PeiMemLen;
       EFI_PHYSICAL_ADDRESS       HobMemoryFreeBottom;
       EFI_PHYSICAL_ADDRESS       HobMemoryFreeTop;
       EFI_PHYSICAL_ADDRESS       UsedPeiMemSize;
       EFI_PHYSICAL_ADDRESS       FreePeiMemSize;
       PEI_CORE_INSTANCE          *PrivateData;
       EFI_PEI_HOB_POINTERS       Hob;

       PrivateData = PEI_CORE_INSTANCE_FROM_PS_THIS (PeiServices);
       
       if (!PrivateData->PeiMemoryInstalled) return EFI_NOT_READY;

       Hob.Raw   = PrivateData->HobList.Raw;
       PeiMemLen = PrivateData->PhysicalMemoryLength;
   
       HobMemoryFreeTop    = Hob.HandoffInformationTable->EfiFreeMemoryTop;
       HobMemoryFreeBottom = Hob.HandoffInformationTable->EfiFreeMemoryBottom;
       UsedPeiMemSize = (Hob.HandoffInformationTable->EfiMemoryTop - HobMemoryFreeTop) + (HobMemoryFreeBottom - Hob.HandoffInformationTable->EfiMemoryBottom);
       FreePeiMemSize = HobMemoryFreeTop - HobMemoryFreeBottom;
       
       DEBUG((DEBUG_INFO, "Pei Memory Base = %x \n", Hob.HandoffInformationTable->EfiMemoryBottom));
       DEBUG((DEBUG_INFO, "Pei Memory Size = %x \n", PeiMemLen));
       DEBUG((DEBUG_INFO, "Used Pei Memory size = %d Bytes. \n", UsedPeiMemSize));
       DEBUG((DEBUG_INFO, "Free Pei Memory size = %d Bytes. \n", FreePeiMemSize));
       
#if defined CMOS_MANAGER_SUPPORT && CMOS_MANAGER_SUPPORT  
       //
       // Save to CMOS for free Pei memory kb Size in S3
       //
       WriteCmos(CRB_CMOS_GET_FREE_PEI_MEM_SIZE_REG, (UINT8)(FreePeiMemSize/1024));
       WriteCmos(CRB_CMOS_GET_FREE_PEI_MEM_SIZE_REG+1, (UINT8)((FreePeiMemSize/1024)>>8));
#endif       
    }
   
    return EFI_SUCCESS;
}
#endif
