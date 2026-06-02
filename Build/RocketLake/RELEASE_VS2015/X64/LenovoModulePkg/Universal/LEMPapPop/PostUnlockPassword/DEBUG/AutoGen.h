/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_981F03B9_7F27_4db8_B58C_20AF7A0AF192
#define _AUTOGENH_981F03B9_7F27_4db8_B58C_20AF7A0AF192

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gAmiTseSetupVarGuid;
extern GUID gAmiTseUserPasswordValidGuid;
extern GUID gAmiTseAdminPasswordValidGuid;
extern GUID gLenovoGlobalVariableGuid;
extern GUID gLenovoPkgTokenSpaceGuid;
extern GUID gEfiCapsuleVendorGuid;
extern GUID gEfiHobListGuid;
extern GUID gAmiRecoveryImageHobGuid;

// Protocols
extern GUID gEfiLEMPostFlagProtocolGuid;
extern GUID gEfiLEMSataPortOverrideProtocolGuid;
extern GUID gEfiLEMSataPortOverride2ProtocolGuid;
extern GUID gLemPasswordStoreProtocolGuid;
extern GUID gEfiLenovoPasswordEncodeProtocolGuid;
extern GUID gLEMFingerPrintProtocolGuid;
extern GUID gEfiLEMDiskRelated2ProtocolGuid;
extern GUID gLemRomLayoutProtocolGuid;
extern GUID gCollectBootInfoProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx  436U
#define _PCD_GET_MODE_16_LnvRequirePswAtReadyToBootEnterMebx  LibPcdGet16(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx)
#define _PCD_GET_MODE_SIZE_LnvRequirePswAtReadyToBootEnterMebx  LibPcdGetSize(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx)
#define _PCD_SET_MODE_16_LnvRequirePswAtReadyToBootEnterMebx(Value)  LibPcdSet16(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx, (Value))
#define _PCD_SET_MODE_16_S_LnvRequirePswAtReadyToBootEnterMebx(Value)  LibPcdSet16S(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx, (Value))


#ifdef __cplusplus
}
#endif

#endif
