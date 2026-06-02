//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  This file contains implementation of UEFI Specification v2.4 section 32.2

**/


#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/AmiCapsuleUpdateLib.h>
#include <Guid/GlobalVariable.h>
#include <Guid/FmpCapsule.h>
#include <Protocol/AMIPostMgr.h>
#include <Protocol/AmiProcessCapsule.h>
// APTIOV_OVERRIDE_START >>>
#include <AmiFmpCapsuleFileLib.h>
// APTIOV_OVERRIDE_END <<<

#include "FmpCapsuleUpdate.h"

static EFI_HANDLE TheImageHandle;

static VOID *DisplayHandle;
static AMI_POST_MGR_KEY OutKey;
static AMI_POST_MANAGER_PROTOCOL *AmiPostMgr = NULL;
static CHAR16 *ProgressTitle;
static CHAR16 *ProgressMessage;


static EFI_HANDLE *PlatformFmpHandles;
static UINTN NoPlatformFmpHandles;
static EFI_HANDLE *CurrentFmpHandles;
static UINTN NoCurrentFmpHandles;

// APTIOV_OVERRIDE_START >>>
BOOLEAN SaveCapsuleImage = FALSE;
// APTIOV_OVERRIDE_END <<<

/**
  Instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL that disables screen output
**/
static AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL AmiFmpNullProtocol = {
        AmiNullInitScreen,
        AmiNullRestoreScreen,
        AmiNullReportError,
        AmiNullShowProgress
};

/**
  Instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL that uses AMI Post Manager for screen output
**/
static AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL AmiFmpPostMgrProtocol = {
        AmiPostMgrInitScreen,
        AmiPostMgrRestoreScreen,
        AmiPostMgrReportError,
        AmiPostMgrShowProgress
};

/**
  This function initializes internal buffers of handles where instances of 
  Firmware Management protocol are installed

  @param[in] Platform  if TRUE, initializes internal Platform buffer, otherwise - Current buffer
  
**/
VOID InitFmpHandles (
        BOOLEAN Platform
        )
{
    if (Platform)
        gBS->LocateHandleBuffer (ByProtocol, &gEfiFirmwareManagementProtocolGuid, NULL, &NoPlatformFmpHandles, &PlatformFmpHandles);
    else
        gBS->LocateHandleBuffer (ByProtocol, &gEfiFirmwareManagementProtocolGuid, NULL, &NoCurrentFmpHandles, &CurrentFmpHandles);
}

/**
  This function returns handle for given device path in case of HDD device

  @param[in] Handle  Handle to check
  
  @retval TRUE       Handle is platform handle
  @retval FALSE      Handle is not a platform handle
**/
BOOLEAN IsPlatformFmpHandle (
        EFI_HANDLE Handle
        )
{
    UINTN i;
    
    for (i = 0; i < NoPlatformFmpHandles; i++) {
        if (Handle == PlatformFmpHandles[i])
            return TRUE;
    }
    return FALSE;
}

/**
  This function removes instance of Firmware Management protocol from given handle

  @param[in] Handle  Handle from which to remove instance of Firmware Management protocol
  
**/
VOID ReleaseFmpHandle (
        EFI_HANDLE Handle
        )
{
    EFI_STATUS Status;
    VOID *Interface;
    
    Status = gBS->HandleProtocol (Handle, &gEfiFirmwareManagementProtocolGuid, &Interface);
    if (!EFI_ERROR(Status))
        gBS->UninstallProtocolInterface (Handle, &gEfiFirmwareManagementProtocolGuid, Interface);
}

/**
  This function resets internal buffers of handles where instances of 
  Firmware Management protocol are installed

  @param[in] Platform  if TRUE, resets internal Platform buffer, otherwise - Current buffer
  
**/
VOID ResetFmpHandles (
        BOOLEAN Platform
        )
{
    UINTN i;
    
    if (Platform) {
        gBS->FreePool (PlatformFmpHandles);
        NoPlatformFmpHandles = 0;
    } else {
        for (i = 0; i < NoCurrentFmpHandles; i++) {
            if (!IsPlatformFmpHandle (CurrentFmpHandles[i]))
                ReleaseFmpHandle (CurrentFmpHandles[i]);
        }
        gBS->FreePool (CurrentFmpHandles);
        NoCurrentFmpHandles = 0;
    }
}

