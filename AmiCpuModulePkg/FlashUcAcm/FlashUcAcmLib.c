//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2021, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file FlashUcAcmLib.c
    Provide functions for updating microcode/Acm

**/

#include <Token.h>
#include <Library/FlashUcAcmLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Protocol/SmmCommunication.h>
#include <Register/Intel/Microcode.h>
#include <Library/CpuCspLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/AmiCspFlashLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

static EFI_PHYSICAL_ADDRESS  gRtBufferAddress = 0;      
static UINTN                 gRtBufferSize = 0;
static EFI_PHYSICAL_ADDRESS  gCommunicateBufferAddress = 0;
static UINTN                 gCommunicateBufferSize = 0;

/**
  This function re-set variable.

**/
VOID
EFIAPI
ResetVarInSmm(
  VOID
  )
{
    EFI_STATUS                      Status;
    EFI_GUID                        AmiUcAcmGuid = AMI_UCACM_FMP_GUID;
    UINTN                           DataSize;
    UINT32                          Attributes = 0;
    EFI_SMM_COMMUNICATE_HEADER      *CommHeader;
    AMI_COMMUNICATION_UC_ACM_DATA   *CommunicationData;
    EFI_SMM_COMMUNICATION_PROTOCOL  *SmmCommunication;

    if (gRtBufferAddress == 0 || gRtBufferSize == 0 || 
        gCommunicateBufferAddress == 0 || gCommunicateBufferSize == 0) {
        DEBUG((DEBUG_ERROR, "AmiUcAcmFmpFlashWrite - buffer not ready\n"));
        return;
    }
    
    DataSize = 0;
    Status = gRT->GetVariable(
              L"UcAcmFmp",
              &AmiUcAcmGuid,
              &Attributes,
              &DataSize,
              NULL
             );
    if (Status == EFI_BUFFER_TOO_SMALL) {
        if (DataSize == sizeof(UCACM_HASH_DATA)) {
            Status = gBS->LocateProtocol (
                           &gEfiSmmCommunicationProtocolGuid,
                           NULL,
                           (VOID **)&SmmCommunication
                           );

            if (EFI_ERROR (Status)) {
                return;
            }
            DEBUG((DEBUG_INFO, "ResetVarInSmm - call reset var\n"));
            CommHeader = (EFI_SMM_COMMUNICATE_HEADER *)gCommunicateBufferAddress;
            CopyMem (&CommHeader->HeaderGuid, &gAmiFlashUcAcmSmmHandlerGuid, sizeof(EFI_GUID));

            CommHeader->MessageLength = sizeof(AMI_COMMUNICATION_UC_ACM_DATA);

            CommunicationData = (AMI_COMMUNICATION_UC_ACM_DATA *)CommHeader->Data;
            
            //ResetVar with below var
            CommunicationData->FlashStartAddress = 0;
            CommunicationData->BufferSize = 0;
            CommunicationData->OffsetHead = 0;
            CommunicationData->FlashMode = 0xFF;

            SmmCommunication->Communicate ( SmmCommunication,
                                            (VOID *)gCommunicateBufferAddress,
                                            &gCommunicateBufferSize);
            //Clear buffer.
            SetMem ((VOID *)gCommunicateBufferAddress, gCommunicateBufferSize, 0xFF);
        }
    }
    return;
}

