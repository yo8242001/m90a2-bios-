//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

#ifndef _INTEL_RST_WRAPPER_H_
#define _INTEL_RST_WRAPPER_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <token.h>
#include <Protocol/BlockIo.h>
#include <Protocol/PciIo.h>
#include <Protocol/DevicePath.h>
#include <CollectBootInfo.h>
#include <Protocol/LEMBootOptionDispatchProtocol.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include <Protocol/CollectBootInfoProtocol.h>


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

#pragma pack(1)

VOID
AddIntelRstBootDevice();

VOID SwapEntries (
    IN CHAR16    *Data,
    IN UINT16   Size
);

VOID
DevicePathOnBlkIoHandle(
    EFI_HANDLE    Handle
);

typedef struct {
  UINT16            Type;
  UINT16            Index;
  CHAR16            *ModelNumber;           //IDENTIFY ModelNumber
}RST_BOOT_INFO;

typedef struct {
  DLINK             Link;
  RST_BOOT_INFO     RstBootDevice;
  EFI_HANDLE        BlkIoHandle;
  UINT32            BusDevFun;  //Bus << 16 | Dev << 8 | Fun
  UINT32            DidVid;
  EFI_DEVICE_PATH_PROTOCOL *FilePathList;   //End use END_ENTIRE_DEVICE_PATH_SUBTYPE 
}RST_BOOT_DEVICE;

VOID
FilterEfiNVMePassThruProtocol(
    IN EFI_HANDLE EfiHandle
);

VOID
FilterEfiAtaPassThruProtocol(
    IN EFI_HANDLE EfiHandle
);

EFI_STATUS
GetSataDevicePath(
    IN EFI_HANDLE Handle,
    IN OUT SATA_DEVICE_PATH **SataDevicePath
);

BOOLEAN
RaidMode(
    IN EFI_HANDLE ControllerHandle
);

EFI_STATUS
GetControllerDidVid(
    IN EFI_HANDLE ControllerHandle,
    IN OUT UINT32 *DidVid
);

LEM_BOOT_OPTION_IRST_DLINK *
NewBootOptionFilterDlink();

BOOLEAN
DeviceHandleAlreadyInDList(
    IN EFI_HANDLE ControllerHandle,
    IN UINT32 DidVid,
    IN LEM_BOOT_OPTION_ATTRIBUTE *Attribute
);

UINT16
GetHBAPortNumberByNamespaceId(
    IN UINT32 NamespaceId,
    IN UINT32 DidVid
);

EFI_HANDLE
GetPhysicalBlockIoHandle(
    EFI_HANDLE BlockIoHandle
);

void
PciToPciBridgeSecondaryBus();

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
