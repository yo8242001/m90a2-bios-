//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file FindUcCapsule.c

**/
#include <Token.h>
#include <Uefi.h>
#include <Pi/PiBootMode.h>
#include <Pi/PiHob.h>
#include <Library/AmiCapsuleUpdateLib.h>
#include <Library/HobLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Protocol/FirmwareManagement.h>
#include <Library/BaseLib.h>
#include <Guid/FmpCapsule.h>
#include <Guid/FmpCapsule.h>
#include <Library/FlashUcAcmLib.h>
#include <Library/CpuCspLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/FmpAuthenticationLib.h>
#include <Library/PcdLib.h>

EFI_GUID gUcEsrtGuid        = UC_ESRT_DEVICE_GUID;
EFI_GUID gBtgAcmEsrtGuid    = BTGACM_ESRT_DEVICE_GUID;
MICROCODE_HASH_DATA           gMicrocodeHashData = {0};
UINT8                         gCapsuleAcmHash256Val[32] = {0};

#pragma pack(1)

typedef struct {
  UINT32  Signature;
  UINT32  HeaderSize;
  UINT32  FwVersion;
  UINT32  LowestSupportedVersion;
} FMP_PAYLOAD_HEADER;

#pragma pack()

EFI_STATUS 
EFIAPI
ComputeHash(
    IN      VOID        *Data,
    IN      UINTN       DataSize,
    OUT     UINT8       *HashValue
);

/**
    This function get hash of the microcode that in capsule

    @retval EFI_SUCCESS Return Status based on errors that occurred while writing.

**/

