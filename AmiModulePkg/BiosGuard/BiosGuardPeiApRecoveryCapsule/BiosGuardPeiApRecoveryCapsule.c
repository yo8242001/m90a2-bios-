//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file BiosGuardPeiApRecoveryCapsule.c
    This file is used for BIOS Guard flash tool executed "/recovery" and "/capsule".

**/

#include "BiosGuardPeiApRecoveryCapsule.h"

/** 
    This is GetBiosGuardCapsuleInfo.
    @param *Desc
    @param *NumDescriptors OPTIONAL,
    @param *CapsuleSize OPTIONAL,
    @param *CapsuleNumber OPTIONAL

    @retval EFI_STATUS
**/
EFI_STATUS
GetBiosGuardCapsuleInfo (
    IN EFI_CAPSULE_BLOCK_DESCRIPTOR   *Desc,
    IN OUT UINTN                      *NumDescriptors OPTIONAL,
    IN OUT UINTN                      *CapsuleSize OPTIONAL,
    IN OUT UINTN                      *CapsuleNumber OPTIONAL
)
{
    UINTN                          Count;
    UINTN                          Size;
    UINTN                          Number;
    UINTN                          ThisCapsuleImageSize;
    EFI_CAPSULE_HEADER             *BiosGuardCapsuleHeader;

    DEBUG ((DEBUG_INFO, "GetBiosGuardCapsuleInfo Enter\n"));

    ASSERT (Desc != NULL);

    Count = 0;
    Size  = 0;
    Number = 0;
    ThisCapsuleImageSize = 0;

    while (Desc->Union.ContinuationPointer != (EFI_PHYSICAL_ADDRESS) (UINTN) NULL) {
        if (Desc->Length == 0) {
            //
            // Descriptor points to another list of block descriptors somewhere
            //
            if ( Desc == (EFI_CAPSULE_BLOCK_DESCRIPTOR  *) (UINTN) Desc->Union.ContinuationPointer ||
                    Desc->Union.ContinuationPointer > MAX_ADDRESS ) {
                Count = 0;
                break;
            }

            Desc = (EFI_CAPSULE_BLOCK_DESCRIPTOR  *) (UINTN) Desc->Union.ContinuationPointer;
        } else {
            //
            // Sanity Check
            // It is needed, because ValidateCapsuleIntegrity() only validate one individual capsule Size.
            // While here we need check all capsules size.
            //
            if (Desc->Length >= (MAX_ADDRESS - Size)) {
                DEBUG ((DEBUG_ERROR, "ERROR: Desc->Length(0x%lx) >= (MAX_ADDRESS - Size(0x%x))\n", Desc->Length, Size));
                return EFI_OUT_OF_RESOURCES;
            }
            Size += (UINTN) Desc->Length;
            Count++;

            //
            // See if this is first capsule's header
            //
            if (ThisCapsuleImageSize == 0) {
                BiosGuardCapsuleHeader = (EFI_CAPSULE_HEADER*)((UINTN)Desc->Union.DataBlock);

                //
                // This has been checked in ValidateCapsuleIntegrity()
                //
                Number++;
                ThisCapsuleImageSize = BiosGuardCapsuleHeader->CapsuleImageSize;
            }

            //
            // This has been checked in ValidateCapsuleIntegrity()
            //
            ASSERT (ThisCapsuleImageSize >= Desc->Length);
            ThisCapsuleImageSize = (UINTN)(ThisCapsuleImageSize - Desc->Length);

            //
            // Move to next
            //
            Desc++;
        }
    }
    //
    // If no descriptors, then fail
    //
    if (Count == 0) {
        DEBUG ((DEBUG_ERROR, "ERROR: Count == 0\n"));
        return EFI_NOT_FOUND;
    }

    //
    // checked in ValidateCapsuleIntegrity()
    //
    ASSERT (ThisCapsuleImageSize == 0);

    if (NumDescriptors != NULL) {
        *NumDescriptors = Count;
    }

    if (CapsuleSize != NULL) {
        *CapsuleSize = Size;
    }

    if (CapsuleNumber != NULL) {
        *CapsuleNumber = Number;
    }

    return EFI_SUCCESS;
}

