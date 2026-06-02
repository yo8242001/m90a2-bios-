//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiPpamPlatformSmmLib.c
    It updates RestrictSmmIoMsrAccess for PPAM 11 (DGR)
    before SpsSmm locks SmmResourceControl Protocol.

*/

#include <Token.h>
#include <CpuSmm.h>
#include <AmiPpamPlatformSmmHooks.h>
#include <Library/DebugLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/PciIo.h>
#include <Protocol/SmmResourceConfigProtocol.h>
#include <IndustryStandard/Pci.h>

typedef struct {
    UINT16      PortBase;
    UINT16      PortLength;
    BOOLEAN     DenyRwAccess;
} AMI_DGR_IO_TABLE;

typedef struct {
    UINT32       Msr;
    BOOLEAN      DenyReadAccess;
    BOOLEAN      DenyWriteAccess;
} AMI_DGR_MSR_TABLE;

AMI_DGR_IO_TABLE    gAmiDgrIoTable[] = {AmiDgrIoList {0, 0, 0}};
UINTN               gAmiDgrIoCount = (sizeof(gAmiDgrIoTable) / sizeof(AMI_DGR_IO_TABLE)) -1;

AMI_DGR_MSR_TABLE   gAmiDgrMsrTable[] = {AmiDgrMsrList {0, 0, 0}};
UINTN               gAmiDgrMsrCount = (sizeof(gAmiDgrMsrTable) / sizeof(AMI_DGR_MSR_TABLE)) -1;

