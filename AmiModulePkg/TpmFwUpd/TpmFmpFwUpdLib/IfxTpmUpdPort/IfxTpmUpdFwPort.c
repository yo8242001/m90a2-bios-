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

/** @file IfxTpmUpdFwProc.c
    C Source file of the TPM FMP for Infineon TPM Device Update
**/

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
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

UINT32                          gTpm20PolicyHandle = 0;

/**
 * The function get Infineon Remain update count
 *
 * @param   Count                   Return the current remain update count
 *
 * @retval  EFI_SUCCESS             Function Success.
 * @retval  others                  Status of function { TpmTisSubmitCommand() }
 */
EFI_STATUS EFIAPI IfxGetRemainUpdate (
    UINTN *Count
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT32          Size;
    VOID            *DummyProtocol;

    do
    {
        Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, &DummyProtocol);
        if( !EFI_ERROR(Status) )
        {
            UINT8 Send12[0x0D] = { 0x00, 0xC1, 0x00, 0x00, 0x00, 0x0D, 0x00, 0x00, 0x00, 0xAA, 0x11, 0x00, 0x00 };
            UINT8 Recv[0x100];

            Size = sizeof(Recv);
            Status =  TpmTisSubmitCommand( sizeof(Send12), Send12, &Size, Recv );
            if (Status != EFI_SUCCESS)
            {
                break;
            }

            *Count = (UINTN)Recv[0x75];
            break;
        }

        Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
        if( !EFI_ERROR(Status) )
        {
            UINT8 send20[0x16] = {
                                    0x80, 0x01, 0x00, 0x00, 0x00, 0x16, 0x00, 0x00, 0x01, 0x7A, 0x00, 0x00, 0x01, 0x00, 0x80, 0x00,
                                    0x00, 0x01, 0x00, 0x00, 0x00, 0x01
                                    };
            UINT8 Recv[0x100];

            Size = sizeof(Recv);
            Status =  TpmTisSubmitCommand( sizeof(send20), send20, &Size, Recv );
            if (Status != EFI_SUCCESS)
            {
                break;
            }

            *Count = (UINTN)Recv[0x7E];
            break;
        }
    } while( FALSE );

    return Status;
}

/**
 * Function for Identify the current platform is Infineon TPM
 *
 * @retval EFI_SUCCESS          Identify the Infineon TPM Chip
 */
EFI_STATUS EFIAPI IsIfxChip( )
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

        if( 0x00584649 == *(UINT32*)Version->tpmVendorID )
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

        if( 0x00584649 == *(UINT32*)(Recv + 23))
        {
            return EFI_SUCCESS;
        }

        return EFI_NOT_FOUND;
    }

    // Check the TIS HW VID
    // IFX Vender?
    if( 0x15D1 == *(UINT16*)((UINTN)0xfed40f00) )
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
EFI_STATUS EFIAPI GetIfxTpmVersion(
    IN OUT  UINT32     *ShortVersion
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
                    0x00,0x00,0x00,0x00 };
        UINT8 Recv[0x100];

        TmpVal = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_CAP_VERSION capability) command to TPM1.2
        Status =  TpmTisSubmitCommand( sizeof(Send12), Send12, &TmpVal, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        Version = (TPM_CAP_VERSION_INFO*)&Recv[14];

        // Set the FW version as the TPM_VERSION(UINT32)
        if ( EFI_ERROR(Status) )
        {
            *ShortVersion = *(UINT32*)(&Version->version);
        }
        else
        {
            // This is reserve for old design. We just keep it for reference.
            ((UINT8*)ShortVersion)[0] = ((UINT8*)&Version->vendorSpecific)[2];              // Vendor Specific
            ((UINT8*)ShortVersion)[1] = ((UINT8*)&Version->vendorSpecific)[3];              // Vendor Specific
            ((UINT16*)ShortVersion)[1] = SwapBytes16(((UINT16*)&Version->version)[1]);      // Rev Major and Rev Minor
        }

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
        UINT8   Send20_1[22] = {
                    0x80,0x01,
                    0x00,0x00,0x00,0x16,
                    0x00,0x00,0x01,0x7a,
                    0x00,0x00,0x00,0x06,
                    0x00,0x00,0x01,0x0c,
                    0x00,0x00,0x00,0x01};
        
        UINT8   Recv[0x40];
        UINT32  u32Tpm20Version;

        TmpVal = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_PT_VERSION_1) command to TPM2.0
        Status =  TpmTisSubmitCommand(sizeof(Send20_0), Send20_0, &TmpVal, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        u32Tpm20Version = SwapBytes32(*(UINT32*)(Recv+23));
        u32Tpm20Version &= 0xFF;
        u32Tpm20Version <<= 24;

        TmpVal = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_PT_VERSION_2) command.
        Status =  TpmTisSubmitCommand(sizeof(Send20_1), Send20_1, &TmpVal, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        u32Tpm20Version |= (SwapBytes32( *(UINT32*)(Recv+23) ) & 0x00FFFFFF);

        *ShortVersion = u32Tpm20Version;
        return EFI_SUCCESS;
    }

    return EFI_DEVICE_ERROR;
}

