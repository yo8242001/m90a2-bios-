//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file
 * CertficateStorageSmm source file that installs SMI handler for certificate
 * storage operations on CERTIFICATE_STORAGE_FV.
 * 
 * This file contains functions which can handle both WMI and DXE protocol 
 * initiated certificate storage operations.
 */

#include "CertificateStorageSmm.h"

CERTIFICATE_STORAGE_SMM_INTERFACE     *gCsInterface = NULL;

/**
 * @internal
 * 
 * Certificate storage GetVariable helper function.
 * 
 * @endinternal
 */
EFI_STATUS 
CertStorageGetVariable(
    IN CHAR16 *VariableName, 
    IN EFI_GUID *VendorGuid,
    OUT UINT32 *Attributes OPTIONAL,
    IN OUT UINTN *DataSize, 
    OUT VOID *Data
) {
    EFI_STATUS                      Status;
    EFI_SMM_VARIABLE_PROTOCOL       *SmmVariable = NULL;
    // Get the WMI operation region and verify the signature in operation 
    // region.
    Status = gSmst->SmmLocateProtocol(
                &gEfiSmmVariableProtocolGuid,
                NULL,
                (VOID**)&SmmVariable
            );
    if(EFI_ERROR(Status)) {
       return Status;
    }
    Status = SmmVariable->SmmGetVariable(VariableName,
                        VendorGuid,
                        Attributes,
                        DataSize,
                        Data);
    return Status;
}

/**
 * @internal
 * 
 * Certificate storage SetVariable helper function.
 * 
 * @endinternal
 */

EFI_STATUS 
CertStorageSetVariable(
    IN CHAR16 *VariableName, 
    IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, 
    IN UINTN DataSize, 
    IN VOID *Data
) {
    EFI_STATUS                      Status;
    EFI_SMM_VARIABLE_PROTOCOL       *SmmVariable = NULL;
    // Get the WMI operation region and verify the signature in operation 
    // region.
    Status = gSmst->SmmLocateProtocol(
                &gEfiSmmVariableProtocolGuid,
                NULL,
                (VOID**)&SmmVariable
            );
    if(EFI_ERROR(Status)) {
       return Status;
    }
    Status = SmmVariable->SmmSetVariable(VariableName,
                        VendorGuid,
                        Attributes,
                        DataSize,
                        Data);
    return Status;
}

/** @internal
    This function checks if defined memory chunk is clean.

    @param Address pointer to memory to check
    @param Size size of the chunk

    @retval BOOLEAN TRUE if Address is clean, otherwise FALSE

    @endinternal
**/
static 
BOOLEAN 
IsClean(
    IN  UINT8           *FlashAddress,
    IN  UINTN           Size
)
{
    UINTN       FlashEmpty = (UINTN)(-FLASH_ERASE_POLARITY);
    UINTN       Data = 0;
    // Loops through the destination looking to see if the buffer is empty
    if (!( (UINTN)FlashAddress & (INT_SIZE-1) ))
    {
        for ( ; Size >= INT_SIZE; Size -= INT_SIZE, FlashAddress += INT_SIZE)
        {
            if (gCsInterface->FlashDeviceNonMemoryMappedonWriteEn) {
                AmiFlashRead (FlashAddress, (UINT8*)&Data, INT_SIZE );
                if (Data != FlashEmpty) return FALSE;
            } else {
                if (*(UINTN*)FlashAddress != FlashEmpty) {
                    return FALSE;
                }
            }
        }
    }

    // since the address may not be INT_SIZE aligned, this checks
    //  the rest of the data
    for ( ; Size > 0; Size--, FlashAddress++)
    {
        if (gCsInterface->FlashDeviceNonMemoryMappedonWriteEn) {
            AmiFlashRead (FlashAddress, (UINT8*)&Data , 1);
            if ((UINT8)Data != (UINT8)FlashEmpty) {
                return FALSE;
            }
        } else {
            if (*FlashAddress != (UINT8)FlashEmpty) {
                return FALSE;
            }
        }
    }

    return TRUE;
}
/** @internal 
 * Performs Flash erase operation.
 * 
 * @param Slot
 * @param Offset
 * @param Size
 * @param DataBuffer
 * @return Status
 * 
 * @endinternal
 */
EFI_STATUS
CsFlashErase(
    IN UINT8           Slot
) {
    BOOLEAN         Status = TRUE;
    UINT8           *FlashAddress;
    UINT32          FlashBlockSize = FLASH_BLOCK_SIZE;//AmiGetFlashBlockSize();
    UINT32          Size;
    
    if( Slot > (gCsInterface->CertSlotCount - 1)) {
        return EFI_INVALID_PARAMETER;
    }
    
    // Erase the flash block corresponding to this input Slot number.
    FlashAddress = (UINT8*)(gCsInterface->CertStorageFlashAddress +
                    gCsInterface->ReservedFvHeaderSize + 
                    (Slot * CERT_SLOT_SIZE));
    
    Size = CERT_SLOT_SIZE;
    
    if(((UINT8*)AmiFlashBlockStartAddress(FlashAddress)!=FlashAddress) || (Size % FlashBlockSize) ) {
        return EFI_UNSUPPORTED;
    }
    // Enable write
    AmiFlashDeviceWriteEnable();
    for (; Status && Size>0; FlashAddress+=FlashBlockSize, Size-=FlashBlockSize) {
            // If block is already clean, skip block erase and continue to the next block
        if (IsClean(FlashAddress, FlashBlockSize)) {
            continue;
        }
        AmiFlashBlockWriteEnable(FlashAddress);
        Status = AmiFlashEraseBlock(FlashAddress);
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] AmiFlashEraseBlock Status:%d, FlashAddress:%x", Status,FlashAddress));
        AmiFlashBlockWriteDisable(FlashAddress);
        // Disable Write
        
    }
    // Disable Write
    AmiFlashDeviceWriteDisable();
    return (Status) ? EFI_SUCCESS : EFI_DEVICE_ERROR;
}
/** @internal
 * Performs flash write operation.
 * 
 * @param Slot
 * @param SlotOffset
 * @param Size
 * @param DataBuffer
 * @return Status
 * 
 * @endinternal
 */
EFI_STATUS
CsFlashWrite(
    UINT8           Slot,
    UINT32          Offset,
    UINT32          Size,
    VOID            *DataBuffer
) {
    BOOLEAN         Status = TRUE;
    UINT8            *FlashAddress;
    UINT8           *BlockAddress; //Align to the block size
    UINT32          FlashBlockSize = FLASH_BLOCK_SIZE;//AmiGetFlashBlockSize();
    UINT32          PartialBlockSize;
    UINT8           *Data = (UINT8*)DataBuffer;
    
    if( Slot > (gCsInterface->CertSlotCount - 1)) {
        return EFI_INVALID_PARAMETER;
    }
    
    // Verify whether SlotOffset is in valid range or not.
    if( (Offset+Size) > sizeof(CERTIFICATE_STORAGE_SLOT)) {
        return EFI_INVALID_PARAMETER;
    }
    // Calculate the destination flash address to read.
    FlashAddress = (UINT8*) (gCsInterface->CertStorageFlashAddress +
                   gCsInterface->ReservedFvHeaderSize + 
                   (Slot * CERT_SLOT_SIZE) + Offset);

    BlockAddress = AmiFlashBlockStartAddress(FlashAddress); //Align to the block size
    
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] CsFlashWrite:FlashAddress:%x,BlockAddress :%x",
            FlashAddress,BlockAddress));

    AmiFlashDeviceWriteEnable();
    // If FlashAddress is not aligned on the flash block boundary
    // perform partial programming of the first block
    if (BlockAddress != FlashAddress) {

        PartialBlockSize = (UINT32) (FlashBlockSize - (FlashAddress - BlockAddress));
        
        if (PartialBlockSize > Size) {
            PartialBlockSize = Size;
        }
        // Write the data
        AmiFlashBlockWriteEnable(BlockAddress);
        Status=AmiFlashProgram(FlashAddress, Data, (UINT32)PartialBlockSize);
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] CsFlashWrite: First partial block programming, Status:%d, FlashAddress:%x", 
                Status, FlashAddress));
        AmiFlashBlockWriteDisable(BlockAddress);
        FlashAddress = BlockAddress + FlashBlockSize;
        Size -= PartialBlockSize;
        Data += PartialBlockSize; 
    }
    // Full blocks programming.
    // This code may not be required now. But in future if certificate size increased
    // above FlashBlockSize.
    for ( ; Status && Size>=FlashBlockSize
            ; FlashAddress+=FlashBlockSize, Size-=FlashBlockSize, Data+=FlashBlockSize) {
        AmiFlashBlockWriteEnable(FlashAddress);
        Status=AmiFlashProgram(FlashAddress, Data, FlashBlockSize);
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] CsFlashWrite: Full block programming, Status:%d, FlashAddress:%x", 
                            Status, FlashAddress));
        AmiFlashBlockWriteDisable(FlashAddress);
    }
    // Partial programming of the last block
    if (Size!=0 && Status) {
        AmiFlashBlockWriteEnable(FlashAddress);
        Status = AmiFlashProgram(FlashAddress, Data, Size);
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] CsFlashWrite: partial last block programming, Status:%d, FlashAddress:%x", 
                    Status, FlashAddress));
        AmiFlashBlockWriteDisable(FlashAddress);
    }
    AmiFlashDeviceWriteDisable();
    return (Status) ? EFI_SUCCESS : EFI_DEVICE_ERROR;
}
/** @internal
 * Performs flash read operation.
 * 
 * @param Slot
 * @param Offset
 * @param Size
 * @param Buffer
 * @return
 * 
 * @endinternal
 */
