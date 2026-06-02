//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Token.h>

extern BOOLEAN gEnterSetup;
BOOLEAN gEnterSetupTemp;

VOID TrustedDeviceBeforeTseCheckForKey (EFI_EVENT Event, VOID *Context)
{
    EFI_STATUS  Status;
    BOOLEAN     TrustedDeviceSupported;
    UINTN       DataSize;
    UINT32      Attribute = 0;
    EFI_GUID    gTrustedDeviceSupportedVariableGuid = TRUSTED_DEVICE_SUPPORTED_VARIABLE_GUID;    
    
    DataSize = sizeof (TrustedDeviceSupported);
    Status = gRT->GetVariable (L"TrustedDeviceSupported",
                    &gTrustedDeviceSupportedVariableGuid,
                    &Attribute,
                    &DataSize,
                    (VOID *)&TrustedDeviceSupported
                    );
    if (!EFI_ERROR (Status)) {
      if (TrustedDeviceSupported) {
        DEBUG((DEBUG_INFO,"TrustedDevice: Skip all key\n"));
        gEnterSetupTemp = gEnterSetup;        
        gEnterSetup = TRUE; // TRUE mean by pass all KEY and BIOS can't enter setup.
      }
    }
}

VOID TrustedDeviceAfterTseCheckForKey (EFI_EVENT Event, VOID *Context)
{
    EFI_STATUS  Status;
    BOOLEAN     TrustedDeviceSupported;
    UINTN       DataSize;
    UINT32      Attribute = 0;
    EFI_GUID    gTrustedDeviceSupportedVariableGuid = TRUSTED_DEVICE_SUPPORTED_VARIABLE_GUID;     
    
    DataSize = sizeof (TrustedDeviceSupported);
    Status = gRT->GetVariable (L"TrustedDeviceSupported",
                    &gTrustedDeviceSupportedVariableGuid,
                    &Attribute,
                    &DataSize,
                    (VOID *)&TrustedDeviceSupported
                    );
    if (!EFI_ERROR (Status)) {                        
      if (TrustedDeviceSupported) {
        gEnterSetup = gEnterSetupTemp;
      }
    }
}

