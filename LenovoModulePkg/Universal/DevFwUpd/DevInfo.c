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
  Communicate with the device to get the device information.

**/

#include <Protocol/FirmwareManagement.h>
#include <DevPlatformInfoLib.h>
#include <Library/LnvDevFwUpdHookLib.h>

/**
  Get the device firmware version currently reside in motherboard.

  @return the dword represent the version.
**/
UINT32
GetCurrDevVer (
    IN EFI_GUID *DevGuid
)
{
    FMP_ESRE_FIRMWARE_INFO DevFwInfo = {0} ;

    LoadFirmwareInfo ( DevGuid , &DevFwInfo ) ;

    LnvOverrideDevVer (DevGuid, &DevFwInfo.FirmwareVersion) ;

    return DevFwInfo.FirmwareVersion ;
}

/**
  Get the lost support version reported by the FMP driver.

  \return UINT32 the dword represent lowest supported version.
**/
UINT32
GetLowestSupportedVer (
    IN EFI_GUID *DevGuid
)
{
    FMP_ESRE_FIRMWARE_INFO DevFwInfo = {0} ;

    LoadFirmwareInfo ( DevGuid , &DevFwInfo ) ;

    LnvOverrideLowestSupportedVer (DevGuid,
                &DevFwInfo.LowestSupportedVersion) ;

    return DevFwInfo.LowestSupportedVersion ;
}