EFI_STATUS GetIfxNameFile (
    UINTN       Size,
    UINT8       *Buffer,
    UINTN       SzString1,
    UINT8       *String1,
    UINTN       SzString2,
    UINT8       *String2
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

//    PrintBufMixChar( 0x100, Buffer);

    do
    {
        UINT8   *Buf;
        UINT8   BufSize;

        Buf = Buffer;
        // Check the version, 1: TPM 1.2, 2: TPM 2.0
        Buf += 0x10;
        if( 0x01 != *Buf && 0x02 != *Buf )
        {
            DEBUG(( DEBUG_INFO, "[%d]GetIfxNameFile: version number failed\n", __LINE__));
            Status = EFI_INVALID_PARAMETER;
            break;
        }
        // Get the String 1 size
        Buf += 0x02;
        BufSize = *Buf;
        if( (UINTN)BufSize > SzString1 )
        {
            DEBUG(( DEBUG_INFO, "[%d]GetIfxNameFile: SzString1 buffer too small\n", __LINE__));
            Status = EFI_BUFFER_TOO_SMALL;
            break;
        }
        // Copy String to String 1
        Buf += 0x01;
        CopyMem( String1, Buf, (UINTN)BufSize);

        // Check the version, 1: TPM 1.2, 2: TPM 2.0
        Buf += BufSize;
        if( 0x01 != *Buf && 0x02 != *Buf )
        {
            DEBUG(( DEBUG_INFO, "[%d]GetIfxNameFile: version number failed\n", __LINE__));
            Status = EFI_INVALID_PARAMETER;
            break;
        }
        // Get the String 2 size
        Buf += 0x02;
        BufSize = *Buf;
        // Copy String to String 1
        Buf += 0x01;
        if ( (UINTN)BufSize > SzString2)
        {
            DEBUG(( DEBUG_INFO, "[%d]SzString2 buffer too small\n", __LINE__));
            Status = EFI_BUFFER_TOO_SMALL;
            break;
        }
        CopyMem( String2, Buf, (UINTN)BufSize);

    } while (FALSE);

    return Status;
}

EFI_STATUS GetIfxNameVersion (
    UINT16      *Major,
    UINT16      *Minor,
    UINT16      *Comb1,
    UINT16      *Sufix
)
{
    EFI_STATUS  Status;
    UINT32      Size;
    VOID        *DummyProtocol;

    Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, &DummyProtocol);
    // TPM1.2
    if( !EFI_ERROR(Status) )
    {
        UINT8 Send12[18] = {0x00,0xc1,0x00,0x00,0x00,0x12,0x00,0x00,0x00,0x65,0x00,0x00,0x00,0x1a,0x00,0x00,0x00,0x00};
        UINT8 Recv[0x100];

        *Major = 0, *Minor = 0, *Comb1 = 0, *Sufix = 0;

        Size = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_CAP_VERSION capability) command to TPM1.2
        Status =  TpmTisSubmitCommand( sizeof(Send12), Send12, &Size, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        // Set the FW version as the TPM_VERSION(UINT32)
        ((UINT8*)Major)[0] = Recv[0x12];        // Major
        ((UINT8*)Minor)[0] = Recv[0x13];        // Minor
//        (*Comb1) += Recv[0x15] * 100;           // specLevel
//        (*Comb1) += Recv[0x17];                 // errataRev
        *Comb1 = ((UINT16)Recv[0x20])<<8;
        *Comb1 |= (UINT16)Recv[0x19];
        *Sufix = (UINT16)Recv[0x21];
        return EFI_SUCCESS;
    }

    // TPM2.0
    Status = gBS->LocateProtocol( &gEfiTrEEProtocolGuid, NULL, &DummyProtocol);
    if( !EFI_ERROR(Status) )
    {
        UINT8 Send20_0[22] = {0x80,0x01,0x00,0x00,0x00,0x16,0x00,0x00,0x01,0x7a,0x00,0x00,0x00,0x06,0x00,0x00,0x01,0x0b,0x00,0x00,0x00,0x01};
        UINT8 Send20_1[22] = {0x80,0x01,0x00,0x00,0x00,0x16,0x00,0x00,0x01,0x7a,0x00,0x00,0x00,0x06,0x00,0x00,0x01,0x0c,0x00,0x00,0x00,0x01};
        UINT8 Recv[0x40];

        *Major = 0, *Minor = 0, *Comb1 = 0, *Sufix = 0;

        Size = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_PT_VERSION_1) command to Nuvoton's TPM2.0
        Status =  TpmTisSubmitCommand(sizeof(Send20_0), Send20_0, &Size, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        // Set Rev Major and Rev Minor
        ((UINT8*)Major)[0] = Recv[0x18];      // Major
        ((UINT8*)Minor)[0] = Recv[0x1A];      // Minor

        Size = sizeof(Recv);
        // Send TPM_GetCapability (with TPM_PT_VERSION_2) command to Nuvoton's TPM2.0
        Status =  TpmTisSubmitCommand(sizeof(Send20_1), Send20_1, &Size, Recv );
        if (Status != EFI_SUCCESS)
            return Status;

        // Set vendor specific (Major and minor)
        ((UINT8*)Comb1)[1] = Recv[0x18];        // Comb1
        ((UINT8*)Comb1)[0] = Recv[0x19];        // Comb1

        ((UINT8*)Sufix)[0] = Recv[0x1A];        // Suffix

        return EFI_SUCCESS;
    }

    return EFI_DEVICE_ERROR;
}