EFI_STATUS
CsFlashRead(
    UINT8           Slot,
    UINT32          Offset,
    UINT32          Size,
    VOID            *DataBuffer
) {
    VOID            *FlashAddress;
    BOOLEAN         Status = TRUE;
    UINT8           *Data = (UINT8*)DataBuffer;
    
    if( Slot > (gCsInterface->CertSlotCount - 1)) {
        return EFI_INVALID_PARAMETER;
    }
    // Verify whether SlotOffset is in valid range or not.
    if( (Offset+Size) > sizeof(CERTIFICATE_STORAGE_SLOT)) {
        return EFI_INVALID_PARAMETER;
    }
    // Calculate the destination flash address to read.
    FlashAddress = (UINT8*)(gCsInterface->CertStorageFlashAddress + 
                   gCsInterface->ReservedFvHeaderSize + 
                   (Slot * CERT_SLOT_SIZE) + Offset);
    
    // If flash device is not memory map under any circumstances both BIT0 and BIT1 will be set
    if (gCsInterface->FlashDeviceNonMemoryMappedonWriteDis) {
        Status = AmiFlashRead(FlashAddress, Data, Size);
    } else {
        CopyMem(Data,FlashAddress,Size);
    }
    return (Status) ? EFI_SUCCESS : EFI_DEVICE_ERROR;
}
/**
 * Performs AES decryption of Certificate data.
 * @param CertStorageSlot
 * @return
 */
EFI_STATUS
DecryptCertData(
    CERTIFICATE_STORAGE_SLOT       *CertStorageSlot) 
{
    EVP_CIPHER_CTX         *AesCipherCtxt = NULL;
    int                    Result;
    UINT8                  *CipherText;
    UINT8                  *PlainText;
    UINT32                  PlainTextLen = 0;
    UINT32                  CipherTextLen = 0;
    UINT32                  RemainingLen = 0;
    
    AesCipherCtxt = EVP_CIPHER_CTX_new();
    if(AesCipherCtxt == NULL) {
        return EFI_NOT_READY;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] DecryptCertData :IV data"));
    // Initialize the context with Encryption key and IV.
    Result = EVP_DecryptInit_ex(AesCipherCtxt, 
                            EVP_aes_128_cbc(),
                            NULL,
                            gCsInterface->AesCbcEncKey,
                            CertStorageSlot->Iv);
    if(!Result) {
        goto Error;
    }
    
    // EVP_CIPHER_CTX_set_padding
    Result = EVP_CIPHER_CTX_set_padding(AesCipherCtxt, 0);
    if(!Result) {
        goto Error;
    }
    CipherText = CertStorageSlot->HeaderClone;
    PlainText = CipherText;
    CipherTextLen = sizeof(CertStorageSlot->HeaderClone) + 
                    sizeof(CertStorageSlot->CertificationData)+
                    sizeof(CertStorageSlot->Hash);

    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] DecryptCertData: CipherTextLen:%d", CipherTextLen));
    // Encrypt the data
    Result = EVP_DecryptUpdate(AesCipherCtxt,
                               PlainText, &PlainTextLen,
                               CipherText, CipherTextLen);
    if(!Result) {
        goto Error;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] DecryptCertData:EVP_DecryptUpdate CipherText Length :%d,PlainTextLen:%d", 
                CipherTextLen,PlainTextLen));
    // Finalize the encryption session.
    Result = EVP_DecryptFinal_ex(AesCipherCtxt, 
                             (PlainText + PlainTextLen),
                             &RemainingLen);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] DecryptCertData: EVP_DecryptFinal_ex result :%d, RemainingLen:%d", 
                Result,RemainingLen));
    if(!Result) {
        goto Error;
    }
    // Final CipherTextLen
    PlainTextLen = PlainTextLen + RemainingLen;
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] DecryptCertData: After decryption, final PlainTextLen :%d,Length:%d", 
                PlainTextLen,RemainingLen));
    
Error:
    if(AesCipherCtxt != NULL) {
        EVP_CIPHER_CTX_free(AesCipherCtxt);
    }
    return Result ? EFI_SUCCESS : EFI_DEVICE_ERROR;
}

/**
 * Performs AES encryption of Certificate data.
 * @param CertStorageSlot
 * @return EFI_SUCCESS - On successful encryption.
 *         Others - On failure during encryption process.
 */
EFI_STATUS
EcryptCertData(
    CERTIFICATE_STORAGE_SLOT       *CertStorageSlot) {
    
    EVP_CIPHER_CTX         *AesCipherCtxt = NULL;
    int                    Result;
    UINT8                  *CipherText;
    UINT8                  *PlainText;
    UINT32                  PlainTextLen = 0;
    UINT32                  CipherTextLen = 0;
    UINT32                  RemainingLen = 0;
    UINT32                  Index = 0;
    
    Result = GetRandomNumber128((UINT64*)CertStorageSlot->Iv);
    
    if(!Result) {
        return EFI_DEVICE_ERROR;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] EncryptCertData: Newly generated IV data\n"));
    for(Index = 0; Index < 16; Index++) {
        DEBUG((DEBUG_INFO," %02X", CertStorageSlot->Iv[Index]));
    }
    // Update the header clone
    CopyMem(CertStorageSlot->HeaderClone, 
            &CertStorageSlot->CertificateGuid,
            sizeof(CertStorageSlot->HeaderClone));
    // Generate SHA256 hash.
    SHA256(CertStorageSlot->HeaderClone,
            OFFSET_OF(CERTIFICATE_STORAGE_SLOT,Hash) - OFFSET_OF(CERTIFICATE_STORAGE_SLOT, HeaderClone),
            CertStorageSlot->Hash);
    PlainText = CertStorageSlot->HeaderClone;
    PlainTextLen = sizeof(CertStorageSlot->HeaderClone) + 
                    sizeof(CertStorageSlot->CertificationData)+
                    sizeof(CertStorageSlot->Hash);
    
    CipherText = PlainText;
    
    AesCipherCtxt = EVP_CIPHER_CTX_new();
    if(AesCipherCtxt == NULL) {
        return EFI_NOT_READY;
    }
    // Initialize the context with Encryption key and IV.
    Result = EVP_EncryptInit_ex(AesCipherCtxt, 
                                EVP_aes_128_cbc(), 
                                NULL,
                                gCsInterface->AesCbcEncKey,
                                CertStorageSlot->Iv);
    if(!Result) {
        goto Error;
    }
    // EVP_CIPHER_CTX_set_padding
    Result = EVP_CIPHER_CTX_set_padding(AesCipherCtxt, 0);
    if(!Result) {
        goto Error;
    }
    // Encrypt the data
    Result = EVP_EncryptUpdate(AesCipherCtxt, 
                               CipherText, &CipherTextLen, 
                               PlainText, PlainTextLen);
    if(!Result) {
        goto Error;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] EncryptCertData: EVP_EncryptUpdate() result:%d "
            "CipherText Length :%d,PlainTextLen:%d", Result, CipherTextLen,PlainTextLen));
    // Finalize the encryption session.
    Result = EVP_EncryptFinal_ex(AesCipherCtxt, 
                             (CipherText + CipherTextLen),
                             &RemainingLen);
    if(!Result) {
        goto Error;
    }
    // Final CipherTextLen
    CipherTextLen = CipherTextLen + RemainingLen;
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] EncryptCertData:EVP_EncryptFinal_ex()"
            "Final CipherTextLen :%d,Length:%d", CipherTextLen,RemainingLen));
    
Error:
    if(AesCipherCtxt != NULL) {
        EVP_CIPHER_CTX_free(AesCipherCtxt);
    }
    return Result ? EFI_SUCCESS : EFI_DEVICE_ERROR;
}
/** @internal
 * 
 * Verifies the Hash value.
 * 
 * @param SlotIndex
 * @param CertStorageSlot
 * @return TRUE - Slot data is valid.
 *         FALSE - Slot data is broken.
 * 
 * @endinternal
 */
BOOLEAN
IsCertDataProper(
    UINT8                       SlotIndex,
    CERTIFICATE_STORAGE_SLOT    *CertStorageSlot) 
{
    EFI_STATUS                     Status;
    BOOLEAN                        ValidSlotData = FALSE;
    UINT8                          Hash[SHA256_DIGEST_SIZE];
    
    // First Decrypt the Certificate data.
    Status = DecryptCertData(CertStorageSlot);
    if(EFI_ERROR(Status)) {
        return FALSE;
    }
    ZeroMem(Hash,SHA256_DIGEST_SIZE);
    SHA256(CertStorageSlot->HeaderClone,
            OFFSET_OF(CERTIFICATE_STORAGE_SLOT,Hash) - OFFSET_OF(CERTIFICATE_STORAGE_SLOT, HeaderClone),
            Hash);
    // Compare the calculated hash with the hash stored while 
    // saving certificate.
    if(!CompareMem(Hash,CertStorageSlot->Hash,SHA256_DIGEST_SIZE)) {
       if(!CompareMem(CertStorageSlot->HeaderClone, 
              &CertStorageSlot->CertificateGuid, 
              sizeof(CertStorageSlot->HeaderClone)) ) {
            ValidSlotData = TRUE;
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] IsCertDataProper(): Certificate Data is valid"));
       } else {
           DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] IsCertDataProper(): Header clone verification failed"));
       }
    } else {
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] IsCertDataProper(): Certificate HASH verification failed"));
    }
    return ValidSlotData;
}
/** @internal
 * Erases the Slot with Invalid flag. (CERT_SLOT_INVALID.)
 * @return
 * 
 * @endinternal
 */

