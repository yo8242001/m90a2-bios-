//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbPlatformOverrideLib.c
    This file contains code for EFI_PLATFORM_DRIVER_OVERRIDE_ELINK_FUNCTION
    initialization in the Library stage

**/
#include <Token.h>
#include <Setup.h>
#include <AmiDxeLib.h>
#include <SbPlatformOverride.h>
#include <Protocol/PlatformDriverOverride.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/DriverBinding.h>
#include <Protocol/PciIo.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Pci.h>
#include <Sb.h>
#include <AmiCspVariables.h>

//
// Definition(s)
//
#ifndef V_INTEL_RAID_VENDOR_ID
#define V_INTEL_RAID_VENDOR_ID   0x8086
#endif

EFI_GUID gGuidListForSbPlatformOverride[] = { PLATFORM_OVERRIDE_GUIDS_FOR_SB {0} };
BOOLEAN gSbRaidGetDriverSupport = FALSE;

EFI_STATUS
SbRaidGetDriver (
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

    //
    // Validate the the Input parameters
    //
    if (This == NULL || DriverImageHandle == NULL || ControllerHandle == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if (!gSbRaidGetDriverSupport) {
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

    if ((PciBus != SB_SATA_BUS) || (PciDev != SB_SATA_DEV) || (PciFun != SB_SATA_FUN)) {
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

    if (Pci.Header.ClassCode[1] != PCI_CL_MASS_STOR_SCL_RAID) {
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
                &gGuidListForSbPlatformOverride[GuidCount]) != 0) {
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
            if (GuidCount >= (sizeof(gGuidListForSbPlatformOverride) / sizeof(EFI_GUID) -1)) {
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
SbPlatformOverrideLibConstructor (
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

    if (!EFI_ERROR (Status) && AmiSbSetup.SataInterfaceMode == SATA_MODE_RAID) {
        gSbRaidGetDriverSupport = TRUE;
    }

    return Status;    
}