/**
 * The function that process the Inifineon TPM Fw Update Process
 *
 * @param   ImageBuf,               Pointer of Setup file browser choose file data buffer
 * @param   ImageSize,              File data buffer size
 * @param   LoadIntBindFmpDrv,      The flag, it indicate load the internal FMP UEFI driver.
 *
 * @retval  EFI_SUCCESS,            Function Success.
 * @retval  others                  Status of function { IsIfxChip(), LocateHandleBuffer(), {EFI_FIRMWARE_MANAGEMENT_PROTOCOL}, ShowSetupMsgBox() }
 */
EFI_STATUS EFIAPI SetIfxTpmFwUpdProc( UINT8* ImageBuf, UINTN ImageSize, BOOLEAN LoadIntBindFmpDrv  )
{
    EFI_STATUS                          Status = EFI_SUCCESS;

    EFI_GUID                            FmpGuid = EFI_FIRMWARE_MANAGEMENT_PROTOCOL_GUID;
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
    UINTN                               RemainCount = 0;
    EFI_GUID                            FmpVdrImgTypeId = EFI_IFXTPM_FIRMWARE_TYPE_GUID;

    DEBUG(( DEBUG_INFO, "[%d]: Enter SetIfxTpmFwUpdProc(...)\n", __LINE__));

    Status = IsIfxChip();
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: It is not the Infineon TPM Chip\n", __LINE__));
        return EFI_NOT_FOUND;
    }

    // For Auxiliary function, help customer to get the IFX update binary information
    {
        // Show the TPM Version.
        UINT16      Major;
        UINT16      Minor;
        UINT16      Comb1;
        UINT16      Sufix;
        CHAR16      String1[0x60];
        CHAR16      String2[0x60];

        Status = GetIfxNameVersion (&Major, &Minor, &Comb1, &Sufix);
        if( !EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: TPM Chip Vender Version: %02d.%02d.%04d(0x%04x).%02d\n", __LINE__, Major, Minor, Comb1, Comb1, Sufix));
        }

        Status = GetIfxNameFile ( ImageSize, ImageBuf, sizeof(String1), (UINT8*)String1, sizeof(String2), (UINT8*)String2);
        if( !EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: File Version: %S to %S\n", __LINE__, String1, String2 ));
        }
    }

    do
    {
        MsgStr = GetMsgStrBuf();
        MsgStrBufSize = GetMsgStrBufSize();

        // Load the TPM FMP UEFI Driver >>
        if( FALSE == TpmFmpDrvInit && TRUE == LoadIntBindFmpDrv )
        {
            EFI_GUID                        FmpFfsGuid = IFX_FMP_DRIVER_FFS_GUID;

            Status = LoadUefiDriverByGuid( &FmpFfsGuid );
            DEBUG(( DEBUG_ERROR, "  [%d]: LoadUefiDriverByGuid(FMP_DRIVER_FFS_GUID) - %r\n", __LINE__, Status ));
            if (EFI_ERROR(Status)) {
//                BufSPrint( ErrStr, L"[%d]: Fail to LoadImage/StartImage FMP FFS ErrCode[0x%x]\n\r", __LINE__, Status );
//              break;
            }

            TpmFmpDrvInit = TRUE;

        }
        // << Finisth Load the TPM FMP UEFI Driver.

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &FmpGuid,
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

        ImageInfo = NULL;
        for( Index=0; Index<HandleNum; ++Index)
        {
            Status = gBS->HandleProtocol (
                            FmpHandleBuffer[Index],
                            &FmpGuid,
                            (VOID*)&FmpProtocol );
            if( EFI_ERROR(Status) )
                continue;

            // Obtain size required for image info structure
            ImageInfoSize = 0;
            Status = FmpProtocol->GetImageInfo(FmpProtocol, &ImageInfoSize, NULL, NULL, NULL, NULL, NULL, NULL);
            if( EFI_BUFFER_TOO_SMALL != Status )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Warning. Failed to get require image info structure Size - %r\n", __LINE__, Status));
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Failed to get require image info structure Size, ErrCode[0x%x]\n\r", __LINE__, Status );
                continue;
            }

            DEBUG(( DEBUG_INFO, "[%d]: Allocate require image info structure, Size: 0x%x\n", __LINE__, ImageInfoSize));
            Status = gBS->AllocatePool(
                                            EfiBootServicesData,
                                            EFI_SIZE_TO_PAGES(ImageInfoSize) *  EFI_PAGE_SIZE ,
                                            (VOID**)&ImageInfo );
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
//                ASSERT( !EFI_ERROR(Status) );
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"Fail on FmpProtocol->GetImageInfo(...), ErrCode[0x%x]\n\rIt might be TPM recovery\n\rKeep Process?\n\r", __LINE__, Status );

                if (NULL != ImageInfo)
                {
                    gBS->FreePool (ImageInfo);
                    ImageInfo = NULL;
                }
                continue;
            }

            DEBUG(( DEBUG_ERROR, "[%d]: Current FMP GetImageInfo.ImageTypeId [%g]\n", __LINE__, ImageInfo->ImageTypeId));

            if (0 == CompareMem (&ImageInfo->ImageTypeId, &FmpVdrImgTypeId, sizeof(EFI_GUID)) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Success, Find the correspond FMP - %r\n", __LINE__, Status));
                break;
            }

            gBS->FreePool (ImageInfo);
            ImageInfo = NULL;
        }

        if( EFI_ERROR(Status) || HandleNum == Index)
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Did not find suitable FMP Protocol -%r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"Did not find suitable FMP Protocol\n\r" );
            Status = EFI_NOT_FOUND;
            break;
        }

        // Check for doing some GetImageInfo
        if (NULL != ImageInfo)
        {

            DEBUG(( DEBUG_INFO, "    ImageInfoSize              [%08x]\n", ImageInfoSize));
            DEBUG(( DEBUG_INFO, "    ImageInfo:"));

            PrintBufMixChar( ImageInfoSize, (UINT8*)ImageInfo );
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
            }

        }

        // Check the Image Status is Success
        if (EFI_ERROR (Status))
        {
            DEBUG(( DEBUG_ERROR, "[%d]: The binary is not Identify by FmpProtocol->CheckImage(...) - %r\n", __LINE__, Status));
//            ASSERT_EFI_ERROR(Status);
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"The binary is not Identify by FmpProtocol->CheckImage(...)\n\r" );
            break;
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
            EFI_ADAPTER_INFORMATION_PROTOCOL    *AdapterInfo = NULL;
            EFI_GUID                            Guid = EFI_IFXTPM_FIRMWARE_UPDATE_DESCRIPTOR_TPM20_1_GUID;
            EFI_IFXTPM_FIRMWARE_UPDATE_DESCRIPTOR_TPM20_1 Descriptor;

            EFI_HANDLE                          *AdapterInfoHandle = NULL;

            IsTpm12 = FALSE;

            Status = Tpm20ResetEmptyPlatformAuth();
            if( !EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_INFO, "[%d]: Get TPM Policy TPM2SimpleGetPolicyHandleWithPHAuthNull(...)\n", __LINE__));
                Status = TPM2SimpleGetPolicyHandleWithPHAuthNull (IFX_TPM_FW_UPD_POLICY_CODE, &gTpm20PolicyHandle);
                if (EFI_ERROR (Status))
                {
                    DEBUG(( DEBUG_ERROR, "[%d]: Err. TPM2SimpleGetPolicyHandleWithPHAuthNull(...) - %r\n", __LINE__, Status));
                    UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. TPM2SimpleGetPolicyHandleWithPHAuthNull(...), ErrCode[0x%x]\n\r", __LINE__, Status );
                    break;
                }
            }
            else
            {
                DEBUG(( DEBUG_INFO, "[%d]: Get TPM Policy GetRtTpmFwUpdPolicyHndl(...)\n", __LINE__));
                Status = GetRtTpmFwUpdPolicyHndl (IFX_TPM_FW_UPD_POLICY_CODE, &gTpm20PolicyHandle);
                if (EFI_ERROR (Status))
                {
                    DEBUG(( DEBUG_ERROR, "[%d]: Err. GetRtTpmFwUpdPolicyHndl(...) - %r\n", __LINE__, Status));
                    UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. GetRtTpmFwUpdPolicyHndl(...), ErrCode[0x%x]\n\r", __LINE__, Status );
                    break;
                }
            }

            Descriptor.SessionHandle = gTpm20PolicyHandle;

            Status = gBS->LocateHandleBuffer(
                                    ByProtocol,
                                    &gEfiAdapterInformationProtocolGuid,
                                    NULL,
                                    &HandleNum,
                                    &AdapterInfoHandle  );
            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not LocateHandleBuffer by gEfiAdapterInformationProtocolGuid - %r\n", __LINE__, Status));
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Can not LocateHandleBuffer by gEfiAdapterInformationProtocolGuid, ErrCode[0x%x]\n\r", __LINE__, Status );
                break;
            }

            for( Index=0; Index<HandleNum; ++Index)
            {
                Status = gBS->HandleProtocol (
                                AdapterInfoHandle[Index],
                                &gEfiAdapterInformationProtocolGuid,
                                (VOID*)&AdapterInfo );
                if( EFI_ERROR(Status) )
                {
                    DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not locate the AdapterInfo Protocol - %r\n", __LINE__, Status));
//                    ASSERT( !EFI_ERROR(Status) );
                    UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. Can not locate the AdapterInfo Protocol, ErrCode[0x%x]\n\r", __LINE__, Status );
                    break;;
                }

                Status = AdapterInfo->SetInformation(AdapterInfo, &Guid, &Descriptor, sizeof(Descriptor));
                if( EFI_ERROR(Status) )
                {
                }
                else
                {
                    // Success.
                    break;
                }

            }

            if( Index == HandleNum || EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. AdapterInfo->SetInformation( PolicyHandle:%x ) - %r\n", __LINE__, gTpm20PolicyHandle, Status ));
                UnicodeSPrint( MsgStr, MsgStrBufSize, L"[%d]: Err. AdapterInfo->SetInformation( PolicyHandle: ), ErrCode[0x%x]\n\r", __LINE__, Status );
                break;
            }
        }