EFI_STATUS
EraseInvalidSlots (
    VOID) 
{
    EFI_STATUS    Status;
    UINT8         SlotIndex = 0;
    UINT32        SlotState;
    
    for(SlotIndex = 0; SlotIndex < gCsInterface->CertSlotCount; SlotIndex++) {
        // Read each certificate slot and check if a certificate
        // is present with CERT_INVALID_SLOT state.
        Status = CsFlashRead(SlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        if(SlotState == CERT_SLOT_INVALID ) {
            Status = CsFlashErase(SlotIndex);
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] EraseInvalidSlots: CsFlashErase() Status:%d,@SlotIndex:%x",
                    Status,SlotIndex));
            if(EFI_ERROR(Status)) {
                return Status;
            }
        }
    }
    return EFI_SUCCESS;
}

/** @internal
 * Gives slot count available for normal operation, overwrite operation 
 * and valid slot count.
 * 
 * @param AvailableNormalOperationSlots
 * @param AvailableOverwriteOperationSlots
 * @param AvailableValidSlots
 * @return Status
 * 
 * @endinternal
 */
EFI_STATUS
GetAvailableSlotCount( 
    UINT8       *AvailableNormalOperationSlots,
    UINT8       *AvailableOverwriteOperationSlots,
    UINT8       *AvailableValidSlots) 
{
    EFI_STATUS      Status;
    UINT8           SlotIndex ;
    UINT32          SlotState;
    UINT8           ValidSlotCount = 0;
    UINT8           EmptySlotCount = 0;
    UINT8           NormalOperationSlotCount = 0;
    UINT8           OverwriteOperationSlotCount = 0;
    
    for(SlotIndex = 0; SlotIndex < gCsInterface->CertSlotCount; SlotIndex++) {
        // Read each certificate slot and check if a certificate
        // is present with this GUID.
        Status = CsFlashRead(SlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetAvailableSlotCount: CsFlashRead(), Status:%d"
                "SlotState:%x,@SlotIndex:%d", Status, SlotState, SlotIndex));
        if(EFI_ERROR(Status)) {
            return Status;
        }
        if(SlotState == CERT_SLOT_EMPTY) {
            EmptySlotCount++;
        }
        if(SlotState == CERT_SLOT_VALID) {
            ValidSlotCount++;
        }
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetAvailableSlotCount: EmptySlotCount:%x",EmptySlotCount));
    if(gCsInterface->SlotsUsedForOverwriteCount > PcdGet8(PcdMaxCertSlotForOverwriteOperation)) {
        // Should never happen.
        return EFI_UNSUPPORTED;
    }
    OverwriteOperationSlotCount = PcdGet8(PcdMaxCertSlotForOverwriteOperation) - 
                                        gCsInterface->SlotsUsedForOverwriteCount;
    if(EmptySlotCount > OverwriteOperationSlotCount) {
        NormalOperationSlotCount = EmptySlotCount - OverwriteOperationSlotCount;
    } else {
        NormalOperationSlotCount = 0;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetAvailableSlotCount: NormalOperationCount :%x,"
            "OverwriteOperationCount:%x,ValidSlotCount:%x", NormalOperationSlotCount, 
            OverwriteOperationSlotCount ,ValidSlotCount));
    if(AvailableNormalOperationSlots != NULL) {
        *AvailableNormalOperationSlots = NormalOperationSlotCount;
    }
    if(AvailableOverwriteOperationSlots != NULL) {
        *AvailableOverwriteOperationSlots = OverwriteOperationSlotCount;
    }
    
    if(AvailableValidSlots != NULL) {
        *AvailableValidSlots = ValidSlotCount;
    }
    return Status;
}

/** @internal
 * 
 * Returns the Slot Index with the input specified guid.
 * @param Guid
 * @param Slot
 * @return EFI_SUCCESS - If matching slot found.
 *         EFI_NOT_FOUND - If slot with input GUID not found.
 * 
 * @endinternal
 */
