//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file AssetQrCodeApp.c
   Application to Display the Asset Information.

**/
#include <AssetQrCode.h>
#include <Library/UefiApplicationEntryPoint.h>

/**
    This AssetQrCodeApplicationEntry() function is EntryPoint of 
    this application. Reads the Asset data from Smbios and display in the 
    Screen along with QR Code 

    @param ImageHandle,
    @param SystemTable 

    @retval EFI_STATUS
**/
EFI_STATUS
AssetQrCodeApplicationEntry (
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable 
)
{
    
    CollectAndDisplayAssetInfo(ONLY_QUIT);
    
    return EFI_SUCCESS;
}
