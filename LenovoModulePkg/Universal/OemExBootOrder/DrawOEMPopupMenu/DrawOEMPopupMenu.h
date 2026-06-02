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

//**********************************************************************
// $Header: \LenovoPkg\Universal\OemExBootOrder\DrawOEMPopupMenu\DrawOEMPopupMenu.h $
//
// $Revision:  $
//
// $Date:  $
//**********************************************************************
// Revision History
// ----------------
// $Log: \LenovoPkg\Universal\OemExBootOrder\DrawOEMPopupMenu\DrawOEMPopupMenu.h  $
// 
//
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	DrawOEMPopupMenu.h
//
// Description:	DrawOEMPopupMenu.h
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef __DRAW_OEM_POPUP_MENU__H__
#define __DRAW_OEM_POPUP_MENU__H__
#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>

#pragma pack(1)
//LEM_D20110115_UEFIBoot_01 >>>
//#if defined LenovoPKG_SUPPORT && LenovoPKG_SUPPORT
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT
#define	OEM_POPUP_BOOT_INDEX_VARIABLE_GUID \
	{0x4a03e5e5, 0x8b4d, 0x4faf, 0x9d, 0xbf, 0x38, 0xa4, 0xe2, 0x0, 0xc, 0x41}

typedef struct {
    UINT8   SelectIndex[OEM_DEVICE_DEFAULT_COUNT];
	EFI_HANDLE  OEMIndexHandle[OEM_DEVICE_DEFAULT_COUNT];
    UINT8   UEFIDeviceFlag[OEM_DEVICE_DEFAULT_COUNT]; //0x00: Legacy Device, 0x01:UEFI Device.
	UINT8	BootOrderIndex[OEM_DEVICE_DEFAULT_COUNT];
} OEM_POPUP_BOOT_INDEX;
#endif //#if (OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT)
//#endif //LenovoPKG_SUPPORT
//LEM_D20110115_UEFIBoot_01 <<<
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