/**
  The user Entry Point for module FmpCapsuleUpdate. The user code starts with this function.

  @param[in] ImageHandle    The firmware allocated handle for the EFI image.  
  @param[in] SystemTable    A pointer to the EFI System Table.
  
  @retval EFI_SUCCESS       The entry point is executed successfully.
  @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS EFIAPI FmpCapsuleUpdateEntryPoint (
        IN EFI_HANDLE ImageHandle,
        IN EFI_SYSTEM_TABLE *SystemTable
        )
{
    EFI_STATUS  Status;
    EFI_EVENT Event;
    VOID *Registration;
    
    static EFI_GUID AllDriversConnectedGuid = BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID;

    Status = gBS->CreateEvent (EVT_NOTIFY_SIGNAL, TPL_CALLBACK, FmpCapsuleUpdateCallback, NULL, &Event);
    if (!EFI_ERROR (Status)) {
        Status = gBS->RegisterProtocolNotify (&AllDriversConnectedGuid, Event, &Registration);
        TheImageHandle = ImageHandle;
    }
    
    return Status;
}

/**
  This function gets called on BDS_ALL_DRIVERS_CONNECTED_PROTOCOL_GUID event

  @param[in] Event    Event structure associated with callback
  @param[in] Context  Pointer to the context associated with callback
  
**/
VOID FmpCapsuleUpdateCallback (
        IN EFI_EVENT Event,
        IN VOID *Context
        )
{
    InitFmpHandles (TRUE);
    ProcessCapsuleInMemory ();
    ProcessCapsuleOnDisk ();
    PopulateVariables ();
    ResetFmpHandles (TRUE);
    PopulateAmiFwImage ();
}

/**
  This function searches and process capsules stored in memory
**/
VOID ProcessCapsuleInMemory (
        VOID
        )
{
    VOID                  *HobStart;
    EFI_HOB_UEFI_CAPSULE  *Hob;
    EFI_CAPSULE_HEADER    *Capsule;
// APTIOV_OVERRIDE_START >>>
    UINTN                 Length;
    EFI_STATUS            Status;
// APTIOV_OVERRIDE_END <<<

    HobStart = GetHobList ();
    if (HobStart == NULL)
        return;

    do {
        Hob = (EFI_HOB_UEFI_CAPSULE *) GetNextHob (EFI_HOB_TYPE_UEFI_CAPSULE, HobStart);
        if (Hob != NULL) {
            Capsule = (EFI_CAPSULE_HEADER *) (VOID *) (UINTN) Hob->BaseAddress;
// APTIOV_OVERRIDE_START >>>
            SaveCapsuleImage = TRUE;
// APTIOV_OVERRIDE_END <<<
            FmpProcessCapsule (Capsule, NULL);
            Hob = GET_NEXT_HOB (Hob);
        }
        HobStart = Hob;
    } while (HobStart != NULL);
// APTIOV_OVERRIDE_START >>>
    Status = FmpReadCapsuleFromDisk ((void **) &Capsule, &Length);
    if (!EFI_ERROR (Status)) {
        SaveCapsuleImage = FALSE;
        FmpProcessCapsule (Capsule, NULL);
    }
// APTIOV_OVERRIDE_END <<<
}