EFI_STATUS 
EFIAPI
CapsuleUcHash(
    IN  CPU_MICROCODE_HEADER    *MicrocodeAddr,
    IN  UINTN                   ImageSize
)
{
    EFI_STATUS                              Status;
    UINTN                                   TotalSize;
    UINTN                                   DataSize;
    UINT32                                  CheckSum32;
    UINT32                                  ProcessorSignature = GetCpuSignature();
    UINT8                                   CpuFlags = (UINT8)(RShiftU64(AsmReadMsr64(0x17), 50)) & 7;
    UINT32                                  ProcessorFlags = 1 << CpuFlags;
    CPU_MICROCODE_HEADER                    *TempAlignBuffer;
    UINT32                                  InCompleteSum32;
    UINTN                                   ExtendedTableLength;
    UINT32                                  ExtendedTableCount;
    CPU_MICROCODE_EXTENDED_TABLE            *ExtendedTable;
    CPU_MICROCODE_EXTENDED_TABLE_HEADER     *ExtendedTableHeader;

    //Header check
    if ((MicrocodeAddr->HeaderVersion != 0x1) || (MicrocodeAddr->LoaderRevision != 0x1)) {
        DEBUG ((DEBUG_ERROR, "CapsuleUcHash: fail on HeaderVersion or LoaderRevision\n"));
        return EFI_INCOMPATIBLE_VERSION;
    }

    //Size check
    TotalSize = (UINTN)GetMicrocodeSize((MICROCODE_HEADER *)MicrocodeAddr);

    if ((TotalSize <= sizeof(CPU_MICROCODE_HEADER)) || ((TotalSize & (SIZE_1KB - 1)) != 0)) {
        DEBUG ((DEBUG_ERROR, "CapsuleUcHash: TotalSize too small or not align on 1024 bytes\n"));
        return EFI_VOLUME_CORRUPTED;
    }

    if (TotalSize != ImageSize) {
        DEBUG ((DEBUG_ERROR, "CapsuleUcHash:  TotalSize (0x%x) not equal to ImageSize (0x%x)\n", TotalSize, ImageSize));
        return EFI_VOLUME_CORRUPTED;
    }

    // Check DataSize
    if (MicrocodeAddr->DataSize == 0) {
        DataSize = 2048 - sizeof(CPU_MICROCODE_HEADER);
    } else {
        DataSize = MicrocodeAddr->DataSize;
    }
    if (DataSize > TotalSize - sizeof(CPU_MICROCODE_HEADER)) {
        DEBUG ((DEBUG_ERROR, "CapsuleUcHash: DataSize too big\n"));
        return EFI_VOLUME_CORRUPTED;
    }

    // Check CheckSum32
    Status = gBS->AllocatePool( EfiBootServicesData,
                                TotalSize,
                                (VOID**)&TempAlignBuffer );
    if (EFI_ERROR (Status)) {
        return Status;
    } else {
        CopyMem((UINT8 *)TempAlignBuffer, (UINT8 *)MicrocodeAddr, TotalSize);
        CheckSum32 = CalculateSum32((UINT32 *)TempAlignBuffer, DataSize + sizeof(CPU_MICROCODE_HEADER));
        if (CheckSum32 != 0) {
            DEBUG ((DEBUG_ERROR, "CapsuleUcHash: fail on CheckSum\n"));
            gBS->FreePool(TempAlignBuffer);
            return EFI_VOLUME_CORRUPTED;
        }
    }
    InCompleteSum32 = CheckSum32;
    InCompleteSum32 -= TempAlignBuffer->ProcessorSignature.Uint32;
    InCompleteSum32 -= TempAlignBuffer->ProcessorFlags;
    InCompleteSum32 -= TempAlignBuffer->Checksum;

    //Check signature, if not equal, check extended table next
    if (! (TempAlignBuffer->ProcessorSignature.Uint32 == ProcessorSignature &&
          (TempAlignBuffer->ProcessorFlags & ProcessorFlags) != 0)) {
        BOOLEAN CorrectMicrocode = FALSE;

        ExtendedTableLength = TotalSize - (DataSize + sizeof(CPU_MICROCODE_HEADER));
        if (ExtendedTableLength != 0) {
            //Extended Table exist, check if the CPU in support list
            ExtendedTableHeader = (CPU_MICROCODE_EXTENDED_TABLE_HEADER *)((UINT8 *)(TempAlignBuffer) + DataSize + sizeof(CPU_MICROCODE_HEADER));
            if ((ExtendedTableLength > sizeof(CPU_MICROCODE_EXTENDED_TABLE_HEADER)) && ((ExtendedTableLength & 0x3) == 0)) {
                CheckSum32 = CalculateSum32((UINT32 *)ExtendedTableHeader, ExtendedTableLength);
                if (CheckSum32 != 0) {
                    // Checksum incorrect
                    DEBUG ((DEBUG_ERROR, "CapsuleUcHash: The checksum for extended table is incorrect\n"));
                } else {
                    // Checksum correct
                    ExtendedTableCount = ExtendedTableHeader->ExtendedSignatureCount;
                    if (ExtendedTableCount > (ExtendedTableLength - sizeof(CPU_MICROCODE_EXTENDED_TABLE_HEADER)) / sizeof(CPU_MICROCODE_EXTENDED_TABLE)) {
                        DEBUG ((DEBUG_ERROR, "CapsuleUcHash: ExtendedTableCount too big\n"));
                    } else {
                        UINTN   Index;
                        ExtendedTable = (CPU_MICROCODE_EXTENDED_TABLE *)(ExtendedTableHeader + 1);
                        for (Index = 0; Index < ExtendedTableCount; Index++) {
                            CheckSum32 = InCompleteSum32;
                            CheckSum32 += ExtendedTable->ProcessorSignature.Uint32;
                            CheckSum32 += ExtendedTable->ProcessorFlag;
                            CheckSum32 += ExtendedTable->Checksum;
                            if (CheckSum32 != 0) {
                                DEBUG ((DEBUG_ERROR, "CapsuleUcHash: The checksum for ExtendedTable entry with index 0x%x is incorrect\n", Index));
                            } else {
                                // Verify Header
                                if (ExtendedTable->ProcessorSignature.Uint32 == ProcessorSignature &&
                                   (ExtendedTable->ProcessorFlag & ProcessorFlags) != 0) {
                                    CorrectMicrocode = TRUE;
                                    DEBUG ((DEBUG_ERROR, "CapsuleUcHash: CorrectMicrocode = TRUE\n"));
                                    break;
                                }
                            }
                            ExtendedTable++;
                        }
                    }
                }
            }
        } 
        if (CorrectMicrocode == FALSE) {
            DEBUG ((DEBUG_ERROR, "CapsuleUcHash: Not for this Cpu Signature = %x, image Signature = %x\n", TempAlignBuffer->ProcessorSignature, ProcessorSignature));
            gBS->FreePool(TempAlignBuffer);
            return EFI_UNSUPPORTED;
        }
    }

    //After checksum has finished, free buffer.
    gBS->FreePool(TempAlignBuffer);

    if (CPULib_GetMicrocodeVer() > MicrocodeAddr->UpdateRevision) {
        DEBUG ((DEBUG_ERROR, "CapsuleUcHash: Update microcode(0x%x) is older the current(0x%x)\n", MicrocodeAddr->UpdateRevision, CPULib_GetMicrocodeVer()));
        return EFI_UNSUPPORTED;
    }


    gMicrocodeHashData.ProcessorFlags = MicrocodeAddr->ProcessorFlags;
    gMicrocodeHashData.ProcessorSignature.Uint32 = MicrocodeAddr->ProcessorSignature.Uint32;
    
    Status = ComputeHash((VOID *)MicrocodeAddr, TotalSize, gMicrocodeHashData.CapsuleUcHash256Val);
    if ( EFI_ERROR( Status )) {
        return Status;
    }

    return EFI_SUCCESS;
}

