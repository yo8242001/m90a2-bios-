//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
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
//******************************************************************************
// Revision History
// ----------------
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:	LenovoServiceSwSmi.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LENOVO_SERVICE_SWSMI_H
#define _LENOVO_SERVICE_SWSMI_H

#ifdef __cplusplus
extern "C" {
#endif

#include <efi.h>
#include <Protocol\FlashProtocol.h>

#include <LmServiceInSmm.h>

#define LENOVO_SERVICE_SW_SMI_SUCCESS 0x00
#define LENOVO_SERVICE_SW_SMI_FAILURE 0x01

#pragma pack(1)
typedef struct {
    UINT8   NumberOfFv;
    EFI_PHYSICAL_ADDRESS FvAddress[1];
} FVB_ADDRESS_TABLE;

typedef struct {
    UINT8   RomSpaceName[16];
    UINT32  Size;
} ROM_SPACE_DATA_HEADER;

// Hdd Info Smi
typedef struct {
    UINT16  HddStatus;              // 0000h
	UINT16	RevisionCode;           // 0000h
	UINT16	SecurityState;          // 0000h
    UINT8   Padding[6];             // 12-6h
    UINT8	SerialNumber[20];	    // 14h
    UINT8	ModelNumber[40];        // 28h
} HDD_FIX_INFO;

// Hdd security Smi Handler
typedef struct {
    UINT8	SerialNumber[20];	
    UINT8	ModelNumber[40];
	UINT16	RevisionCode;
	UINT16	SecurityState;
	UINT16	BaseAddress;
	UINT16	DeviceControlReg;
	UINT8	Device;				// Master/Slave
	UINT16	Control;
    UINT8   PortNumber;
    UINT8   PMPortNumber;
    BOOLEAN ModeFlag;  
} HDD_SEC_INFO;
#pragma pack()

/*
EFI_STATUS 
HddSecurity_HddHddInfo(
    EFI_HANDLE ImageHandle, 
    EFI_SYSTEM_TABLE *SystemTable
);
*/

EFI_STATUS
LenovoServicePasswordHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
LenovoServiceHDDSecurityHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
LenovoServiceEncryptArithmeticHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
LenovoServiceFixedHDDInformationHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
LenovoServiceEepromWRHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
LenovoServiceSpiPartUsageArchitectureHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

EFI_STATUS
LenovoServiceSwSmiHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
);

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
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
