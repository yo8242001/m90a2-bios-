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
  Declare the function which used by other files.

**/

/**
  Launch the Driver which install Firmware Management Protocol for device.

  @param[in] FmpCapHdr Pointer to the location in which the package is placed.
  @param[in] DevsHandle Pointer to the buffer in which the handle will be 
                stored.

  @return  EFI_STATUS
           return the protocol return status
**/
EFI_STATUS
LaunchDevFmpDriver (
    IN OUT EFI_FIRMWARE_MANAGEMENT_CAPSULE_HEADER   *FmpCapHdr ,
    IN OUT EFI_HANDLE                               *DevsHandle
    ) ;

/**
  Unload the driver and the firmware management protocol in the driver.

  @param[in] DrvsHandle Pointer to the array in which the handles will be
                stored.
  @param[in] DrvsCount The count of the drivers handle.

  @retval EFI_SUCCESS Only this status will be return currently.
**/
EFI_STATUS
UnloadCapFmpDriver (
    IN EFI_HANDLE   *DevsHandle ,
    IN UINT16       DrvsCount
    ) ;
