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

/** @file StTpmUpFwPort.c
    C Source file of the TPM FMP for ST TPM Device Update
**/
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Token.h>
#include <Protocol/FirmwareManagement.h>
#include <Protocol/AdapterInformation.h>
#include "../TpmUpdFwUpdInfo.h"
#include "../Tpm12CommandLib.h"
#include "../Tpm20.h"
#include "../Tpm12.h"
#include "../Tpm20CommandLib.h"
#include "../OemEfiAdpInfo.h"
#include "Tpm20AuxLib.h"

#define ST_ALREADY_IMPLEMENT_CHECK_IMAGE    1
#define ST_CO_WORK_DEBUG                    0

/**
 * Function for Identify the current platform is ST TPM
 *
 * @retval EFI_SUCCESS          Identify the ST TPM Chip
 */
EFI_STATUS EFIAPI IsStChip( )
{
    EFI_STATUS  Status;
    UINT32      Size;
    VOID        *DummyProtocol;

    Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, &DummyProtocol);
    // TPM1.2
    if( !EFI_ERROR(Status) )
    {
        TPM_CAP_VERSION_INFO* Version;
        UINT8 Send12[18] = {0x00,0xc1,0x00,0x00,0x00,0x12,0x00,0x00,0x00,0x65,0x00,0x00,0x00,0x1a,0x00,0x00,0x00,0x00};
        UINT8 Recv[0x100];

        Size = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_CAP_VERSION capability) command to Nuvoton's TPM1.2
        Status =  TpmTisSubmitCommand( sizeof(Send12), Send12, &Size, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        Version = (TPM_CAP_VERSION_INFO*)&Recv[14];

        DEBUG(( DEBUG_INFO, "[%d]: TPM 1.2 tpmVerdorID[%x]\n", __LINE__, *(UINT32*)Version->tpmVendorID ));

        if( 0x204d5453 == *(UINT32*)Version->tpmVendorID )
            return EFI_SUCCESS;

        return EFI_NOT_FOUND;
    }

    // TPM2.0
    Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
    if( !EFI_ERROR(Status) )
    {
        UINT8 Send20TpmVender[22] = {0x80,0x01,0x00,0x00,0x00,0x16,0x00,0x00,0x01,0x7a,0x00,0x00,0x00,0x06,0x00,0x00,0x01,0x05,0x00,0x00,0x00,0x01};
        UINT8 Recv[0x100];

        Size = sizeof(Recv);
        Status =  TpmTisSubmitCommand(sizeof(Send20TpmVender), Send20TpmVender, &Size, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        if( 0x204d5453 == *(UINT32*)(Recv + 23))
        {
            return EFI_SUCCESS;
        }

        return EFI_NOT_FOUND;
    }

    // Check the TIS HW VID
    // STM Vender?
    if( 0x104A == *(UINT16*)((UINTN)0xfed40f00) )
    {
        return EFI_SUCCESS;
    }

    return EFI_DEVICE_ERROR;
}

/**
 * The function get the Tpm Version for ESRT Report
 *
 * @param   ShortVersion            Return the current TPM device version for ESRT Table
 *
 * @retval  EFI_SUCCESS             Function Success.
 * @retval  EFI_DEVICE_ERROR        TPM communication fail.
 * @retval  others                  Status of function { TpmTisSubmitCommand() }
 */
EFI_STATUS EFIAPI GetStTpmVersion(
    UINT32     *ShortVersion
)
{
    EFI_STATUS  Status;
    UINT32      TmpVal;
    VOID        *DummyProtocol;

    Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, &DummyProtocol);
    // TPM1.2
    if( !EFI_ERROR(Status) )
    {
        TPM_CAP_VERSION_INFO* Version;
        UINT8   Send12[18] = {
                    0x00,0xc1,
                    0x00,0x00,0x00,0x12,
                    0x00,0x00,0x00,0x65,
                    0x00,0x00,0x00,0x1a,
                    0x00,0x00,0x00,0x00};
        UINT8   Recv[0x100];

        TmpVal = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_CAP_VERSION capability) command to TPM1.2
        Status =  TpmTisSubmitCommand( sizeof(Send12), Send12, &TmpVal, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        Version = (TPM_CAP_VERSION_INFO*)&Recv[14];

        // Set the FW version (including the vendor specific)
        ((UINT16*)ShortVersion)[0] = SwapBytes16(((UINT16*)&Version->vendorSpecific)[0]);  // Vendor Specific
        ((UINT16*)ShortVersion)[1] = SwapBytes16(((UINT16*)&Version->version)[1]);         // Rev Major and Rev Minor

        return EFI_SUCCESS;
    }

    // TPM2.0
    Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
    if( !EFI_ERROR(Status) )
    {
        UINT8   Send20_0[22] = {
                    0x80,0x01,
                    0x00,0x00,0x00,0x16,
                    0x00,0x00,0x01,0x7a,
                    0x00,0x00,0x00,0x06,
                    0x00,0x00,0x01,0x0b,
                    0x00,0x00,0x00,0x01};
        UINT8   Recv[0x40];

        TmpVal = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_PT_VERSION_1) command to TPM2.0
        Status =  TpmTisSubmitCommand(sizeof(Send20_0), Send20_0, &TmpVal, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        // Just use the TPM_PT_VERSION_1, Confirm with ST TPM Vender
        *ShortVersion = SwapBytes32(*(UINT32*)(Recv+23));

        return EFI_SUCCESS;
    }

    return EFI_DEVICE_ERROR;
}