#if defined USB_RUNTIME_DRIVER_IN_SMM && USB_RUNTIME_DRIVER_IN_SMM != 0
#if defined UHCI_SUPPORT && UHCI_SUPPORT == 1
/**
  Allow access to Uhci Io resource within SMM after End Of Dxe.
**/
VOID
AllowSmmUhciIoResource(
    SMM_RESOURCE_CONFIG_PROTOCOL    *SmmResourceConfigProtocol
)
{
    EFI_STATUS                                  Status;
    EFI_HANDLE                                  *HandleBuffer;
    UINTN                                       HandleCount;
    UINTN                                       Index;
    EFI_PCI_IO_PROTOCOL                         *PciIo;
    UINT8                                       Class[3];
    UINT64                                      Supports;
    EFI_ACPI_QWORD_ADDRESS_SPACE_DESCRIPTOR     *Resources = NULL;                                    
    
    Status = gBS->LocateHandleBuffer(
                    ByProtocol,
                    &gEfiPciIoProtocolGuid,
                    NULL,
                    &HandleCount,
                    &HandleBuffer
                    );
    
    if (EFI_ERROR(Status)) {
        return;
    }
    
    for (Index = 0; Index < HandleCount; Index++) {
        Status = gBS->HandleProtocol(
                      HandleBuffer[Index],
                      &gEfiPciIoProtocolGuid,
                      (VOID **)&PciIo
                      );
        if (EFI_ERROR(Status)) {
            continue;
        }
        Status = PciIo->Pci.Read(PciIo, EfiPciIoWidthUint8, PCI_CLASSCODE_OFFSET, 3, &Class);
        
        if (EFI_ERROR(Status)) {
            continue;
        }
           
        if ((Class[2] == PCI_CLASS_SERIAL) && (Class[1] == PCI_CLASS_SERIAL_USB) &&
                (Class[0] == PCI_IF_UHCI)) {
            
            Resources = NULL;
            Status = PciIo->GetBarAttributes(PciIo, 4, &Supports, &Resources);
            
            if (EFI_ERROR(Status)) {
                DEBUG((DEBUG_ERROR, "AmiDgrUhci GetBarAttributes %r\n", Status));
                continue;
            }
            
            Status = SmmResourceConfigProtocol->SmmConfigIoBitmap(
                           (UINT16)Resources->AddrRangeMin,
                           (UINT16)Resources->AddrLen,
                           FALSE
                           );
            
            DEBUG((DEBUG_INFO, "AmiDgrUhci PortBase %04x PortLength %04x %r\n", 
                    (UINT16)Resources->AddrRangeMin,
                    (UINT16)Resources->AddrLen,
                    Status));
            
            gBS->FreePool(Resources);
        }
    }
    gBS->FreePool(HandleBuffer);
}
#endif
#endif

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
AmiPpamPlatformSmmLibEndOfDxeNotify(
    IN CONST EFI_GUID  *Protocol,
    IN VOID            *Interface,
    IN EFI_HANDLE      Handle
)
{
    EFI_STATUS                      Status;
    SMM_RESOURCE_CONFIG_PROTOCOL    *SmmResourceConfigProtocol;
    UINTN                           Index;
    
    DEBUG((DEBUG_INFO, "AmiPpamPlatformSmmLibEndOfDxeNotify\n"));
    
    Status = gSmst->SmmLocateProtocol(
                      &gSmmResourceConfigProtocolGuid,
                      NULL,
                      (VOID **)&SmmResourceConfigProtocol
                      );

    if (EFI_ERROR (Status) || (SmmResourceConfigProtocol == NULL)) {
        return EFI_SUCCESS;
    }
    
    DEBUG((DEBUG_INFO, "DGR with Nifty Rock 1.1 feature is enabled.\n"));
    DEBUG((DEBUG_INFO, "Update RestrictSmmIoMsrAccess\n"));
    
#if defined USB_RUNTIME_DRIVER_IN_SMM && USB_RUNTIME_DRIVER_IN_SMM != 0
#if defined UHCI_SUPPORT && UHCI_SUPPORT == 1 
    AllowSmmUhciIoResource(SmmResourceConfigProtocol);
#endif
#endif
    
    for (Index = 0; Index < gAmiDgrIoCount; Index++) {
        Status = SmmResourceConfigProtocol->SmmConfigIoBitmap(
                gAmiDgrIoTable[Index].PortBase,
                gAmiDgrIoTable[Index].PortLength,
                gAmiDgrIoTable[Index].DenyRwAccess
                );
        DEBUG((DEBUG_INFO, "AmiDgrIoTable PortBase %04x PortLength %04x DenyRwAccess %x %r\n", 
                gAmiDgrIoTable[Index].PortBase,
                gAmiDgrIoTable[Index].PortLength,
                gAmiDgrIoTable[Index].DenyRwAccess,
                Status));
    }
    

    for (Index = 0; Index < gAmiDgrMsrCount; Index++) {
        Status = SmmResourceConfigProtocol->SmmConfigMsrBitmap(
                gAmiDgrMsrTable[Index].Msr,
                gAmiDgrMsrTable[Index].DenyReadAccess,
                gAmiDgrMsrTable[Index].DenyWriteAccess
                );
        DEBUG((DEBUG_INFO, "AmiDgrMsrTable %08x DenyReadAccess %x DenyWriteAccess %x %r\n", 
                gAmiDgrMsrTable[Index].Msr,
                gAmiDgrMsrTable[Index].DenyReadAccess,
                gAmiDgrMsrTable[Index].DenyWriteAccess,
                Status));
    }
    
    return EFI_SUCCESS;
}

/**
  AmiPpamPlatformSmmLibConstructor function

  @param[in]  ImageHandle  The firmware allocated handle for the EFI image.
  @param[in]  SystemTable  A pointer to the EFI System Table.

  @retval EFI_SUCCESS      The constructor always returns EFI_SUCCESS.

**/
EFI_STATUS
EFIAPI
AmiPpamPlatformSmmLibConstructor (
    IN EFI_HANDLE        ImageHandle,
    IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
    EFI_STATUS      Status;
    UINT8           NrPpamSupportLevel;
    VOID            *RegistrationSmmEndOfDxe = NULL;
    
    NrPpamSupportLevel = NiftyRockSupportLevel();
    if (NrPpamSupportLevel != NR_PPAM_11_SUPPORT) {
        return EFI_SUCCESS;
    }
    
    //
    // Register SmmEndOfDxe notification.
    //
    Status = gSmst->SmmRegisterProtocolNotify(
                      &gEfiSmmEndOfDxeProtocolGuid,
                      AmiPpamPlatformSmmLibEndOfDxeNotify,
                      &RegistrationSmmEndOfDxe
                      );
    return Status;
}
