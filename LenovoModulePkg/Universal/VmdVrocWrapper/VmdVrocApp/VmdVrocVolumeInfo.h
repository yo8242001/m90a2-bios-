#ifndef __VMD_VROC_DRIVER_APP_H__
#define __VMD_VROC_DRIVER_APP_H__

#include <Uefi.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

/**
  VROC Private Volume Info Protocol GUID.
  {6139796A-3DF0-4838-827B-427E7DC8281C}
**/
#define  EFI_VROC_VOLUME_INFO_PROTOCOL_GUID \
      {0x6139796a, 0x3df0, 0x4838,{0x82,0x7b,0x42,0x7e,0x7d,0xc8,0x28,0x1c}}

#define VROC_VOLUME_RAID0           0
#define VROC_VOLUME_RAID1           1
#define VROC_VOLUME_RAID5           5
#define VROC_VOLUME_RAID10         10

#define VROC_VOLUME_SATA            0
#define VROC_VOLUME_sSATA           1
#define VROC_VOLUME_VROC            2

/**
  VROC Private Volume Info Protocol GUID global variable. 
**/
EFI_GUID gEfiVROCVolumeInfoProtocolGuid =  EFI_VROC_VOLUME_INFO_PROTOCOL_GUID;

/**
  RSTe Volume Info protocol interface.
**/
#pragma pack(1)
typedef struct _VROC_VOLUME_INFO_PROTOCOL {
    EFI_STRING  VendorID;
    EFI_STRING  ProductID;
    EFI_STRING  VolumeName;
    UINT64      TotalBlocks;
    UINTN       BlockSize;
    UINT8       RaidLevel;
    UINT8       VolumeType;
} VROC_VOLUME_INFO_PROTOCOL;
#pragma pack()


#endif
