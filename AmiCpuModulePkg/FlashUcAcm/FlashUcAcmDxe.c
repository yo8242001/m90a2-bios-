//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file UcEsrtUpdateDxe.c
    Main microcode esrt update driver file.

**/

#include "FlashUcAcmDxe.h"

/**
    This function compute hash.

    @param[in]  Data       Data to hash
    @param[in]  DataSize   the size of data
    @param[out] HashValue  Hash Value

    @retval EFI_SUCCESS Return Status.

**/

EFI_STATUS 
EFIAPI
ComputeHash(
    IN      VOID        *Data,
    IN      UINTN       DataSize,
    OUT     UINT8       *HashValue
)
{
    //We don't need compute hash in this driver.
    return EFI_SUCCESS;
}

/**
  Callback function executed when the EndOfDxe event group is signaled.

  Uninstall Flash microcode acm protocol until BDS signals EndOfDxe.

  @param[in]  Event    Event whose notification function is being invoked.
  @param[out] Context  Pointer to the MTRR_SETTINGS buffer to fill in.
**/
VOID
EFIAPI
UninstallProtocolEndOfDxe (
  IN  EFI_EVENT  Event,
  OUT VOID       *Context
  )
{
    EFI_STATUS                  Status;
    AMI_FLASH_UC_ACM_PROTOCOL   *AmiFlashUcAcmProtocol;
    
    Status = gBS->LocateProtocol (&gAmiFlashUcAcmProtocolGuid, NULL, (VOID **) &AmiFlashUcAcmProtocol);
    if (EFI_ERROR(Status)) {
       ASSERT_EFI_ERROR (Status);
       return;
    }

    Status = gBS->UninstallProtocolInterface (
                  gImageHandle,
                  &gAmiFlashUcAcmProtocolGuid,
                  AmiFlashUcAcmProtocol
                  );
    ASSERT_EFI_ERROR (Status);

    //Free the protocol memory
    FreePool (AmiFlashUcAcmProtocol);
}

/**
  This function handles E3DongleReadyToBootCallback task at the ready to boot

  @param[in]  Event     The Event this notify function registered to.
  @param[in]  Context   Pointer to the context data registered to the
                        Event.
**/
VOID
EFIAPI
AcmUcReadyToBootCallback (
  IN EFI_EVENT Event,
  IN VOID      *Context
  )
{
    ResetVarInSmm();
    gBS->CloseEvent (Event);
}

/**
  Install.

  @param[in] ImageHandle  Pointer to the loaded image protocol for this driver
  @param[in] SystemTable  Pointer to the EFI System Table

  @retval EFI_SUCCESS     The driver installes/initialized correctly.

**/

