//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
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

//******************************************************************************
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\LEMCollectBootFlowInfo.h   2015/11/18 10:08:16   IvanHu $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16   
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMCollectBootFlowInfo\LEMCollectBootFlowInfo.h  $
//
// 1. 2015/11/18 10:08:16   IvanHu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMCollectBootFlowInfo.h
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _LEM_COLLECT_BOOT_FLOW_INFO_H_
#define _LEM_COLLECT_BOOT_FLOW_INFO_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/
// NVMe Password >>
//#if LEMNvmeSecurity_SUPPORT
#include "MdePkg/Include/Library/UefiLib.h"
#include "MdePkg/Include/Protocol/PciIo.h"
//#include "AmiModulePkg/Nvme/NvmeController.h"
//#include "AmiModulePkg/Include/Protocol/AmiNvmeController.h"
#include <Protocol/LEMDiskRelatedProtocol.h>
//#endif
// NVMe Password <<
//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#ifndef EFI_PCI_CFG_ADDRESS
#define	EFI_PCI_CFG_ADDRESS(bus,dev,func,reg)	\
 ((UINT64) ( (((UINTN)bus) << 24)+(((UINTN)dev)	<< 16) + (((UINTN)func)	<< 8) + ((UINTN)reg)))& 0x00000000ffffffff
#endif

#define PCI_CL_MASS_STOR_SCL_AHCI		0x06
#define PCI_CL_MASS_STOR_NVME		    0x08
#define MSG_NVME_DP                     0x17

//#define EfiIsDevicePathEndType(a)             ((a)->Type == 0x7f)
//#define EfiIsDevicePathEndSubType(a)          ((a)->SubType == 0xff)
//#define EfiIsDevicePathEnd(a)                 (EfiIsDevicePathEndType (a) && EfiIsDevicePathEndSubType (a))

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

EFI_STATUS
NvmePassThruIdentifyCommand(
  IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *PassThru,
  IN UINT32                      NamespaceId,
  IN OUT IDENTIFY_CONTROLLER_DATA   *IdentifyData
);

EFI_HANDLE GetNvmePassthruHandle(
    EFI_HANDLE BlockIoHandle
);

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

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
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
