//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiBiosGuardDGRSmmLib.c
    It updates RestrictSmmIoMsrAccess for PPAM 11 (DGR)
    before SpsSmm locks SmmResourceControl Protocol.

*/

#include <Token.h>
#include <CpuSmm.h>
#include <Library/DebugLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/SmmResourceConfigProtocol.h>
#include <BiosGuardNvs.h>

AMI_BIOS_GUARD_NVS_AREA_PROTOCOL             *mBiosGuardNvsAreaProtocol;

/**
  SMM End Of Dxe event notification handler.

  Update RestrictSmmIoMsrAccess for PPAM 11 before SpsSmm locks SmmResourceControl Protocol.

  @param[in] Protocol   Points to the protocol's unique identifier
  @param[in] Interface  Points to the interface instance
  @param[in] Handle     The handle on which the interface was installed

  @retval EFI_SUCCESS   Notification handler runs successfully.
**/

EFI_STATUS
EFIAPI
AmiBiosGuardDGRSmmLibEndOfDxeNotify(
    IN CONST EFI_GUID  *Protocol,
    IN VOID            *Interface,
    IN EFI_HANDLE      Handle
)
{
    EFI_STATUS                      Status;
    SMM_RESOURCE_CONFIG_PROTOCOL    *SmmResourceConfigProtocol;
    UINT16                          PortBase;
    UINT16                          PortLength;
    BOOLEAN                         DenyRwAccess = FALSE;    
    
    DEBUG((DEBUG_INFO, "AmiBiosGuardDGRSmmLibEndOfDxeNotify\n"));
    
    Status = gSmst->SmmLocateProtocol(
                      &gSmmResourceConfigProtocolGuid,
                      NULL,
                      (VOID **)&SmmResourceConfigProtocol
                      );

    if (EFI_ERROR (Status)) {
        return EFI_SUCCESS;
    }
    
    PortBase = mBiosGuardNvsAreaProtocol->Area->AmiBiosGuardIoTrapAddress;
    PortLength = mBiosGuardNvsAreaProtocol->Area->AmiBiosGuardIoTrapLength;
    DEBUG((DEBUG_INFO,"BiosGuardIoTrapAddress:%x\n",PortBase));
    DEBUG((DEBUG_INFO,"BiosGuardIoTrapLength:%x\n",PortLength));

    DEBUG((DEBUG_INFO, "DGR with Nifty Rock 1.1 feature is enabled.\n"));
    DEBUG((DEBUG_INFO, "Update RestrictSmmIoMsrAccess\n"));
    
    Status = SmmResourceConfigProtocol->SmmConfigIoBitmap(
            PortBase,
            PortLength,
            DenyRwAccess
            );
    DEBUG((DEBUG_ERROR, "AmiDgrIoTable PortBase %04x PortLength %04x DenyRwAccess %x %r\n", 
            PortBase,
            PortLength,
            DenyRwAccess,
            Status));
       
    return EFI_SUCCESS;
}

/**
  AmiBiosGuardDGRSmmLibConstructor function

  @param[in]  ImageHandle  The firmware allocated handle for the EFI image.
  @param[in]  SystemTable  A pointer to the EFI System Table.

  @retval EFI_SUCCESS      The constructor always returns EFI_SUCCESS.

**/
EFI_STATUS
EFIAPI
AmiBiosGuardDGRSmmLibConstructor (
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS      Status;
    UINT8           NrPpamSupportLevel;
    VOID            *RegistrationBGEndDXE = NULL;
    
    NrPpamSupportLevel = NiftyRockSupportLevel();
    if (NrPpamSupportLevel < NR_PPAM_11_SUPPORT) {
        return EFI_SUCCESS;
    }
    
    //
    // Locate Bios Guard Global NVS 
    //
    Status = gBS->LocateProtocol (&gBiosGuardNvsAreaProtocolGuid, NULL, (VOID **) &mBiosGuardNvsAreaProtocol);
    ASSERT_EFI_ERROR (Status);


    // Register SmmEndOfDxe notification.
    //
    Status = gSmst->SmmRegisterProtocolNotify(
                      &gEfiSmmEndOfDxeProtocolGuid,
                      AmiBiosGuardDGRSmmLibEndOfDxeNotify,
                      &RegistrationBGEndDXE
                      );
    return Status;
}
