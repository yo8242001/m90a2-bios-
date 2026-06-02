//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Provide the instance which flash the device firmware, it support multiple
  types.

  The main work is done by the firmware management protocol, this file only
  invoke the protocol.

  FMP - Firmware Management Protocol

  @par Specification Reference:
  [Unified Extensible Firmware Interface Specification, Version 2.7, Section 23.3, EFI System Resource Table](http://www.uefi.org/sites/default/files/resources/UEFI_Spec_2_7.pdf)

**/

#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/PrintLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/LnvCapsuleUpdateLib.h>
#include <Library/LnvDevFwUpdHookLib.h>
#include <Protocol/FirmwareManagement.h>
#include <DevPlatformInfoLib.h>
#include <Guid/FmpCapsule.h>
#include <Protocol/GraphicsOutput.h>
#include <Protocol/AMIPostMgr.h>
#include <Token.h>
#include <DevMapTypeId.h>

/**
  Initialize the progress bar, when flash device firmware, if it is finished
  that flash one firmware and ready to flash next one, global progress should
  be initialized to indicate new progress.
**/
VOID
InitProgressBar (
    VOID
    ) ;

/**
  Displays a progress bar dialog to indicate ongoing operation.

  It is invoked by the Flash routine to show progress bar, for example, capsule
  will use it to show progress bar.

  @param[in] Percent Indicate the percent of the current operation.

  @return EFI_STATUS The subroutine will return it.
**/
EFI_STATUS
FlashProgressBar (
    IN  UINTN   Percent
    ) ;

/**
  Print the image information for the FMP.

  It will print trough DEBUG function, so you need refer to the DEBUG to figure
  out where the information output to.
**/
VOID
ImageInfoPrint (
    IN EFI_FIRMWARE_IMAGE_DESCRIPTOR *ImageInfo ,
    IN UINTN                         ImageInfoSize
)
{
    LEM_DEBUG (( DEBUG_VERBOSE, "  ImageInfoSize is %08X\n", ImageInfoSize )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "  ImageInfo:\n" )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    ImageIndex                   [%08x]\n" , (UINTN)ImageInfo->ImageIndex )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    ImageTypeId                  [%g]\n"   , ImageInfo->ImageTypeId )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    ImageId                      [%08x]\n" , (UINTN)ImageInfo->ImageId )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    ImageIdName - %S\n"                    , ImageInfo->ImageIdName )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    Version                      [%08x]\n" , (UINTN)ImageInfo->Version )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    VersionName - %S\n"                    , ImageInfo->VersionName )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    Size                         [%08x]\n" , (UINTN)ImageInfo->Size )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    AttributesSupported          [%08x]\n" , (UINTN)ImageInfo->AttributesSupported )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    AttributesSetting            [%08x]\n" , (UINTN)ImageInfo->AttributesSetting )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    Compatibilities              [%08x]\n" , (UINTN)ImageInfo->Compatibilities )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "    LowestSupportedImageVersion  [%08x]\n" , (UINTN)ImageInfo->LowestSupportedImageVersion )) ;
}

/**
  Print the descriptor information for the FMP.

  It will print trough DEBUG function, so you need refer to the DEBUG to figure
  out where the information output to.
**/
VOID
DescriptorPrint (
    IN UINT32 DescriptorVersion ,
    IN UINT8  DescriptorCount ,
    IN UINTN  DescriptorSize
)
{
    LEM_DEBUG (( DEBUG_VERBOSE, "  DescriptorVersion          [%08x]\n"     , DescriptorVersion )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "  DescriptorCount            [%08x]\n"     , DescriptorCount )) ;
    LEM_DEBUG (( DEBUG_VERBOSE, "  DescriptorSize             [%08x]\n"     , DescriptorSize )) ;
}

/**
  Show progress bar to the user, so the use can know the rate of progress.
**/
EFI_STATUS
EFIAPI
DevFwUpdProgress (
    IN  UINTN   Completion
)
{
    return  FlashProgressBar ( Completion ) ;   //@todo EIP504078 :Protocol\LEMProgressBarProtocol  ProgressBarChanges#4.rar
}