EFI_STATUS
EFIAPI
FlashUcAcmDxeEntry(
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS                  Status;
    BOOLEAN                     Result;
    EFI_PHYSICAL_ADDRESS        BackUpRuntimeBuffer;
    UINTN                       AlignedBufferSize;
    UINT8                       *CommunicateBuffer = NULL;
    UINTN                       CommunicateBufferSize;
    AMI_FLASH_UC_ACM_PROTOCOL   *AmiFlashUcAcmProtocol;
    VOID                        *MicrocodePatchAddress;
    VOID                        *MicrocodeFfsAddress;
    UINTN                       MicrocodePatchRegionSize;
    UINTN                       OffsetHead, OffsetHead2;
    UINTN                       OffsetTail, OffsetTail2;
    EFI_EVENT                   Event;
    EFI_GUID                    AmiUcAcmGuid = AMI_UCACM_FMP_GUID;
    UINTN                       DataSize;
    UINT32                      Attributes;
    BOOLEAN                     McuBtGAcmCapsuleCheck;
    UINT8                       Dummy = 0;
    UINTN                       AlignedAcmSize;

    //Always delete UcAcmFmpInit, it will be created in SMM if needed.
    gRT->SetVariable (
            L"UcAcmFmpInit",
            &AmiUcAcmGuid,
            0,
            0,
            NULL
            );

    // Check microcode FMP capsule exist or not
    McuBtGAcmCapsuleCheck = GetCapsuleInMemory();
    if (!McuBtGAcmCapsuleCheck) {
        //if don't find fmp in memory, check variable second.
        DataSize = 0;
        Status = gRT->GetVariable(
                  L"UcAcmFmp",
                  &AmiUcAcmGuid,
                  &Attributes,
                  &DataSize,
                  NULL
                 );

        if (Status == EFI_BUFFER_TOO_SMALL) {
            if (DataSize == sizeof(UINT8)) {
                DEBUG ((DEBUG_INFO, "FlashUcAcmDxe: No Fmp update.\n"));
                Status = EFI_UNSUPPORTED;
            } else if (DataSize != sizeof(UCACM_HASH_DATA)){
                //Data size should only be sizeof(UINT8) or sizeof(UCACM_HASH_DATA)
                //If other size delete it and re-created it.
                gRT->SetVariable (
                            L"UcAcmFmp",
                            &AmiUcAcmGuid,
                            0,
                            0,
                            NULL
                            );

                //Create Dummy variable.
                DataSize = sizeof(UINT8);
                gRT->SetVariable (
                         L"UcAcmFmp",
                         &AmiUcAcmGuid,
                         EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                         DataSize,
                         &Dummy
                );
                DEBUG ((DEBUG_INFO, "FlashUcAcmDxe: No Fmp update1.\n"));
                Status = EFI_UNSUPPORTED;
            } else {
                //cpasule from disk
                Status = EFI_SUCCESS;
            }
        } else if (Status == EFI_NOT_FOUND) {
            //Create dummy variable.
            DataSize = sizeof(UINT8);
            gRT->SetVariable (
                     L"UcAcmFmp",
                     &AmiUcAcmGuid,
                     EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                     DataSize,
                     &Dummy
            );
            DEBUG ((DEBUG_INFO, "FlashUcAcmDxe: No Fmp update2.\n"));
            Status =  EFI_UNSUPPORTED;
        } else {
            //Should not happen
            Status =  EFI_UNSUPPORTED;
        }
        if (EFI_ERROR(Status)) {
            DEBUG ((DEBUG_INFO, "FlashUcAcmDxe: Didn't find microcode FMP image\n"));
            return EFI_SUCCESS;
        }
    }

    //For delete variable.
    Status = EfiCreateEventReadyToBootEx (
             TPL_NOTIFY,
             AcmUcReadyToBootCallback,
             NULL,
             &Event
             );
    
    ASSERT_EFI_ERROR (Status);

    // Decide how much memory need to allocate for microcode update
#if MICROCODE_SPLIT_BB_UPDATE
    Result = GetMicrocodeInformation((VOID*)FV_MICROCODE_UPDATE_BASE, &MicrocodePatchAddress, &MicrocodeFfsAddress, &MicrocodePatchRegionSize);
    if (!Result) Result = GetMicrocodeInformation((VOID*)FV_MICROCODE_BASE, &MicrocodePatchAddress, &MicrocodeFfsAddress, &MicrocodePatchRegionSize);
#else
    Result = GetMicrocodeInformation((VOID*)FV_MICROCODE_BASE, &MicrocodePatchAddress, &MicrocodeFfsAddress, &MicrocodePatchRegionSize);
#endif
    
    if (!Result) {
        DEBUG ((DEBUG_ERROR, "FlashUcAcmDxe: Fail to get Microcode Region\n"));
        return EFI_SUCCESS;
    }

    //Microcode range size.
    OffsetHead = (UINTN)MicrocodePatchAddress & (FLASH_BLOCK_SIZE - 1);
    OffsetTail = ((UINTN)MicrocodePatchAddress + MicrocodePatchRegionSize) & (FLASH_BLOCK_SIZE - 1);
    if (OffsetTail != 0) {
        OffsetTail = FLASH_BLOCK_SIZE - OffsetTail;
    }

    AlignedBufferSize = MicrocodePatchRegionSize + OffsetHead + OffsetTail;

    //Acm range size
    OffsetHead2 = (UINTN)FV_BOOT_GUARD_ACM_BASE & (FLASH_BLOCK_SIZE - 1);
    OffsetTail2 = (UINTN)(FV_BOOT_GUARD_ACM_BASE + MODIFY_ACMSIZE) & (FLASH_BLOCK_SIZE - 1);
    if (OffsetTail2 != 0) {
        OffsetTail2 = FLASH_BLOCK_SIZE - OffsetTail2;
    }
    
    AlignedAcmSize = MODIFY_ACMSIZE + OffsetHead2 + OffsetTail2;

    //Check with ACM size, chose which need more memory.
    if (AlignedBufferSize < AlignedAcmSize) {
        AlignedBufferSize = AlignedAcmSize;
    }
    
    //Allocate EfiRuntimeServicesData buffer as Smm communicate buffer.
    Status = gBS->AllocatePages (AllocateAnyPages, EfiRuntimeServicesData, EFI_SIZE_TO_PAGES (AlignedBufferSize), &BackUpRuntimeBuffer);
    if (EFI_ERROR(Status)) {
        ASSERT_EFI_ERROR (Status);
        return EFI_SUCCESS;
    }

    //SMM communicate buffer
    //Communicate buffer size
    CommunicateBufferSize  = OFFSET_OF (EFI_SMM_COMMUNICATE_HEADER, Data) + sizeof(AMI_COMMUNICATION_UC_ACM_DATA);

    //Allocate Memory for Communication buffer.   
    Status = gBS->AllocatePool( EfiRuntimeServicesData,
                                CommunicateBufferSize,
                                (VOID**)&CommunicateBuffer );
    
    if ( EFI_ERROR( Status )) {
        if (BackUpRuntimeBuffer != 0) {
            gBS->FreePages(BackUpRuntimeBuffer, EFI_SIZE_TO_PAGES (AlignedBufferSize));
        }
        return EFI_SUCCESS;
    }
    
    Status = gBS->AllocatePool( EfiBootServicesData,
                                sizeof(AMI_FLASH_UC_ACM_PROTOCOL),
                                (VOID**)&AmiFlashUcAcmProtocol );

    if ( EFI_ERROR( Status )) {
        if (BackUpRuntimeBuffer != 0) {
            gBS->FreePages(BackUpRuntimeBuffer, EFI_SIZE_TO_PAGES (AlignedBufferSize));
        }
        return EFI_SUCCESS;
    }

/*    DEBUG ((DEBUG_ERROR, "FlashUcAcmDxe: BackUpRuntimeBuffer = %x\n", BackUpRuntimeBuffer));
    DEBUG ((DEBUG_ERROR, "FlashUcAcmDxe: AlignedMicrocodeSize = %x\n", AlignedMicrocodeSize));
    DEBUG ((DEBUG_ERROR, "FlashUcAcmDxe: CommunicateBuffer = %x\n", CommunicateBuffer));
    DEBUG ((DEBUG_ERROR, "FlashUcAcmDxe: CommunicateBufferSize = %x\n", CommunicateBufferSize));*/

    ZeroMem((VOID *)(UINTN)AmiFlashUcAcmProtocol, sizeof(AMI_FLASH_UC_ACM_PROTOCOL));
    AmiFlashUcAcmProtocol->BufferAddress = BackUpRuntimeBuffer;
    AmiFlashUcAcmProtocol->BufferSize = AlignedBufferSize;
    AmiFlashUcAcmProtocol->CommunicateBufferAddress = (EFI_PHYSICAL_ADDRESS)(UINTN)CommunicateBuffer;
    AmiFlashUcAcmProtocol->CommunicateBufferSize = CommunicateBufferSize;
    
    Status = gBS->InstallProtocolInterface(
                &ImageHandle,
                &gAmiFlashUcAcmProtocolGuid,
                EFI_NATIVE_INTERFACE,
                AmiFlashUcAcmProtocol
    );
    ASSERT_EFI_ERROR (Status);
    
    Status = gBS->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  UninstallProtocolEndOfDxe,
                  NULL,
                  &gEfiEndOfDxeEventGroupGuid,
                  &Event
                  );
    ASSERT_EFI_ERROR (Status);

    return EFI_SUCCESS;
}