/**
    This function get hash of the microcode that in capsule

    @retval EFI_SUCCESS Return Status based on errors that occurred while writing.

**/

EFI_STATUS 
EFIAPI
CapsuleAcmHash(
    IN  VOID                *AcmAddr,
    IN  UINTN               ImageSize
)
{
    return ComputeHash(AcmAddr, MODIFY_ACMSIZE, gCapsuleAcmHash256Val);
}

/**
  Returns the version described in the FMP Payload Header.

  @param[in]  Header          FMP Payload Header to evaluate
  @param[in]  FmpPayloadSize  Size of FMP payload
  @param[out] Version         The firmware version described in the FMP Payload
                              Header.

  @retval EFI_SUCCESS            The firmware version was returned.
  @retval EFI_INVALID_PARAMETER  Header is NULL.
  @retval EFI_INVALID_PARAMETER  Version is NULL.
  @retval EFI_INVALID_PARAMETER  Header is not a valid FMP Payload Header.

**/
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderVersion (
  IN  CONST VOID   *Header,
  IN  CONST UINTN  FmpPayloadSize,
  OUT UINT32       *Version
  )
{
  FMP_PAYLOAD_HEADER  *FmpPayloadHeader;

  FmpPayloadHeader = NULL;

  if (Header == NULL || Version == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  FmpPayloadHeader = (FMP_PAYLOAD_HEADER *)Header;
  if ((UINTN)FmpPayloadHeader + sizeof (FMP_PAYLOAD_HEADER) < (UINTN)FmpPayloadHeader ||
      (UINTN)FmpPayloadHeader + sizeof (FMP_PAYLOAD_HEADER) >= (UINTN)FmpPayloadHeader + FmpPayloadSize ||
      FmpPayloadHeader->HeaderSize < sizeof (FMP_PAYLOAD_HEADER)) {
    return EFI_INVALID_PARAMETER;
  }

  *Version = FmpPayloadHeader->FwVersion;
  return EFI_SUCCESS;
}

/**
  Returns the FMP Payload Header size in bytes.

  @param[in]  Header          FMP Payload Header to evaluate
  @param[in]  FmpPayloadSize  Size of FMP payload
  @param[out] Size            The size, in bytes, of the FMP Payload Header.

  @retval EFI_SUCCESS            The firmware version was returned.
  @retval EFI_INVALID_PARAMETER  Header is NULL.
  @retval EFI_INVALID_PARAMETER  Size is NULL.
  @retval EFI_INVALID_PARAMETER  Header is not a valid FMP Payload Header.

**/
EFI_STATUS
EFIAPI
GetFmpPayloadHeaderSize (
  IN  CONST VOID   *Header,
  IN  CONST UINTN  FmpPayloadSize,
  OUT UINT32       *Size
  )
{
  FMP_PAYLOAD_HEADER  *FmpPayloadHeader;

  FmpPayloadHeader = NULL;

  if (Header == NULL || Size == NULL) {
    return EFI_INVALID_PARAMETER;
  }

  FmpPayloadHeader = (FMP_PAYLOAD_HEADER *)Header;
  if ((UINTN)FmpPayloadHeader + sizeof (FMP_PAYLOAD_HEADER) < (UINTN)FmpPayloadHeader ||
      (UINTN)FmpPayloadHeader + sizeof (FMP_PAYLOAD_HEADER) >= (UINTN)FmpPayloadHeader + FmpPayloadSize ||
      FmpPayloadHeader->HeaderSize < sizeof (FMP_PAYLOAD_HEADER)) {
    return EFI_INVALID_PARAMETER;
  }

  *Size = FmpPayloadHeader->HeaderSize;
  return EFI_SUCCESS;
}

/**
  Helper function to safely retrieve the FMP header from
  within an EFI_FIRMWARE_IMAGE_AUTHENTICATION structure.

  @param[in]   Image        Pointer to the image.
  @param[in]   ImageSize    Size of the image.
  @param[out]  PayloadSize

  @retval  !NULL  Valid pointer to the header.
  @retval  NULL   Structure is bad and pointer cannot be found.

**/
VOID *
GetFmpHeader (
  IN  CONST EFI_FIRMWARE_IMAGE_AUTHENTICATION  *Image,
  IN  CONST UINTN                              ImageSize,
  OUT UINTN                                    *PayloadSize
  )
{
  //
  // Check to make sure that operation can be safely performed.
  //
  if (((UINTN)Image + sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength) < (UINTN)Image || \
      ((UINTN)Image + sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength) >= (UINTN)Image + ImageSize) {
    //
    // Pointer overflow. Invalid image.
    //
    return NULL;
  }

  *PayloadSize = ImageSize - (sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength);

  return (VOID *)((UINT8 *)Image + sizeof (Image->MonotonicCount) + Image->AuthInfo.Hdr.dwLength);
}

/**
  Checks if the firmware image is valid for the device.

  @param[in]  Image              Points to the new image.
  @param[in]  ImageSize          Size of the new image in bytes.

  @retval EFI_SUCCESS            The image was successfully checked.
  @retval EFI_ABORTED            The operation is aborted.
  @retval EFI_UNSUPPORTED        The operation is not supported.
  @retval EFI_SECURITY_VIOLATION The operation could not be performed due to an authentication failure.

**/
EFI_STATUS
EFIAPI
CheckAuthentication (
  IN  CONST VOID                        *Image,
  IN  UINTN                             ImageSize
  )
{
  EFI_STATUS  Status;
  UINT32      Index;
  VOID        *PublicKeyData;
  UINTN       PublicKeyDataLength;
  UINT8       *PublicKeyDataXdr;
  UINT8       *PublicKeyDataXdrEnd;

  Status           = EFI_SUCCESS;


  PublicKeyDataXdr    = PcdGetPtr (PcdFmpDevicePkcs7CertBufferXdr);
  PublicKeyDataXdrEnd = PublicKeyDataXdr + PcdGetSize (PcdFmpDevicePkcs7CertBufferXdr);

  if (PublicKeyDataXdr == NULL || (PublicKeyDataXdr == PublicKeyDataXdrEnd)) {
    DEBUG ((DEBUG_ERROR, "CheckAuthentication: Invalid certificate, skipping it.\n"));
    return EFI_ABORTED;
  } else {
    //
    // Try each key from PcdFmpDevicePkcs7CertBufferXdr
    //
    for (Index = 1; PublicKeyDataXdr < PublicKeyDataXdrEnd; Index++) {
      Index++;
      DEBUG (
        (DEBUG_INFO,
        "CheckAuthentication: Certificate #%d [%p..%p].\n",
        Index,
        PublicKeyDataXdr,
        PublicKeyDataXdrEnd
        )
        );

      if ((PublicKeyDataXdr + sizeof (UINT32)) > PublicKeyDataXdrEnd) {
        //
        // Key data extends beyond end of PCD
        //
        DEBUG ((DEBUG_ERROR, "CheckAuthentication: Certificate size extends beyond end of PCD, skipping it.\n"));
        Status = EFI_ABORTED;
        break;
      }
      //
      // Read key length stored in big-endian format
      //
      PublicKeyDataLength = SwapBytes32 (*(UINT32 *)(PublicKeyDataXdr));
      //
      // Point to the start of the key data
      //
      PublicKeyDataXdr += sizeof (UINT32);
      if (PublicKeyDataXdr + PublicKeyDataLength > PublicKeyDataXdrEnd) {
        //
        // Key data extends beyond end of PCD
        //
        DEBUG ((DEBUG_ERROR, "CheckAuthentication: Certificate extends beyond end of PCD, skipping it.\n"));
        Status = EFI_ABORTED;
        break;
      }
      PublicKeyData = PublicKeyDataXdr;
      Status = AuthenticateFmpImage (
                 (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)Image,
                 ImageSize,
                 PublicKeyData,
                 PublicKeyDataLength
                 );
      if (!EFI_ERROR (Status)) {
        break;
      }
      PublicKeyDataXdr += PublicKeyDataLength;
      PublicKeyDataXdr = (UINT8 *)ALIGN_POINTER (PublicKeyDataXdr, sizeof (UINT32));
    }
  }

  if (EFI_ERROR (Status)) {
    DEBUG ((DEBUG_ERROR, "CheckAuthentication: Authentication Failed %r.\n", Status));
    return Status;
  }

  return Status;
}

/**
  This function will compute body hash

  @param[in] Image      Pointer to the image
  @param[in] ImageEnd   Address of image last byte
  
  @retval EFI_STATUS    

**/
EFI_STATUS 
EFIAPI
GetUcAcmHash(
    IN EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *Payload
) {
    EFI_STATUS          Status;
    VOID                *FmpPayloadHeader;
    VOID                *Image;
    UINTN               ImageSize;
    UINTN               FmpPayloadSize;
    UINT32              FmpHeaderSize;
    UINTN               RawSize;
    UINT32              Version;
    UINTN               FmpImageHeaderSize;

    /// Current Init ImageHeader version is 3. UpdateHardwareInstance field was added in version 2
    /// and ImageCapsuleSupport field was added in version 3
    if (Payload->Version == 1) {
      FmpImageHeaderSize = OFFSET_OF(EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER, UpdateHardwareInstance);
    } else if (Payload->Version == 2){
      FmpImageHeaderSize = OFFSET_OF(EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER, ImageCapsuleSupport);
    } else {
      FmpImageHeaderSize = sizeof(EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER);
    }

    //Payload + FmpImageHeaderSize to skip header
    Image = (VOID *)((UINTN)Payload + FmpImageHeaderSize);
    ImageSize = Payload->UpdateImageSize;

    //Check overflow
    if (((UINTN)Image < (UINTN)Payload) || ((UINTN)Image) >= (UINTN)Payload + ImageSize) {
        return EFI_ABORTED;
    }

    Status = CheckAuthentication((UINT8 *)Image, ImageSize);
    if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_ERROR, "CheckAuthentication failed %r.\n", Status));
        return Status;
    }
    
    FmpPayloadHeader = GetFmpHeader ( (EFI_FIRMWARE_IMAGE_AUTHENTICATION *)Image, ImageSize, &FmpPayloadSize );
    if (FmpPayloadHeader == NULL) {
        DEBUG ((DEBUG_ERROR, "Didn't find FMP MCU/ACM image\n"));
        Status = EFI_ABORTED;
        return Status;
    }

    Status = GetFmpPayloadHeaderVersion (FmpPayloadHeader, FmpPayloadSize, &Version);
    if (EFI_ERROR (Status)) {
        DEBUG ((DEBUG_ERROR, "GetFmpPayloadHeaderVersion failed %r.\n", Status));
        return Status;
    }
    
    Status = GetFmpPayloadHeaderSize (FmpPayloadHeader, FmpPayloadSize, &FmpHeaderSize);
    if ( EFI_ERROR( Status )) {
        return Status;
    }
    
    FmpPayloadHeader = (VOID *)(((UINT8 *)FmpPayloadHeader) + FmpHeaderSize);
    
    RawSize = FmpPayloadSize - (UINTN)FmpHeaderSize;

    if (CompareGuid (&gUcEsrtGuid, &Payload->UpdateImageTypeId)){
        Status = CapsuleUcHash((CPU_MICROCODE_HEADER *)FmpPayloadHeader, RawSize);
        if (EFI_ERROR (Status)) {
            DEBUG ((DEBUG_ERROR, "GetUcAcmHash: CapsuleUcHash fail Status = %r\n", Status));
            return Status;
        }
    }
    
    if (CompareGuid (&gBtgAcmEsrtGuid, &Payload->UpdateImageTypeId)){
        Status = CapsuleAcmHash((VOID *)FmpPayloadHeader, RawSize);
        if (EFI_ERROR (Status)) {
            DEBUG ((DEBUG_ERROR, "GetUcAcmHash: CapsuleUcHash fail Status = %r\n", Status));
            return Status;
        }
    }

    return EFI_SUCCESS;
}

