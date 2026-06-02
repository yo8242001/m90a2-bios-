/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_72D5A6BC_0A3D_41C8_9B88_25A204F60296
#define _AUTOGENH_72D5A6BC_0A3D_41C8_9B88_25A204F60296

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiCryptoPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_AmiPcdCpMaxHeapSize  549U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdCpMaxHeapSize;
#define _PCD_GET_MODE_32_AmiPcdCpMaxHeapSize  _gPcd_FixedAtBuild_AmiPcdCpMaxHeapSize
//#define _PCD_SET_MODE_32_AmiPcdCpMaxHeapSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdCpMaxHeapSize 0x10000
#define _PCD_SIZE_AmiPcdCpMaxHeapSize 4
#define _PCD_GET_MODE_SIZE_AmiPcdCpMaxHeapSize _PCD_SIZE_AmiPcdCpMaxHeapSize

EFI_STATUS
EFIAPI
AmiCryptLibRunConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
AmiCryptLibRunDestructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