/**
  This function processes the capsule

  @param[in] Capsule    Pointer to the capsule
  @param[in] FileName   Pointer to the filename associated with capsule or NULL for capsules in memory
  
**/
VOID FmpProcessCapsule(
    IN EFI_CAPSULE_HEADER *Capsule,
    IN CHAR16 *FileName
)
{
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER *FmpCapsuleHeader;
    EFI_STATUS Status;
    UINT64 *ItemOffsetPointer;
    UINT64 CapsuleEndPointer;
    UINT64 BufferSize;
    VOID *Buffer;
    UINT8 *Walker;
    UINT16 i;
    UINT16 j;
    BOOLEAN Check;
    AMI_PROCESS_CAPSULE_PROTOCOL *AmiCaps;
    
    if (AmiIsEsrtUpdateCapsule(Capsule)) {  //remove ESRT header if any
        Walker = (UINT8*) Capsule;
        Walker += Capsule->HeaderSize;
        Capsule = (EFI_CAPSULE_HEADER*) Walker;
    }
    
    if (!CompareGuid (&(Capsule->CapsuleGuid), &gEfiFmpCapsuleGuid)) { //not FMP capsule, check AMI capsule
        Status = gBS->LocateProtocol (&(Capsule->CapsuleGuid), NULL, &AmiCaps);
        if (!EFI_ERROR (Status))
            AmiCaps->ProcessCapsule (AmiCaps, Capsule, Capsule->CapsuleImageSize);
        return;
    }

    Walker = (UINT8 *)Capsule;
// APTIOV_OVERRIDE_START >>>
    if (SaveCapsuleImage) {
        FmpSaveCapsuleToDisk (Walker, Capsule->CapsuleImageSize);
    }
// APTIOV_OVERRIDE_END <<< 
    CapsuleEndPointer = (UINT64) (Walker + Capsule->CapsuleImageSize);
    Walker += Capsule->HeaderSize;              //skip capsule header
    FmpCapsuleHeader = (EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER *)Walker;
    //All Fmp offsets are FmpCapsuleHeader relative - correct end pointer
    CapsuleEndPointer -= (UINTN)FmpCapsuleHeader;
    Check = IsImageConsistant(FmpCapsuleHeader, CapsuleEndPointer);
    if(!Check)
        return;
    
    Walker = (UINT8 *)(FmpCapsuleHeader + 1);   //skip header
    ItemOffsetPointer = (UINT64 *)Walker;
    Walker += sizeof(UINT64) * (FmpCapsuleHeader->EmbeddedDriverCount + FmpCapsuleHeader->PayloadItemCount); //skip offset array
    for (i = 0; i < FmpCapsuleHeader->EmbeddedDriverCount; i++) {
        Buffer = Walker;
        BufferSize = ((i + 1) == FmpCapsuleHeader->EmbeddedDriverCount &&
                      FmpCapsuleHeader->PayloadItemCount == 0) ? CapsuleEndPointer - ItemOffsetPointer[i] :
                      ItemOffsetPointer[i + 1] - ItemOffsetPointer[i];
        FmpProcessDriver (Buffer, (UINTN) BufferSize);
        Walker += BufferSize;
    }
    
    InitFmpHandles (FALSE);
    
    for(j = 0; j < FmpCapsuleHeader->PayloadItemCount; j++) {
        i = j + FmpCapsuleHeader->EmbeddedDriverCount;
        Buffer = Walker;
        BufferSize = ((j + 1) == FmpCapsuleHeader->PayloadItemCount) ? CapsuleEndPointer - ItemOffsetPointer[i] :
                      ItemOffsetPointer[i + 1] - ItemOffsetPointer[i];
        Status = FmpProcessPayload (Buffer, (UINTN) BufferSize);
        ReportResults (Capsule, Buffer, j, Status, FileName);
        Walker += BufferSize;
    }
    
    ResetFmpHandles (FALSE);
// APTIOV_OVERRIDE_START >>>
    FmpDeleteCapsuleFromDisk ();
    DEBUG((DEBUG_INFO, "Capsule Request Cold Reboot.\n"));            
    gRT->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
// APTIOV_OVERRIDE_END <<< 
}

