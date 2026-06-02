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
#ifndef _ROMHOLE_REPLACEMENT_H_
#define _ROMHOLE_REPLACEMENT_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <AmiLib.h>
#include <OA2RomHoleData.h>


#define RTC_NMI_MASK        0x80
#define RTC_INDEX_REG       0x70
#define RTC_DATA_REG        0x71



#define OA2_ROMHOLE_REPLACEMENT_FFS_GUID \
  { 0x64709192, 0x2f58, 0x412a, 0x9e, 0xb4, 0xe5, 0x4f, 0xb3, 0xbb, 0xcf, 0xc }

#define OA3_ROMHOLE_REPLACEMENT_FFS_GUID \
  { 0x217b1fb5, 0x97f1, 0x4df8, 0xb7, 0x1, 0xc, 0xb6, 0x8e, 0x59, 0x76, 0x1f }

#define LOGO_ROMHOLE_REPLACEMENT_FFS_GUID \
  { 0x36d0972c, 0xf2f6, 0x4e4a, 0x82, 0x50, 0xde, 0x39, 0xd0, 0xce, 0x12, 0xbf }

#define RomHoleReplaceOA2VarName L"RomHoleReplaceOA2Var"
#define RomHoleReplaceOA2BackupVarName L"RomHoleReplaceOA2BackupVar"
#define RomHoleReplaceOA3VarName L"RomHoleReplaceOA3Var"
#define RomHoleReplaceLogoVarName L"RomHoleReplaceLogoVar"

EFI_STATUS
RomHoleReplaceAllocatePool(
  IN  UINTN                        Size,
  OUT VOID                         **Buffer
);

EFI_STATUS
RomHoleReplaceFreePool(
  IN  VOID                         *Buffer
);

EFI_STATUS
GetRomHoleReplacement (
  IN     UINT32 RomHoleReplaceMentType,
  IN OUT UINTN  *RomHoleReplacementBufferSize,
  IN OUT VOID   **RomHoleReplacementBuffer
);

EFI_STATUS
SetRomHoleReplacement (
  IN     UINT32 RomHoleReplaceMentType,
  IN OUT UINTN  RomHoleReplacementBufferSize,
  IN OUT VOID   *RomHoleReplacementBuffer
);

EFI_STATUS
ResetRomHoleReplacement (
  IN     UINT32 RomHoleReplaceMentType
);

EFI_STATUS
GetSysManuSetting (
  IN OUT SYSTEM_MANUFACTURER_SETTING  *SysManuSetting
);

EFI_STATUS
InitRandomNumber(
  IN LE_SLP20_ROMHOLE_DATA *Slp20Data
);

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
