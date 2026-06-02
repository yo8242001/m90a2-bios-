//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file SmmTraceHubDbgMain.c
   Debug Agent library implementation for Smm Core and Smm modules.

*/

//---------------------------------------------------------------------------

#include <CommonTraceHubSupport.h>
#include <Library/HobLib.h>

#pragma optimize( "", off )
#include <Library/SmmServicesTableLib.h>
#include <Protocol/SmmVariable.h>
#define DXE_DBG_DATA_GUID  \
    {0x6c8ed77f, 0x6ec3, 0x4c61, 0x96, 0x4e, 0x6, 0xdb, 0x5d, 0x96, 0xc7, 0x7c}
EFI_GUID  mDxeDebugDataGuidDbgSup = DXE_DBG_DATA_GUID;
extern EFI_GUID gTraceHubDebugDataGuid;
extern UINTN gThDebugDataBaseAddress;
extern UINTN gDebugDataBaseAddress;

UINTN UpdateServicesPointer (UINTN DbgContextAddr)
{
    return 0;
}

UINTN GetBootPhase()
{
    return 3;
}

/**
  Returns the Base address of the memory buffer allocated in the Hob

  Searches the Hob Table for the Hob with Guid TRACE_HUB_DATA_GUID. If Hob 
  is found returns the BaseAddress stored in the Hob. Else will return 0.

  @param None

  @return BaseAddress stored in the Debugger memory Hob
*/
UINTN
GetDbgDataBaseAddress()
{
    EFI_PEI_HOB_POINTERS  Hob;
    UINTN VarSize = sizeof(UINTN);
    EFI_STATUS Status = EFI_SUCCESS;
    EFI_SMM_VARIABLE_PROTOCOL     *SmmVariable;
    if(gDebugDataBaseAddress == 0) {
		//Try to use the get smm get variable to get the base address.
	    //if not able to get the address from the get variable, fall back to HOB method to get the variable.
	    //access the HOB in SMM will cause the page fault excepetion.
	    //So in SMM init, will save the base address to the vairable. 
	    //Then we can get it from the variable, after enter SMM.
    	Status = gSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**)&SmmVariable);
                
    	if((!EFI_ERROR (Status)) && SmmVariable != NULL) {
    	// AMI_OVERRIDE_START - Read / Write Host Router Status in NVRAM
    	Status = SmmVariable->SmmGetVariable( L"SMMDxeDbgDataBaseAddr", \
       											&mDxeDebugDataGuidDbgSup, \
                                                NULL, \
                                                &VarSize, \
                                                &gDebugDataBaseAddress );
    	}
                        
    	if((!EFI_ERROR (Status)) && gDebugDataBaseAddress != 0) 
                    return gDebugDataBaseAddress;
        Hob.Raw = GetHobList ();

        if (Hob.Raw == NULL) {
            return 0;
        } else {
            while ((Hob.Raw = GetNextHob (EFI_HOB_TYPE_MEMORY_ALLOCATION, Hob.Raw)) != NULL) {
                if (CompareGuid (&Hob.MemoryAllocationModule->MemoryAllocationHeader.Name, &gTraceHubDebugDataGuid)) {
                    //TraceHub DebugData Hob Found
                    gDebugDataBaseAddress = (UINTN)(Hob.MemoryAllocationModule->MemoryAllocationHeader.MemoryBaseAddress);
                    break;
                }
                Hob.Raw = GET_NEXT_HOB (Hob);
            }
        }
    }
    
    return gDebugDataBaseAddress;
}

//<AMI_PHDR_START>
//--------------------------------------------------------------------
// Procedure:   GetDbgDataBaseAddress
//
// Description: Returns the Debug data Base Address.
//
// Input:       void
//
// Output:      UINTN
//
//--------------------------------------------------------------------
//<AMI_PHDR_END>
UINTN GetTraceHubDbgDataBaseAddress()
{
    //BOOLEAN     RetStatus = FALSE;

    //If PeiDbgDataSection is available then return PEIDbgDataBase Address
    if(gThDebugDataBaseAddress == 0)
    {
        gThDebugDataBaseAddress = GetDbgDataBaseAddress();
    }
    return gThDebugDataBaseAddress;
}

#pragma optimize( "", on )

//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
