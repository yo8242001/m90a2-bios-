//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
/** @file AmiBoardInitPeiLibInternal.h
    This head file for Board initialization library Internal function
    in the PEI stage

**/

//-------------------------------------------------------------------------
// Include(s)
//-------------------------------------------------------------------------
#include <AmiPeiLib.h>
#include <AmiGpioLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/HobLib.h>
#include <Library/GpioLib.h>
#include <Library/AmiGpioLib.h>
#include <Library/PchInfoLib.h>
#include <Library/AmiBoardInitPeiLib.h>
#include <Library/PcdLib.h>
#include <Library/PciLib.h>
#include <Library/DebugLib.h>
#include <PlatformBoardId.h>
#include <Library/AmiBoardInfoLib.h>
#include <Ppi/SbPpi.h>
#include <Ppi/NbPpi.h>
#include <AmiSbGpio.h>
#include <Library/BoardConfigLib.h>

//----------------------------------------------------------------------------
// GUID Definition(s)
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)
EFI_STATUS
EFIAPI
AmiBoardInitEndOfMemDetectPhase (
  IN  EFI_PEI_SERVICES                     **PeiServices,
  IN  EFI_PEI_NOTIFY_DESCRIPTOR            *NotifyDescriptor,
  IN  VOID                                 *InvokePpi
);

AMI_GPIO_PROGRAM_STYLE
AmiGetGpioProgramStyle (
    VOID
);

EFI_STATUS
GetOemGpioTable (
    IN  UINT16                   BoardId,
    OUT GPIO_INIT_CONFIG         **GpioTable,
    OUT UINTN                    *TableSize
);

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