EFI_STATUS
GetCertSlotIndex(
    EFI_GUID        *Guid,
    UINT8           *Slot) 
{
    EFI_STATUS       Status;
    EFI_GUID         SlotGuid;
    UINT32           SlotState;
    UINT8            SlotIndex = 0;
   
    // Check if the GUID is already present in the FV.
    // If not present create the entry in an empty slot.
    for(SlotIndex = 0; SlotIndex < gCsInterface->CertSlotCount; SlotIndex++) {
        // Read each certificate slot and check if a certificate
        // is present with this GUID.
        Status = CsFlashRead(SlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        if(SlotState == CERT_SLOT_VALID ) {
            // Read each certificate slot and check if a certificate
            // is present with this GUID.
            Status = CsFlashRead(SlotIndex,
                               OFFSET_OF (CERTIFICATE_STORAGE_SLOT, CertificateGuid),
                               sizeof(EFI_GUID),
                               &SlotGuid);
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetCertSlotIndex: CsFlashRead:%r, SlotGuid:%g, @SlotIndex:%d", Status, &SlotGuid, SlotIndex));
            if(EFI_ERROR(Status)) {
                return Status;
            }
            if(CompareGuid(&SlotGuid, Guid)) {
                *Slot = SlotIndex;
                DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetCertSlotIndex: MatchingSlot found at SlotIndex:%x",SlotIndex));
                return EFI_SUCCESS;
            }
        }
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetCertSlotIndex: Certificate slot with input guid was not found."));
    return EFI_NOT_FOUND;
}

/**
 * Performs password authentication.
 * 
 * @param Auth
 * @param AuthSize
 * @return
 */
EFI_STATUS
AuthenticatePassword (
  UINT8         *Auth,
  UINT32        AuthSize) 
{
    EFI_SMM_VARIABLE_PROTOCOL            *SmmVariable = NULL;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *LenovoPasswordEncodeSmmProtocol = NULL;
    LEM_PASSWORD_SMM_READ_PROTOCOL       *LemPwdSmmRead = NULL;
    UINT16                               AuthPwd[SETUP_PASSWORD_LENGTH] = {0};
    UINT8                                HashResult[LEM_PASSWORD_LENGTH] = {0};
    EFI_STATUS                           Status = EFI_DEVICE_ERROR;
    EFI_GUID                             AmiTseSetupGuid = AMITSESETUP_GUID;
    AMITSESETUP                          AmiTseSetupVar;
    UINTN                                VariableSize = sizeof(AMITSESETUP);
    BOOLEAN                              SupervisorPwdInstalled = FALSE;
    BOOLEAN                              SmpInstalled = FALSE;
    CHAR16                               TestPassword[SETUP_PASSWORD_LENGTH + 1];
    
    Status = CertStorageGetVariable(L"AMITSESetup",
                            &AmiTseSetupGuid,
                            NULL,
                            &VariableSize,
                            &AmiTseSetupVar
                        );
    if(EFI_ERROR(Status)) {
        return EFI_DEVICE_ERROR;
    }
    ZeroMem(TestPassword, sizeof(TestPassword));
    if (CompareMem(TestPassword, &AmiTseSetupVar.AdminPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ){
        SupervisorPwdInstalled = TRUE;       // system has Supervisor password
    }
#if LEM_SMP_SUPPORT
    //if (CompareMem( TestPassword, &AmiTseSetupVar.Smp[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ){
    if (CompareMem( TestPassword, &AmiTseSetupVar.SystemPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16) ) ){
        SmpInstalled = TRUE;       // system has setted pop
    }
#endif
    
    if(!SupervisorPwdInstalled && !SmpInstalled) {
        return EFI_INVALID_PARAMETER;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] AP: Locate LenovoPasswordEncodeSmmProtocol %r",Status));
    Status = gSmst->SmmLocateProtocol(&gEfiLenovoPasswordEncodeSmmProtocolGuid, 
                            NULL,
                            &LenovoPasswordEncodeSmmProtocol);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    
    //In some platform the protocol locate error, we hope OEM/ODM help to debug it first.   
    Status = gSmst->SmmLocateProtocol(&gLemPasswordSmmStoreProtocolGuid, 
                        NULL, 
                        &LemPwdSmmRead);
    DEBUG((DEBUG_INFO, "\n[LVIF-CertificateStorage] AP: Locate LemPasswordSmmStoreProtocol %r",Status));
    if(EFI_ERROR(Status)) {
        return Status;
    }
    // First check password against Supervisor Password
    if((LemPwdSmmRead->PAPRetryCount >= LemPwdSmmRead->PAPMaximumRetryCount) &&
        (LemPwdSmmRead->SysMgmtPswRetryCount >= LemPwdSmmRead->SysMgmtPswMaximumRetryCount)) {
        DEBUG((DEBUG_INFO, "\n[LVIF-CertificateStorage] AP: Both SVP & SMP password retry count exceeded."));
        return EFI_ACCESS_DENIED;
    }
    ZeroMem(AuthPwd, sizeof(AuthPwd));
    AsciiStrToUnicodeStrS(Auth, AuthPwd, SETUP_PASSWORD_LENGTH * sizeof(CHAR16));
    // Get the password encoding of the input password
    Status = LenovoPasswordEncodeSmmProtocol->EfiLenovoPapPopEncode (
                        AuthPwd,
                        AuthSize,
                        HashResult,
                        LEM_PASSWORD_LENGTH);
    DEBUG((DEBUG_INFO, "\n[LVIF-CertificateStorage] AP: Locate EfiLenovoPapPopEncode Status %r",Status));
    if(EFI_ERROR(Status)) {
        return EFI_DEVICE_ERROR;
    }
    // Convert to UINT16 hash value.
    // First compare the hash value against the Supervisor password
    if(SupervisorPwdInstalled && (LemPwdSmmRead->PAPRetryCount <= LemPwdSmmRead->PAPMaximumRetryCount) ) {
        if(!CompareMem(HashResult, AmiTseSetupVar.AdminPassword, LEM_PASSWORD_LENGTH)) {
            // Password matched with Supervisor password.
            LemPwdSmmRead->PAPRetryCount = 0;
            return EFI_SUCCESS;
        } else {
            DEBUG((DEBUG_INFO,"[LVIF-CertificateStorage] Input authentication password doesn't match with SVP."));
            LemPwdSmmRead->PAPRetryCount++;
        }
    }
#if LEM_SMP_SUPPORT
    if(SmpInstalled && (LemPwdSmmRead->SysMgmtPswRetryCount < LemPwdSmmRead->SysMgmtPswMaximumRetryCount)) {
        //if(!CompareMem(HashResultUnicode, AmiTseSetupVar.Smp, LEM_PASSWORD_LENGTH)) {
        if(!CompareMem(HashResult, AmiTseSetupVar.SystemPassword, LEM_PASSWORD_LENGTH)) {
            if(SupervisorPwdInstalled && LemPwdSmmRead->PAPRetryCount) {
                // Decrement the retry count as the password matched with SMP.
                LemPwdSmmRead->PAPRetryCount--;
            }
            LemPwdSmmRead->SysMgmtPswRetryCount = 0;
            return EFI_SUCCESS;
        } else {
            DEBUG((DEBUG_INFO,"[LVIF-CertificateStorage] Input authentication password doesn't match with SMP."));
            LemPwdSmmRead->SysMgmtPswRetryCount++;
        }
    }
#endif
    DEBUG((DEBUG_INFO,"[LVIF-CertificateStorage] Input authentication password doesn't match with SVP/SMP."));
    return EFI_SECURITY_VIOLATION;
}


/**
 *
 *  Check if SVP or SMP installed.
 *  @return TRUE - Supervisor or system management password installed.
 *          FALSE - No SVP or SMP installed.
 */

BOOLEAN 
CheckPwdInstalled()
{
    EFI_STATUS                           Status;
    AMITSESETUP                          AmiTseSetupVar;
    UINTN                                VariableSize = sizeof(AMITSESETUP);
    EFI_GUID                             AmiTseSetupGuid = AMITSESETUP_GUID;
    CHAR16                               TestPassword[SETUP_PASSWORD_LENGTH + 1];

    Status = CertStorageGetVariable(L"AMITSESetup",&AmiTseSetupGuid,NULL,&VariableSize,&AmiTseSetupVar);
    if(!EFI_ERROR(Status)){ 
    	  ZeroMem(TestPassword, sizeof(TestPassword));
        if(CompareMem(TestPassword,&AmiTseSetupVar.AdminPassword[0], SETUP_PASSWORD_LENGTH * sizeof(CHAR16))
#if LEM_SMP_SUPPORT
        || CompareMem(TestPassword,&AmiTseSetupVar.SystemPassword[0],SETUP_PASSWORD_LENGTH * sizeof(CHAR16))
#endif
        )
            return TRUE;
    }
    return FALSE;
}

/** @internal
 *  
 *  Enumerates the whole FV and returns the Valid slot's certificate information.
 *  in the input buffer.
 *  
 *  @param[in, out] CertificateDataSets      The buffer to return an array of CERTIFICATE_DATA_SETS of 
                                           each certificate slot.
 *  @param[in, out] CertificateDataSetSize   Buffer size to hold an array of CERTIFICATE_DATA_SETS of
                                           all slots that have been set.
 *  @param[in, out] NumberOfAvailableSlots   The buffer to return number of available slots.
 *  @retval EFI_SUCCESS          - If Operation is successful.
 *          EFI_BUFFER_TOO_SMALL - Specified buffer size not enough to fill the data sets.
 */
EFI_STATUS
EnumerateCertificateData(
    IN OUT  CERTIFICATE_DATA_SET  *CertificateDataSets,
    IN OUT  UINT32                *CertificateDataSetSize,
    IN OUT  UINT32                *NumberOfAvailableSlots)
{
    EFI_STATUS                          Status;
    UINT8                               SlotIndex;
    UINT32                              SlotState;
    UINT8                               AvailableSlotCount = 0;
    UINT8                               ValidSlotCount = 0;
    
    // Verify input parameters.
    if( (CertificateDataSetSize == NULL) || (NumberOfAvailableSlots == NULL)) {
        return EFI_INVALID_PARAMETER;
    }

    Status = GetAvailableSlotCount(&AvailableSlotCount, NULL, &ValidSlotCount);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    if(ValidSlotCount == 0 ) {
        *NumberOfAvailableSlots = AvailableSlotCount;
        *CertificateDataSetSize = 0;
        return EFI_SUCCESS;
    }
    if(*CertificateDataSetSize < 
            ValidSlotCount * sizeof(CERTIFICATE_DATA_SET)) {
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] EnumerateCertificateData: Size is not sufficient to "
                "store the enumerated certificate data"));
        *CertificateDataSetSize = ValidSlotCount * sizeof(CERTIFICATE_DATA_SET);
        return EFI_BUFFER_TOO_SMALL;
    }
    
    // Now start enumerating and filling the certificate data set.
    for(SlotIndex = 0; SlotIndex < gCsInterface->CertSlotCount; SlotIndex++) {
        // Read each certificate slot and check if a certificate
        // is present with this GUID.
        Status = CsFlashRead(SlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        if(SlotState == CERT_SLOT_VALID) {
            // Read the Certificate Data info to the destination buffer.
            Status = CsFlashRead(SlotIndex,
                               OFFSET_OF (CERTIFICATE_STORAGE_SLOT, CertificateGuid),
                               sizeof(CERTIFICATE_DATA_SET),
                               CertificateDataSets);
            
            if(EFI_ERROR(Status)) {
                return Status;
            }
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] EnumerateCertificateData:CertificateDataSet @SlotIndex:%x, Guid:%g", 
                    Status, SlotIndex, CertificateDataSets->Guid));
            CertificateDataSets++;
        }
    }
    *NumberOfAvailableSlots = AvailableSlotCount;
    *CertificateDataSetSize = ValidSlotCount * sizeof(CERTIFICATE_DATA_SET);
    return EFI_SUCCESS;
}
/** @internal
 * Get's the certificate with the specified guid and returns the 
 * certificate data in the input buffer.
 * 
 * @param[in]      Guid         A unique GUID of the certificate to get. Only one certificate will 
                                be present in the system with one GUID.
 * @param[in]      Type         A bit mapped attribute that represent configuration of access control type. 
                                Will be  following combinations. 
                                - Bit0: Set if certificate slot is write protected. 
                                - Bit1: Set if certificate slot is read protected.  
 * @param[in, out] DataSize     Pointer to store the size in bytes of the Data buffer.
 * @param[in, out] Data         The buffer to return the contents of the certificate.May be NULL
                                when DataSize is zero.
 * @param[in]      AuthSize     The size in bytes of the BIOS supervisor password (Svp) or 
                                system management password(Smp).Required to get a read protected
                                certificate.
 * @param[in]      Auth         A pointer to the buffer that contains a BIOS Svp or Smp. May be NULL 
                                with a zero AuthSize. 
 * @return EFI_SUCCESS  - If certificate data is retrieved successfully.
 *         EFI_ABORTED  - If certificate data was broken.
 *         EFI_BUFFER_TOO_SMALL - Buffer size is smaller than actual certificate size.
 *                                On return specifies the actual certificate size.
 *         EFI_NOT_FOUND  - The target certificate is not found.
 * 
 * @endinternal
 */
