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
  Provide the declaration about device information.

**/

/**
  Get the device firmware version currently reside in motherboard.

  @return the dword represent the version.
**/
UINT32
GetCurrDevVer (
    IN EFI_GUID *DevGuid
    ) ;

/**
  Get the lost support version reported by the FMP driver.

  \return UINT32 the dword represent lowest supported version.
**/
UINT32
GetLowestSupportedVer (
    IN EFI_GUID *DevGuid
    ) ;
