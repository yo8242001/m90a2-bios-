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
  Provide the interface which the other file will use to implement device
  firmware update function.

**/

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
    ) ;