/**
  Get the payload from the capsule.

The OS will pass the entire FMP image to capsule, should get the payload from
  image.

  @param[in]  FmpCapBuffer Point to start address which save the FMP capsule.
  @param[in]  FmpCapLength Point to the buffer the Length of the FMP capsule.
  @param[out] FmpPayload   Point to the start address which save the FMP
                           payload.
**/
EFI_STATUS
GetFmpPayload (
    IN  EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER          *FmpCapBuffer ,
    IN  UINTN                                           FmpCapLength ,
    OUT EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER    **FmpPayload
)
{
    EFI_STATUS                                      Status = EFI_SUCCESS ;
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER    *FmpCapImgHeader = NULL ;
    UINT16                                          ItemIndex ; /// @todo Currently the ItemIndex can be UINT16,
                                                                /// but pay attention that PayLoadCount+DriverCount may be larger than
                                                                /// UINT16.
    UINT64                                          *ItemOffsetList =
                                                (UINT64*)(FmpCapBuffer + 1) ;

    if ( FmpCapBuffer->Version !=
            EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER_INIT_VERSION )
    {
        Status = EFI_INVALID_PARAMETER ;
        LEM_DEBUG (( DEBUG_ERROR ,
                "Error: Header version is invalid, it should be %d, but the actual value is %d\n" ,
                EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER_INIT_VERSION ,
                FmpCapBuffer->Version )) ;
        return Status ;
    }

    if ( FmpCapBuffer->EmbeddedDriverCount > 1 )
    {
        Status = EFI_INVALID_PARAMETER ;
        LEM_DEBUG (( DEBUG_WARN ,
                "Warning: Detecting %d FMP driver, but only one will be supported\n" ,
                FmpCapBuffer->EmbeddedDriverCount )) ;
        return Status ;
    }

    if ( FmpCapBuffer->PayloadItemCount != 1 )
    {
        Status = EFI_INVALID_PARAMETER ;
        LEM_DEBUG (( DEBUG_WARN, "Warning: Detecting %d Payload, but only one will be supported\n" ,
                FmpCapBuffer->EmbeddedDriverCount )) ;
        return Status ;
    }

    for ( ItemIndex = FmpCapBuffer->EmbeddedDriverCount ;
            ItemIndex < FmpCapBuffer->EmbeddedDriverCount + FmpCapBuffer->PayloadItemCount ;
            ItemIndex++ )
    {
        *FmpPayload = (EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER*)
                ( (UINT8*)FmpCapBuffer + ItemOffsetList[ItemIndex] ) ;
    }

    return EFI_SUCCESS ;
}

