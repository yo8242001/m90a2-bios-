//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>
#include <Token.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/HobLib.h>
#include <Ppi/Stall.h>
#include <Ppi/DeviceRecoveryModule.h>
#include <Hob.h>
#include <Library/DebugLib.h>
#include <Library/AmiBiosGuardMiscLib.h>
#include <Library/IoLib.h>
#include <Library/AmiBiosGuardVerifyRomPeiLib.h>
#include <AmiBiosGuard.h>
#include <AmiHobs.h>
//----------------------------------------------------------------------------
// Local prototypes
typedef struct
{
    EFI_PEI_DEVICE_RECOVERY_MODULE_PPI          *pDRM_Ppi;
    EFI_PEI_DEVICE_LOAD_RECOVERY_CAPSULE        SavedLoadCapsule;
} DEVICE_RECOVERY_MODULE_INFO;

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined (PdrRecovery_SUPPORT) && (PdrRecovery_SUPPORT == 1)
EFI_STATUS
EFIAPI
HookDeviceRecoveryPpiNotify(
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
    IN  VOID                        *Ppi
);
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
//----------------------------------------------------------------------------
// Local Variables
DEVICE_RECOVERY_MODULE_INFO gDeviceRecoveryModuleInfo[MAX_DEVICE_RECOVERY_MODULE];
EFI_PHYSICAL_ADDRESS    SavedBiosGuardImage = 0;

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined (PdrRecovery_SUPPORT) && (PdrRecovery_SUPPORT == 1)
EFI_PEI_NOTIFY_DESCRIPTOR gDeviceRecoveryPpiNotify = {
    EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gEfiPeiDeviceRecoveryModulePpiGuid,
    HookDeviceRecoveryPpiNotify
};
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

/** 
    This is FindAvailableMemory.

    @param PeiServices Pointer to pointer to EFI_PEI_SERVICES structure

    @retval EFI_PHYSICAL_ADDRESS
**/
EFI_PHYSICAL_ADDRESS
FindAvailableMemory (
    IN EFI_PEI_SERVICES      **PeiServices
)
{
    EFI_PHYSICAL_ADDRESS    TopOfMemory = 0xffffffff;
    EFI_PEI_HOB_POINTERS          Hob;
    EFI_HOB_MEMORY_ALLOCATION     *MemoryAllocationHob;

    MemoryAllocationHob = NULL;
    Hob.Raw = GetFirstHob (EFI_HOB_TYPE_MEMORY_ALLOCATION);
    while (Hob.Raw != NULL) {
        MemoryAllocationHob = (EFI_HOB_MEMORY_ALLOCATION *) Hob.Raw;
        if((TopOfMemory > MemoryAllocationHob->AllocDescriptor.MemoryBaseAddress) &&\
           (MemoryAllocationHob->AllocDescriptor.MemoryBaseAddress > BIOSGUARD_RECOVERY_IMAGE_SIZE))
                TopOfMemory = MemoryAllocationHob->AllocDescriptor.MemoryBaseAddress;

        Hob.Raw = GET_NEXT_HOB (Hob);
        Hob.Raw = GetNextHob (EFI_HOB_TYPE_MEMORY_ALLOCATION, Hob.Raw);
    }

    return (TopOfMemory - (BIOSGUARD_RECOVERY_IMAGE_SIZE & 0xFFF00000));
}

/** 
    This is ReportBiosGuardRecoverySize update the RecoveryHob size.

    @param PeiServices Pointer to pointer to EFI_PEI_SERVICES structure
    @param *Size - return the size

    @retval VOID
**/
VOID
ReportBiosGuardRecoverySize (
    EFI_PEI_SERVICES **PeiServices,
    UINT32 Size
)
{
    static EFI_GUID RecoveryHobGuid = AMI_RECOVERY_IMAGE_HOB_GUID;
    EFI_STATUS Status;
    RECOVERY_IMAGE_HOB *RecoveryHob = NULL;
    EFI_HOB_GENERIC_HEADER  *Hobs = NULL;
    
    Status = (*PeiServices)->GetHobList((CONST EFI_PEI_SERVICES**)PeiServices, (VOID**)&Hobs);
    if(EFI_ERROR(Status))
        return ;

    RecoveryHob = GetNextGuidHob(&RecoveryHobGuid, (VOID *)Hobs);
    if(RecoveryHob == NULL) {
        return ;
    }

    RecoveryHob->ImageSize = Size;
}

