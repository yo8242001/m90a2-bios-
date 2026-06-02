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
extern GUID gSaSetupVariableGuid;
extern GUID gAmiChipsetModulePkgTokenSpaceGuid;

// Protocols
extern GUID gEfiDevicePathProtocolGuid;
extern GUID gAmiBoardPciInitProtocolGuid;
extern GUID gAmiOpromPolicyProtocolGuid;
extern GUID gAmiCsmOpromPolicyProtocolGuid;
extern GUID gEfiFirmwareVolume2ProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid  5U
#define _PCD_GET_MODE_PTR_PcdIntelGraphicsVBiosFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid)
#define _PCD_GET_MODE_SIZE_PcdIntelGraphicsVBiosFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid)
#define _PCD_SET_MODE_PTR_PcdIntelGraphicsVBiosFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdIntelGraphicsVBiosFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid, (SizeOfBuffer), (Buffer))


#ifdef __cplusplus
}
#endif

#endif