EFI_STATUS
GetCertificateData (
    IN       EFI_GUID        *Guid,
    IN OUT   UINT32          *Type,
    IN OUT   UINT32          *DataSize,
    IN OUT   UINT8           *Data,
    IN       UINT32          AuthSize,
    IN       UINT8           *Auth
) {
    EFI_STATUS                     Status;
    CERTIFICATE_STORAGE_SLOT       *CertStorageSlot = NULL;
    UINT8                          CertSlotIndex  = 0;
    
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetCertificateData: Guid:%g, AuthSize:%d", Guid, AuthSize));
    if( (DataSize == NULL) || (Guid == NULL) || IsZeroGuid(Guid)) {
        return EFI_INVALID_PARAMETER;
    }
 
    // Check if Auth parameters are proper & Input Auth is not too long.
    if(AuthSize > SETUP_PASSWORD_LENGTH) {
        return EFI_INVALID_PARAMETER;
    }
    
    // Check if matching slot is present.
    Status = GetCertSlotIndex(Guid, &CertSlotIndex);
    // If slot not found return here.
    if(EFI_ERROR(Status)) {
        return EFI_NOT_FOUND;
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GetCertificateData, Found slot with Guid:%g,"
            "@SlotIndex:%x", Guid, CertSlotIndex));
    // Read the certificate data and return.
    CertStorageSlot = AllocateZeroPool(sizeof(CERTIFICATE_STORAGE_SLOT));
    if(CertStorageSlot == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    // Read certificate data.
    Status = CsFlashRead(CertSlotIndex,
                       OFFSET_OF(CERTIFICATE_STORAGE_SLOT, State),
                       sizeof(CERTIFICATE_STORAGE_SLOT),
                       CertStorageSlot);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    // Verify if the Certificate needs password validation for certificate
    // read operation.
    if(CertStorageSlot->Type & READ_PROTECTED_CERT) {
        if((AuthSize == 0) || (Auth == NULL)) {
            FreePool(CertStorageSlot);
            return EFI_SECURITY_VIOLATION;
        }
        Status = AuthenticatePassword(Auth, AuthSize);
        if(EFI_ERROR(Status)) {
            FreePool(CertStorageSlot);
            return Status;
        }
    }
    
    // Check if the target certificate data for overwrite is broken.
    // This routine will decrypt the Cert data also.
    if(!IsCertDataProper(CertSlotIndex,CertStorageSlot)) {
        DEBUG((DEBUG_ERROR,"\n[LVIF-CertificateStorage] Certificate data broken with Guid:%g",CertStorageSlot->CertificateGuid));
        FreePool(CertStorageSlot);
        return EFI_ABORTED;
    }
    *Type = CertStorageSlot->Type;
    if(*DataSize >= CertStorageSlot->DataSize) {
        CopyMem(Data, CertStorageSlot->CertificationData, CertStorageSlot->DataSize);
    } else {
        Status = EFI_BUFFER_TOO_SMALL;
    }
    *DataSize = CertStorageSlot->DataSize;
    
    FreePool(CertStorageSlot);
    return Status;
}
/** @internal
 * Main routine to save the certificate data to Flash.
 * @param[in} Guid          A unique GUID of the certificate to set. Only one certificate can be set 
                           to a system with one GUID. 
 * @param[in] Type          A bit mapped attribute that represent configuration of access control type. 
                           Will be  following combinations. 
                           - Bit0: Set if certificate slot is write protected. 
                           - Bit1: Set if certificate slot is read protected. 
 * @param[in] DataSize      Input the size in bytes of the Data buffer.
 * @param[in] Data          The buffer to input the contents of the certificate. Could be NULL with 
                           zero in DataSize in order to erase the certificate that has been set.
 * @param[in] AuthSize      The size in bytes of the BIOS supervisor password (Svp) or 
                           system management password(Smp). 
 * @param[in] Auth          A pointer to the buffer that contains a BIOS Svp or Smp. May be NULL 
                           with a zero AuthSize.
 * @return EFI_SUCCESS - If the certificate stored successfully.
 *         EFI_OUT_OF_RESOURCES - If not free slot to write/overwrite certificate.
 *         EFI_ABORTED - The target certificate data to overwrites was broken.
 *         EFI_NOT_FOUND - The target certificate to erase was not found.
 * 
 * @endinternal
 */