/** 
    This is BiosGuardFindCapHdrFFS.

    @param *pCapsule - Input data
    @param *pFfsData - Out put the CapHdrFF data.

    @retval EFI_STATUS
**/
EFI_STATUS
BiosGuardFindCapHdrFFS (
    IN  VOID    *pCapsule,
    OUT UINT8   **pFfsData
)
{
    UINT32                          Signature;
    UINT32                          *SearchPointer;
    AMI_FFS_COMMON_SECTION_HEADER   *FileSection;
    APTIO_FW_CAPSULE_HEADER         *pFwCapHdr;

    if (pCapsule == NULL) return EFI_INVALID_PARAMETER;

    SearchPointer = (UINT32 *)((UINT8 *)pCapsule - sizeof(AMI_FFS_COMMON_SECTION_HEADER) + FLASH_SIZE);
    Signature = FwCapFfsGuid.Data1;

    do {
        if ( *SearchPointer == Signature ) {
            FileSection = (AMI_FFS_COMMON_SECTION_HEADER *)SearchPointer;
            if ( CompareGuid(&FwCapFfsGuid, &(FileSection->FfsHdr.Name)) && CompareGuid(&FwCapSectionGuid, &(FileSection->SectionGuid)) ) {
                pFwCapHdr = (APTIO_FW_CAPSULE_HEADER*)(FileSection->FwCapHdr);
                // just a sanity check - Cap Size must match the Section size
                if (((*(UINT32 *)FileSection->FfsHdr.Size) & 0xffffff) >= pFwCapHdr->CapHdr.HeaderSize + sizeof(AMI_FFS_COMMON_SECTION_HEADER) &&
                        CompareGuid((EFI_GUID*)&pFwCapHdr->CapHdr.CapsuleGuid, &FWCapsuleGuid)) {
                    *pFfsData = (UINT8*)pFwCapHdr;
                    return EFI_SUCCESS;
                }
            }
        }
    } while ( SearchPointer-- != pCapsule );

    return EFI_NOT_FOUND;
}

