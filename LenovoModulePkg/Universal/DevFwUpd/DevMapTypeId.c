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
  Map the project device name GUID to the device type GUID. every project may
  have the different project device name GUID but the device type GUID may be
  same.

**/

#include <Uefi.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Token.h>
#include <DevMapTypeId.h>

/**
  Map table that map project device name GUID to the device type GUID.
**/
EFI_GUID MapTable[][2] = {
    {PROJ_EC_DEVICE_NAME, EC_DEVICE_TYPE} ,
    {PROJ_TPM_DEVICE_NAME, TPM_DEVICE_TYPE} ,
    {NULL_GUID, NULL_GUID}
} ;

/**
  Map the project device name to device type.

  If unmatch or NULL, do not map and return the original pointer.

  @return EFI_GUID Return the original pointer if unmatch GUID, otherwise
    return the mapped GUID pointer.
**/
EFI_GUID*
MapTypeId (
    EFI_GUID *DeviceName
)
{
    UINT8   Index ;
    for (Index = 0; Index < sizeof(MapTable)/sizeof(GUID)/2; Index++)
        if ( CompareGuid(&MapTable[Index][0], DeviceName) &&
            !IsZeroGuid(&MapTable[Index][0]) )
            return &MapTable[Index][1] ;

    LEM_DEBUG ((DEBUG_WARN,
            "[DevFwUpd] Warning: No mapped GUID, use original pointer\n")) ;
    return DeviceName ;
}
