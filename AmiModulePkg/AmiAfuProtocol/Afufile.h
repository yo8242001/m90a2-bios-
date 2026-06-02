//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
/** @file 
Afufile.h

This is the header file of AFU generic functions .

*///**********************************************************************
#ifndef _AFUFILE_H_
#define _AFUFILE_H_

#include "afucommon.h"

#define BOOTBLOCK   0x0
#define MAINBIOS    0x1
#define SLP_NUMBER          2

BOOLEAN     AFU_RomFile_SearchNCB(PBYTE lpFilebuff);
UINT8       AFU_RomFile_GetRomHoleNumber();
BOOLEAN     AFU_RomFile_HaveSLP20();
BOOLEAN     AFU_RomFile_CheckRomLayoutData(PBYTE pFileBuffer, DWORD FileSize);
EFI_FFS_FILE_HEADER*  AFU_RomFile_Get_RomLayout_pFFS_Hander();
PBYTE       AFU_RomFile_Get_RomLayout_pRomAreaData(UINT32 * Size);
BOOLEAN     AFU_RomFile_CheckME_FV(PBYTE lpFilebuff, UINT32 FileSize, UINT32 * ME_Addr, DWORD * ME_Size);
//BOOLEAN     AFU_RomFile_GetME_FV_BIOSAddrSeting(PBYTE* pBIOSBuf, DWORD* BIOSSize, PBYTE* pMEBuf, DWORD* MESize);

#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