EFI_STATUS
SetCertificateData (
    IN    EFI_GUID           *Guid,
    IN    UINT32             Type,
    IN    UINT32             DataSize,
    IN    UINT8              *Data,
    IN    UINT32             AuthSize,
    IN    UINT8              *Auth
) {
    EFI_STATUS                     Status;
    UINT32                         SlotState;
    UINT32                         OldCertType;
    UINT8                          SlotIndex;
    UINT8                          OldValidSlotIndex;
    BOOLEAN                        IsValidCertSlotPresent = FALSE;
    CERTIFICATE_STORAGE_SLOT       *CertStorageSlot = NULL;
    UINT8                          SlotCountForNormalOperation = 0;
    UINT8                          SlotCountForOverwriteOperation = 0;
    
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] SetCertificate:Guid:%g,Type:%d,Size:%d,"
            "AuthSize:%d", Guid, Type, DataSize, AuthSize));
    
    // Verify input parameters.
    if((Guid == NULL) || IsZeroGuid(Guid)) {
        return EFI_INVALID_PARAMETER;
    }
    if(DataSize > MAX_CERTIFICATE_SIZE) {
        return EFI_INVALID_PARAMETER;
    }
    if(AuthSize > SETUP_PASSWORD_LENGTH) {
        return EFI_INVALID_PARAMETER;
    }
    // Verify Type is valid or not.
    if(Type & ~(WRITE_PROTECTED_CERT | READ_PROTECTED_CERT)) {
        return EFI_INVALID_PARAMETER;
    }
    if(gCsInterface->WriteOperationCount >= MAX_SUCCESSFUL_WRITE_OPERATION_COUNT && DataSize != 0) { // EIP573309: Flow Spec V1.01
        return EFI_ABORTED;
    }
    // GetAvailableSlot Count for normal and overrite operation.
    Status = GetAvailableSlotCount(&SlotCountForNormalOperation, &SlotCountForOverwriteOperation, NULL);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    if((DataSize != 0) && !SlotCountForNormalOperation && !SlotCountForOverwriteOperation) {
        return EFI_OUT_OF_RESOURCES;
    }
    // Check if the GUID is already present in the FV.
    // If not present create the entry in an empty slot.
    Status = GetCertSlotIndex(Guid, &OldValidSlotIndex);
    if(!EFI_ERROR(Status)) {
        IsValidCertSlotPresent = TRUE;
    } else if(Status != EFI_NOT_FOUND) {
        return Status;
    }
    gCsInterface->OperationFlag &= ~CS_OP_OVERW_IDENTICAL_CERT_FLAG; // EIP573311: Flow Spec V1.01
    gCsInterface->OperationFlag &= ~CS_OP_ERASE_OPERATION_FLAG; // EIP573309: Flow Spec V1.01
    if (IsValidCertSlotPresent) {
        // Authenticate the password if its a write protected certificate.
        // Read certificate data.
        Status = CsFlashRead(OldValidSlotIndex,
                          OFFSET_OF(CERTIFICATE_STORAGE_SLOT, Type),
                          sizeof(UINT32),
                          &OldCertType);
        if(EFI_ERROR(Status)) {
           return Status;
        }
        // Verify if the Certificate needs password validation for certificate
        // read operation.
        if(OldCertType & WRITE_PROTECTED_CERT) {
           if((AuthSize == 0) || (Auth == NULL)) {
               return EFI_SECURITY_VIOLATION;
           }
           Status = AuthenticatePassword(Auth, AuthSize);
           if(EFI_ERROR(Status)) {
               return Status;
           }
        }
        // Check if this operation is to delete this certificate.
        // Mark the slot as CERT_SLOT_INVALID, erase operation will be performed
        // in the subsequent POST cycle.
        if ( DataSize  == 0) {
            // Set the current slot state as CERT_SLOT_INVALID
            SlotState = CERT_SLOT_INVALID;
            // Write the new SlotState.
            Status = CsFlashWrite(OldValidSlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
            gCsInterface->OperationFlag |= CS_OP_ERASE_OPERATION_FLAG; // EIP573309: Flow Spec V1.01
            return Status;
        } else {
            
            if(!SlotCountForOverwriteOperation) {
                DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] SetCertificate: No slot available for overwrite operation."));
                return EFI_OUT_OF_RESOURCES;
            }
            // Read the certificate data and return.
            CertStorageSlot = AllocateZeroPool(sizeof(CERTIFICATE_STORAGE_SLOT));
            if(CertStorageSlot == NULL) {
                return EFI_OUT_OF_RESOURCES;
            }
            // Read certificate data.
            Status = CsFlashRead(OldValidSlotIndex,
                           OFFSET_OF(CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(CERTIFICATE_STORAGE_SLOT),
                           CertStorageSlot);
            
            if(EFI_ERROR(Status)) {
                FreePool(CertStorageSlot);
                return Status;
            }
            // Check if the target certificate data for overwrite is broken.
            if(!IsCertDataProper(OldValidSlotIndex, CertStorageSlot)) {
                FreePool(CertStorageSlot);
                return EFI_ABORTED;
            }
            // Compare if the Certificate data is matching with the existing 
            // certificate content on SPI flash.
            if((CertStorageSlot->DataSize == DataSize) &&
                (CertStorageSlot->Type == Type) &&
                 !CompareMem(CertStorageSlot->CertificationData,Data, DataSize)) {
                // Certificate content matched.
                DEBUG((DEBUG_INFO, "[LVIF-CertificateStorage] New certificate content matched with existing certificate data.\n"));
                gCsInterface->OperationFlag |= CS_OP_OVERW_IDENTICAL_CERT_FLAG; // EIP573311: Flow Spec V1.01
                FreePool(CertStorageSlot);
                return EFI_SUCCESS;
            }
            // Follow Figure 5. State transition diagram of Overwrite operation.
            // Slot should be overwritten with new data. 
            // Mark this slot as CERT_SLOT_IN_TRANSITION and use empty slot
            // for writing new data.
            SlotState = CERT_SLOT_IN_TRANSITION;
            // Write the new SlotState.
            Status = CsFlashWrite(OldValidSlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
            if(EFI_ERROR(Status)) {
                return Status;
            }
        }
    } else {
        //Check SVP or SMP installed.
        if( CheckPwdInstalled() ){
            if((AuthSize == 0) || (Auth == NULL))
                return EFI_SECURITY_VIOLATION;
            Status = AuthenticatePassword(Auth, AuthSize);
            if(EFI_ERROR(Status))
                return EFI_SECURITY_VIOLATION;
        }
        // The target certificate to erase was not found.
        if(DataSize == 0) {
            return EFI_NOT_FOUND;
        }
        // Going to add a new certificate entry, check if there are any slots
        // available for storing.
        // Check if the count of valid certificates reached maximum allowed.
        if(!SlotCountForNormalOperation) {
            return EFI_OUT_OF_RESOURCES;
        }
    }
    // Check for a free certificate slot.
    for(SlotIndex = 0; SlotIndex < gCsInterface->CertSlotCount; SlotIndex++) {
        Status = CsFlashRead(SlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
        if(EFI_ERROR(Status)) {
            return Status;
        }
        if(SlotState == CERT_SLOT_EMPTY) {
            // Initialize the Certificate storage structure SMM interface for internal usage.
            if(CertStorageSlot == NULL) {
                CertStorageSlot = AllocateZeroPool(sizeof(CERTIFICATE_STORAGE_SLOT));
                if(CertStorageSlot == NULL) {
                    return EFI_OUT_OF_RESOURCES;
                }
            } else {
                ZeroMem(CertStorageSlot, sizeof(CERTIFICATE_STORAGE_SLOT));
            }
            // Write new certificate data to this empty slot.
            CertStorageSlot->State = CERT_SLOT_VALID;
            CertStorageSlot->DataSize = DataSize;
            CertStorageSlot->Type = Type;
            CopyGuid(&CertStorageSlot->CertificateGuid, Guid);
            CopyMem(CertStorageSlot->CertificationData,
                    Data, 
                    DataSize);
            
            Status = EcryptCertData(CertStorageSlot);
            if(EFI_ERROR(Status)) {
                FreePool(CertStorageSlot);
                return Status;
            }
            // Write new certificate.
            Status = CsFlashWrite(SlotIndex,
                               OFFSET_OF(CERTIFICATE_STORAGE_SLOT, State),
                               sizeof(CERTIFICATE_STORAGE_SLOT),
                               CertStorageSlot);
            FreePool(CertStorageSlot);
            break;
        }
    }
    // Update the state of CERT_SLOT_IN_TRANSITION to CERT_SLOT_INVALID.
    // This slot will be erased in the subsequent POST cycle.
    if(IsValidCertSlotPresent) {
        // Follow Figure 5. State transition diagram of Overwrite operation 
        if(!EFI_ERROR(Status)) {
            SlotState = CERT_SLOT_INVALID;
            gCsInterface->SlotsUsedForOverwriteCount++;
        } else {
            //Figure 6. Image of dealing transition state (pattern 1).
            // Rare case: Check if the new empty slot is partially written.
            Status = CsFlashRead(SlotIndex,
                           OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                           sizeof(UINT32),
                           &SlotState);
            if(EFI_ERROR(Status)) {
                return Status;
            }
            // Set this slot to CERT_SLOT_INVALID and erase it in next POST.
            if( SlotState != CERT_SLOT_EMPTY) {
                gCsInterface->SlotsUsedForOverwriteCount++;
                SlotState = CERT_SLOT_INVALID;
                Status = CsFlashWrite(SlotIndex,
                            OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                            sizeof(UINT32),
                            &SlotState);
                if(EFI_ERROR(Status)) {
                    return Status;
                }
            }
            SlotState = CERT_SLOT_VALID;
        }
        Status = CsFlashWrite(OldValidSlotIndex,
                       OFFSET_OF (CERTIFICATE_STORAGE_SLOT, State),
                       sizeof(UINT32),
                       &SlotState);
    }
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] SetCertificate: Final Status:%r", Status));
    return Status;
}
/** @internal
 * Handles certificate storage operations happens through EFI_SMM_COMMUNICATE protocol.
 * @param CertStorageOperationHeader
 * @return
 * 
 * @endinternal
 */

EFI_STATUS
HandleUefiProtCertStorageOperation(
    CERT_STORAGE_OPERATION_HEADER       *CertStorageOperationHeader) {
    
    EFI_STATUS                      Status;
    GET_SET_CERTIFICATE_DATA        *GetSetCertificateData = NULL;
    GET_CERTIFICATE_DATA_SET        *GetCertificateDataSet = NULL;
    
    switch(CertStorageOperationHeader->Opcode) {
        case GetCertificateDataOpcode:
            GetSetCertificateData = (GET_SET_CERTIFICATE_DATA *)&CertStorageOperationHeader->Data;
            Status = GetCertificateData(&GetSetCertificateData->Guid,
                            &GetSetCertificateData->Type,
                            &GetSetCertificateData->CertificateSize,
                            GetSetCertificateData->Data,
                            GetSetCertificateData->AuthSize,
                            GetSetCertificateData->Auth);
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HUPCSOperation: GetCertificateData "
                    "Status:%r, Type:%d, Size:%d ",Status,GetSetCertificateData->Type,
                    GetSetCertificateData->CertificateSize));
            break;
        case SetCertificateDataOpcode:
            GetSetCertificateData = (GET_SET_CERTIFICATE_DATA *)&CertStorageOperationHeader->Data;
            Status = SetCertificateData(&GetSetCertificateData->Guid,
                            GetSetCertificateData->Type,
                            GetSetCertificateData->CertificateSize,
                            GetSetCertificateData->Data,
                            GetSetCertificateData->AuthSize,
                            GetSetCertificateData->Auth);
            if(!EFI_ERROR(Status)) {
                if(!(gCsInterface->OperationFlag & CS_OP_ERASE_OPERATION_FLAG) &&\
                   !(gCsInterface->OperationFlag & CS_OP_OVERW_IDENTICAL_CERT_FLAG)) // EIP573309 & EIP573311: Flow Spec V1.01
                    gCsInterface->WriteOperationCount++;
            }
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HUPCSOperation: SetCertificateData Status:%r", Status));
            break;
        case EnumerateCertifcateDataOpcode:
            GetCertificateDataSet = (GET_CERTIFICATE_DATA_SET *)&CertStorageOperationHeader->Data; 
            Status = EnumerateCertificateData(
                            (CERTIFICATE_DATA_SET*)GetCertificateDataSet->CertificateDataSets,
                            &GetCertificateDataSet->CertificateDataSetSize,
                            &GetCertificateDataSet->AvailableCertSlotCount
                            );
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HUPCSOperation:EumerateCertificateData "
                    "Status:%r, CertificateDataSetSize:%d", Status, GetCertificateDataSet->CertificateDataSetSize));
            break;
        default:
            Status = EFI_UNSUPPORTED;
            break;
    }

    CertStorageOperationHeader->Result = Status;
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HUPCSOperation: Final result:%r",Status));
    return Status;
}

/**
 * Converts the input status to WMI error code.
 * @param Status
 * @return
 */

UINT32
GetWmiErrorCode(
    EFI_STATUS     Status,
    CERTIFICATE_STORAGE_OPERATION  Opcode) {
    
    UINT32        ErrorCode;
    switch(Status) {
        case EFI_SUCCESS:
            ErrorCode = CsWmiOperationSuccess;
            break;
        case EFI_INVALID_PARAMETER:
            ErrorCode = CsWmiInvalidParameter;
            break;
        case EFI_ABORTED:
            ErrorCode = CsWmiOperationAborted;
            break;
        case EFI_ACCESS_DENIED:
            ErrorCode = CsWmiPwdRetryCountExceeded;
            break;
        case EFI_SECURITY_VIOLATION:
            ErrorCode = CsWmiPwdInvalid;
            break;
        case EFI_OUT_OF_RESOURCES:
            ErrorCode = CsWmiNoFreeSlot;
            break;
        case EFI_NOT_FOUND:
            ErrorCode = CsWmiCertNotFound;
            break;
        default:
            ErrorCode = CsWmiInternalError;
            break;
    }
    return ErrorCode;
}
/**
 * Handles the password encoding based on the Password Encoding type (Wenc)
 * and Keyboard language (Wkbd)
 * @param AcpiWmiOperationRegion
 * @return
 */

