#ifndef __VMD_VROC_DRIVER_APP_H__
#define __VMD_VROC_DRIVER_APP_H__

#include <Uefi.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiLib.h>

/**
  VROC Private Device Protocol GUID.
  {EF104449-A5CD-44FF-9A65-150DFDA527EE}
**/
#define EFI_VROC_DEVICE_INFO_PROTOCOL_GUID \
      {0xef104449, 0xa5cd, 0x44ff,{0x9a,0x65,0x15,0xd,0xfd,0xa5,0x27,0xee}}


/**
  VROC Private Device Protocol GUID global variable.
**/
EFI_GUID gEfiVROCDeviceInfoProtocolGuid = EFI_VROC_DEVICE_INFO_PROTOCOL_GUID;

/**
  VROC Private Device Protocol interface.
**/
#pragma pack(1)
typedef struct _VROC_DEVICE_INFO_PROTOCOL
{
    UINTN      SocketNumber;
    UINTN      VmdControllerNumber;
    UINTN      RootPortNumber;
    UINT32     SlotNumber;
    UINTN      BusNumber;
    UINTN      DeviceNumber;
    UINTN      FunctionNumber;
    UINT16     VendorId;
    EFI_STRING SerialNumber;
    EFI_STRING ModelNumber;
    UINT64     TotalBlocks;
    UINT32     BlockSize;
    BOOLEAN    RaidDeviceMember;
    UINT16     RootPortOffset;
} VROC_DEVICE_INFO_PROTOCOL;
#pragma pack()


#endif
