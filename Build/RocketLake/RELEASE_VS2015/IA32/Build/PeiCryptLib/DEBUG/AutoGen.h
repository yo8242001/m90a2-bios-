/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9ECD2C5A_90F2_471B_8419_1DB62BD9CC27
#define _AUTOGENH_9ECD2C5A_90F2_471B_8419_1DB62BD9CC27

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiCryptoPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_AmiPcdCpMaxHeapSize  551U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdCpMaxHeapSize;
#define _PCD_GET_MODE_32_AmiPcdCpMaxHeapSize  _gPcd_FixedAtBuild_AmiPcdCpMaxHeapSize
//#define _PCD_SET_MODE_32_AmiPcdCpMaxHeapSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdCpMaxHeapSize 0x10000
#define _PCD_SIZE_AmiPcdCpMaxHeapSize 4
#define _PCD_GET_MODE_SIZE_AmiPcdCpMaxHeapSize _PCD_SIZE_AmiPcdCpMaxHeapSize
#define _PCD_TOKEN_AmiPcdCpHeapAddr  8U
#define _PCD_GET_MODE_32_AmiPcdCpHeapAddr  LibPcdGet32(_PCD_TOKEN_AmiPcdCpHeapAddr)
#define _PCD_GET_MODE_SIZE_AmiPcdCpHeapAddr  LibPcdGetSize(_PCD_TOKEN_AmiPcdCpHeapAddr)
#define _PCD_SET_MODE_32_AmiPcdCpHeapAddr(Value)  LibPcdSet32(_PCD_TOKEN_AmiPcdCpHeapAddr, (Value))
#define _PCD_SET_MODE_32_S_AmiPcdCpHeapAddr(Value)  LibPcdSet32S(_PCD_TOKEN_AmiPcdCpHeapAddr, (Value))

EFI_STATUS
EFIAPI
AmiPeiCryptLibConstructor (
  IN       EFI_PEI_FILE_HANDLE       FileHandle,
  IN CONST EFI_PEI_SERVICES          **PeiServices
  );


#ifdef __cplusplus
}
#endif

#endif