EFI_STATUS
PasswordEncode(
    CERT_STORAGE_WMI_OPERATION_REGION       *AcpiWmiOperationRegion) 
{
    EFI_STATUS              Status;
    UINT32                  Index;
    UINT32                  Index1 = 0;
    UINT8                   *ConversionBuf = NULL;
    CHAR8                   *Auth = NULL;
    UINT32                   AuthSize = 0;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    LEM_POSTFLAG            LnvPostFlag;
    UINT8                   FrToUs[][3]= { 'a',    'A',    'q',
                                           'q',    'Q',    'a',
                                           'm',    'M',    ';',
                                           ',',    '?',    'm',
                                           ';',    '.',    ',',
                                           '\0',  '\0',    '\0' //end, do not remove
                                          };

    UINT8                   GrToUs[][3]= { 'y',    'Y',    'z',
                                           'z',    'Z',    'y',
                                           ';',    ',',    '"',
                                           '\0',  '\0',    '\0' //end, do not remove
                                         };
    
    Auth = (CHAR8*)AcpiWmiOperationRegion->Apwd;
    AuthSize = (UINT32)AsciiStrLen(Auth);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] PasswordEncode: Password Buffer:%a, Password size:%d", Auth, AuthSize));
    
    // Input password is empty
    if(AuthSize == 0) {
        return EFI_SUCCESS;
    }
    // Scan codes will be common across all keyboard layouts.
    // So no need to do conversion.
    if(AcpiWmiOperationRegion->Wenc != 0) {
        return EFI_SUCCESS;
    }
    
    Status = gSmst->SmmLocateProtocol(&gEfiLEMPostFlagSmmProtocolGuid, NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)) {
        Status = PostFlagProtocol->ReadPostFlag(0, sizeof(LEM_POSTFLAG), &LnvPostFlag);
    }
    if(EFI_ERROR(Status)) {
        return EFI_DEVICE_ERROR;
    }
    
    if(LnvPostFlag.LnvKbdLayoutSupported == 0) {
        // Convert the password characters to English keyboard characters
        // only if Keyboard layout feature unsupported.
        if(AcpiWmiOperationRegion->Wkbd == 1) {
            //It is French
            ConversionBuf = (UINT8*) FrToUs;
        } else if(AcpiWmiOperationRegion->Wkbd == 2) {
            ConversionBuf = (UINT8*) GrToUs;
        }
                
        // Get the equivalent conversion character as per the Keyboard selected.
        if(ConversionBuf != NULL) {
            for( Index=0; Index < AuthSize; Index++) {
                //for(Index1=0; Index1 < AsciiStrLen(ConversionBuf); Index1+=3) {
                for(Index1=0; ; Index1+=3) {
                    if(('\0' == ConversionBuf[Index1 + 0]) && 
                       ('\0' == ConversionBuf[Index1 + 1]) && 
                       ('\0' == ConversionBuf[Index1 + 2])) {
                        break;
                    }
                    if((Auth[Index] == ConversionBuf[Index1 + 0]) || \
                             (Auth[Index] == ConversionBuf[Index1 + 1]) ){
                        Auth[Index] = ConversionBuf[Index1 + 2];
                        break;
                    }
                }
            }
        }
    }
    return EFI_SUCCESS;
}
/**
 * Handles certificate storage WMI operations.
 * @param WmiOperationRegion
 * @return
 */
EFI_STATUS
HandleWmiCertStorageOperation(
    CERT_STORAGE_WMI_OPERATION_REGION       *AcpiWmiOperationRegion) {

    EFI_STATUS                      Status;
    UINT32                          AvailableCertSlotCount = 0;
    UINT32                          CertificateDataSetSize = 0;
    UINT32                          AuthSize = 0 ;
    
    // If certificate Set or Get operation encode the password buffer
    if((AcpiWmiOperationRegion->Opcode == SetCertificateDataOpcode) ||
            (AcpiWmiOperationRegion->Opcode == GetCertificateDataOpcode)) {
        AuthSize = (UINT32)AsciiStrLen(AcpiWmiOperationRegion->Apwd);
        Status = PasswordEncode(AcpiWmiOperationRegion);
        DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HWCSOperation: Password encode status:%r",Status));
        if(EFI_ERROR(Status)) {
            goto WmiCertStorageOperationEnd;
        }
    }
    switch(AcpiWmiOperationRegion->Opcode) {
        case SetCertificateDataOpcode:
            // Check if this is WMI SetCertificate second call.
			// On second call return the previously stored SetCertificate operation
			// status.
           if(gCsInterface->SetCertWmiFirstCall) {
               // Load the last SetCertificate Status.
               Status = gCsInterface->SetCertLastStatus;
               gCsInterface->SetCertWmiFirstCall = FALSE;
               goto WmiCertStorageOperationEnd;
           }
           gCsInterface->SetCertWmiFirstCall = TRUE;
           Status = SetCertificateData((EFI_GUID*)&AcpiWmiOperationRegion->Guid,
                           AcpiWmiOperationRegion->Type,
                           AcpiWmiOperationRegion->Csze,
                           AcpiWmiOperationRegion->Cert,
                           AuthSize,
                           AuthSize ? AcpiWmiOperationRegion->Apwd : NULL);
           gCsInterface->SetCertLastStatus = Status;
           if(!EFI_ERROR(Status)) {
                if(!(gCsInterface->OperationFlag & CS_OP_ERASE_OPERATION_FLAG) &&\
                   !(gCsInterface->OperationFlag & CS_OP_OVERW_IDENTICAL_CERT_FLAG)) // EIP573309 & EIP573311: Flow Spec V1.01
                    gCsInterface->WriteOperationCount++;
           }
           DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HWCSOperation: SetCertificateData Status:%r", Status));
           break;
        case GetCertificateDataOpcode:
            ZeroMem(AcpiWmiOperationRegion->Cert, sizeof(AcpiWmiOperationRegion->Cert));
            AcpiWmiOperationRegion->Csze = sizeof(AcpiWmiOperationRegion->Cert);
            Status = GetCertificateData((EFI_GUID*)&AcpiWmiOperationRegion->Guid,
                            &AcpiWmiOperationRegion->Type,
                            &AcpiWmiOperationRegion->Csze,
                            AcpiWmiOperationRegion->Cert,
                            AuthSize,
                            AuthSize ? AcpiWmiOperationRegion->Apwd : NULL);
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HWCSOperation: GetCertificateData Status:%r"
                    "\n[LVIF-CertificateStorage] HWCSOperation: Certificate size :%d, Type:%d", 
                    Status, AcpiWmiOperationRegion->Csze, AcpiWmiOperationRegion->Type));
            break;
        case EnumerateCertifcateDataOpcode:
            ZeroMem(AcpiWmiOperationRegion->Cert, sizeof(AcpiWmiOperationRegion->Cert));
            // Pass a maximum buffer size to store the certificate data set.
            CertificateDataSetSize = PcdGet8(PcdMaxCertSlotForNormalOperation) 
                                        * sizeof(CERTIFICATE_DATA_SET);
            Status = EnumerateCertificateData(
                            (CERTIFICATE_DATA_SET*)AcpiWmiOperationRegion->Cert,
                            &CertificateDataSetSize,
                            &AvailableCertSlotCount
                            );
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HWCSOperation:EnumerateCertificateData Status:%r"
                       "\n Certificate dataset size:%d", Status,CertificateDataSetSize)); 
            break;
        case GetAvailableSlotCountOpcode:
            // Pass a maximum buffer size to store the certificate data set.
            Status = GetAvailableSlotCount((UINT8*)&AcpiWmiOperationRegion->Aslt, 
                                            NULL, 
                                            NULL);
            DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HWCSOperation:GetAvailableSlotCount Status:%r"
                        "slot Count available:%d", Status, AcpiWmiOperationRegion->Aslt));
            break;
        default:
            Status = EFI_UNSUPPORTED;
            break;
    }