/**
    Perform Uc/Acm write operation dedicated for SPI update
    
    @param FlashAddress      The address of flash device to be accessed, it should align on FLASH_BLOCK_SIZE.
    @param Buffer            The pointer to the data buffer.
    @param Length            The length of data buffer in bytes,  it should align on FLASH_BLOCK_SIZE.
    @param FlashMode         Flash Mode. 1/2 = MCU/BtGAcm.
    
    @retval EFI_SUCCESS           The operation returns successfully.
    @retval EFI_UNSUPPORTED       The flash device access is unsupported.
    @retval EFI_DEVICE_ERROR      Flash fail
**/
EFI_STATUS
EFIAPI
AmiUcAcmFmpFlashWrite(
    IN EFI_PHYSICAL_ADDRESS         FlashAddress,
    IN VOID                         *Buffer,
    IN UINTN                        Length,
    IN UINT8                        FlashMode
    )
{
    EFI_PHYSICAL_ADDRESS            AlignedFlashAddress;
    UINTN                           AlignedLength;
    UINTN                           OffsetHead;
    UINTN                           OffsetTail;
    EFI_STATUS                      Status;
    EFI_SMM_COMMUNICATE_HEADER      *CommHeader;
    AMI_COMMUNICATION_UC_ACM_DATA   *CommunicationData;
    EFI_SMM_COMMUNICATION_PROTOCOL  *SmmCommunication;
    EFI_FIRMWARE_VOLUME_HEADER      *BackupFvHdr;
    EFI_GUID                        AmiUcAcmGuid = AMI_UCACM_FMP_GUID;
    UINTN                           DataSize;
    UINT64                          InitStatus;
    UINT32                          Attributes;
    
    if (gRtBufferAddress == 0 || gRtBufferSize == 0 || 
        gCommunicateBufferAddress == 0 || gCommunicateBufferSize == 0) {
        DEBUG((DEBUG_ERROR, "AmiUcAcmFmpFlashWrite - buffer not ready\n"));
        return EFI_UNSUPPORTED;
    }

    //Limit to address and size should align on FLASH_BLOCK_SIZE
    if (((FlashAddress & (FLASH_BLOCK_SIZE - 1)) != 0) || ((Length & (FLASH_BLOCK_SIZE - 1)) != 0)) {
        DEBUG((DEBUG_ERROR, "AmiUcAcmFmpFlashWrite - FlashAddress(%x) or Length(%x) is not aligned\n"));
        return EFI_UNSUPPORTED;
    }

    //If backup is corrupted, we should not update microcode or ACM.
    //because if update fail and top swap is on, system may not boot successfully.
    BackupFvHdr = (EFI_FIRMWARE_VOLUME_HEADER*)FV_DATA_BACKUP_BASE;
    if(BackupFvHdr->Signature != EFI_FVH_SIGNATURE) {
        DEBUG((DEBUG_ERROR, "AmiUcAcmFmpFlashWrite - backup corrupted\n"));
        return EFI_DEVICE_ERROR;
    }

    //Get SMM initialize status
    DataSize = sizeof(InitStatus);
    Status = gRT->GetVariable(
              L"UcAcmFmpInit",
              &AmiUcAcmGuid,
              &Attributes,
              &DataSize,
              &InitStatus
             );

    if (EFI_ERROR (Status)) {
        DEBUG((DEBUG_ERROR, "AmiUcAcmFmpFlashWrite - can't get init Status = %r\n", Status));
        return InitStatus;
    } else {
        if (InitStatus != EFI_SUCCESS) {
            DEBUG((DEBUG_ERROR, "AmiUcAcmFmpFlashWrite - init InitStatus = %016lx \n", InitStatus));
            return InitStatus;
        }
    }

    //Clear memory
    SetMem ((VOID *)gRtBufferAddress, gRtBufferSize, 0xFF);
    SetMem ((VOID *)gCommunicateBufferAddress, gCommunicateBufferSize, 0xFF);
    
    
    DEBUG((DEBUG_INFO, "AmiUcAcmFmpFlashWrite - 0x%x - 0x%x\n", (UINTN)FlashAddress, Length));
    
    //
    // Need make buffer FLASH_BLOCK_SIZE aligned to support ERASE
    //
    // [Aligned] FlashAddress Aligned]
    // |                      |                                 |
    // V                     V                                V
    // +--------------+========+------------+
    // | OffsetHeader | Length | OffsetTail |
    // +--------------+========+------------+
    // ^
    // |<-----------AlignedLength----------->
    // |
    // AlignedFlashAddress
    //
    OffsetHead = FlashAddress & (FLASH_BLOCK_SIZE - 1);
    OffsetTail = (FlashAddress + Length) & (FLASH_BLOCK_SIZE - 1);
    if (OffsetTail != 0) {
        OffsetTail = FLASH_BLOCK_SIZE - OffsetTail;
    }

    AlignedFlashAddress = FlashAddress - OffsetHead;
    AlignedLength = Length + OffsetHead + OffsetTail;

    //Check if buffer size is enough.
    if (AlignedLength > gRtBufferSize) {
        DEBUG((DEBUG_ERROR, "AmiUcAcmFmpFlashWrite - Not enough memory\n"));
        return EFI_OUT_OF_RESOURCES;
    }

    // SMI will Copy content in Header and Tail alignment area 
    // Only need to copy microcode
    CopyMem((UINT8 *)gRtBufferAddress + OffsetHead, Buffer, Length);
    
    Status = gBS->LocateProtocol (
                   &gEfiSmmCommunicationProtocolGuid,
                   NULL,
                   (VOID **)&SmmCommunication
                   );

    if (EFI_ERROR (Status)) {
        return Status;
    }
    
    CommHeader = (EFI_SMM_COMMUNICATE_HEADER *)gCommunicateBufferAddress;

    CopyMem (&CommHeader->HeaderGuid, &gAmiFlashUcAcmSmmHandlerGuid, sizeof(EFI_GUID));

    CommHeader->MessageLength = sizeof(AMI_COMMUNICATION_UC_ACM_DATA);

    CommunicationData = (AMI_COMMUNICATION_UC_ACM_DATA *)CommHeader->Data;
    
    CommunicationData->FlashStartAddress = AlignedFlashAddress;
    CommunicationData->BufferSize = AlignedLength;
    CommunicationData->OffsetHead = OffsetHead;

    //Flash
    CommunicationData->FlashMode = FlashMode;
    //Enable top swap before update microcode
    SetTopSwap(TRUE);
    SmmCommunication->Communicate ( SmmCommunication,
                                    (VOID *)gCommunicateBufferAddress,
                                    &gCommunicateBufferSize);
    //Disable top swap
    SetTopSwap(FALSE);

    if (CompareMem ((VOID*)(UINTN)AlignedFlashAddress,(VOID*)(UINTN) gRtBufferAddress, AlignedLength) != 0) {
        Status = EFI_DEVICE_ERROR;
    }

    //Clear memory
    SetMem ((VOID *)gRtBufferAddress, gRtBufferSize, 0xFF);
    SetMem ((VOID *)gCommunicateBufferAddress, gCommunicateBufferSize, 0xFF);

    //Always reset variable
    ResetVarInSmm();

    return Status;
}