/** 
    This is GetRecoveryImageSize.

    @param PeiServices Pointer to pointer to EFI_PEI_SERVICES structure
    @param *Size - return the size

    @retval VOID
**/
VOID
GetRecoveryImageSize (
    EFI_PEI_SERVICES **PeiServices,
    UINT32 *Size
)
{
    static EFI_GUID RecoveryHobGuid = AMI_RECOVERY_IMAGE_HOB_GUID;
    EFI_STATUS Status;
    RECOVERY_IMAGE_HOB      *RecoveryHob = NULL;
    EFI_HOB_GENERIC_HEADER  *Hobs = NULL;
    
    Status = (*PeiServices)->GetHobList((CONST EFI_PEI_SERVICES**)PeiServices, (VOID**)&Hobs);
    if(EFI_ERROR(Status))
        return ;
    RecoveryHob = GetNextGuidHob(&RecoveryHobGuid, (VOID*)Hobs);

    if(RecoveryHob == NULL) {
        return ;
    }
    
    *Size = RecoveryHob->ImageSize;
}


/** 
    This is BiosGuardRecoveryFileLoaded.

    @param PeiServices Pointer to pointer to EFI_PEI_SERVICES structure
    @param *RecoveryHob

    @retval EFI_STATUS
**/
EFI_STATUS
BiosGuardRecoveryFileLoaded (
    IN EFI_PEI_SERVICES         **PeiServices,
    IN RECOVERY_IMAGE_HOB       *RecoveryHob
)
{
    UINT8                   AmiBiosGuardSign[] = "_AMIPFAT";
    UINT8                   *RecoveryRomAddress;
    UINT32                  CurrentBGUPAddress = 0;
    EFI_STATUS              Status;
    EFI_PHYSICAL_ADDRESS    Buffer = 0;
    EFI_BOOT_MODE           BootMode;
    RECOVERY_IMAGE_HOB      *BiosGuardRecoveryImageHob;
    EFI_GUID                gBiosGuardRecoveryImageHobGuid = AMI_BIOSGUARD_RECOVERY_IMAGE_HOB_GUID;
    UINT32                  RecoveryImageSize;
    UINT8                   *FWCapsuleHdr;
    // UINT32                  PchSpiBase;
    UINT32                  BiosGuardBiosStartRomAddress = 0;
    BOOLEAN                 MeUpdate = FALSE;
    BOOLEAN                 EcUpdate = FALSE;
    BOOLEAN                 BiosUpdate = FALSE;  //EIP429536
    UINT32                  BiosOffset = 0;
    UINT8                   *Payload = NULL;   


    DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : BiosGuardRecoveryFileLoaded Start\n"));
    
    // PchSpiBase = MmioRead32 (MmPciBase (
    //                           DEFAULT_PCI_BUS_NUMBER_PCH,
    //                           PCI_DEVICE_NUMBER_PCH_SPI,
    //                           PCI_FUNCTION_NUMBER_PCH_SPI)
    //                           + R_SPI_CFG_BAR0) & ~B_SPI_CFG_BAR0_MASK;
    // ASSERT (PchSpiBase != 0);
    
    // if (PchSpiBase != 0) {
    //     BiosGuardBiosStartRomAddress = (UINT32) LShiftU64 ((*(UINT16*)(UINTN) PchSpiBase), 12);
    // }
    BiosGuardBiosStartRomAddress = AmiGetBiosGuardStartAddress();

    Status = (*PeiServices)->GetBootMode((CONST EFI_PEI_SERVICES**)PeiServices, &BootMode);
    if ( (EFI_ERROR(Status)) || !(BootMode == BOOT_ON_FLASH_UPDATE || BootMode == BOOT_IN_RECOVERY_MODE) ) return Status;

    //
    // To avoid out of memory resource with AllocatePages in PEI phase, find out the top of available memory for collecting ROM.
    //
    Buffer = FindAvailableMemory(PeiServices);
    DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : FindAvailableMemory =%x\n", Buffer));

    RecoveryRomAddress = (UINT8*)(UINTN)RecoveryHob->Address;
    DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : RecoveryRomAddress =%x\n", RecoveryRomAddress));
    RecoveryImageSize = RecoveryHob->ImageSize;
    DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : ImageSize =%x\n", RecoveryHob->ImageSize));

    //
    // Checking the recovery ROM whether is AMI BIOS GUARD ROM or Not.
    //
    if (CompareMem (RecoveryRomAddress + 8, AmiBiosGuardSign, 8)) {
        DEBUG ((DEBUG_ERROR, "BiosGuardRecovery.c : This is Not BIOS Guard ROM.\n"));
        ASSERT_EFI_ERROR (EFI_UNSUPPORTED);
        return EFI_SECURITY_VIOLATION;
    }
    
    // Verify bios image
    Status = AmiBiosGuardVerifiyBiosImage(PeiServices, (EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress, RecoveryImageSize);
    if (EFI_ERROR(Status)) {
        DEBUG ((DEBUG_ERROR, "BiosGuardRecovery.c : Verify BiosGuard image fail.\n"));
        return EFI_SECURITY_VIOLATION;
    }
    DEBUG((DEBUG_ERROR, "AmiBiosGuardVerifiyBiosImage(%r)\n", Status));
    
    DEBUG ((DEBUG_ERROR, " ####################################### *(UINT8*)(RecoveryRomAddress + 0x10):%X \n",*(UINT8*)(RecoveryRomAddress + 0x10)));
    switch (*(UINT8*)(RecoveryRomAddress + 0x10)) {
        case BiosGuardUpdateImageFull:
            DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : Use the Full IFWI recovery image found!.\n"));
            BiosOffset = BiosGuardBiosStartRomAddress;
            break;
        case BiosGuardUpdateImageBios:
            DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : Bios only recovery image found!.\n"));
            BiosUpdate = TRUE;
            break;
        case BiosGuardUpdateImageBiosMe:
            DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : Bios + ME recovery image found!.\n"));
            MeUpdate = TRUE;
            break;
        case BiosGuardUpdateImageBiosMeEc:
            DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : Bios + ME + EC recovery image found!.\n"));
            MeUpdate = TRUE;
            EcUpdate = TRUE;
            break;
        case BiosGuardUpdateImageBiosEc:
            DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : Bios + EC recovery image found!.\n"));
            EcUpdate = TRUE;
            break;
        default:
            //
            // For backward compatible will remove in future
            //
            DEBUG ((DEBUG_ERROR, "Capsuletype not match, Change use the detece the recoveryimage size.\n"));            
            switch (RecoveryImageSize) {
                //EIP429536
                case BIOSGUARD_MEUD_BIOS_SIZE:
                    BiosUpdate = TRUE;
                    break;
                //EIP429536 <<
                case BIOSGUARD_RECOVERY_IMAGE_SIZE:
                    BiosOffset = BiosGuardBiosStartRomAddress;
                    break;                    
                case (BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE):
                    MeUpdate = TRUE;
                    break;                    
                case (BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE + EC_FIRMWARE_BIN_ALIGNMENT_SIZE):
                    MeUpdate = TRUE;
                    EcUpdate = TRUE;
                    break;                    
                case (BIOSGUARD_MEUD_BIOS_SIZE + EC_FIRMWARE_BIN_ALIGNMENT_SIZE):
                    EcUpdate = TRUE;
                    break;                    
                default:    
                    DEBUG ((DEBUG_ERROR, "RecoveryImageSize not match, Stop doing BiosGuard recovery.\n"));
                    return EFI_UNSUPPORTED;
            }
            break;
//        default:
//             DEBUG ((DEBUG_ERROR, "RecoveryType not match, Stop doing BiosGuard recovery.\n"));
//             return EFI_UNSUPPORTED;
    }
    AmiBiosGuardReOrgnizeRomImage((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress, Buffer, RecoveryImageSize, &CurrentBGUPAddress, BiosOffset);

    //
    // Allocate memory for saving BiosGuard image.
    //
    if (SavedBiosGuardImage == 0){
        Status = (*PeiServices)->AllocatePages ( \
             (CONST EFI_PEI_SERVICES**)PeiServices, \
                EfiBootServicesData, \
                (RecoveryImageSize >> 12) + 1, \
                &SavedBiosGuardImage);
        ASSERT_EFI_ERROR(Status);
        if ( EFI_ERROR( Status ) ) {
            ASSERT_EFI_ERROR (Status);
            SavedBiosGuardImage = 0;
            return Status;
        }
    }
    if (!EFI_ERROR(Status)) {
        DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : Saved BiosGuard Image %lx\n", SavedBiosGuardImage));

        //
        // Save BiosGuard image to HOB.
        //
        (*PeiServices)->CopyMem ((UINT8*)(UINTN)SavedBiosGuardImage, (UINT8*)(UINTN)RecoveryRomAddress, RecoveryImageSize);
        Status = (*PeiServices)->CreateHob ((CONST EFI_PEI_SERVICES**)PeiServices, EFI_HOB_TYPE_GUID_EXTENSION, sizeof(RECOVERY_IMAGE_HOB), (VOID **)&BiosGuardRecoveryImageHob);
        if ( !EFI_ERROR(Status) ) {
            //
            // Create BiosGuard recovery Image HOB for DXE used.
            //
            BiosGuardRecoveryImageHob->Header.Name = gBiosGuardRecoveryImageHobGuid;
            BiosGuardRecoveryImageHob->Address = SavedBiosGuardImage;
            BiosGuardRecoveryImageHob->FailedStage = 0;
            BiosGuardRecoveryImageHob->ImageSize = RecoveryImageSize;
        }
    }

    //
    // Make sure the RecoveryHob->Address data is clear.
    //
    SetMem((UINT8*)(UINTN)RecoveryHob->Address, BIOSGUARD_RECOVERY_IMAGE_SIZE, 0);

    if (FWCAPSULE_FILE_FORMAT) {
        FWCapsuleHdr = (UINT8*)((UINTN)SavedBiosGuardImage + RecoveryImageSize - FWCAPSULE_IMAGE_ALLIGN - SIGNATURE_SIZE);
        //
        // Skip ME Region if needed (CurrentBGUPAddress = Original image size).
        //
        (*PeiServices)->CopyMem ((UINT8*)(UINTN)RecoveryHob->Address, FWCapsuleHdr, FWCAPSULE_IMAGE_ALLIGN );

        if (MeUpdate || EcUpdate || BiosUpdate) {  //EIP429536
            (*PeiServices)->CopyMem ((UINT8*)(UINTN)RecoveryHob->Address + FWCAPSULE_IMAGE_ALLIGN, (UINT8*)(UINTN)(Buffer), FLASH_SIZE );
        } else {
            (*PeiServices)->CopyMem ((UINT8*)(UINTN)RecoveryHob->Address + FWCAPSULE_IMAGE_ALLIGN, (UINT8*)(UINTN)(Buffer + BiosGuardBiosStartRomAddress), FLASH_SIZE );
        }
        // Copy EC bin
        if (EcUpdate) {
            if (MeUpdate) {
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FWCAPSULE_IMAGE_ALLIGN + FLASH_SIZE), Payload, BIOSGUARD_ME_ALIGNMENT_SIZE );
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FWCAPSULE_IMAGE_ALLIGN + FLASH_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE), Payload, EC_FIRMWARE_BIN_SIZE );
            } else {
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FWCAPSULE_IMAGE_ALLIGN + FLASH_SIZE), Payload, EC_FIRMWARE_BIN_SIZE );
            }
        }else{
            if (MeUpdate) {
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FWCAPSULE_IMAGE_ALLIGN + FLASH_SIZE), Payload, BIOSGUARD_ME_ALIGNMENT_SIZE );
            }
        }
    } else {
        if (MeUpdate || EcUpdate || BiosUpdate) {  //EIP429536
            (*PeiServices)->CopyMem ((UINT8*)(UINTN)RecoveryHob->Address, (UINT8*)(UINTN)(Buffer), FLASH_SIZE );
        } else {
            (*PeiServices)->CopyMem ((UINT8*)(UINTN)RecoveryHob->Address, (UINT8*)(UINTN)(Buffer + BiosGuardBiosStartRomAddress), FLASH_SIZE );
        }
        // Copy EC bin
        if (EcUpdate) {
            if (MeUpdate) {
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FLASH_SIZE), Payload, BIOSGUARD_ME_ALIGNMENT_SIZE );
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FLASH_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE), Payload, EC_FIRMWARE_BIN_SIZE );
            } else {
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FLASH_SIZE), Payload, EC_FIRMWARE_BIN_SIZE );
            }
        }else{
            if (MeUpdate) {
                Payload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)SavedBiosGuardImage + BIOSGUARD_MEUD_BIOS_SIZE);
                (*PeiServices)->CopyMem ((UINT8*)(UINTN)(RecoveryHob->Address + FLASH_SIZE), Payload, BIOSGUARD_ME_ALIGNMENT_SIZE );
            }
        }
    }

    ReportBiosGuardRecoverySize (PeiServices, FLASH_SIZE);
    return EFI_SUCCESS;
}

