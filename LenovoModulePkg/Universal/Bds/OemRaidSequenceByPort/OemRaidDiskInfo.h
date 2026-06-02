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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//*************************************************************************
// $Header:LenovoPkg\Universal\OemExBootOrder\OemRaidDiskInfo.h  2015/07/17 15:42:37 IvanHu$
//
// $Revision:1 $
//
// $Date: 2015/07/17 15:42:37 $
//*************************************************************************
// Revision History
// ----------------
//
// 1. 2015/07/17 15:42:37 IvanHu
//   Initial Version.
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:  OemRaidDiskInfo.h
//
// Description:	
//
//<AMI_FHDR_END>
//*************************************************************************

#ifndef __OEM_RAID_DISK_INFO_H__
#define __OEM_RAID_DISK_INFO_H__
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <Dxe.h>
#if CSM_SUPPORT
#include <Protocol/LegacyBios.h>
#include <Protocol/LegacyBiosExt.h>
#include <CSM/csm.h>
#endif
#include <Setup.h>
#include <AmiDxeLib.h>
#include <Protocol/DriverBinding.h>
#include <Protocol/DevicePath.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/BlockIo.h>
#include <AhciBus.h>

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#pragma pack(1)

#define OEM_RAID_DISK_INFO_DRIVER_GUID \
    { 0x39ea8f50, 0xbb23, 0x4de0, 0xbc, 0xe2, 0xec, 0xb2, 0x5c, 0x77, 0xab, 0x78 }


typedef struct _OEM_RAID_DISK_HANDLE_DIDVID{
    EFI_HANDLE DiskInfoHandle;
    UINT32 DIDVID;
}OEM_RAID_DISK_HANDLE_DIDVID;

typedef struct _OEM_RAID_DISK_INFO
{
    UINTN HandleCount ;                     // Total of Disk Info Protocol
    OEM_RAID_DISK_HANDLE_DIDVID Handle_DidVid[1];
    //EFI_HANDLE DiskInfoHandle[1] ;          // Disk info Handle
    //UINT32 DIDVID[1];
} OEM_RAID_DISK_INFO;

#pragma pack()
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS 
OemRaidDiskInfoSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN EFI_HANDLE                       Controller,
    IN EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath 
) ;

EFI_STATUS 
OemRaidDiskInfoStart (
    IN EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN EFI_HANDLE                       Controller,
    IN EFI_DEVICE_PATH_PROTOCOL         *RemainingDevicePath
) ;

EFI_STATUS 
OemRaidDiskInfoStop (
    IN EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN EFI_HANDLE                       Controller,
    IN UINTN                            NumberOfChildren,
    IN EFI_HANDLE                       *ChildHandleBuffer
) ;

#ifndef EFI_PCI_CFG_ADDRESS	
#define	EFI_PCI_CFG_ADDRESS(bus,dev,func,reg)	\
 ((UINT64) ( (((UINTN)bus) << 24)+(((UINTN)dev)	<< 16) + (((UINTN)func)	<< 8) + ((UINTN)reg)))& 0x00000000ffffffff
#endif
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif  //#ifndef __OEM_RAID_DISK_INFO_H__

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************