/** 
    This is BiosGuardGetCapsuleImage.

    @param *PeiServices
    @param *NotifyDescriptor
    @param *InvokePpi

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
BiosGuardGetCapsuleImage (
    IN EFI_PEI_SERVICES                   **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR          *NotifyDescriptor,
    IN VOID                               *InvokePpi
)
{
    EFI_STATUS                          Status;
    // UINT32                              PchSpiBase;
    UINT32                              BiosGuardBiosStartRomAddress;
    EFI_GUID                            BiosGuardCapsuleVariableGuid = BIOS_GUARD_CAPSULE_VARIABLE_GUID;
    EFI_GUID                            gBiosGuardRecoveryImageHobGuid = AMI_BIOSGUARD_RECOVERY_IMAGE_HOB_GUID;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *ReadOnlyVariable;
    UINTN                               BiosGuardCapsuleVarSize = sizeof(AMI_BIOS_GUARD_RECOVERY);
    AMI_BIOS_GUARD_RECOVERY             ApRecoveryAddress;
    EFI_PEI_HOB_POINTERS                HobPointer;
    EFI_CAPSULE_HEADER                  *BiosGuardCapsuleHeader;    
    // EFI_CAPSULE_BLOCK_DESCRIPTOR        *BiosGuardCapsuleBlockDesc;
    EFI_PHYSICAL_ADDRESS                SavedBiosGuardImage;
    EFI_PHYSICAL_ADDRESS                SaveCapsuleImage;
    EFI_PHYSICAL_ADDRESS                CapsuleAddress;
    UINT8                               AmiBiosGuardSign[] = "_AMIPFAT";
    UINT8                               *RecoveryRomAddress;    
    UINT32                              BiosImageSize;
    UINT32                              CurrentBGUPAddress = 0;
    UINTN                               CapsuleSize;
    BOOLEAN                             MeUpdate = FALSE;
    UINT8                               *MePayload = NULL;   
    BOOLEAN                             EcUpdate = FALSE;
    BOOLEAN                             BiosUpdate = FALSE;  //EIP429536
    UINT8                               *EcPayload = NULL;
#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1    
    APTIO_FW_CAPSULE_HEADER             *FWCapsuleHdr;
#endif //#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1
    RECOVERY_IMAGE_HOB                  *BiosGuardRecoveryImageHob;
    EFI_PHYSICAL_ADDRESS                TempAddress = 0;
    BOOLEAN                             BgtCapsule = FALSE;
    BOOLEAN                             FoundBiosGuardUpdateImage = FALSE;
    UINT32                              FwCapsuleHdrSize;
    UINT32                              BiosOffset = 0;
#if BIOS_GUARD_DEBUG_MODE
    UINTN                               i, j;
#endif    
    
    BiosGuardBiosStartRomAddress = AmiGetBiosGuardStartAddress();

    Status = PeiServicesLocatePpi (&gEfiPeiReadOnlyVariable2PpiGuid, 0, NULL, (VOID **) &ReadOnlyVariable);
    if ( EFI_ERROR( Status ) ) {
        return Status;
    }

    Status = ReadOnlyVariable->GetVariable (
                 ReadOnlyVariable,
                 L"BiosGuardCapsuleVariable",
                 &BiosGuardCapsuleVariableGuid,
                 NULL,
                 &BiosGuardCapsuleVarSize,
                 &ApRecoveryAddress
             );

    if ( !EFI_ERROR( Status ) && (ApRecoveryAddress.Signature != 0) ) {
#if BIOS_GUARD_DEBUG_MODE
        DEBUG ((DEBUG_INFO, "ApRecoveryAddress = %X \n", ApRecoveryAddress));
        DEBUG ((DEBUG_INFO, "ApRecoveryAddress.Signature = %lX\n", ApRecoveryAddress.Signature));
        DEBUG ((DEBUG_INFO, "ApRecoveryAddress.Version = %X\n", ApRecoveryAddress.Version));
        DEBUG ((DEBUG_INFO, "ApRecoveryAddress.ReoveryMode = %X\n", ApRecoveryAddress.ReoveryMode));
        DEBUG ((DEBUG_INFO, "ApRecoveryAddress.ReoveryAddress = %X\n", ApRecoveryAddress.ReoveryAddress));
#endif
        if ( (ApRecoveryAddress.ReoveryAddress == 0) || (ApRecoveryAddress.ReoveryAddress == 0xFFFFFFF) ) return EFI_SUCCESS;
        if( ApRecoveryAddress.ReoveryMode == BiosGuardRecoveryMode ) {
            return EFI_SUCCESS;
        } else if( ApRecoveryAddress.ReoveryMode == BiosGuardCapsuleMode ) {
            BgtCapsule = TRUE;
        }
    }

    //
    // Capsule update for BIOS Guard
    //
    HobPointer.Raw = GetHobList ();
    while ( (HobPointer.Raw = GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobPointer.Raw)) != NULL ) {
        BiosGuardCapsuleHeader = (EFI_CAPSULE_HEADER*)((UINTN)HobPointer.Capsule->BaseAddress);
        CapsuleAddress = (EFI_PHYSICAL_ADDRESS)(UINTN)BiosGuardCapsuleHeader;
        RecoveryRomAddress = (UINT8*)(UINTN)(CapsuleAddress + (EFI_PHYSICAL_ADDRESS)BiosGuardCapsuleHeader->HeaderSize);

        //
        // Checking the recovery ROM whether is AMI BIOS GUARD ROM or Not.
        //
        if ( CompareMem ( RecoveryRomAddress + 8, AmiBiosGuardSign, 8 ) ) {
            DEBUG ((DEBUG_INFO, "This is Not BIOS Guard ROM.\n"));
            HobPointer.Raw = GET_NEXT_HOB (HobPointer);
            continue;
        }
        FoundBiosGuardUpdateImage = TRUE;
        CapsuleSize = BiosGuardCapsuleHeader->CapsuleImageSize - BiosGuardCapsuleHeader->HeaderSize;
        DEBUG ((DEBUG_INFO, "BiosGuardCapsuleHeader->HeaderSize = %X\n", BiosGuardCapsuleHeader->HeaderSize));
        DEBUG ((DEBUG_INFO, "CapsuleSize = %X\n", CapsuleSize));            
        if (CapsuleSize > INVALID_IMAGE_SIZE) continue;

#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1
        FwCapsuleHdrSize = FWCAPSULE_MAX_HDR_SIZE;
#else
        FwCapsuleHdrSize = BiosGuardCapsuleHeader->HeaderSize;
#endif //#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1

        // Allocate temp pool for store BIOS+FWCapsuleHdr
        Status = PeiServicesAllocatePages (EfiBootServicesData, EFI_SIZE_TO_PAGES (FLASH_SIZE + FwCapsuleHdrSize), &TempAddress);
        ASSERT_EFI_ERROR(Status);
        if ( EFI_ERROR( Status ) ) {
            ASSERT_EFI_ERROR (Status);
            return Status;
        }
#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 0
        CopyMem ((UINT8*)(UINTN)TempAddress, BiosGuardCapsuleHeader, BiosGuardCapsuleHeader->HeaderSize);
        //
        // Recovery module capsule path UpdateCapsule function only access the FWCapsuleGuid.
        // So Chagne this to FWCapsuleGuid.
        //
        CopyGuid(&((EFI_CAPSULE_HEADER*)(UINTN)TempAddress)->CapsuleGuid, &FWCapsuleGuid);
#endif //#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1
        //
        // Allocate memory for saving BiosGuard image.
        //
		//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function >>++
		#if defined (LnvPdr_SUPPORT) && (LnvPdr_SUPPORT == 1)
	        Status = PeiServicesAllocatePages (EfiRuntimeServicesData, EFI_SIZE_TO_PAGES (CapsuleSize), &SavedBiosGuardImage);
		#else
	        Status = PeiServicesAllocatePages (EfiBootServicesData, EFI_SIZE_TO_PAGES (CapsuleSize), &SavedBiosGuardImage);
		#endif
		//EIP585832 [USI][Lenovo-AIO][M90a-2] Add Top Swap function <<++
        ASSERT_EFI_ERROR(Status);
        if ( EFI_ERROR( Status ) ) {
            ASSERT_EFI_ERROR (Status);
            return Status;
        }

        DEBUG ((DEBUG_INFO, "Saved BiosGuard capsule Image : %lx\n", SavedBiosGuardImage));
        CopyMem((UINT8*)(UINTN)SavedBiosGuardImage, RecoveryRomAddress, CapsuleSize);    
        
        // Move SaveCapsuleImage to CV Hob BaseAddress
        SaveCapsuleImage = HobPointer.Capsule->BaseAddress;
#if BIOS_GUARD_DEBUG_MODE
        DEBUG ((DEBUG_INFO, "SaveCapsuleImage = %x\n\n", SaveCapsuleImage));
#endif            
        RecoveryRomAddress = (UINT8*)(UINTN)SavedBiosGuardImage;
        BiosImageSize = CapsuleSize;
        switch (*(UINT8*)(RecoveryRomAddress + 0x10)) {
            case BiosGuardUpdateImageFull:
                DEBUG ((DEBUG_INFO, "BiosGuardPeiAPRecoveryCapusle.c : Use the Full IFWI recovery image found!.\n"));
                BiosOffset = BiosGuardBiosStartRomAddress;
                break;
            case BiosGuardUpdateImageBios:
                DEBUG ((DEBUG_INFO, "BiosGuardPeiAPRecoveryCapusle.c : Bios only recovery image found!.\n"));
                BiosUpdate = TRUE;
                break;
            case BiosGuardUpdateImageBiosMe:
                DEBUG ((DEBUG_INFO, "BiosGuardPeiAPRecoveryCapusle.c : Bios + ME recovery image found!.\n"));
                MeUpdate = TRUE;
                MePayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE);
                break;
            case BiosGuardUpdateImageBiosMeEc:
                DEBUG ((DEBUG_INFO, "BiosGuardPeiAPRecoveryCapusle.c : Bios + ME + EC recovery image found!.\n"));
                MeUpdate = TRUE;
                EcUpdate = TRUE;
                MePayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE);
                EcPayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE);
                break;
            case BiosGuardUpdateImageBiosEc:
                DEBUG ((DEBUG_INFO, "BiosGuardPeiAPRecoveryCapusle.c : Bios + EC recovery image found!.\n"));
                EcUpdate = TRUE;
                EcPayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE);        
                break;
            default:
                //
                // For backward compatible will remove in future
                //
                DEBUG ((DEBUG_ERROR, "Matched Capsuletype is not found, so check the Capsule size instead.\n"));
                switch (CapsuleSize) {
                    //EIP429536 >>
                    case BIOSGUARD_MEUD_BIOS_SIZE:
                        BiosUpdate = TRUE;
                        break;
                    //EIP429536 <<
                    case BIOSGUARD_RECOVERY_IMAGE_SIZE:
                        BiosOffset = BiosGuardBiosStartRomAddress;
                        break;
                    case (BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE):
                        MeUpdate = TRUE;
                        MePayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE);
                        break;
                    case (BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE + EC_FIRMWARE_BIN_ALIGNMENT_SIZE):
                        MeUpdate = TRUE;
                        EcUpdate = TRUE;
                        MePayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE);
                        EcPayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE);
                        break;
                    case (BIOSGUARD_MEUD_BIOS_SIZE + EC_FIRMWARE_BIN_ALIGNMENT_SIZE):
                        EcUpdate = TRUE;
                        EcPayload = (UINT8 *)(UINTN)((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress + BIOSGUARD_MEUD_BIOS_SIZE);
                        break;          
                    default:    
                        DEBUG ((DEBUG_ERROR, "Capsuletype and CapsuleSize not match, Stop doing BiosGuard Capsule.\n"));
                        return EFI_UNSUPPORTED;
                }
                break;
        }
        
        // Re-build BIOS image 
        AmiBiosGuardReOrgnizeRomImage((EFI_PHYSICAL_ADDRESS)(UINTN)RecoveryRomAddress, SaveCapsuleImage, BiosImageSize, &CurrentBGUPAddress, BiosOffset);
#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1        
        // Get the FWCapsuleHdr
        if (FWCAPSULE_FILE_FORMAT) {
            FWCapsuleHdr = (APTIO_FW_CAPSULE_HEADER*)(RecoveryRomAddress + CapsuleSize - FWCAPSULE_IMAGE_ALLIGN - SIGNATURE_SIZE);            
        } else {                
            if (MeUpdate || EcUpdate || BiosUpdate) {  //EIP429536
                if ( EFI_ERROR(BiosGuardFindCapHdrFFS((VOID*)(UINTN)(SaveCapsuleImage), (UINT8**)&FWCapsuleHdr))) {
                    ASSERT_EFI_ERROR (EFI_SECURITY_VIOLATION);
                    return EFI_SECURITY_VIOLATION;
                }
            } else {
                if ( EFI_ERROR(BiosGuardFindCapHdrFFS((VOID*)(UINTN)(SaveCapsuleImage + BiosGuardBiosStartRomAddress), (UINT8**)&FWCapsuleHdr))) {
                    ASSERT_EFI_ERROR (EFI_SECURITY_VIOLATION);
                    return EFI_SECURITY_VIOLATION;
                }
            }
        }
#endif //#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1        

#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1
        CopyMem ((UINT8*)(UINTN)TempAddress, FWCapsuleHdr, FwCapsuleHdrSize);
#endif //#if defined(SecureMod_SUPPORT) && SecureMod_SUPPORT == 1
        if ((MeUpdate == FALSE) && (EcUpdate == FALSE)) {
            //EIP429536 >>
            if (BiosUpdate){
                CopyMem ((UINT8*)(UINTN)(TempAddress + FwCapsuleHdrSize), (UINT8*)(UINTN)SaveCapsuleImage, FLASH_SIZE );
            }
            else
            //EIP429536 <<
                CopyMem ((UINT8*)(UINTN)(TempAddress + FwCapsuleHdrSize), (UINT8*)((UINT32)SaveCapsuleImage + BiosGuardBiosStartRomAddress), FLASH_SIZE );
        } else {
            CopyMem ((UINT8*)(UINTN)(TempAddress + FwCapsuleHdrSize), (UINT8*)(UINTN)SaveCapsuleImage, FLASH_SIZE );
        }
        CopyMem ((UINT8*)(UINTN)SaveCapsuleImage, (UINT8*)(UINTN)TempAddress, FLASH_SIZE + FwCapsuleHdrSize);
        
        if (MeUpdate) {
            // Copy ME capsule image to the end of SaveCapsuleImage
            CopyMem ((UINT8*)(UINTN)SaveCapsuleImage + FwCapsuleHdrSize + FLASH_SIZE, MePayload, BIOSGUARD_ME_ALIGNMENT_SIZE);
            HobPointer.Capsule->Length = FwCapsuleHdrSize + FLASH_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE;
            if (EcUpdate) {
                // Copy EC Fw capsule image to the end of SaveCapsuleImage
                if (EcPayload != NULL){
                    CopyMem ((UINT8*)(UINTN)SaveCapsuleImage + FwCapsuleHdrSize + FLASH_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE, EcPayload, EC_FIRMWARE_BIN_ALIGNMENT_SIZE);
                    HobPointer.Capsule->Length = FwCapsuleHdrSize + FLASH_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE + EC_FIRMWARE_BIN_ALIGNMENT_SIZE;
                }
            }
        } else {
            // MeUpdate == FALSE
            if (EcUpdate) {
                // Copy EC Fw capsule image to the end of SaveCapsuleImage
                if (EcPayload != NULL){
                    CopyMem ((UINT8*)(UINTN)SaveCapsuleImage + FwCapsuleHdrSize + FLASH_SIZE, EcPayload, EC_FIRMWARE_BIN_ALIGNMENT_SIZE);
                    HobPointer.Capsule->Length = FwCapsuleHdrSize + FLASH_SIZE + EC_FIRMWARE_BIN_ALIGNMENT_SIZE;
                }
            }
        }

#if BIOS_GUARD_DEBUG_MODE
        SaveCapsuleImage = HobPointer.Capsule->BaseAddress;

        DEBUG ((DEBUG_INFO, "APTIO_FW_CAPSULE_HEADER\n\n"));
        for ( i = 0, j = 0; i < FwCapsuleHdrSize;i++, j++ ) {
            if (j == 16) {
                DEBUG ((DEBUG_INFO, "\n"));
                j = 0;
            }
            DEBUG ((DEBUG_INFO, "%02X ", *(UINT8*)SaveCapsuleImage++));
        }

        DEBUG ((DEBUG_INFO, "\nBIOS Data\n"));
        for ( i = 0; i < 16; i++ ) {
            for ( j = 0; j < 16; j++ ) {
                DEBUG ((DEBUG_INFO, "%02X ", *(UINT8*)SaveCapsuleImage++));
            }
            DEBUG ((DEBUG_INFO, "\n"));
        }
#endif
        //
        // Save BiosGuard image to HOB.
        //
        Status = PeiServicesCreateHob (EFI_HOB_TYPE_GUID_EXTENSION, sizeof (RECOVERY_IMAGE_HOB), (VOID **) &BiosGuardRecoveryImageHob);
        if ( EFI_ERROR( Status ) ) {
            ASSERT_EFI_ERROR (Status);
            return Status;
        }

        //
        // Create BiosGuard recovery Image HOB for DXE used.
        //
        BiosGuardRecoveryImageHob->Header.Name = gBiosGuardRecoveryImageHobGuid;
        BiosGuardRecoveryImageHob->Address = SavedBiosGuardImage;
        BiosGuardRecoveryImageHob->ImageSize = CapsuleSize;
        
        if (BgtCapsule) {
            PeiServicesSetBootMode(BOOT_ON_FLASH_UPDATE);
            PeiServicesInstallPpi(&FlashUpdateModePpi);
        }
        
        break;
    }
    
    if ((FoundBiosGuardUpdateImage == FALSE) && (BgtCapsule)) {
        HobPointer.Raw = GetHobList ();
        while ( (HobPointer.Raw = GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobPointer.Raw)) != NULL ) {
            BiosGuardCapsuleHeader = (EFI_CAPSULE_HEADER*)((UINTN)HobPointer.Capsule->BaseAddress);
            CapsuleAddress = (EFI_PHYSICAL_ADDRESS)(UINTN)BiosGuardCapsuleHeader;
            RecoveryRomAddress = (UINT8*)(UINTN)(CapsuleAddress + (EFI_PHYSICAL_ADDRESS)BiosGuardCapsuleHeader->HeaderSize);
            CapsuleSize = BiosGuardCapsuleHeader->CapsuleImageSize - BiosGuardCapsuleHeader->HeaderSize;
            DEBUG ((DEBUG_INFO, "CapsuleSize = %X\n", CapsuleSize));
            
            SaveCapsuleImage = HobPointer.Capsule->BaseAddress;
            
            Status = PeiServicesAllocatePages (EfiBootServicesData, EFI_SIZE_TO_PAGES (CapsuleSize), &TempAddress);
            ASSERT_EFI_ERROR(Status);
            if ( EFI_ERROR( Status ) ) {
                ASSERT_EFI_ERROR (Status);
                return Status;
            }
            
            CopyMem((UINT8*)(UINTN)TempAddress, RecoveryRomAddress, CapsuleSize);
            CopyMem((UINT8*)(UINTN)SaveCapsuleImage, (UINT8*)(UINTN)TempAddress, CapsuleSize);
            HobPointer.Capsule->Length = CapsuleSize;
            break;
        }
        
        PeiServicesSetBootMode(BOOT_ON_FLASH_UPDATE);
        PeiServicesInstallPpi(&FlashUpdateModePpi);
    }

    return EFI_SUCCESS;
}

/** 
    This is BiosGuardMeFwBootOnFlashUpdateNotify Notify event.

    @param *PeiServices
    @param *NotifyDescriptor
    @param *InvokePpi

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
BiosGuardMeFwBootOnFlashUpdateNotify(
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
    IN  VOID                        *NullPpi
)
{
#if defined(BIOS_GUARD_MEUD_SUPPORT) && (BIOS_GUARD_MEUD_SUPPORT == 1)     
    EFI_PEI_HOB_POINTERS        HobPointer;
    EFI_CAPSULE_HEADER          *FwCapHdr = (EFI_CAPSULE_HEADER*)NULL;
    UINT8                       *p;
    UINT32                      i;
    EFI_GUID mMeFwCapsuleFvGuid = {0x9F8B1DEF, 0xB62B, 0x45F3, 0x82, 0x82, 0xBF, 0xD7, 0xEA, 0x19, 0x80, 0x1B};

    HobPointer.Raw = GetHobList ();
    while ( (HobPointer.Raw = GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobPointer.Raw)) != NULL ) {    
        FwCapHdr = (EFI_CAPSULE_HEADER*)((UINTN)HobPointer.Capsule->BaseAddress);
        
        p = (UINT8*)FwCapHdr;
        if ((FwCapHdr->CapsuleImageSize - FwCapHdr->HeaderSize) == FLASH_SIZE) {
            // BIOSGUARD MEUD by AMIBGT
            for (i = FwCapHdr->CapsuleImageSize; i < (FwCapHdr->CapsuleImageSize + BIOSGUARD_ME_ALIGNMENT_SIZE); i+=16) {
                if( ((EFI_FIRMWARE_VOLUME_HEADER*)(p + \
                                i))->Signature != EFI_FVH_SIGNATURE ) continue;
                if( !CompareMem( (UINT8*)p + i + ((EFI_FIRMWARE_VOLUME_HEADER*)(p + i))->ExtHeaderOffset, &mMeFwCapsuleFvGuid, sizeof(EFI_GUID)) ) break;
                i += (UINT32)(((EFI_FIRMWARE_VOLUME_HEADER*)(p + i))->FvLength - 16);
            }
            if( i >= (FwCapHdr->CapsuleImageSize + BIOSGUARD_ME_ALIGNMENT_SIZE) ) {
                HobPointer.Raw = GET_NEXT_HOB (HobPointer);
                continue;
            } 
        } else if ((FwCapHdr->CapsuleImageSize - FwCapHdr->HeaderSize) == BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE) {
            // BIOSGUARD MEUD by Windows Capsule
            for (i = FwCapHdr->CapsuleImageSize - BIOSGUARD_ME_ALIGNMENT_SIZE; i < (FwCapHdr->CapsuleImageSize); i+=16) {
                if( ((EFI_FIRMWARE_VOLUME_HEADER*)(p + \
                                i))->Signature != EFI_FVH_SIGNATURE ) continue;
                if( !CompareMem( (UINT8*)p + i + ((EFI_FIRMWARE_VOLUME_HEADER*)(p + i))->ExtHeaderOffset, &mMeFwCapsuleFvGuid, sizeof(EFI_GUID)) ) break;
                i += (UINT32)(((EFI_FIRMWARE_VOLUME_HEADER*)(p + i))->FvLength - 16);
            }
            if( i >= (FwCapHdr->CapsuleImageSize) ) {
                HobPointer.Raw = GET_NEXT_HOB (HobPointer);
                continue;
            } 
        } 
#if defined (BIOS_GUARD_ECFW_UPDATE_SUPPORT) && (BIOS_GUARD_ECFW_UPDATE_SUPPORT == 1)        
        else if ((FwCapHdr->CapsuleImageSize - FwCapHdr->HeaderSize) == (BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_ME_ALIGNMENT_SIZE + EC_FIRMWARE_BIN_ALIGNMENT_SIZE)) {
            
            for (i = FwCapHdr->CapsuleImageSize - BIOSGUARD_ME_ALIGNMENT_SIZE - EC_FIRMWARE_BIN_ALIGNMENT_SIZE; i < (FwCapHdr->CapsuleImageSize); i+=16) {
                if( ((EFI_FIRMWARE_VOLUME_HEADER*)(p + \
                                i))->Signature != EFI_FVH_SIGNATURE ) continue;
                if( !CompareMem( (UINT8*)p + i + ((EFI_FIRMWARE_VOLUME_HEADER*)(p + i))->ExtHeaderOffset, &mMeFwCapsuleFvGuid, sizeof(EFI_GUID)) ) break;
                i += (UINT32)(((EFI_FIRMWARE_VOLUME_HEADER*)(p + i))->FvLength - 16);
            }
            if( i >= (FwCapHdr->CapsuleImageSize) ) {
                HobPointer.Raw = GET_NEXT_HOB (HobPointer);
                continue;
            } 
        }
#endif        
        else {
            HobPointer.Raw = GET_NEXT_HOB (HobPointer);
            continue;
        }
                                      
        ResetForHECI();
    }
#endif    
    return EFI_SUCCESS;
}

/** 
    This is the entry point of the BiosGuardPeiApRecoveryCapsuleEntry driver.

    @param FileHandle  Handle of this PEIM
    @param PeiServices Pointer to pointer to EFI_PEI_SERVICES structure

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
BiosGuardPeiApRecoveryCapsuleEntry (
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS                       Status = EFI_SUCCESS;
    EFI_BOOT_MODE                    BootMode;

    PlatformInitPcdAmiBiosGuard();

    if ( PcdGet8 (PcdAmiBiosGuard) == Enable ) {
        PeiServicesNotifyPpi(BiosGuardGetCapsuleImageNotifyList);
        PlatformBiosGuardPeiApRecoveryCapsule(PeiServices);
        if (BIOSGUARD_MEUD_WARMRESET) {
            Status = PeiServicesGetBootMode(&BootMode);
            if (!EFI_ERROR(Status) && (BootMode == BOOT_ON_S3_RESUME)) {
                PeiServicesNotifyPpi(BiosGuardMeFwBootOnFlashUpdateNotifyList);
            }
        }
    }

    return Status;
}