#if defined (Sha1CheckSum_Support) && Sha1CheckSum_Support == 1
        DEBUG(( DEBUG_INFO, "\n[%d]: Check TPM Update Image Info:", __LINE__));
        PrintBufMixChar( 0x100, (UINT8*)ImageBuf );
        DEBUG(( DEBUG_INFO, "    Actuall Size [%x]\n", ImageSize));
        {
            UINT8       Digest[20];

            sha1_vector( 1, (UINT8**)&ImageBuf, &ImageSize, &Digest[0] );
            DEBUG(( DEBUG_INFO, "  Check Image Digest:"));
            PrintBufMixChar( sizeof(Digest), &Digest[0] );
        }
#endif

        Status = IfxGetRemainUpdate( &RemainCount );
        if( EFI_ERROR(Status) )
        {
            RemainCount = 0;
        }

        if( RemainCount )
            UnicodeSPrint( MsgStr, MsgStrBufSize, L"Are you sure want to %s.\n\rRemaining Updates Count: %04d\n\rAll TPM data will be cleared\n\rFor Security vulnerability or more information please check the user manual", L"flash TPM FW", RemainCount );
        else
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

        if (ImageInfo->AttributesSetting & IMAGE_ATTRIBUTE_RESET_REQUIRED)
        {
            // Here, defer the Reset System, it should be execute by caller.
//            Status = FmpResetSystem( EfiResetCold );
        }

    }while(0);

    if( NULL != FmpHandleBuffer )
    {
        gBS->FreePool( FmpHandleBuffer );
        FmpHandleBuffer = NULL;
    }
	
    if( NULL != ImageInfo )
    {
        gBS->FreePool( ImageInfo );
        ImageInfo = NULL;
    }

    if (EFI_ERROR (Status))
    {
        ShowSetupMsgBox (MsgStr, NULL);
    }

    if( gTpm20PolicyHandle )
    {

    }

    if( EFI_ERROR(FinishTpmFwUpdMode()) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: FinishTpmFwUpdMode(...). - %r\n", __LINE__, Status ));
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
