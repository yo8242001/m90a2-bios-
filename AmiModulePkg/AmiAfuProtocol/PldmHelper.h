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
PldmHelper.h

This is the header file of functions of creating the pldm table.

*/
#ifndef _PLDMHELPER_H_
#define _PLDMHELPER_H_

#include <AmiDxeLib.h>
#include <Efi.h>
#include <Protocol/AmiAfuProtocol.h>
#include <Protocol/SimpleFileSystem.h>
#include <Library/FileHandleLib.h>
#include <Library/UefiBootServicesTableLib.h>

#include "basictypes.h"
#include "ofbd_cfg.h"
#include "flash/flashInterface.h"

#if defined (BIOS_CONFIG_PRESERVE_BIN_SUPPORT) && (BIOS_CONFIG_PRESERVE_BIN_SUPPORT == 1)
#include <PldmSceStruct.h>
#include <AmiPldmInterfaces.h>
#include <AfuCommunication.h>
#include <PldmPreserve.h>
extern EFI_GUID gAmiPreservePldmInterfaceProtocolGuid;
#endif

#define PLDMDATA_FILENAME "PldmData_AfuP.bin"
#define PLDMDATA_FILENAME_WIDTH L"PldmData_AfuP.bin"

EFI_FILE * SearchRoot();
UINTN FileWrite(EFI_FILE_HANDLE dir,CHAR16 *FileName, CHAR8 *content, UINTN len, UINTN FileAttributes);
EFI_STATUS FileDelete(EFI_FILE_HANDLE dir,CHAR16 *FileName,UINTN FileAttributes);
EFI_STATUS  CreatePldmTable(UINTN Selection, UINT8 FlashOpType);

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