/**
    LoadRecoveryCapsuleHook function invoke the Original LoadRecoveryCapsule 
    procedure, and check if the loaded ROM is BiosGuard ROM then reconstruct 
    the BIOS image.
        
    @param PeiServices - pointer to PeiServices Structure 
    @param This - pointer to the PPI structure
    @param CapsuleInstance - value indicating the instance of the PPI
    @param Buffer - contains information read from the block device

         
    @retval EFI_SUCCESS-  File read from recovery media
    @retval EFI_INVALID_PARAMETER - Buffer is a NULL pointer
    @retval EFI_NOT_FOUND - asking for a 1 or greater instance of the PPI
    @retval Other return error values from LocatePpi or FsRecoveryRead
**/
EFI_STATUS
LoadRecoveryCapsuleHook (
    IN EFI_PEI_SERVICES                   **PeiServices,
    IN EFI_PEI_DEVICE_RECOVERY_MODULE_PPI *This,
    IN UINTN                              CapsuleInstance,
    OUT VOID                              *Buffer
)
{
    UINT8                                 NumberOfImageProviders = 0;
    RECOVERY_IMAGE_HOB                    RecoveryHob;
    EFI_STATUS                            Status = EFI_LOAD_ERROR;

    DEBUG ((DEBUG_INFO, "\nBiosGuardRecovery.c : LoadRecoveryCapsuleHook Start\n"));

    for (NumberOfImageProviders = 0; gDeviceRecoveryModuleInfo[NumberOfImageProviders].pDRM_Ppi != NULL; NumberOfImageProviders++) {
        //
        // Checking "This" for identfiy the LoadRecoveryCapsule call.
        //
        if (This != gDeviceRecoveryModuleInfo[NumberOfImageProviders].pDRM_Ppi) continue;

        //
        // Invoke the Original LoadRecoveryCapsule procedure
        //
        Status = gDeviceRecoveryModuleInfo[NumberOfImageProviders].SavedLoadCapsule ( PeiServices, This, CapsuleInstance, Buffer );
        if (EFI_ERROR(Status)) {
            DEBUG ((DEBUG_ERROR, "BiosGuardRecovery.c : Invoke the Original LoadRecoveryCapsule procedure is fail.\n"));
            return Status;
        }
        
        //
        // Recovery image loaded, check if BiosGuard ROM, reconstruct the BIOS image.
        //
        RecoveryHob.Address = (EFI_PHYSICAL_ADDRESS)(UINTN)Buffer;
        GetRecoveryImageSize(PeiServices, &RecoveryHob.ImageSize);

        DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : Ready to do BIOS Guard recovery.\n"));
        Status = BiosGuardRecoveryFileLoaded(PeiServices, &RecoveryHob);
        break;
    }
    return Status;
}

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
#if defined (PdrRecovery_SUPPORT) && (PdrRecovery_SUPPORT == 1)
EFI_STATUS
EFIAPI
HookDeviceRecoveryPpiNotify(
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
    IN  VOID                        *Ppi
)
{
    UINT8                               Index;
    EFI_PEI_DEVICE_RECOVERY_MODULE_PPI  *RecoveryDevice;

    for (Index = 0; Index < MAX_DEVICE_RECOVERY_MODULE; Index++) {
        if (gDeviceRecoveryModuleInfo[Index].pDRM_Ppi != NULL)
            continue;

        RecoveryDevice = (EFI_PEI_DEVICE_RECOVERY_MODULE_PPI*)Ppi;
        gDeviceRecoveryModuleInfo[Index].pDRM_Ppi = RecoveryDevice;
        gDeviceRecoveryModuleInfo[Index].SavedLoadCapsule = RecoveryDevice->LoadRecoveryCapsule;
        RecoveryDevice->LoadRecoveryCapsule = LoadRecoveryCapsuleHook;

        break;
    }

    return EFI_SUCCESS;
}
#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

