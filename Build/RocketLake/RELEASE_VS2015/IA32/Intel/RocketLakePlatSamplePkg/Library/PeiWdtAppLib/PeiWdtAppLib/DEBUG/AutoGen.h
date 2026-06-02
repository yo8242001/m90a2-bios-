/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_F6139A5F_9B75_431A_83C3_8986A72B42F1
#define _AUTOGENH_F6139A5F_9B75_431A_83C3_8986A72B42F1

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gWdtPersistentDataGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// PPIs
extern EFI_GUID gWdtPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe  321U
#define _PCD_GET_MODE_8_PcdWdtTimeoutBetweenPeiDxe  LibPcdGet8(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe)
#define _PCD_GET_MODE_SIZE_PcdWdtTimeoutBetweenPeiDxe  LibPcdGetSize(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe)
#define _PCD_SET_MODE_8_PcdWdtTimeoutBetweenPeiDxe(Value)  LibPcdSet8(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe, (Value))
#define _PCD_SET_MODE_8_S_PcdWdtTimeoutBetweenPeiDxe(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe, (Value))


#ifdef __cplusplus
}
#endif

#endif
