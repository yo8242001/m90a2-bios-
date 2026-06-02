//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbPlatformOverrideLib.c
    This file contains code for EFI_PLATFORM_DRIVER_OVERRIDE_ELINK_FUNCTION
    initialization in the Library stage

**/
#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <NbPlatformOverride.h>
#include <Protocol/PlatformDriverOverride.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/DriverBinding.h>
#include <Protocol/PciIo.h>
#include <Protocol/DevicePath.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Pci.h>
#include <IndustryStandard/PciCodeId.h>
#include <Nb.h>
#include <AmiCspVariables.h>

//
// Definition(s)
//
#ifndef V_INTEL_RAID_VENDOR_ID
#define V_INTEL_RAID_VENDOR_ID   0x8086
#endif

typedef struct {
    UINT8 Bus;
    UINT8 Dev;
    UINT8 Fun;
} NB_PEG_BRIDGE_LIST;

NB_PEG_BRIDGE_LIST gPegBridgesList[] = {
    { PCIEBRN_BUS, PCIEBRN_DEV, PCIEBRN_FUN  },
    { PCIEBRN_BUS, PCIEBRN_DEV, PCIEBRN_FUN1 },
    { PCIEBRN_BUS, PCIEBRN_DEV, PCIEBRN_FUN2 },
    { PCIEBRN_BUS, SA_PEG6_DEV_NUM, SA_PEG6_FUN_NUM }        
};
UINTN gPegBridgesListSize = sizeof(gPegBridgesList) / sizeof(NB_PEG_BRIDGE_LIST);

EFI_GUID gGuidListForNbPlatformOverride[] = { PLATFORM_OVERRIDE_GUIDS_FOR_NB {0} };
BOOLEAN gNbRaidGetDriverSupport = FALSE;

