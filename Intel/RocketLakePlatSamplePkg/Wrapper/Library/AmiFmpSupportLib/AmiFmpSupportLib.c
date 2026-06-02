//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/AmiCapsuleUpdateLib.h>
#include <Guid/FmpCapsule.h>



/**
    This function check capsule hob is FMP ESRT firmware update capsule.
    
    @param VOID
    
    @retval TRUE  - capsule hob is FMP ESRT firmware update capsule
    @retval FALSE - capsule hob is not FMP ESRT firmware update capsule
**/
BOOLEAN
CheckFmpCapsuleHobExist(
    VOID
    )
{
    VOID                    *HobStart;
    EFI_HOB_UEFI_CAPSULE    *Hob;
    EFI_CAPSULE_HEADER      *Capsule;
    BOOLEAN                 Result = FALSE;
  
    HobStart = GetHobList ();
    if (HobStart == NULL)
        return Result;
  
    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if (Hob != NULL) {
            Capsule = (EFI_CAPSULE_HEADER *) (VOID *) (UINTN) Hob->BaseAddress;
            if (CompareGuid (&(Capsule->CapsuleGuid), &gEfiFmpCapsuleGuid)) {
                Result = TRUE;
                break;
            }
            
            if (AmiIsEsrtUpdateCapsule(Capsule)) {
                Result = TRUE;
                break;
            }
  
            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while (HobStart != NULL);
    
    return Result;
}

/**
  This function processes the capsule

  @param[in] Capsule    Pointer to the capsule
  @param[OUT] Payload   Pointer to the microcode payload if found
  
  @retval TRUE       microcode capsule was found
  @retval FALSE      microcode capsule was not found
  
**/
BOOLEAN
EFIAPI
IsCallerIdCapsule(
    IN EFI_CAPSULE_HEADER                   *Capsule
)
{
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER  *FmpCapsuleHeader;
    UINT64                                  *ItemOffsetPointer;
    UINT64                                  CapsuleEndPointer;
    UINT64                                  BufferSize;
    VOID                                    *Buffer;
    UINT8                                   *Walker;
    UINT16                                  i;
    UINT16                                  j;

    if (AmiIsEsrtUpdateCapsule(Capsule)) {  //remove ESRT header if any
        Walker = (UINT8*) Capsule;
        Walker += Capsule->HeaderSize;
        Capsule = (EFI_CAPSULE_HEADER*) Walker;
    }
    
    if (!CompareGuid (&(Capsule->CapsuleGuid), &gEfiFmpCapsuleGuid)) { //not FMP capsule, check AMI capsule
        return FALSE;
    }

    Walker = (UINT8 *)Capsule;
    CapsuleEndPointer = (UINT64) (Walker + Capsule->CapsuleImageSize);
    Walker += Capsule->HeaderSize;              //skip capsule header
    FmpCapsuleHeader = (EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER *)Walker;
    //All Fmp offsets are FmpCapsuleHeader relative - correct end pointer
    CapsuleEndPointer -= (UINTN)FmpCapsuleHeader;

    Walker = (UINT8 *)(FmpCapsuleHeader + 1);   //skip header
    ItemOffsetPointer = (UINT64 *)Walker;
    Walker += sizeof(UINT64) * (FmpCapsuleHeader->EmbeddedDriverCount + FmpCapsuleHeader->PayloadItemCount); //skip offset array
    for (i = 0; i < FmpCapsuleHeader->EmbeddedDriverCount; i++) {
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
            if ( CompareGuid (&gEfiCallerIdGuid, &TempPayload->UpdateImageTypeId)) {
                return TRUE;
            }
        }
        Walker += BufferSize;
    }

    return FALSE;
}

/**
    This function check capsule hob is FMP CallerId ESRT firmware update capsule.
    
    @param VOID
    
    @retval TRUE  - capsule hob is FMP ESRT firmware update capsule
    @retval FALSE - capsule hob is not FMP ESRT firmware update capsule
**/
BOOLEAN
CheckFmpCallerIdCapsuleHobExist(
    VOID
    )
{
    VOID                    *HobStart;
    EFI_HOB_UEFI_CAPSULE    *Hob;
    EFI_CAPSULE_HEADER      *Capsule;
  
    HobStart = GetHobList ();
    if (HobStart == NULL)
        return FALSE;
  
    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if (Hob != NULL) {
            Capsule = (EFI_CAPSULE_HEADER *) (VOID *) (UINTN) Hob->BaseAddress;
            if (IsCallerIdCapsule(Capsule)) { 
                return TRUE;
            }
            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while (HobStart != NULL);
    
    return FALSE;
}

