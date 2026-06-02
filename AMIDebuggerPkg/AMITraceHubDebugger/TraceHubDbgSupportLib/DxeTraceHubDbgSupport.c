//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

//---------------------------------------------------------------------------

/** @file DxeTraceHubDbgMain.c
   Debug Agent library implementation for Dxe Core and Dxe modules.

*/

//---------------------------------------------------------------------------

#include <CommonTraceHubSupport.h>
#include <PiDxe.h>
#include <Library/HobLib.h>

#pragma optimize( "", off )

extern EFI_GUID gTraceHubDebugDataGuid;
extern UINTN gDebugDataBaseAddress;

UINTN UpdateServicesPointer (UINTN DbgContextAddr)
{
    return 0;
}

UINTN GetBootPhase()
{
    return 2;
}

/**
  Returns the Base address of the memory buffer allocated in the Hob

  Searches the Hob Table for the Hob with Guid TRACE_HUB_DATA_GUID. If Hob 
  is found returns the BaseAddress stored in the Hob. Else will return 0.

  @param None

  @return BaseAddress stored in the Debugger memory Hob
*/
UINTN
GetTraceHubDbgDataBaseAddress()
{
    EFI_PEI_HOB_POINTERS  Hob;

    if(gDebugDataBaseAddress == 0) {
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

#pragma optimize( "", on )

//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************
