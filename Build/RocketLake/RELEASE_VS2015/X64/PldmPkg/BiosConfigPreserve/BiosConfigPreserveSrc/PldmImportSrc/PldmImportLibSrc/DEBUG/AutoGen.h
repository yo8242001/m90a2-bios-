/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_00000000_0000_0000_0000_000000000000
#define _AUTOGENH_00000000_0000_0000_0000_000000000000

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gEfiFileInfoGuid;
extern GUID gEfiHashAlgorithmSha256Guid;
extern GUID gNvramPreserveStatusGuid;
extern GUID gEfiPldmTokenGuid;
extern GUID gAmiModulePkgTokenSpaceGuid;

// Protocols
extern GUID gAmiDigitalSignatureProtocolGuid;
extern GUID gEfiSimpleFileSystemProtocolGuid;
extern GUID gFlashProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdUseNewImageOnFlashUpdate  580U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdUseNewImageOnFlashUpdate;
#define _PCD_GET_MODE_BOOL_PcdUseNewImageOnFlashUpdate  _gPcd_FixedAtBuild_PcdUseNewImageOnFlashUpdate
//#define _PCD_SET_MODE_BOOL_PcdUseNewImageOnFlashUpdate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdUseNewImageOnFlashUpdate 0
#define _PCD_SIZE_PcdUseNewImageOnFlashUpdate 1
#define _PCD_GET_MODE_SIZE_PcdUseNewImageOnFlashUpdate _PCD_SIZE_PcdUseNewImageOnFlashUpdate


#ifdef __cplusplus
}
#endif

#endif