/**
  Programming the device firmware.

  Only invoke the Firmware Management Protocol to implement it.
  Assume only one Firmware Management Protocol for device firmware, not judge
  the second if there are more than one, i think it is impossible that multiple
  device on the same motherboard, for example, two EC or two TPM or two HDD.

  Please provide the valid image to avoid unexpected behavior.

  @param DevCapHdr Pointer to the location in which the capsule in placed.

  @return EFI_STATUS The status the FMP and other UEFI interface return.
**/
EFI_STATUS
DevFlash (
    IN  EFI_CAPSULE_HEADER  *DevCapHdr
)
{
    EFI_STATUS                          Status ;
    UINTN                               NoHandles ;
    EFI_HANDLE                          *FmpHandleBuffer ;
    UINTN                               Index ;
    EFI_FIRMWARE_MANAGEMENT_PROTOCOL    *Fmp ;
    UINT32                              ImageUpdFlag ;
    UINTN                               ImageInfoSize ;
    EFI_FIRMWARE_IMAGE_DESCRIPTOR       *ImageInfo ;
    UINT32                              DescriptorVersion ;
    UINT8                               DescriptorCount ;
    UINTN                               DescriptorSize ;
    UINT32                              PackageVersion ;
    CHAR16                              *PackageVersionName = NULL ;
    CHAR16                              *StrAbortReason ;
    EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER    *Payload ;
    UINT16                              PayloadIndex, TotalItemCount ;
    UINT64                              *ItemOffsetList ;
    VOID                                *VendorCode = NULL ;

    Status = gBS->LocateHandleBuffer (
                                ByProtocol ,
                                &gEfiFirmwareManagementProtocolGuid ,
                                NULL ,
                                &NoHandles ,
                                &FmpHandleBuffer ) ;
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LDEVFWUPD] Locate FMP handles return %r\n" ,
                Status )) ;
    for ( Index=0 ; Index<NoHandles ; ++Index )
    {
        Status = gBS->HandleProtocol (
                            FmpHandleBuffer[Index] ,
                            &gEfiFirmwareManagementProtocolGuid ,
                            (VOID*)&Fmp ) ;
        ASSERT_EFI_ERROR ( Status ) ;

        ImageInfoSize = 0 ;
        Status = Fmp->GetImageInfo ( Fmp, &ImageInfoSize ,
                        NULL , NULL , NULL , NULL , NULL , NULL ) ;
        if( EFI_BUFFER_TOO_SMALL != Status )
        {
            LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: FMP[%d].GetImageInfo %r, try next FMP instance\n" , Index , Status )) ;
            continue ;
        }
        Status = gBS->AllocatePages (
                            AllocateAnyPages ,
                            EfiBootServicesData ,
                            EFI_SIZE_TO_PAGES(ImageInfoSize) ,
                            (EFI_PHYSICAL_ADDRESS*)&ImageInfo ) ;
        if( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR ,
                        "[LDEVFWUPD] Error: Allocate page %r, Device Flash Abort\n" ,
                        Status )) ;
            ASSERT_EFI_ERROR (Status) ; // it is import that allocate enough memory, it fail return directly.
            return Status ;
        }
        gBS->SetMem( ImageInfo , ImageInfoSize , 0 ) ;

        Status = Fmp->GetImageInfo (
                        Fmp ,
                        &ImageInfoSize ,
                        ImageInfo ,
                        &DescriptorVersion ,
                        &DescriptorCount ,
                        &DescriptorSize ,
                        &PackageVersion ,
                        &PackageVersionName ) ;
        if( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR,
                        "[LDEVFWUPD] Error: FMP.GetImageInfo return %r, try next FMP instance\n" ,
                        Status )) ;
            gBS->FreePages ( (EFI_PHYSICAL_ADDRESS)ImageInfo , EFI_SIZE_TO_PAGES(ImageInfoSize) ) ;
            continue ;
        }
        else
        {
            ImageInfoPrint ( ImageInfo , ImageInfoSize ) ;
            DescriptorPrint ( DescriptorVersion , DescriptorCount , DescriptorSize ) ;

            if ( !CompareGuid (&ImageInfo->ImageTypeId , MapTypeId(&DevCapHdr->CapsuleGuid)) ||
                    !LnvDevListFound(&DevCapHdr->CapsuleGuid) )
            {
                LEM_DEBUG (( DEBUG_WARN ,
                        "[LDEVFWUPD] The ImageTypeId is ummatched with capsule, try next FMP instance\n" )) ;
                gBS->FreePages ( (EFI_PHYSICAL_ADDRESS)ImageInfo , EFI_SIZE_TO_PAGES(ImageInfoSize) ) ;
                continue ;
            }
            if (ImageInfo->ImageIndex != 1)
            {
                LEM_DEBUG (( DEBUG_WARN ,
                        "[LDEVFWUPD] ImageIndex must be 1 both Package and Image but not meet the rule actually, Abort Device Flash\n" )) ;
                gBS->FreePages ( (EFI_PHYSICAL_ADDRESS)ImageInfo , EFI_SIZE_TO_PAGES(ImageInfoSize) ) ;
                continue ;
            }
            if ( NULL != PackageVersionName )
            {
                gBS->FreePool ( PackageVersionName ) ;
                PackageVersionName = NULL ;
            }
        }

        PayloadIndex = ((EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER*)
                            (DevCapHdr->HeaderSize + (UINT8*)DevCapHdr))->EmbeddedDriverCount ;
        ItemOffsetList = (UINT64*)( DevCapHdr->HeaderSize + (UINT8*)DevCapHdr +
                            sizeof(EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER) ) ;
        TotalItemCount = ( (EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER*)
                            (DevCapHdr->HeaderSize + (UINT8*)DevCapHdr)
                            )->EmbeddedDriverCount +
                                ( (EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER*)
                                    (DevCapHdr->HeaderSize + (UINT8*)DevCapHdr)
                                    )->PayloadItemCount ;
        LEM_DEBUG (( DEBUG_VERBOSE ,
                    "[LDEVFWUPD] First PayloadIndex = %d, TotalItemCount = %d\n" ,
                    PayloadIndex , TotalItemCount )) ;
        for ( ; PayloadIndex < TotalItemCount ; ++PayloadIndex )
        {
            Payload = (EFI_FIRMWARE_MANAGEMENT_CAPSULE_IMAGE_HEADER*)
                        ( (DevCapHdr->HeaderSize + (UINT8*)DevCapHdr) +
                            ItemOffsetList[PayloadIndex] ) ;

            if ( !CompareGuid(&Payload->UpdateImageTypeId , &DevCapHdr->CapsuleGuid) )
            {
                LEM_DEBUG (( DEBUG_WARN ,
                            "[LDEVFWUPD] PayloadIndex[%d] is unmatched with capsule, try next\n" ,
                            PayloadIndex )) ;
                continue ;
            }

            Status = Fmp->CheckImage (
                                    Fmp ,
                                    Payload->UpdateImageIndex ,
                                    (Payload+1) ,
                                    Payload->UpdateImageSize ,
                                    &ImageUpdFlag ) ;
            LEM_DEBUG (( DEBUG_VERBOSE ,
                        "[LDEVFWUPD] FMP[%d].CheckImage return flag %r\n" ,
                        Index , Status )) ;

            if( EFI_ERROR(Status) )
            {
                LEM_DEBUG (( DEBUG_WARN ,
                            "[LDEVFWUPD] PayloadIndex[%d] return %r, try next\n" ,
                            Index , Status )) ;
                continue ;
            }
            
            if ( (ImageUpdFlag & IMAGE_UPDATABLE_VALID) != IMAGE_UPDATABLE_VALID )
            {
                LEM_DEBUG (( DEBUG_VERBOSE ,
                            "[LDEVFWUPD] FMP[%d] PayloadIndex[%d] update flag is invalid, check the next handle\n" ,
                             Index , PayloadIndex )) ;
                Status = EFI_NOT_FOUND ;
                continue ;
            }

            LEM_DEBUG (( DEBUG_VERBOSE ,
                        "[LDEVFWUPD] FMP[%d].CheckImage for PayloadIndex[%d] worked, prepare for update\n" ,
                        Index , PayloadIndex )) ;
                break ;
        }

        if ( PayloadIndex == TotalItemCount )
        {
            LEM_DEBUG (( DEBUG_WARN ,
                        "[LDEVFWUPD] No payload is suitable for the FMP[%d], try next FMP instance\n" ,
                        Index )) ;
            gBS->FreePages ( (EFI_PHYSICAL_ADDRESS)ImageInfo , EFI_SIZE_TO_PAGES(ImageInfoSize) ) ;
            continue ;
        }

        LnvDevFwUpdBeforeSetImage ( &DevCapHdr->CapsuleGuid , &VendorCode ) ;
        InitProgressBar () ;
        Status = Fmp->SetImage (
                        Fmp ,
                        Payload->UpdateImageIndex ,
                        (Payload+1) ,
                        Payload->UpdateImageSize ,
                        VendorCode ,
                        &DevFwUpdProgress ,
                        &StrAbortReason
                    ) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] FMP.SetImage return %r\n" , Status )) ;
        if ( EFI_ERROR(Status) ) LEM_DEBUG (( DEBUG_ERROR , "[LDEVFWUPD] Error: Abort reason : %s\n" , StrAbortReason )) ;
        LnvDevFwUpdAfterSetImage ( &DevCapHdr->CapsuleGuid , VendorCode ) ;

        Status = Fmp->GetImageInfo (
                        Fmp ,
                        &ImageInfoSize ,
                        ImageInfo ,
                        &DescriptorVersion ,
                        &DescriptorCount ,
                        &DescriptorSize ,
                        &PackageVersion ,
                        &PackageVersionName ) ;
        if( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR,
                        "[LDEVFWUPD] Error: FMP.GetImageInfo return %r\n" ,
                        Status )) ;
            gBS->FreePages ( (EFI_PHYSICAL_ADDRESS)ImageInfo ,
                    EFI_SIZE_TO_PAGES(ImageInfoSize) ) ;

            return Status ;
        }
        else
        {
            LEM_DEBUG (( DEBUG_VERBOSE ,
                    "[LDEVFWUPD] SetImage have returned, check the image information again\n" )) ;
            ImageInfoPrint ( ImageInfo , ImageInfoSize ) ;
            DescriptorPrint ( DescriptorVersion , DescriptorCount , DescriptorSize ) ;

            if ( NULL != PackageVersionName )
            {
                gBS->FreePool ( PackageVersionName ) ;
                PackageVersionName = NULL ;
            }

            Status = SaveFirmwareInfo ( &DevCapHdr->CapsuleGuid , ImageInfo ) ;

            gBS->FreePages ( (EFI_PHYSICAL_ADDRESS)ImageInfo ,
                    EFI_SIZE_TO_PAGES(ImageInfoSize) ) ;
        }

        return Status ;
    }

    if ( NoHandles == Index )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: No FMP handle is suitable for device firmware, Device Flash Abort\n" )) ;
    }

    return Status ;
}
