//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file GuncFmpUpdFw.c
    C Source file of the Customer or Generic FMP Device Update
**/

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Token.h>
#include <Protocol/FirmwareManagement.h>
#include "../EzFmpFwUpdateAux.h"


/**
 * Process the Generic FMP Update buffer.
 *
 * @param   ImageBuf                Pointer to update image buffer
 * @param   ImageSize               Image buffer size
 * @param   LoadIntBindFmpDrv       The flag, it indicate load the internal FMP UEFI driver.
 *
 * @retval  EFI_SUCCESS             Function Success.
 * @retval  others                  Status of function { LocateHandleBuffer(), HandleProtocol(), {EFI_FIRMWARE_MANAGEMENT_PROTOCOL}, ShowSetupMsgBox() }
 */
EFI_STATUS
EFIAPI
SetOemFmpFwUpdProc( UINT8* ImageBuf, UINTN ImageSize, BOOLEAN LoadIntBindFmpDrv  )
{
    EFI_STATUS                          Status = EFI_SUCCESS;

    EFI_GUID                            Fmpguid = EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GUID;
    EFI_FIRMWARE_IMAGE_DESCRIPTOR       *ImageInfo = NULL;
    UINTN                               ImageInfoSize = 0;
    UINT32                              DescriptorVersion = 0;
    UINT8                               DescriptorCount = 0;
    UINTN                               DescriptorSize = 0;
    UINT32                              PackageVersion = 0;
    CHAR16                              *PackageVersionName = NULL;
    CHAR16                              *StrAbortReason = NULL;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *FmpProtocol = NULL;
    UINTN                               HandleNum, nIndex;
    EFI_HANDLE                          *FmpHandleBuffer = NULL;
    UINT32                              CheckImgFlag = (UINT32)-1;
    static BOOLEAN                      FmpDrvInit = FALSE;
    UINT8                               MsgBoxSel;


    DEBUG(( DEBUG_INFO, "[%d]: Enter SetOemFmpFwUpdProc(...)\n", __LINE__));

    do
    {
        // Load the TPM FMP UEFI Driver >>
        if( FALSE == FmpDrvInit && TRUE == LoadIntBindFmpDrv )
        {
            // TODO: Oem Porting, for OEM, porting it.
#if 0
            EFI_GUID                        OemFfsGuid = OEM_FMP_DRIVER_FFS_GUID;


            Status = LoadUefiDriverByGuid( &OemFfsGuid );
            DEBUG(( DEBUG_INFO, "  [%d]: LoadDriverByGuid(FMP_DRIVER_FFS_GUID) - %r\n", __LINE__, Status ));
            if (EFI_ERROR(Status)) {
//                BufSPrint( ErrStr, L"[%d]: Fail to LoadImage/StartImage FMP FFS ErrCode[0x%x]\n\r", __LINE__, Status );
//                ErrMsg = ErrStr;
//              break;
            }
#endif
            FmpDrvInit = TRUE;

        }
        // << Finisth Load the TPM FMP UEFI Driver.

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &Fmpguid,
                                NULL,
                                &HandleNum,
                                &FmpHandleBuffer  );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Did not Locate any FMP protocol  - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            break;
        }

        for( nIndex=0; nIndex<HandleNum; ++nIndex)
        {
            Status = gBS->HandleProtocol (
                            FmpHandleBuffer[nIndex],
                            &Fmpguid,
                            (VOID*)&FmpProtocol );
            if( EFI_ERROR(Status) )
                continue;

            Status = FmpProtocol->CheckImage(
                                                FmpProtocol,
                                                1,
                                                ImageBuf,
                                                ImageSize,
                                                &CheckImgFlag);
            DEBUG(( DEBUG_INFO, "[%d]: FmpProtocol->CheckImage(...), CheckImgFlag[%x] - %r\n", __LINE__, CheckImgFlag, Status));
            if( !EFI_ERROR(Status) )
            {
                // Find the actual FmpProtocol instance, Check the firmware update flag
                if ((CheckImgFlag & IMAGE_UPDATABLE_VALID) != IMAGE_UPDATABLE_VALID)
                {
                    // If did not found the Image Update available, find the next.
                    Status = EFI_NOT_FOUND;
                    continue;
                }

                // Success.
                break;
            }
            else
            {
                // Find the next FmpProtocol to check the capsule update.
            }
        }

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Did not find suitable FMP Protocol\nOr the binary is not match - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            break;
        }


        // Obtain size required for image info structure
        ImageInfoSize = 0;
        Status = FmpProtocol->GetImageInfo(FmpProtocol, &ImageInfoSize, NULL, NULL, NULL, NULL, NULL, NULL);
        if( EFI_BUFFER_TOO_SMALL != Status )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Failed to get require image info structure Size - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            break;
        }

        DEBUG(( DEBUG_INFO, "[%d]: Allocate require image info structure, Size: 0x%x\n", __LINE__, ImageInfoSize));
        Status = gBS->AllocatePages(
                                        AllocateAnyPages,
                                        EfiBootServicesData,
                                        EFI_SIZE_TO_PAGES(ImageInfoSize) ,
                                        (EFI_PHYSICAL_ADDRESS*)&ImageInfo );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Failed to allocate memory, Size : %x - %r\n", __LINE__, ImageInfoSize, Status));
            ASSERT_EFI_ERROR(Status);
            break;
        }

        gBS->SetMem(ImageInfo, ImageInfoSize, 0);

        Status = FmpProtocol->GetImageInfo(
                    FmpProtocol,
                    &ImageInfoSize,
                    ImageInfo,
                    &DescriptorVersion,
                    &DescriptorCount,
                    &DescriptorSize,
                    &PackageVersion,
                    &PackageVersionName
                );

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Fail on FmpProtocol->GetImageInfo - %r\n", __LINE__, Status));
//            ASSERT( !EFI_ERROR(Status) );
            // Here we comment the return, it is because that we still have the chance to flash second.