WmiCertStorageOperationEnd:
	AcpiWmiOperationRegion->Err = GetWmiErrorCode(Status,
                                                  AcpiWmiOperationRegion->Opcode);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] HWCSOperation: Final result:%r, WMI error code:%d", 
                    Status,AcpiWmiOperationRegion->Err ));
    // clear the password authentication buffer
    if((AcpiWmiOperationRegion->Opcode == SetCertificateDataOpcode) ||
         (AcpiWmiOperationRegion->Opcode == GetCertificateDataOpcode)) {
        if(AuthSize != 0) {
            ZeroMem(AcpiWmiOperationRegion->Apwd, 
                    sizeof(AcpiWmiOperationRegion->Apwd));
		    AcpiWmiOperationRegion->Wenc = 0;
            AcpiWmiOperationRegion->Wkbd = 0;
        }
        ZeroMem(AcpiWmiOperationRegion->Guid, 
                sizeof(AcpiWmiOperationRegion->Guid));
    }
    if(AcpiWmiOperationRegion->Opcode == SetCertificateDataOpcode) {
        // Clear the certificate data and certificate size.
        ZeroMem(AcpiWmiOperationRegion->Cert, AcpiWmiOperationRegion->Csze);
        AcpiWmiOperationRegion->Csze = 0;
    }
    
    return Status;
}
/**
    Main SMI handler function to perform Set/Get and Enumerate certificate data operations.

    @param DispatchHandle The unique handle assigned to this handler by SmiHandlerRegister()
    @param Context Points to an optional handler context which was specified when the handler was registered
    @param CommBuffer A pointer to memory will be conveyed from a non-SMM environment into an SMM environment
    @param CommBufferSize The size of the CommBuffer

    @return EFI_STATUS

**/
EFI_STATUS
EFIAPI
CertificateStorageSmiHandler(
    IN      EFI_HANDLE  DispatchHandle,
    IN      CONST VOID  *Context        OPTIONAL,
    IN  OUT VOID        *CommBuffer     OPTIONAL,
    IN  OUT UINTN       *CommBufferSize OPTIONAL
) {

    EFI_STATUS                              Status = EFI_SUCCESS;
    CERT_STORAGE_OPERATION_HEADER           *CertStorageOperationHeader = NULL;
    CERT_STORAGE_WMI_OPERATION_REGION       *WmiOperationRegion = NULL;
    UINTN                                   VarSize = sizeof(WmiOperationRegion);
    EFI_SMM_VARIABLE_PROTOCOL               *SmmVariable = NULL;
    
    if(gCsInterface->AtRuntime) {
        
        // Get the WMI operation region and verify the signature in operation 
        // region.
        Status = gSmst->SmmLocateProtocol(
                     &gEfiSmmVariableProtocolGuid,
                     NULL,
                     (VOID**)&SmmVariable
                 );
        if(EFI_ERROR(Status)) {
            return EFI_SUCCESS;
        }
        Status = SmmVariable->SmmGetVariable(
                        L"CertStorageWmiAcpiMemAddr", 
                        &gLenovoCertStorageWmiAcpiMemAddrNvramGuid, 
                        NULL, 
                        &VarSize, 
                        &WmiOperationRegion); 
        if(EFI_ERROR(Status))
        {
            return EFI_SUCCESS; 
        }
        // Validate Communicate buffer
        if(EFI_ERROR(AmiValidateMemoryBuffer(WmiOperationRegion, sizeof(CERT_STORAGE_WMI_OPERATION_REGION)))) {
            return EFI_SUCCESS;
        }
        
        // Check for valid signature in WMI operation region.
        // Verify the signature to know if the call is initiated from UEFI protocol 
        // to do Certificate storage operation.
        if(CERT_STORAGE_WMI_SMI_SIGNATURE != WmiOperationRegion->Signature) {
            return EFI_SUCCESS;
        }
        HandleWmiCertStorageOperation(WmiOperationRegion);
    } else {
        // Validate Communicate buffer
        if(EFI_ERROR(AmiValidateMemoryBuffer(CommBuffer, *CommBufferSize))) {
            return EFI_SUCCESS;
        }
        CertStorageOperationHeader = (CERT_STORAGE_OPERATION_HEADER *)CommBuffer;
        
        // Verify the signature to know if the call is initiated from UEFI protocol 
        // to do Certificate storage operation.
        if(CERT_STORAGE_PROTOCOL_SMI_SIGNATURE != CertStorageOperationHeader->Signature) {
            return EFI_SUCCESS;
        }
        HandleUefiProtCertStorageOperation(CertStorageOperationHeader);
    }
    return EFI_SUCCESS;
}
/**
  This is the Event call back function is triggered in SMM to notify the Library
  the system is entering runtime phase.

  @param[in] Protocol   Points to the protocol's unique identifier
  @param[in] Interface  Points to the interface instance
  @param[in] Handle     The handle on which the interface was installed

  @retval EFI_SUCCESS SmmAtRuntimeCallBack runs successfully
 **/
EFI_STATUS
EFIAPI
CertStorageSmmAtExitBsCallBack (
  IN CONST EFI_GUID     *Protocol,
  IN VOID               *Interface,
  IN EFI_HANDLE         Handle
  )
{
  if(!gCsInterface->AtRuntime) {
      gCsInterface->AtRuntime = TRUE;
  }
  return EFI_SUCCESS;
}

/**
 * Verify if there is a SecureKey enrolled in system if not create a new.
 * 
 * @param VOID
 * @return
 */

EFI_STATUS
CheckAndCreateSecureKey(VOID) {
    EFI_STATUS                      Status;
    UINT8                           SecureKey[SECURE_KEY_SIZE];
    UINTN                           VarSize = SECURE_KEY_SIZE;
    
    Status = CertStorageGetVariable(
                    L"CertStorageSecureKey", 
                    &gLenovoCertStorageSecureKeyNvramGuid, 
                    NULL, 
                    &VarSize, 
                    &SecureKey);
    if(Status == EFI_NOT_FOUND) {
        // Variable not present create new one.
        CopyMem(SecureKey, "CSSECKEY", SECURE_KEY_SIZE);
        Status = CertStorageSetVariable(
                        L"CertStorageSecureKey", 
                        &gLenovoCertStorageSecureKeyNvramGuid, 
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS, 
                        SECURE_KEY_SIZE, 
                        &SecureKey);
    }
    return Status;
}
/**
 * Generates AES CBC Encryption key.
 * 
 * @param VOID
 * @return
 */

EFI_STATUS
GenerateAesCbcEncKey(VOID) {
    EFI_STATUS              Status;
    UINT8                   SecureKey[SECURE_KEY_SIZE];
    UINTN                   VarSize = SECURE_KEY_SIZE;
    
    Status = CertStorageGetVariable(
                        L"CertStorageSecureKey", 
                        &gLenovoCertStorageSecureKeyNvramGuid, 
                        NULL, 
                        &VarSize, 
                        &SecureKey);
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] GenerateAesCbcEncKey: CertStorageGetVariable Status:%r", Status));
    if(EFI_ERROR(Status)) {
        return Status;
    }
    // Generate SHA256 hash.
    SHA256(SecureKey,
           VarSize,
           gCsInterface->AesCbcEncKey);
    return EFI_SUCCESS;
}
/** 
 * Entry point function of CertificateStorageSmm which installs SMI handler
 * to perform operations to set/get certificate to/from FV.
 * 
 * @param ImageHandle
 * @param SystemTable
 * @return
 */
EFI_STATUS
EFIAPI
CertificateStorageSmmEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                             Status;
    EFI_HANDLE                             Handle = NULL;
    EFI_SMM_SW_DISPATCH2_PROTOCOL          *SmmSwDispatch2 = NULL;
    EFI_SMM_SW_REGISTER_CONTEXT            SwContext = {CERTIFICATE_STORAGE_WMI_SW_SMI_VALUE};
    EFI_HANDLE                             SwSmiHandle = NULL;
    VOID                                   *RegistrationSmmExitBootServices = NULL;
    // Register SMM communication handler.
    Status = gSmst->SmiHandlerRegister(
                        CertificateStorageSmiHandler,
                        &gLenovoCertificateStorageSmiHandlerGuid,
                        &Handle
                        );
    
    if (EFI_ERROR(Status)) {
        return Status;  
    }
    Status = gSmst->SmmLocateProtocol(&gEfiSmmSwDispatch2ProtocolGuid, 
                            NULL, 
                            &SmmSwDispatch2); 
    if(EFI_ERROR(Status)) {
        return Status;
    }
    //Register Software SMI handler.
    Status = SmmSwDispatch2->Register(SmmSwDispatch2, 
                    CertificateStorageSmiHandler, 
                    &SwContext, 
                    &SwSmiHandle );
    if (EFI_ERROR(Status)) {
        return Status;  
    }
    // Register SmmExitBootServices and SmmLegacyBoot notification.
    Status = gSmst->SmmRegisterProtocolNotify (
                                &gEdkiiSmmExitBootServicesProtocolGuid,
                                CertStorageSmmAtExitBsCallBack,
                                &RegistrationSmmExitBootServices
                                );
    if (EFI_ERROR(Status)) {
        return Status;  
    }
    // Initialize the Certificate storage structure SMM interface for internal usage.
    gCsInterface = AllocateZeroPool(sizeof(CERTIFICATE_STORAGE_SMM_INTERFACE));
    if(gCsInterface == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    gCsInterface->CertSlotCount = PcdGet8(PcdMaxCertSlotForNormalOperation) + 
                                      PcdGet8(PcdMaxCertSlotForOverwriteOperation);
    gCsInterface->CertStorageFlashAddress = CERTIFICATE_STORAGE_FV_ADDRESS;
    gCsInterface->ReservedFvHeaderSize = RESERVED_CERT_STORAGE_FV_HEADER_SIZE;
    
    gCsInterface->FlashDeviceNonMemoryMappedonWriteDis = 
        PcdGet32(AmiPcdFlashPropertyMask) & AMI_FLASH_PROPERTY_NON_MEMORY_MAPPED_ON_WRITE_DISABLE;
    gCsInterface->FlashDeviceNonMemoryMappedonWriteEn = 
        PcdGet32(AmiPcdFlashPropertyMask) & AMI_FLASH_PROPERTY_NON_MEMORY_MAPPED_ON_WRITE_ENABLE;
    DEBUG((DEBUG_INFO,"\n[LVIF-CertificateStorage] CertificateStorageSmmEntry: CertSlotCount:%x, "
            "CertStorageFlashAddress:%x", gCsInterface->CertSlotCount, 
                                          gCsInterface->CertStorageFlashAddress));
    
    // Check and erase certificate slot entries with CERT_SLOT_INVALID State.
    Status = EraseInvalidSlots();
    // With current driver version, created the SecureKey NVRAM variable locally
    Status = CheckAndCreateSecureKey();
    if(EFI_ERROR(Status)) {
        return Status;
    }
    // Generate AES key for encryption from SecureKey.
    Status = GenerateAesCbcEncKey();
    if(EFI_ERROR(Status)) {
        return Status;
    }
    return EFI_SUCCESS;
}