EFI_STATUS
NbRaidGetDriver (
    IN EFI_PLATFORM_DRIVER_OVERRIDE_PROTOCOL	*This,
    IN     EFI_HANDLE							ControllerHandle,
    IN OUT EFI_HANDLE							*DriverImageHandle
)
{
    EFI_STATUS                  	Status;
    static BOOLEAN              	LoadedImageDone = FALSE;
    static EFI_HANDLE           	ImageHandleArray[5] = {NULL};
    UINTN                       	HandleCount;
    EFI_HANDLE                  	*HandleBuffer = NULL;
    UINTN                       	Index;
    EFI_LOADED_IMAGE_PROTOCOL   	*LoadedImage;
    EFI_DRIVER_BINDING_PROTOCOL 	*DriverBindingProtocol=NULL;
    static UINT8               		GuidCount = 0;
    EFI_PCI_IO_PROTOCOL         	*PciIo;
    UINTN                       	PciSeg;
    UINTN                       	PciBus;
    UINTN                       	PciDev;
    UINTN                       	PciFun;
    PCI_STD_DEVICE              	Pci;
    EFI_DEVICE_PATH_PROTOCOL    	*DevicePath;
    EFI_DEVICE_PATH_PROTOCOL    	*RootbridgeDevPath;
    EFI_HANDLE                  	RootbridgeHandle;
    UINTN                       	RootbridgeDevPathLength;
    BOOLEAN                     	IsPegBridgeDevice = FALSE;

    //
    // Validate the the Input parameters
    //
    if (This == NULL || DriverImageHandle == NULL || ControllerHandle == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (!gNbRaidGetDriverSupport) {
        return EFI_NOT_FOUND;
    }

    Status = gBS->HandleProtocol(ControllerHandle, &gEfiPciIoProtocolGuid, (VOID **)&PciIo);
    if (EFI_ERROR(Status)) {
        return EFI_NOT_FOUND;
    }

    // Get PCI Device Bus/Device/Function Numbers
    Status = PciIo->GetLocation(PciIo, &PciSeg, &PciBus, &PciDev, &PciFun);
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR(Status)) {
        return EFI_NOT_FOUND;
    }

    Status = PciIo->Pci.Read(
                            PciIo,
                            EfiPciIoWidthUint32,
                            0,
                            sizeof(Pci) / sizeof(UINT32),
                            &Pci
                            );

    // Check for Onboard Raid controller and if's it's onboard install the Guid on that Handle.
    if (EFI_ERROR(Status)) {
        return EFI_NOT_FOUND;
    }

    if (Pci.Header.VendorId != V_INTEL_RAID_VENDOR_ID) {
        return EFI_NOT_FOUND;
    }

    if (Pci.Header.ClassCode[1] != PCI_CLASS_MASS_STORAGE_SOLID_STATE) {
        return EFI_NOT_FOUND;
    }
    
    Status = gBS->HandleProtocol (ControllerHandle, &gEfiDevicePathProtocolGuid, (VOID **)&DevicePath);
    if (!EFI_ERROR(Status)) {
        RootbridgeDevPathLength = sizeof(ACPI_HID_DEVICE_PATH) + sizeof(PCI_DEVICE_PATH) + sizeof(EFI_DEVICE_PATH_PROTOCOL);
        while (DPLength(DevicePath) > RootbridgeDevPathLength){
            DevicePath = DPCut(DevicePath);
            RootbridgeDevPath = DevicePath;
            Status = gBS->LocateDevicePath (
                            &gEfiPciIoProtocolGuid,
                            &RootbridgeDevPath,
                            &RootbridgeHandle );
            if (!EFI_ERROR (Status)){
                Status = gBS->HandleProtocol (RootbridgeHandle, &gEfiPciIoProtocolGuid, (VOID **)&PciIo);
                ASSERT_EFI_ERROR(Status);
                Status = PciIo->GetLocation(PciIo, &PciSeg, &PciBus, &PciDev, &PciFun);
                ASSERT_EFI_ERROR(Status);
                for(Index = 0; Index <gPegBridgesListSize; Index++){
                    if((PciBus == gPegBridgesList[Index].Bus) && (PciDev == gPegBridgesList[Index].Dev) && (PciFun == gPegBridgesList[Index].Fun)){
                            IsPegBridgeDevice = TRUE;
                    }
                }
            }
        }
    }

    if(!IsPegBridgeDevice){
        return EFI_NOT_FOUND;
    }

    //
    // If already Found all the images,proceed to return the data
    //
    if (!LoadedImageDone) {
        LoadedImageDone = TRUE;
        //
        // Locate all the driver binding protocols
        //
        Status = gBS->LocateHandleBuffer (
                                      ByProtocol,
                                      &gEfiDriverBindingProtocolGuid,
                                      NULL,
                                      &HandleCount,
                                      &HandleBuffer
                                      );

        if (EFI_ERROR(Status)) {
            return Status;
        }

        for (Index = 0; Index < HandleCount; Index++) {
            //
            // Get the Driver Binding Protocol Interface
            //
            Status = gBS->HandleProtocol( HandleBuffer[Index],
                                          &gEfiDriverBindingProtocolGuid,
                                          (VOID **)&DriverBindingProtocol );

            if (EFI_ERROR(Status) || DriverBindingProtocol == NULL) {
                continue;
            }

            //
            // Get the LoadedImage Protocol from ImageHandle
            //
            Status = gBS->HandleProtocol(DriverBindingProtocol->ImageHandle,
                                          &gEfiLoadedImageProtocolGuid,
                                          (VOID **)&LoadedImage);

            if (EFI_ERROR(Status)){
                continue;
            }

            if (guidcmp(&(((MEDIA_FW_VOL_FILEPATH_DEVICE_PATH*)(LoadedImage->FilePath))->FvFileName), \
                &gGuidListForNbPlatformOverride[GuidCount]) != 0) {
                continue;
            }
            //
            // Driver Image handle found. Add it in the Array
            //
            ImageHandleArray[GuidCount] = DriverBindingProtocol->ImageHandle;
            GuidCount++;
            //
            // Start from the begining
            //
            Index = -1;
            //
            // Check All the Guid's are found. If found break the loop
            //
            if (GuidCount >= (sizeof(gGuidListForNbPlatformOverride) / sizeof(EFI_GUID) -1)) {
                break;
            }
        }
        //
        // Free the HandleBuffer Memory.
        //
        if (HandleBuffer) {
            gBS->FreePool(HandleBuffer);
        }
    }

    if (GuidCount == 0) {
        //
        // Image handle not found
        //
        return EFI_NOT_FOUND;
    }

    //
    //If the *DriverImageHandle is NULL , return the first ImageHandle
    //
    if (*DriverImageHandle == NULL) {
        if (ImageHandleArray[0] != NULL) {
            *DriverImageHandle = ImageHandleArray[0];
            return EFI_SUCCESS;
        }
    } else {
        //
        // If *DriverImageHandle not NULL , return the next ImageHandle
        // from the available image handle list
        //
        for (Index = 0; Index < 4; Index++) {
            if (*DriverImageHandle == ImageHandleArray[Index] && (ImageHandleArray[Index + 1] != NULL)) {
                *DriverImageHandle = ImageHandleArray[Index + 1];
                return EFI_SUCCESS;
            }
            if (*DriverImageHandle == ImageHandleArray[Index] && (ImageHandleArray[Index + 1] == NULL)) {
                ZeroMem (&ImageHandleArray, sizeof (ImageHandleArray));
                LoadedImageDone = FALSE;
                GuidCount = 0;
                return EFI_NOT_FOUND;
            }
        }
    }

    //
    // No more Image handle found to handle the controller.
    //
    return EFI_INVALID_PARAMETER;
}

EFI_STATUS
EFIAPI
NbPlatformOverrideLibConstructor (
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS      Status;
    EFI_GUID        AmiSbSetupGuid = AMI_SB_SETUP_GUID;
    AMI_SB_SETUP    AmiSbSetup;
    UINTN           VariableSize;

    VariableSize = sizeof(AMI_SB_SETUP);
    Status = gRT->GetVariable (AMI_SB_SETUP_NAME, &AmiSbSetupGuid, NULL, &VariableSize, &AmiSbSetup);

    if (!EFI_ERROR (Status)) {
        if( (AmiSbSetup.SataInterfaceMode == SATA_MODE_RAID) && (!AmiSbSetup.SataRstCpuAttachedStorage) ) {
            gNbRaidGetDriverSupport = TRUE;
        }
    }

    return Status;    
}
