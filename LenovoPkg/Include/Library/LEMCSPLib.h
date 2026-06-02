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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Include\Library\LEMCSPLib.h   2014/2/18 11:26:16    DerekLun$
//
// $Revision: 1 $
//
// $Date: 2014/2/18 11:26:48 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Library\LEMCSPLib.h $
//
// 1. 2014/2/18 11:26:51	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMCSPLib.h
//
// Description:	
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef __LEMCSP_LIB__H__
#define __LEMCSP_LIB__H__

//Support mutiple platform.	 
#if L_Intel_Platform
    #define SMB_BUS_NUM         0x00
    #define SMB_DEV_NUM         0x1F   
    #define SMB_FUN_NUM         0x04
    #define SMB_BAR             0x20

    #define S3_SLP_TYP          0x05
    #define S4_SLP_TYP          0x06

    #define L_SATA0_BUS 0x00
    #define L_SATA0_DEV 0x17
    #define L_SATA0_FUN 0x00
    #define L_SATA1_BUS 0x00
    #define L_SATA1_DEV 0x17
    #define L_SATA1_FUN 0x00
#elif L_AMD_Platform
    #define SMB_BUS_NUM         0x00
    #define SMB_DEV_NUM         0x14   
    #define SMB_FUN_NUM         0x00
    #define SMB_BAR             0x90

    #define S3_SLP_TYP        0x03
    #define S4_SLP_TYP        0x04

    #define L_SATA0_BUS 0x00
    #define L_SATA0_DEV 0x11
    #define L_SATA0_FUN 0x00
    #define L_SATA1_BUS 0x00
    #define L_SATA1_DEV 0x14
    #define L_SATA1_FUN 0x01
#endif

//---------------------------------------------------------------------------
//Common Define.
#define	SMBUS_IO_READ_BIT	BIT00

//For SMBUS I/O space
#define OEMCSP_HOST_STATUS_REGISTER            0x00  // Host Status Register R/W
    #define OEMCSP_HST_STS_HOST_BUSY               0x01  // RO
    #define OEMCSP_HST_STS_INTR                    0x02  // R/WC
    #define OEMCSP_HST_STS_DEV_ERR                 0x04  // R/WC
    #define OEMCSP_HST_STS_BUS_ERR                 0x08  // R/WC
    #define OEMCSP_HST_STS_FAILED                  0x10  // R/WC
    #define OEMCSP_HST_STS_INUSE                   0x40  // R/WC
    #define OEMCSP_HST_STS_BYTE_DONE               0x80  // R/WC
#define OEMCSP_HOST_CONTROL_REGISTER           0x02  // Host Control Register R/W
#define OEMCSP_HOST_COMMAND_REGISTER           0x03  // Host Command Register R/W
#define OEMCSP_XMIT_SLAVE_ADDRESS_REGISTER     0x04  // Transmit Slave Address Register R/W
#define OEMCSP_HOST_DATA_0_REGISTER            0x05  // Data 0 Register R/W
#define OEMCSP_HOST_DATA_1_REGISTER            0x06  // Data 1 Register R/W
#define OEMCSP_AUXILIARY_CONTROL_REGISTER0     0x0D  // Auxiliary Control Register R/W //rename AUXILIARY_CONTROL_REGISTER.


#define OEMCSP_SLAVE_STATUS_REGISTER           0x00  // Slave Status Register R/W

#define OEMCSP_HST_CNT_KILL                    0x02  // RW

#define SMB_PCI_ADD (0x80000000 | (SMB_BUS_NUM<<16) | (((SMB_DEV_NUM<<3)|(SMB_FUN_NUM))<<8))
#define SMB_PCI_IOBAR_ADD (0x80000000 | (SMB_BUS_NUM<<16) | (((SMB_DEV_NUM<<3)|(SMB_FUN_NUM))<<8) | SMB_BAR)

//----------------------------------------------------------------------------
//function can be invoked external
//--------------------------- SB Function ---------------------
EFI_STATUS
AssetIDRWSmbus(
    UINT8   SlAddr,
    UINT8   DataOffset,
    UINT8   AssetIDRWFlag,
    UINT8   LengthAccess,
    UINT8   *Data
);

//--------------------------- NB Function ---------------------

EFI_STATUS 
GetAllDimmSizeRoutine(
  UINTN     *MemorySize
);

EFI_STATUS 
GetMemoryBusSpeedRoutine(
  UINTN     *MemoryBusSpeed
);

EFI_STATUS
CheckCpuFanRoutine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckSysFanRoutine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckPowerFanRoutine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckAuxFanRoutine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckAuxFan2Routine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckWakeOnLanRoutine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckWakeOnPCIModemRoutine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckWakeOnSerialPortRingRoutine(
    BOOLEAN   *CheckFlag 
);

EFI_STATUS
CheckWakeOnPCIDeviceRoutine(
    BOOLEAN   *CheckFlag 
);

VOID
EnableDisableAllShadowWriteRoutine(
    UINT8       Enableflag
);

VOID
EnableDisablePhaseShadowWriteRoutine(
    UINT8       Enableflag,
    IN UINT32   StartAddress,
    IN UINT32   Length
);

BOOLEAN
LEMCMOSBadRouine(
BOOLEAN     ClearCmosBadFlag
);

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
void
LemSBLibShutDown( );

void LNVFixedDelay(UINTN dCount);

extern
VOID LemEnableDisableAllShadowWriteRoutine(
  IN BOOLEAN Enable
);

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//---------------------------------------------------------------------------

#endif		// __OEMBSPLIB__H__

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