/**
 * The function that implement the ST TPM Firmware Update process
 * This function that OEM/Customer can add their device FMP update
 *
 * @param ImageBuf                          Pointer of Setup file browser choose file data buffer
 * @param ImageSize                         File data buffer size
 * @param LoadIntBindFmpDrv                 The flag, it indicate load the internal FMP UEFI driver.
 *
 * @retval EFI_SUCCESS                      Function Success.
 * @retval others                           Status of function { IsStChip(), LocateHandleBuffer(), {EFI_FIRMWARE_MANAGEMENT_PROTOCOL}, ShowSetupMsgBox() }
 */
EFI_STATUS EFIAPI SetStTpmFwUpdProc( UINT8* ImageBuf, UINTN ImageSize, BOOLEAN LoadIntBindFmpDrv  )
{
    EFI_STATUS                          Status;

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
    UINTN                               HandleNum, Index;
    EFI_HANDLE                          *FmpHandleBuffer = NULL;
    UINT32                              CheckImgFlag = (UINT32)-1;
    VOID                                *DummyProtocol = NULL;
    static BOOLEAN                      TpmFmpDrvInit = FALSE;
    CHAR16                              *MsgStr = NULL;
    UINTN                               MsgStrBufSize = 0;
    UINT8                               MsgBoxSel;
    BOOLEAN                             IsTpm12 = FALSE;
    VOID                                *VendorCode = NULL;

    DEBUG(( DEBUG_INFO, "[%d]: Enter SetStTpmFwUpdProc(...)\n", __LINE__));

    Status = IsStChip();
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: It is not the ST TPM Chip\n", __LINE__));
        return EFI_NOT_FOUND;
    }

    do
    {
        MsgStr = GetMsgStrBuf();
        MsgStrBufSize = GetMsgStrBufSize();

        // Load the TPM FMP UEFI Driver >>
        if( FALSE == TpmFmpDrvInit && TRUE == LoadIntBindFmpDrv )
        {
            EFI_GUID                        FmpFfsGuid = ST_FMP_DRIVER_FFS_GUID;
            EFI_GUID                        Fmp2FfsGuid = ST_FMP_DRIVER2_FFS_GUID;
            EFI_GUID                        Fmp3FfsGuid = ST_FMP_DRIVER3_FFS_GUID;

            Status = LoadUefiDriverByGuid( &FmpFfsGuid );
            DEBUG(( DEBUG_INFO, "  [%d]: LoadUefiDriverByGuid(FMP_DRIVER_FFS_GUID) - %r\n", __LINE__, Status ));
            if (EFI_ERROR(Status)) {
//                BufSPrint( ErrStr, L"[%d]: Fail to LoadImage/StartImage FMP FFS ErrCode[0x%x]\n\r", __LINE__, Status );
//                ErrMsg = ErrStr;
//              break;
            }

            Status = LoadUefiDriverByGuid( &Fmp2FfsGuid );
            DEBUG(( DEBUG_INFO, "  [%d]: LoadUefiDriverByGuid(ST_FMP_DRIVER2_FFS_GUID) - %r\n", __LINE__, Status ));
            if (EFI_ERROR(Status)) {
//                BufSPrint( ErrStr, L"[%d]: Fail to LoadImage/StartImage FMP FFS ErrCode[0x%x]\n\r", __LINE__, Status );
//                ErrMsg = ErrStr;
//              break;
            }

            Status = LoadUefiDriverByGuid( &Fmp3FfsGuid );
            DEBUG(( DEBUG_INFO, "  [%d]: LoadUefiDriverByGuid(ST_FMP_DRIVER3_FFS_GUID) - %r\n", __LINE__, Status ));
            if (EFI_ERROR(Status)) {
//                BufSPrint( ErrStr, L"[%d]: Fail to LoadImage/StartImage FMP FFS ErrCode[0x%x]\n\r", __LINE__, Status );
//                ErrMsg = ErrStr;
//              break;
            }

            TpmFmpDrvInit = TRUE;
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
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Did not Locate any FMP protocol, ErrCode[0x%x]\n\r", __LINE__, Status );
            break;
        }
#if ST_CO_WORK_DEBUG
        {
            // Debug for CheckImage
            DEBUG(( DEBUG_INFO, "ImageDump:"));
            PrintBufMixChar( ImageSize, (UINT8*)ImageBuf );
            DEBUG(( DEBUG_INFO, "Current Fmp Handle Count[0x%x]\n", HandleNum));
        }
#endif
        for( Index=0; Index<HandleNum; ++Index)
        {
#if ST_CO_WORK_DEBUG
            UINT8       FixForCheckImage_1;
            FixForCheckImage_1 = ImageBuf[1];
#endif
            Status = gBS->HandleProtocol (
                            FmpHandleBuffer[Index],
                            &Fmpguid,
                            (VOID*)&FmpProtocol );
            if( EFI_ERROR(Status) )
                continue;

#if ST_ALREADY_IMPLEMENT_CHECK_IMAGE
#if ST_CO_WORK_DEBUG
            if( FixForCheckImage_1 <= 29 )
                ImageBuf[1] = 30;
#endif
            Status = FmpProtocol->CheckImage(
                                                FmpProtocol,
                                                1,
                                                ImageBuf,
                                                ImageSize,
                                                &CheckImgFlag);
#if ST_CO_WORK_DEBUG
            ImageBuf[1] = FixForCheckImage_1;
#endif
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
#else
            // For ST chip, did not implement the check Image.
            break;
#endif
        }

        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Did not find suitable FMP Protocol\nOr the binary is not match - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"Did not find suitable FMP Protocol\n\rOr the binary is not match\n\r" );
            break;
        }

        // Obtain size required for image info structure
        ImageInfoSize = 0;
        Status = FmpProtocol->GetImageInfo(FmpProtocol, &ImageInfoSize, NULL, NULL, NULL, NULL, NULL, NULL);
        if( EFI_BUFFER_TOO_SMALL != Status )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Warning. Failed to get require image info structure Size - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Failed to get require image info structure Size, ErrCode[0x%x]\n\r", __LINE__, Status );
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
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Failed to allocate memory, ErrCode[0x%x]\n\r", __LINE__, Status );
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
    //        ASSERT( !EFI_ERROR(Status) );
            // Here we comment the return, it is because that we still have the chance to flash second.
    //        return;
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"Fail on FmpProtocol->GetImageInfo(...), ErrCode[0x%x]\n\rIt might be TPM recovery\n\rKeep Process?\n\r", __LINE__, Status );
            Status = ShowSetupMsgBox( MsgStr, &MsgBoxSel );
            if( !EFI_ERROR(Status) )
            {
                // 0: Yes/OK, 1:No/Cancel
                if( MsgBoxSel )
                {
                    DEBUG(( DEBUG_ERROR, "[%d]: User Abort\n", __LINE__));
                    UnicodeSPrint( MsgStr, MsgStrBufSize, L"User Abort\n\r", __LINE__ );
                    Status = EFI_ABORTED;
                    break;
                }
            }
