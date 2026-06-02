//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Register/PchRegs.h>
#include <Base.h>

//
// Copy IsHybridStorageDevice() from Intel\ClientOneSiliconPkg\IpBlock\Rst\LibraryPrivate\PeiHybridStorageLib\PeiHybridStorageLib.c
//

GLOBAL_REMOVE_IF_UNREFERENCED STATIC CONST UINT16 mHybridStorageDidList[] = {
  0x0975,
  0x09AC,
  0x09AD,
  0x09AE,
  0x09AF,
  0x09B0,
  0x09B1,
  0x09B2,
  0x09B3,
  0x09B4,
  0x09B5,
  0x09B6,
  0x09B7,
  0x09B8,
  0x09B9,
  0x09BA,
  0x09BB
};

/**
  Determine if device is a Hybrid Storage Device or not

  @param[in] VendorId               Vendor Id of the device
  @param[in] DeviceId               Device Id of the device

  @retval TRUE                      Device is a Hybrid Storage Device
  @retval FALSE                     Device is not a Hybrid Storage Device
**/
BOOLEAN
IsHybridStorageDevice (
  IN    UINT16      VendorId,
  IN    UINT16      DeviceId
  )
{
  UINT8  Index;

  if (VendorId == V_PCH_INTEL_VENDOR_ID) {
    for (Index = 0; Index < ARRAY_SIZE (mHybridStorageDidList); Index++) {
      if (DeviceId == mHybridStorageDidList[Index]) {
        return TRUE;
      }
    }
  }
  return FALSE;
}
