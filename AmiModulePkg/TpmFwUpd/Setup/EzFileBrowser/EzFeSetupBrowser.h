//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

#include <Protocol/DevicePath.h>
#include <Guid/FileInfo.h>
#include <Protocol/SimpleFileSystem.h>

#ifndef __EZ_FE_SETUP_BROWSER_OPT_H__
#define __EZ_FE_SETUP_BROWSER_OPT_H__
#ifdef __cplusplus
extern "C" {
#endif

#define MAX_HII_ADDSTRTOK_COUNT 0x0400      // The maxnum of the dynamic add string in Hii Database
#define FE_SUFFIX_FILTER_SIZE 0x10

#if !defined(EFI_FIELD_OFFSET)
#define EFI_FIELD_OFFSET(TYPE,Field) ((UINTN)(&(((TYPE *) 0)->Field)))
//returns the field size within a structure
#define EFI_FIELD_SIZE(TYPE,Field) (sizeof((((TYPE *) 0)->Field)))
#define OUTTER(pField, Field, OutterType) ((OutterType*)((UINT8*)(pField)-EFI_FIELD_OFFSET(OutterType,Field)))
#endif

// {B96115F9-2809-4757-8B33-76010FAFCC2B}
#define EZ_FILE_BROWSER_SETUP_PROTOCOL_GUID   \
    { 0xb96115f9, 0x2809, 0x4757, { 0x8b, 0x33, 0x76, 0x1, 0xf, 0xaf, 0xcc, 0x2b } }

typedef struct _EZ_FILE_BROWSER_SETUP_PROTOCOL EZ_FILE_BROWSER_SETUP_PROTOCOL;

typedef
VOID
(EFIAPI *EZ_FB_SETUP_SELECT_FILE_CALLBACK_FUNC) (
    EZ_FILE_BROWSER_SETUP_PROTOCOL  *This
);

/**
  Function for Setup item selection file callback

  @param    DevicePath      Select file DevicePath.
  @param    FsHandle        File System root handle, ex: "fs0:"
  @param    FileName        Full file name, ex: L"/MyFolder/MyFile.xxx".
  @param    Context         User define call back input parameter.

  @return  VOID
           Nothing return.
 */
typedef
VOID
(EFIAPI *EZ_FB_PROCESS_SELECT_FILE_FUNC) (
    IN  EFI_DEVICE_PATH_PROTOCOL    *DevicePath,
    IN  EFI_FILE_PROTOCOL           *FsHandle,
    IN  CHAR16                      *FileName,
    IN  VOID                        *Context
);

typedef
EFI_STATUS
(EFIAPI *EZ_FB_SET_PROC_FILE_CALLBACK) (
    IN  EZ_FILE_BROWSER_SETUP_PROTOCOL      *This,
    IN  EZ_FB_PROCESS_SELECT_FILE_FUNC         ProcessFileFunc,
    IN  VOID                                *CallBackContext
);

typedef
EFI_STATUS
(EFIAPI *EZ_FB_SET_SUFFIX_FILTER_FUNC) (
    IN  EZ_FILE_BROWSER_SETUP_PROTOCOL      *This,
    IN  CHAR16                              *SuffixString
);


// The pTseHiiAddString is the TSE Hook Binary Binding, so keep the prototype declaration
#if defined(EZ_FB_USE_EFIAPI) && EZ_FB_USE_EFIAPI
typedef
UINT16
(EFIAPI *EZ_TSE_HII_ADD_STRING)( VOID* handle, CHAR16 *string );
#else
typedef
UINT16
(*EZ_TSE_HII_ADD_STRING)( VOID* handle, CHAR16 *string );
#endif


EFI_STATUS EFIAPI EzFeSetupBrowserPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
);

typedef struct{
    VOID                            *CallBackContext;
    EZ_FB_PROCESS_SELECT_FILE_FUNC  ProcSelFileFunc;
    VOID                            **gHiiHandle;
    CHAR16                          **ppStrTokTable;
    CHAR16                          SuffixFilter[FE_SUFFIX_FILTER_SIZE];
}EZ_FE_ITEM_PRIVATE;

struct _EZ_FILE_BROWSER_SETUP_PROTOCOL{
    EZ_FE_ITEM_PRIVATE                      FeitemPrivate;
    EZ_FB_SETUP_SELECT_FILE_CALLBACK_FUNC   SetupItemCallBackFunc;
    EZ_FB_SET_PROC_FILE_CALLBACK            SetCallBackSelFunc;
    EZ_TSE_HII_ADD_STRING                   pTseHiiAddString;
    EZ_FB_SET_SUFFIX_FILTER_FUNC            SetSuffixFilterFunc;
};

EFI_STATUS
EFIAPI
SetProcFileCallBackFuncFunc(
    IN  EZ_FILE_BROWSER_SETUP_PROTOCOL      *This,
    IN  EZ_FB_PROCESS_SELECT_FILE_FUNC      CallBackFunc,
    IN  VOID                                *CallBackContext
);

EFI_STATUS
EFIAPI
SetProcFileSuffixFilter(
    IN  EZ_FILE_BROWSER_SETUP_PROTOCOL      *This,
    IN  CHAR16                              *SuffixFilter
);

VOID
EFIAPI
SetupSelFileCallBackFunc(
    IN  EZ_FILE_BROWSER_SETUP_PROTOCOL   *This
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