/**
  This function checks if capsule image is not corrupted

  @param[in] Image      Pointer to the image
  @param[in] ImageEnd   Address of image last byte
  
  @retval TRUE       Image is valid
  @retval FALSE      Image is corrupted

**/
BOOLEAN
EFIAPI
IsImageConsistant(
    IN EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER *Image,
    IN UINT64 ImageEnd
)
{
    UINT64 *Offset;
    UINT32 Count;
    UINT32 i;
    
    Offset = (UINT64 *)(Image + 1);
    Count = Image->EmbeddedDriverCount + Image->PayloadItemCount;
    if(Offset[Count - 1] >= ImageEnd)
        return FALSE;
    
    for(i = Count - 1; i > 0; i--) {
        if(Offset[i - 1] >= Offset[i])
            return FALSE;
    }
    return TRUE;
}

/**
  This function processes the capsule

  @param[in] CapsuleAddress    Address of the capsule
  
  @retval TRUE       microcode or ACM capsule was found
  @retval FALSE      microcode and ACM capsule was not found
  
**/
BOOLEAN
EFIAPI
IsMcuBtGAcmCapsule(
    IN EFI_PHYSICAL_ADDRESS   CapsuleAddress
)
{
    EFI_STATUS                              Status;
    EFI_CAPSULE_HEADER                      *Capsule;
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER  *FmpCapsuleHeader;
    UINT64                                  *ItemOffsetPointer;
    UINT64                                  CapsuleEndPointer;
    UINT64                                  BufferSize;
    VOID                                    *Buffer;
    UINT8                                   *Walker;
    BOOLEAN                                 Check;
    UINT16                                  i;
    UINT16                                  j;
    BOOLEAN                                 FindMcuBtGFmp = FALSE;

    Capsule = (EFI_CAPSULE_HEADER*)(UINTN)CapsuleAddress;

    if (AmiIsEsrtUpdateCapsule(Capsule)) {  //remove ESRT header
        Walker = (UINT8*) Capsule;
        Walker += Capsule->HeaderSize;
        Capsule = (EFI_CAPSULE_HEADER*) Walker;
    }
    
    if (!CompareGuid (&(Capsule->CapsuleGuid), &gEfiFmpCapsuleGuid)) { //not FMP capsule
        return FALSE;
    }

    Walker = (UINT8 *)Capsule;
    CapsuleEndPointer = (UINT64) (Walker + Capsule->CapsuleImageSize);
    Walker += Capsule->HeaderSize;              //skip capsule header
    FmpCapsuleHeader = (EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER *)Walker;
    //All Fmp offsets are FmpCapsuleHeader relative - correct end pointer
    CapsuleEndPointer -= (UINTN)FmpCapsuleHeader;
    Check = IsImageConsistant(FmpCapsuleHeader, CapsuleEndPointer);
    if(!Check)
        return FALSE;

    Walker = (UINT8 *)(FmpCapsuleHeader + 1);   //skip header
    ItemOffsetPointer = (UINT64 *)Walker;
    Walker += sizeof(UINT64) * (FmpCapsuleHeader->EmbeddedDriverCount + FmpCapsuleHeader->PayloadItemCount); //skip offset array
    for (i = 0; i < FmpCapsuleHeader->EmbeddedDriverCount; i++) {
        Buffer = Walker;
        BufferSize = ((i + 1) == FmpCapsuleHeader->EmbeddedDriverCount &&
                      FmpCapsuleHeader->PayloadItemCount == 0) ? CapsuleEndPointer - ItemOffsetPointer[i] :
                      ItemOffsetPointer[i + 1] - ItemOffsetPointer[i];
        Walker += BufferSize;
    }

    for(j = 0; j < FmpCapsuleHeader->PayloadItemCount; j++) {
        i = j + FmpCapsuleHeader->EmbeddedDriverCount;
        Buffer = Walker;
        BufferSize = ((j + 1) == FmpCapsuleHeader->PayloadItemCount) ? CapsuleEndPointer - ItemOffsetPointer[i] :
                      ItemOffsetPointer[i + 1] - ItemOffsetPointer[i];
        {
            EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *TempPayload;
            TempPayload = (EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *)Buffer;
            if ( CompareGuid (&gUcEsrtGuid, &TempPayload->UpdateImageTypeId) || \
                 CompareGuid (&gBtgAcmEsrtGuid, &TempPayload->UpdateImageTypeId)){
                Status = GetUcAcmHash(TempPayload);
                if (!EFI_ERROR(Status)) {
                    FindMcuBtGFmp = TRUE;
                }
            }
        }
        Walker += BufferSize;
    }

    return FindMcuBtGFmp;
}

/**
  This function searches microcode or ACM capsules

  @retval TRUE       microcode or ACM capsule was found
  @retval FALSE      microcode and ACM capsule was not found
**/
BOOLEAN
EFIAPI
GetCapsuleInMemory (
    VOID
)
{
    VOID                  *HobStart;
    EFI_HOB_UEFI_CAPSULE  *Hob;
    BOOLEAN               McuBtGAcmCapsuleCheck = FALSE;

    HobStart = GetHobList ();
    if (HobStart == NULL)
        return FALSE;

    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if (Hob != NULL) {
            BOOLEAN TempStatus;
            TempStatus = IsMcuBtGAcmCapsule(Hob->BaseAddress);
            if(TempStatus == TRUE) {
                McuBtGAcmCapsuleCheck = TempStatus;
            }
            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while (HobStart != NULL);

    return McuBtGAcmCapsuleCheck;
}