//            return;
            break;
        }
        else
        {

            DEBUG(( DEBUG_INFO, "    ImageInfoSize              [%08x]\n", ImageInfoSize));
            DEBUG(( DEBUG_INFO, "    ImageInfo:"));

//            PrintBufMixChar( ImageInfoSize, (UINT8*)ImageInfo );
            DEBUG(( DEBUG_INFO, "  ImageIndex                   [%08x]\n", (UINTN)ImageInfo->ImageIndex ));
            DEBUG(( DEBUG_INFO, "  ImageId                      [%08x]\n", (UINTN)ImageInfo->ImageId ));
            DEBUG(( DEBUG_INFO, "  ImageIdName - %S\n", ImageInfo->ImageIdName ));
            DEBUG(( DEBUG_INFO, "  Version                      [%08x]\n", (UINTN)ImageInfo->Version ));
            DEBUG(( DEBUG_INFO, "  VersionName - %S\n", ImageInfo->VersionName ));
            DEBUG(( DEBUG_INFO, "  Size                         [%08x]\n", (UINTN)ImageInfo->Size ));
            DEBUG(( DEBUG_INFO, "  AttributesSupported          [%08x]\n", (UINTN)ImageInfo->AttributesSupported ));
            DEBUG(( DEBUG_INFO, "  AttributesSetting            [%08x]\n", (UINTN)ImageInfo->AttributesSetting ));
            DEBUG(( DEBUG_INFO, "  Compatibilities              [%08x]\n", (UINTN)ImageInfo->Compatibilities ));
            DEBUG(( DEBUG_INFO, "  LowestSupportedImageVersion  [%08x]\n", (UINTN)ImageInfo->LowestSupportedImageVersion ));

            DEBUG(( DEBUG_INFO, "    DescriptorVersion          [%08x]\n", DescriptorVersion));
            DEBUG(( DEBUG_INFO, "    DescriptorCount            [%08x]\n", DescriptorCount));
            DEBUG(( DEBUG_INFO, "    DescriptorSize             [%08x]\n", DescriptorSize));
            DEBUG(( DEBUG_INFO, "    PackageVersion             [%08x]\n", PackageVersion));
            DEBUG(( DEBUG_INFO, "    PackageVersionName: %S\n", PackageVersionName));

            if( NULL != PackageVersionName)
            {
                gBS->FreePool( PackageVersionName );
                PackageVersionName = NULL;
            }
        }
#if defined (Sha1CheckSum_Support) && Sha1CheckSum_Support == 1
        DEBUG(( DEBUG_INFO, "\n[%d]: Check Update Image Info:", __LINE__));
        PrintBufMixChar( 0x100, (UINT8*)ImageBuf );
        DEBUG(( DEBUG_INFO, "    Actuall Size [%x]\n", ImageSize));
        {
            UINT8       digest[20];
            void sha1_vector(UINTN num_elem, const UINT8 *addr[], const UINTN *len,
                     UINT8 *mac);

            sha1_vector( 1, (UINT8**)&ImageBuf, &ImageSize, &digest[0] );
            DEBUG(( DEBUG_INFO, "  Check Image Digest:"));
            PrintBufMixChar( sizeof(digest), &digest[0] );
        }
#endif

        Status = ShowSetupMsgBox(
                    L"Are you sure want to process firmware update?\n\r",
                    &MsgBoxSel);

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Prompt Yes/No Message Box[0x%x]\n", __LINE__, Status));
            break;
        }

        // 0: Yes/OK, 1:No/Cancel
        if( MsgBoxSel )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: User Abort\n", __LINE__));
            Status = EFI_ABORTED;
            break;
        }
        Status = FmpProtocol->SetImage(
                    FmpProtocol,
                    1,
                    ImageBuf,
                    ImageSize,
                    NULL,
                    &ShowUpdateProgressCallBack,
                    &StrAbortReason
                );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. SetImage. - %r\n", __LINE__, Status));

            if( NULL != StrAbortReason)
            {
                DEBUG(( DEBUG_ERROR, "[%d]: SetImage AbortReason - %S\n", __LINE__, StrAbortReason));
            }
            break;
        }
        else
        {
            DEBUG(( DEBUG_INFO, "[%d]: SetImage. - %r\n", __LINE__, Status));
        }

        DEBUG(( DEBUG_INFO, "[%d]: FMP Update Success.\n", __LINE__ ));
        ShowSetupMsgBox( L"FMP Update Success\n\r", NULL);
        if (ImageInfo->AttributesSetting & IMAGE_ATTRIBUTE_RESET_REQUIRED)
        {
            gRT->ResetSystem(EfiResetCold, EFI_SUCCESS, 0, NULL);
        }

    }while(0);

    if( NULL != FmpHandleBuffer )
    {
        gBS->FreePool( FmpHandleBuffer );
        FmpHandleBuffer = NULL;
    }
	
    if( NULL != ImageInfo )
    {
        gBS->FreePages((EFI_PHYSICAL_ADDRESS)ImageInfo, EFI_SIZE_TO_PAGES(ImageInfoSize));
        ImageInfo = NULL;
    }

    return Status;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
