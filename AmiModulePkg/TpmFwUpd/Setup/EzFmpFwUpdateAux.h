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
//**********************************************************************

/** @file EzFmpFwUpdateAux.h
**/

#include <Protocol/SimpleTextIn.h>
#include <Token.h>

#include <Protocol/DevicePath.h>
#include <Protocol/SimpleFileSystem.h>
#include "EzFmpFwUpdate.h"
#include "EzFileBrowser/EzFeSetupBrowser.h"


#include <EzFmpUpdElinks.h>


#ifndef __EZ_FILE_BROWSER_AUX__H__
#define __EZ_FILE_BROWSER_AUX__H__

// {DAF429E4-E3EB-4f66-80E6-C6718F15F1C6}
#define EZ_FMP_SYNC_DATA_PROTOCOL_GUID   \
    { 0xdaf429e4, 0xe3eb, 0x4f66, { 0x80, 0xe6, 0xc6, 0x71, 0x8f, 0x15, 0xf1, 0xc6 } }



typedef enum
{
    En_EzFmpBinNone = 0,
    En_EzFmpBin,
    En_EzFmpDrv
} EN_EZ_FMP_BIN_TYPE;

typedef struct{
    EN_EZ_FMP_BIN_TYPE          FmpBinOrDrv;            // FALSE: FmpBin, TRUE: FmpDrv
    EN_EZ_FMP_DEVICE_TYPE       FmpUpdType;            // 1: TpmFwUpd, 2: Generic/Oem Fmp Upd
    BOOLEAN                     LoadIntBindFmpDrv;     // 0: Disable, 1: Enable
} EZ_FMP_EXT_FLAG;


typedef
EFI_STATUS
(EFIAPI *EZFMP_SET_FMP_FWUPD_PROC)(
    IN UINT8            *ImageBuf,
    IN UINTN            ImageSize
);

typedef
EFI_STATUS
(EFIAPI *EZFMP_SHOW_SETUP_MSG_BOX)(
    IN CHAR16           *Msg,
    OUT UINT8           *YesNoSel
);

typedef
EFI_STATUS
(EFIAPI *EZFMP_SHOW_RPOGRESS_BAR)(
    IN CHAR16           *Title,
    IN CHAR16           *PercentMsg,
    IN UINTN            Percent
);

typedef struct _EZ_FMP_SYNC_DATA_PROTOCOL
{
    EZ_FMP_EXT_FLAG                         ExtUsed;
    EZFMP_SET_FMP_FWUPD_PROC                SetFmpFwUpdProc;
    EZFMP_SHOW_SETUP_MSG_BOX                ShowSetupMsgBox;
    EZFMP_SHOW_RPOGRESS_BAR                 ShowProgressStatus;
    EZ_FB_PROCESS_SELECT_FILE_FUNC          ProcessFile;
} EZ_FMP_SYNC_DATA_PROTOCOL;

typedef
EFI_STATUS
(EFIAPI DISP_DEV_TYPE_FWUPD_FUNC) (
    IN UINT8*       ImageBuf,
    IN UINTN        ImageSize
);

typedef
EFI_STATUS
(EFIAPI DISP_OEM_FMP_FWUPD_FUNC) (
    IN UINT8*       ImageBuf,
    IN UINTN        ImageSize,
    IN BOOLEAN      LoadIntBindFmpDrv
);

EFI_STATUS
EFIAPI
SetFmpFwUpdProc(
    UINT8*  ImageBuf,
    UINTN   ImageSize
);

EFI_STATUS
EFIAPI
ShowSetupMsgBox(
    CHAR16      *Msg,
    UINT8       *YesNoSel
);

EFI_STATUS
EFIAPI
ShowProgressStatus(
    CHAR16          *Title,
    CHAR16          *PercentMsg,
    UINTN           Percent
);

VOID
PrintBufMixChar(
    UINTN           BufSize,
    CONST UINT8*    Buffer
);


/**
  Print function: Wide String Print format output

  @param   Buffer      Input Buffer
  @param   BufferSize  Input Buffer Size
  @param   Format      Output format

  @return The number of Unicode characters in the produced output buffer not including the
          Null-terminator.
 */
UINTN BufSPrint(
    CHAR16      *Buffer,
    UINTN       BufferSize,
    CHAR16*     Format, ... );

EFI_STATUS
EFIAPI
ShowUpdateProgressCallBack(
    UINTN   Completion
);

#if defined(SMDBG_SUPPORT_LIB) && SMDBG_SUPPORT_LIB
#undef TRACE
#undef DEBUG
    #define DEBUG(Args) SMDbgTrace Args
    #define TRACE(Arguments) SMDbgTrace Arguments
    #undef  ASSERT_EFI_ERROR
    #undef  ASSERT
    #define ASSERT(Condition) if(!(Condition)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: %s\n",__FILE__, __LINE__, #Condition);\
        SMDbgStepBreak("");\
        }
    #define ASSERT_EFI_ERROR(Status) if(EFI_ERROR(Status)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: -%r\n",__FILE__, __LINE__, Status);\
        SMDbgStepBreak("");\
        }
#endif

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
//**********************************************************************