/** 
    This is the entry point of the BiosGuardRecoveryEntry driver.

    @param FileHandle  Handle of this PEIM
    @param PeiServices Pointer to pointer to EFI_PEI_SERVICES structure

    @retval EFI_STATUS

**/
EFI_STATUS 
EFIAPI
BiosGuardRecoveryEntry (
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    UINTN                                 NumberOfImageProviders = 0;
    EFI_STATUS                            Status;
    EFI_PEI_DEVICE_RECOVERY_MODULE_PPI    *pRecoveryDevice;
    EFI_PEI_PPI_DESCRIPTOR                *pDummy;

    DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : BiosGuardRecoveryEntry Start\n"));

    if (!AmiGetBiosGuard()){
        //
        // BIOS Guard is disabled or not supported
        //
        DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : BIOS Guard is disabled or not supported\n"));
        return EFI_SUCCESS;
    }

    //
    // When enable the BIOS_GUARD_MEUD_SUPPORT, that could be happen two recovery size is same.
    // So for avoid this happen we add the RESERVE 0x20000 for BIOS+ME.
    //                             add the RESERVE 0x10000 for IFWI (full image) 
    // That had case that BIOS+ME will big than IFWI. 
    // Here we need check which one is big. than use this for the PcdRecoveryImageSize.
    //
#if defined (BIOS_GUARD_MEUD_SUPPORT) && (BIOS_GUARD_MEUD_SUPPORT == 1)
    if (BIOSGUARD_RECOVERY_IMAGE_SIZE < BIOSGUARD_MEUD_RECOVERY_IMAGE_SIZE) {
        PcdSet32S(PcdRecoveryImageSize, BIOSGUARD_MEUD_RECOVERY_IMAGE_SIZE);
    } else
#endif
    PcdSet32S(PcdRecoveryImageSize, BIOSGUARD_RECOVERY_IMAGE_SIZE);

    //
    // Initialize gDeviceRecoveryModuleInfo structure
    //
    for(NumberOfImageProviders = 0; NumberOfImageProviders < MAX_DEVICE_RECOVERY_MODULE; NumberOfImageProviders++) {
        gDeviceRecoveryModuleInfo[NumberOfImageProviders].pDRM_Ppi = NULL;
        gDeviceRecoveryModuleInfo[NumberOfImageProviders].SavedLoadCapsule = NULL;
    }

    NumberOfImageProviders = 0;
    do {
        //
        // Discover the Device Recovery Module PPIs for hooking the LoadRecoveryCapule procedure.
        //
        Status = (*PeiServices)->LocatePpi(PeiServices, &gEfiPeiDeviceRecoveryModulePpiGuid, NumberOfImageProviders, &pDummy, (VOID **)&pRecoveryDevice);
        if (!EFI_ERROR(Status)) {
            //
            // Save Ppi pointer and LoadRecoveryCapsule procedure for Hook used.
            //
            gDeviceRecoveryModuleInfo[NumberOfImageProviders].pDRM_Ppi = pRecoveryDevice;
            gDeviceRecoveryModuleInfo[NumberOfImageProviders].SavedLoadCapsule = pRecoveryDevice->LoadRecoveryCapsule;
            NumberOfImageProviders++;
            //
            // Hook the LaodRecoveryCapsule procedure.
            //
            pRecoveryDevice->LoadRecoveryCapsule = LoadRecoveryCapsuleHook;
        }
    } while( !EFI_ERROR(Status) );

//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
	#if defined (PdrRecovery_SUPPORT) && (PdrRecovery_SUPPORT == 1)
    Status = (*PeiServices)->NotifyPpi(PeiServices, &gDeviceRecoveryPpiNotify);
	#endif
//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++

    DEBUG ((DEBUG_INFO, "BiosGuardRecovery.c : BiosGuardRecoveryEntry End\n"));
    return EFI_SUCCESS;
}