//            break;
        }
        else
        {

            DEBUG(( DEBUG_INFO, "    ImageInfoSize              [%08x]\n", ImageInfoSize));
            DEBUG(( DEBUG_INFO, "    ImageInfo:"));

            PrintBufMixChar( ImageInfoSize, (UINT8*)ImageInfo );
            DEBUG(( DEBUG_INFO, "  ImageIndex                   [%08x]\n", (UINTN)ImageInfo->ImageIndex ));
            DEBUG(( DEBUG_INFO, "  ImageId                      [%08x]\n", (UINTN)ImageInfo->ImageId ));
            DEBUG(( DEBUG_INFO, "  ImageTypeId [%g]\n", &ImageInfo->ImageTypeId ));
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

        // Send TPM 1.2 Command
        Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, &DummyProtocol);
        if( !EFI_ERROR(Status) )
        {
            BOOLEAN     Tpm12OwnerCap = FALSE;

            IsTpm12 = TRUE;

            Status = CheckTpmOwnership(&Tpm12OwnerCap);
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM 1.2 CheckTpmOwnership() - %r\n", __LINE__, Status));
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. TPM 1.2 CheckTpmOwnership(), ErrCode[0x%x]\n\r", __LINE__, Status );
                break;
            }

            if( TRUE == Tpm12OwnerCap )
            {
                Status = Tpm_ForceClear();
                DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM 1.2 Tpm_ForceClear() - %r\n", __LINE__, Status));
            }

            Status = SetDefferedPP();
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM 1.2 SetDefferedPP() - %r\n", __LINE__, Status));
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. TPM 1.2 SetDefferedPP(), ErrCode[0x%x]\n\r", __LINE__, Status );
                break;
            }
        }

        // Send TPM 2.0 Command
        Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
        if( !EFI_ERROR(Status) )
        {
            IsTpm12 = FALSE;
            Status = Tpm20ResetEmptyPlatformAuth();
            if( EFI_ERROR(Status) )
            {
//#if ST_TPM_FW_UPD_POLICY_CODE == TPM_CC_HierarchyChangeAuth
                DEBUG(( DEBUG_ERROR, "[%d]: Err Tpm20ResetEmptyPlatformAuth(...) - %r\n", __LINE__, Status));
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Tpm20ResetEmptyPlatformAuth(...), ErrCode[0x%x]\n\r", __LINE__, Status );
                break;
//#else
            /*
             * Once ST have support the Policy Handle with PolicyCommand Code for ST Policy.
             * It will be more safety with authenticate second level by TPM Vender
             * Please check the IfxTpmUpdFwPort.c , calling function "GetRtTpmFwUpdPolicyHndl(...)"
             *
             * */
//             #error please porting ST support policy part code.
//#endif
            }
        }

        DEBUG(( DEBUG_INFO, "\n[%d]: Check TPM Update Image Info:", __LINE__));
        PrintBufMixChar( 0x100, (UINT8*)ImageBuf );
        DEBUG(( DEBUG_INFO, "    Actuall Size [%x]\n", ImageSize));