/**
  This function checks if capsule image is not corrupted

  @param[in] Image      Pointer to the image
  @param[in] ImageEnd   Address of image last byte
  
  @retval TRUE       Image is valid
  @retval FALSE      Image is corrupted

**/
BOOLEAN IsImageConsistant(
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
  This function executes drivers resided in the capsule

  @param[in] Buffer    Pointer to the driver address
  @param[in] Size      Driver size
  
**/
VOID FmpProcessDriver (
        IN VOID *Buffer,
        IN UINTN Size
        )
{
    EFI_STATUS Status;
    EFI_HANDLE ImageHandle;
    VOID *Driver;
    
    Driver = AllocatePool (Size);
    if (Driver == NULL)
        return;
    
    CopyMem (Driver, Buffer, Size);
    
    Status = gBS->LoadImage (FALSE, TheImageHandle, NULL, Buffer, (UINTN)Size, &ImageHandle);
    if (!EFI_ERROR(Status)) {
        Status = gBS->StartImage (ImageHandle, NULL, NULL);
    } else {
       FreePool (Driver);
    }
}

/**
  This function checks if instance of capsule and FMP matches

  @param[in] Instance   Capsule Hardware Instance
  @param[in] Info       FMP Image descriptor info
  
  @retval TRUE          Instances match
  @retval FALSE         Instances doesn't match
**/
BOOLEAN CompareHwInstance (
        IN UINT64 PayloadInstance,
        IN UINT64 FmpInstance,
        IN UINT32 DescVer
        )
{
    if (PayloadInstance == 0)      //No instance in Capsule - match all
        return TRUE;
    
    if (DescVer < 3)  //No instance in FMP - match none
        return FALSE;
    
    return (PayloadInstance == FmpInstance);
}

/**
  This function returns handle of the device for which capsule image is intended

  @param[in] ImageTypeId       Image type GUID
  
  @return Handle of the device
**/
EFI_HANDLE GetFmpHandle (
        IN OUT UINTN *Idx,
        IN EFI_GUID *ImageTypeId,
        IN UINT64 HwInstance
        )
{
    UINTN i;
    EFI_STATUS Status;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL *Fmp;
    EFI_HANDLE Result = NULL;
    BOOLEAN NoMatch = TRUE;
    
    UINTN InfoSize;
    EFI_FIRMWARE_IMAGE_DESCRIPTOR *Info;
    UINT32 DescVer;
    UINT8 DescCnt;
    UINTN DescSize;
    UINT32 PackVer;
    CHAR16 *PackName;
    
    for (i = *Idx; i < NoCurrentFmpHandles && NoMatch; i++) {
        Status = gBS->HandleProtocol(CurrentFmpHandles[i], &gEfiFirmwareManagementProtocolGuid, &Fmp);
        if (EFI_ERROR (Status))
            continue;
        
        Info = NULL;
        InfoSize = 0;
        PackName = NULL;
        Status = Fmp->GetImageInfo(Fmp, &InfoSize, Info, &DescVer, &DescCnt, &DescSize, &PackVer, &PackName);
        if (Status == EFI_BUFFER_TOO_SMALL) {
            Info = AllocatePool (InfoSize);
            if (Info == NULL)
                return NULL;
            
            Status = Fmp->GetImageInfo(Fmp, &InfoSize, Info, &DescVer, &DescCnt, &DescSize, &PackVer, &PackName);
        }
        
        if (!EFI_ERROR (Status) && 
            CompareGuid (ImageTypeId, &Info->ImageTypeId) &&
            CompareHwInstance (HwInstance, Info->HardwareInstance, DescVer)) {
                Result = CurrentFmpHandles[i];
                *Idx = i + 1;
                NoMatch = FALSE;
        }
        
        if (Info != NULL) {
            FreePool (Info);
            InfoSize = 0;
        }
        
        if (PackName != NULL)
            gBS->FreePool (PackName);
    }
    return Result;
}

/**
  This function processes payloads resided in the capsule

  @param[in] Buffer     Pointer to the payload address
  @param[in] Size       Payload size
  
  @retval EFI_SUCCESS   Payload processed successfully.
  @retval other         Some error occurs when processing payload
**/
EFI_STATUS FmpProcessPayload(
    IN VOID *Buffer,
    IN UINTN Size
)
{
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *Payload;
    EFI_STATUS Status = EFI_NOT_FOUND;
    EFI_HANDLE FmpHandle;
    UINTN Idx = 0;
    UINT64 HwInstance;
    
    Payload = (EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *)Buffer;
    HwInstance = (Payload->Version < 2) ? 0 : Payload->UpdateHardwareInstance;
    do {
        FmpHandle = GetFmpHandle (&Idx, &Payload->UpdateImageTypeId, HwInstance);
        if (FmpHandle == NULL)
            break;
    
        //relocate payload for processing
        Payload = AllocatePool (Size);
        if (Payload == NULL)
            return EFI_OUT_OF_RESOURCES;
    
        CopyMem (Payload, Buffer, Size);
        Status = SetFmpImage (FmpHandle, Payload);
        FreePool (Payload);
    } while (FmpHandle != NULL);
    
    return Status;
}

/**
  This function updates device firmware

  @param[in] FmpHandle  Handle, where firmware management protocol is installed
  @param[in] Payload    Pointer to the image with new firmware for update
  
  @retval EFI_SUCCESS   Firmware updated successfully
  @retval other         Some error occurs during update
**/
EFI_STATUS SetFmpImage(
    IN EFI_HANDLE FmpHandle,
    IN EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER *Payload
)
{
    EFI_STATUS Status;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL *Fmp;
    static EFI_GUID AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;
    static CHAR16 FailedCaption[] = L"Firmware Update failed";
    static CHAR16 Title[] = L"Flash Update Progress";
// APTIOV_OVERRIDE_START >>>
    UINTN               FmpImageHeaderSize;
// APTIOV_OVERRIDE_END <<<

    AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL *Prp;
    VOID *Image;
    VOID *VendorCode;
    CHAR16 *AbortReason;
    
    Status = gBS->HandleProtocol(FmpHandle, &gEfiFirmwareManagementProtocolGuid, &Fmp);
    if (EFI_ERROR (Status))
        return Status;
    
    Status = gBS->LocateProtocol (&AmiPostManagerProtocolGuid, NULL, &AmiPostMgr);
    Prp = (EFI_ERROR(Status)) ? &AmiFmpNullProtocol : &AmiFmpPostMgrProtocol;

// APTIOV_OVERRIDE_START >>>
#if 0
    Image = (VOID *)(Payload + 1);
#endif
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
// APTIOV_OVERRIDE_END <<<

    VendorCode = (Payload->UpdateVendorCodeSize == 0) ? NULL : (VOID *)((UINT8 *)Image + Payload->UpdateImageSize);
    AbortReason = NULL;
        
    Prp->InitScreen (Title, NULL);
        
    Status = Fmp->SetImage(Fmp,
                           Payload->UpdateImageIndex,
                           Image,
                           Payload->UpdateImageSize,
                           VendorCode,
                           Prp->ShowProgress,
                           &AbortReason);
        
    Prp->RestoreScreen ();
        
    if (EFI_ERROR(Status) && AbortReason != NULL) {
        Prp->ReportError (FailedCaption, AbortReason);
        gBS->FreePool(AbortReason);
    }

    return Status;
}
    
/**
  This function shows firmware update progress

  @param[in] Completion  Number between 1 - 100 corresponded with persentage completed
  
  @retval EFI_SUCCESS   Progress reported
**/
EFI_STATUS FmpUpdateProgress(
    IN UINTN Completion
)
{
    if(AmiPostMgr != NULL) {
        AmiPostMgr->DisplayProgress(AMI_PROGRESS_BOX_UPDATE,
                                     L"Flash Update Progress",
                                     NULL,
                                     NULL,
                                     Completion,
                                     &DisplayHandle,
                                     &OutKey);
    }
    return EFI_SUCCESS;
}

/**
  This function implement InitScreen member function of NULL instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

  @param[in] Title      Pointer to the title to show on the top of the screen
  @param[in] Message    Pointer to the message to show on the screen
  
**/
VOID AmiNullInitScreen (
        CHAR16 *Title,
        CHAR16 *Message
        )
{}

/**
  This function implement RestoreScreen member function of NULL instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

**/
VOID AmiNullRestoreScreen (
        VOID
        )
{}

/**
  This function implement ReportError member function of NULL instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

  @param[in] Title      Pointer to the title to show on the top of the screen
  @param[in] Error      Pointer to the error message to show on the screen
  
**/
VOID AmiNullReportError (
        CHAR16 *Title,
        CHAR16 *Error
        )
{}

/**
  This function implement ShowProgress member function of NULL instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

  @param[in] Completion  Number between 1 - 100 corresponded with persentage completed
  
  @retval EFI_SUCCESS   Progress reported
**/
EFI_STATUS AmiNullShowProgress (
        UINTN Completion
        )
{ return EFI_SUCCESS; }

/**
  This function implement InitScreen member function of AMI Post Manager instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

  @param[in] Title      Pointer to the title to show on the top of the screen
  @param[in] Message    Pointer to the message to show on the screen
  
**/
VOID AmiPostMgrInitScreen (
        CHAR16 *Title,
        CHAR16 *Message
        )
{
    ProgressTitle = Title;
    ProgressMessage = Message;
    
    AmiPostMgr->DisplayProgress (AMI_PROGRESS_BOX_INIT,
            ProgressTitle,
            ProgressMessage,
            NULL,
            0,
            &DisplayHandle,
            &OutKey);
}

/**
  This function implement RestoreScreen member function of AMI Post Manager instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

**/
VOID AmiPostMgrRestoreScreen (
        VOID
        )
{
    AmiPostMgr->DisplayProgress (AMI_PROGRESS_BOX_CLOSE,
            ProgressTitle,
            ProgressMessage,
            NULL,
            0,
            &DisplayHandle,
            &OutKey);
}

/**
  This function implement ReportError member function of AMI Post Manager instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

  @param[in] Title      Pointer to the title to show on the top of the screen
  @param[in] Error      Pointer to the error message to show on the screen
  
**/
VOID AmiPostMgrReportError (
        CHAR16 *Title,
        CHAR16 *Error
        )
{
    UINT8 MsgKey;
    AmiPostMgr->DisplayMsgBox(Title, Error, MSGBOX_TYPE_OK, &MsgKey);
}

/**
  This function implement ShowProgress member function of AMI Post Manager instance of AMI_FIRMWARE_MANAGEMENT_PROGRESS_PROTOCOL

  @param[in] Completion  Number between 1 - 100 corresponded with persentage completed
  
  @retval EFI_SUCCESS   Progress reported
**/
EFI_STATUS AmiPostMgrShowProgress (
        UINTN Completion
        )
{
    AmiPostMgr->DisplayProgress(AMI_PROGRESS_BOX_UPDATE,
            ProgressTitle,
            ProgressMessage,
            NULL,
            Completion,
            &DisplayHandle,
            &OutKey);
    return EFI_SUCCESS;
}


//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