/**
    This function gets registered as a callback to perform
  
    @param[in]  Event     - A pointer to the Event that triggered the callback.
    @param[in]  Context   - A pointer to private data registered with the callback function.
**/
VOID
EFIAPI
FlashMicrocodeInitCallback (
    IN EFI_EVENT    Event,
    IN VOID         *Context
    )
{
    EFI_STATUS                      Status;
    AMI_FLASH_UC_ACM_PROTOCOL       *AmiFlashUcAcmProtocol;

    Status = gBS->LocateProtocol (&gAmiFlashUcAcmProtocolGuid, NULL, (VOID **) &AmiFlashUcAcmProtocol);
    if ( EFI_ERROR( Status )) {
        return ;
    }

    gRtBufferAddress = AmiFlashUcAcmProtocol->BufferAddress;
    gRtBufferSize = AmiFlashUcAcmProtocol->BufferSize;
    gCommunicateBufferAddress = AmiFlashUcAcmProtocol->CommunicateBufferAddress;
    gCommunicateBufferSize = AmiFlashUcAcmProtocol->CommunicateBufferSize;

    if (Event != NULL) {
        gBS->CloseEvent (Event);
    }
}

/**
    The constructor function.
    
    @param[in]  ImageHandle   The firmware allocated handle for the EFI image.
    @param[in]  SystemTable   A pointer to the EFI System Table.
    
    @retval EFI_SUCCESS   The constructor successfully .
**/
EFI_STATUS
EFIAPI
FlashUcAcmLibConstructor (
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
    )
{
    EFI_STATUS                      Status;
    AMI_FLASH_UC_ACM_PROTOCOL       *AmiFlashUcAcmProtocol;
   
    Status = gBS->LocateProtocol (&gAmiFlashUcAcmProtocolGuid, NULL, (VOID **) &AmiFlashUcAcmProtocol);
    if ( !EFI_ERROR( Status )) {
        FlashMicrocodeInitCallback(NULL, NULL);
    } else {
        EFI_EVENT   CallbackEvent;
        VOID       *Registration;

        Status = gBS->CreateEvent (
                           EVT_NOTIFY_SIGNAL,
                           TPL_CALLBACK,
                           FlashMicrocodeInitCallback,
                           NULL,
                           &CallbackEvent
                           );
        ASSERT_EFI_ERROR (Status);

        Status = gBS->RegisterProtocolNotify (
                           &gAmiFlashUcAcmProtocolGuid,
                           CallbackEvent,
                           &Registration
                           );
        ASSERT_EFI_ERROR (Status);
    }
    
    
    return EFI_SUCCESS;
}
