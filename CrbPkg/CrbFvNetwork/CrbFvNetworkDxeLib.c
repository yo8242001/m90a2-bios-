//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------

#include <AmiDxeLib.h>
#include <Token.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesTableLib.h>
#include <NetworkStackSetup.h>
// Produced Protocols

// Consumed Protocols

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


BOOLEAN
FvNetworkPublishPolicy()
{
    UINTN                   VarSize;
    UINT32                  VarAttr;
    EFI_STATUS              Status;
    NETWORK_STACK           NetworkStackData;
    
    VarSize = sizeof(NETWORK_STACK);
        
    Status = pRS->GetVariable (
                        L"NetworkStackVar",
                        &gEfiNetworkStackSetupGuid,
                        &VarAttr,
                        &VarSize,
                        &NetworkStackData
                        );
    
    if (!EFI_ERROR (Status)) {
        if (NetworkStackData.Enable == 1) {
            DEBUG((DEBUG_INFO, "NetworkStackData Enabled.\n"));
            return TRUE;
        }
    }
    
    return FALSE;
}