#if defined (Sha1CheckSum_Support) && Sha1CheckSum_Support == 1
        {
            UINT8       Digest[20];

            sha1_vector( 1, (UINT8**)&ImageBuf, &ImageSize, &Digest[0] );
            DEBUG(( DEBUG_INFO, "  Check Image Digest:"));
            PrintBufMixChar( sizeof(Digest), &Digest[0] );
        }
#endif
        UnicodeSPrint( MsgStr, MsgStrBufSize, L"Are you sure want to %s.\n\rAll TPM data will be cleared\n\rFor Security vulnerability or more information please check the user manual", L"flash TPM FW" );
        Status = ShowSetupMsgBox( MsgStr, &MsgBoxSel);
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Prompt Yes/No Message Box[0x%x]\n", __LINE__, Status));
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Prompt Yes/No Message Box[0x%x]\n\r", __LINE__, Status );
            break;
        }

        // 0: Yes/OK, 1:No/Cancel
        if( MsgBoxSel )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: User Abort\n", __LINE__));
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"User Abort\n\r", __LINE__ );
            Status = EFI_ABORTED;
            break;
        }

        // Set Tpm Fw Upgarde Mode.
        Status = SetTpmFwUpdMode( TRUE, NULL );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. SetTpmFwUpdMode. - %r\n", __LINE__, Status));
        }

        Status = FmpProtocol->SetImage(
                    FmpProtocol,
                    ImageInfo->ImageIndex,
                    ImageBuf,
                    ImageSize,
                    VendorCode,
                    &ShowUpdateProgressCallBack,
                    &StrAbortReason
                );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. SetImage. - %r\n", __LINE__, Status));
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. SetImage., ErrCode[0x%x]\n\r", __LINE__, Status );

            if( NULL != StrAbortReason)
            {
                DEBUG(( DEBUG_ERROR, "[%d]: FMP Inner AbortReason - %S\n", __LINE__, StrAbortReason));
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"FMP inner abort reason - %s \n\r", StrAbortReason );
            }

            break;
        }
        else
        {
            DEBUG(( DEBUG_INFO, "[%d]: SetImage. - %r\n", __LINE__, Status));
        }

        DEBUG(( DEBUG_INFO, "[%d]: TPM Update Success.\n", __LINE__ ));
        ShowSetupMsgBox( L"TPM Update Success.\n\r", NULL);

        Status = FinishTpmFwUpdMode();
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: FinishTpmFwUpdMode(...). - %r\n", __LINE__, Status ));
        }

        // Here, defer the Reset System, it should be execute by caller.
//            Status = FmpResetSystem( EfiResetCold );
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

    if( EFI_ERROR (Status) )
    {
        ShowSetupMsgBox( MsgStr, NULL );
    }

    if( EFI_ERROR(FinishTpmFwUpdMode()) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: FinishTpmFwUpdMode(...). - %r\n", __LINE__, Status ));
    }

//    if( Tpm20PolicyHandle )
//    {

//    }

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
