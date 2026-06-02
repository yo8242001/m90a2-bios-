//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>
#include <AmiDxeLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Token.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <Library/OEMEMLib.h>

BOOLEAN  gLEMTrustedDeviceInactiveHotKey = FALSE;

/**
    If it is a Trusted Device Setup boot flow, need to inactive LEM hot keys

    @param
    @retval
**/
EFI_STATUS 
LEMTrustedDeviceSetupInactiveHotKey()
{
    EFI_STATUS      Status = EFI_SUCCESS ;
    BOOLEAN         TrustedDeviceSupported = FALSE;
    UINTN           DataSize = 0;
    UINT32          Attribute = 0;
    EFI_GUID        gTrustedDeviceSupportedVariableGuid = TRUSTED_DEVICE_SUPPORTED_VARIABLE_GUID;    
    
    DataSize = sizeof (TrustedDeviceSupported);
    Status = gRT->GetVariable (L"TrustedDeviceSupported",
                    &gTrustedDeviceSupportedVariableGuid,
                    &Attribute,
                    &DataSize,
                    (VOID *)&TrustedDeviceSupported
                    );
   // LEM_DEBUG((DEBUG_INFO,"[LEM] LEMTrustedDeviceSetupInactiveHotKey: GetVariable = %r ,TrustedDeviceSupported = %x\n",Status,TrustedDeviceSupported));
            
    if( TrustedDeviceSupported == TRUE ){
        gLEMTrustedDeviceInactiveHotKey = TRUE;
        return Status;
    }
  
    return Status;
}
