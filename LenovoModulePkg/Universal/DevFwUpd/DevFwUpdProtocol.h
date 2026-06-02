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
  Provide the interface used by main function to produce the protocol consumed
  by other driver.

**/

/**
  Add all devices ESRE to the ESRT, the ESRT will be captured by the
  operating system.
**/
VOID
AddDevsEsre (
    VOID
    ) ;

/**
  Produce the AmiReflashProtocol to the Reflash driver which use update the
  device.
  Install the ReflashProtocol for device to the driver.

  @param[in] Handle the pointer to the device driver.
  @param[in] CapHdr the pointer to the buffer in which the capsule is placed.

  @return EFI_STATUS BootServices will return the status.
**/
EFI_STATUS
ProduceDevReflashProtocol (
    IN  EFI_HANDLE          *Handle ,
    IN  EFI_CAPSULE_HEADER  *CapHdr
    ) ;
