//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiPciPlatform.c
    AMI Pci Platform driver installs EfiPciPlatformProtocol.

**/

#include "AmiPciPlatform.h"

EFI_PCI_PLATFORM_PROTOCOL gAmiEfiPciPlatform = {
    PhaseNotify,
    PlatformPrepController,
    GetPlatformPolicy,
    GetPciRom
};

EFI_HANDLE gAmiEfiPciPlatformHandle = NULL;

/**
  The notification from the PCI bus enumerator to the platform that it is
  about to enter a certain phase during the enumeration process.

  @param This           The pointer to the EFI_PCI_PLATFORM_PROTOCOL instance.
  @param HostBridge     The handle of the host bridge controller.
  @param Phase          The phase of the PCI bus enumeration.
  @param ExecPhase      Defines the execution phase of the PCI chipset driver.

  @retval EFI_SUCCESS   The function completed successfully.

**/
EFI_STATUS
EFIAPI    
PhaseNotify(
    IN  EFI_PCI_PLATFORM_PROTOCOL                      *This,
    IN  EFI_HANDLE                                     HostBridge,
    IN  EFI_PCI_HOST_BRIDGE_RESOURCE_ALLOCATION_PHASE  Phase,
    IN  EFI_PCI_CHIPSET_EXECUTION_PHASE                ChipsetPhase
)
{
    EFI_PCI_HOST_BRIDGE_RESOURCE_ALLOCATION_PROTOCOL *HbResAlloc;
    PCI_HOST_BRIDGE_INSTANCE                         *HbInstance;
    PCI_ROOT_BRIDGE_INSTANCE                         *RbInstance;
    LIST_ENTRY                                       *Link;
    EFI_STATUS                                       Status;
    EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL                  **RbIoProtocolBuffer;
    UINTN                                            RootBridgeCount;
    UINTN                                            Index;
    BOOLEAN                                          ResSubmitted;
    VOID                                             *TempBuffer = NULL;
     
    if (ChipsetPhase != ChipsetEntry) {
        return EFI_UNSUPPORTED;
    }
    
    Status = gBS->HandleProtocol(
                               HostBridge,
                               &gEfiPciHostBridgeResourceAllocationProtocolGuid,
                               (VOID**)&HbResAlloc);
    
    if (EFI_ERROR(Status))  {
        return Status;
    }
  
    HbInstance = PCI_HOST_BRIDGE_FROM_THIS(HbResAlloc);
  
    RootBridgeCount = 0;
    ResSubmitted = TRUE;
    
    for (Index = 0, Link = GetFirstNode (&HbInstance->RootBridges) 
       ; !IsNull (&HbInstance->RootBridges, Link)
       ; Link = GetNextNode (&HbInstance->RootBridges, Link), Index++
       ) {
    }
    
    RootBridgeCount = Index;
    
    if (RootBridgeCount == 0) {
        return EFI_INVALID_PARAMETER; 
    }
    
    Status = gBS->AllocatePool(EfiBootServicesData, 
            sizeof(VOID*) * RootBridgeCount, (VOID**)&TempBuffer);
    
    ASSERT(TempBuffer);
    if (!TempBuffer || EFI_ERROR(Status)) {
        return EFI_INVALID_PARAMETER;
    }

    RbIoProtocolBuffer = TempBuffer;
    
    for (Index = 0, Link = GetFirstNode (&HbInstance->RootBridges)
         ; !IsNull (&HbInstance->RootBridges, Link)
         ; Link = GetNextNode (&HbInstance->RootBridges, Link), Index++
         ) {
        RbInstance = ROOT_BRIDGE_FROM_LINK(Link);
        RbIoProtocolBuffer[Index] = &RbInstance->RootBridgeIo;
        if (!RbInstance->ResourceSubmitted)  {
            ResSubmitted = FALSE;
        }
    }

    switch (Phase) {
        case EfiPciHostBridgeBeginEnumeration:
            Status = HbNotifyCspBeforeEnumeration(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        case EfiPciHostBridgeBeginBusAllocation:
            Status = HbNotifyCspBeginBusAllocation(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        case EfiPciHostBridgeEndBusAllocation:
            Status = HbNotifyCspEndBusAllocation(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        case EfiPciHostBridgeBeginResourceAllocation:
            Status = HbNotifyCspBeginResourceAllocation(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        case EfiPciHostBridgeAllocateResources:
            if (!ResSubmitted)  {
                Status = EFI_NOT_READY;
                break;
            }
            Status = HbNotifyCspAllocateResources(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        case EfiPciHostBridgeSetResources:
            if (!ResSubmitted)  {
                Status = EFI_NOT_READY;
                break;
            }
            Status = HbNotifyCspSetResources(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        case EfiPciHostBridgeFreeResources:
            return EFI_UNSUPPORTED;
            break;
        case EfiPciHostBridgeEndResourceAllocation:
            Status = HbNotifyCspEndResourceAllocation(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        case EfiPciHostBridgeEndEnumeration:
            Status = HbNotifyCspEndEnumeration(HbResAlloc, &RbIoProtocolBuffer[0], RootBridgeCount);
            ASSERT_EFI_ERROR(Status);
            break;
        default:
            Status = EFI_INVALID_PARAMETER;
            break;   
    }
    
    gBS->FreePool(TempBuffer);
    
    return Status;
}

/**
  The notification from the PCI bus enumerator to the platform for each PCI
  controller at several predefined points during PCI controller initialization.

  @param This           The pointer to the EFI_PCI_PLATFORM_PROTOCOL instance.
  @param HostBridge     The associated PCI host bridge handle.
  @param RootBridge     The associated PCI root bridge handle.
  @param PciAddress     The address of the PCI device on the PCI bus.
  @param Phase          The phase of the PCI controller enumeration.
  @param ExecPhase      Defines the execution phase of the PCI chipset driver.

  @retval EFI_SUCCESS   The function completed successfully.

**/
EFI_STATUS
EFIAPI
PlatformPrepController(
    IN  EFI_PCI_PLATFORM_PROTOCOL                      *This,
    IN  EFI_HANDLE                                     HostBridge,
    IN  EFI_HANDLE                                     RootBridge,
    IN  EFI_PCI_ROOT_BRIDGE_IO_PROTOCOL_PCI_ADDRESS    PciAddress,
    IN  EFI_PCI_CONTROLLER_RESOURCE_ALLOCATION_PHASE   Phase,
    IN  EFI_PCI_CHIPSET_EXECUTION_PHASE                ChipsetPhase
)
{
    return EFI_UNSUPPORTED;
}

/**

  Retrieves the platform policy regarding enumeration..

  @param  This       -  The pointer to the Protocol itself.
  @param  PciPolicy  -  the returned Policy.

  @retval EFI_UNSUPPORTED        -  Function not supported.
  @retval EFI_INVALID_PARAMETER  -  Invalid PciPolicy value.

**/
EFI_STATUS
EFIAPI
GetPlatformPolicy(
    IN  CONST EFI_PCI_PLATFORM_PROTOCOL         *This,
    OUT EFI_PCI_PLATFORM_POLICY                 *PciPolicy
)
{
    if (PciPolicy == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    return EFI_UNSUPPORTED;
}

/**

  Gets the PCI device's option ROM from a platform-specific location.

  @param This       -  Protocol instance pointer.
  PciHandle  -  PCI device to return the ROM image for.
  RomImage   -  PCI Rom Image for onboard device.
  RomSize    -  Size of RomImage in bytes.

  @retval EFI_SUCCESS    -  RomImage is valid.
  @retval EFI_NOT_FOUND  -  No RomImage.

**/
EFI_STATUS
EFIAPI
GetPciRom(
    IN  CONST EFI_PCI_PLATFORM_PROTOCOL   *This,
    IN  EFI_HANDLE                        PciHandle,
    OUT VOID                              **RomImage,
    OUT UINTN                             *RomSize
)
{
    return EFI_UNSUPPORTED;
}

/**

  Main Entry point of the Pci Platform Driver.
  
  @param ImageHandle  -  Handle to the image.
  @param SystemTable  -  Handle to System Table.
  
  @retval EFI_STATUS  -  Status of the function calling.

**/
EFI_STATUS
EFIAPI
PciPlatformDriverEntry(
    IN EFI_HANDLE                         ImageHandle,
    IN EFI_SYSTEM_TABLE                   *SystemTable
)
{
    EFI_STATUS  Status;

    //
    // Install on a new handle
    //
    Status = gBS->InstallMultipleProtocolInterfaces (
                  &gAmiEfiPciPlatformHandle,
                  &gEfiPciPlatformProtocolGuid,
                  &gAmiEfiPciPlatform,
                  NULL
                  );

    return Status;
}

