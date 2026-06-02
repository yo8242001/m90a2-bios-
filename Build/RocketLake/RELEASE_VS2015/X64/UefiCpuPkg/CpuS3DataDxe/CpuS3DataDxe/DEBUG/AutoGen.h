/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_4D2E57EE_0E3F_44DD_93C4_D3B57E96945D
#define _AUTOGENH_4D2E57EE_0E3F_44DD_93C4_D3B57E96945D

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x4D2E57EE, 0x0E3F, 0x44DD, {0x93, 0xC4, 0xD3, 0xB5, 0x7E, 0x96, 0x94, 0x5D}}

// Guids
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiMpServiceProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdCpuApStackSize  882U
#define _PCD_SIZE_PcdCpuApStackSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuApStackSize  _PCD_SIZE_PcdCpuApStackSize 
#define _PCD_VALUE_PcdCpuApStackSize  0x8000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuApStackSize;
#define _PCD_GET_MODE_32_PcdCpuApStackSize  _gPcd_FixedAtBuild_PcdCpuApStackSize
//#define _PCD_SET_MODE_32_PcdCpuApStackSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress  1610612752U
#define _PCD_TOKEN_PcdCpuS3DataAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress
#define _PCD_GET_MODE_64_PcdCpuS3DataAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuS3DataAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_SET_MODE_64_PcdCpuS3DataAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuS3DataAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))

#define _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable  17825792U
#define _PCD_TOKEN_PcdAcpiS3Enable  _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable
#define _PCD_GET_MODE_BOOL_PcdAcpiS3Enable  LibPcdGetExBool(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable)
#define _PCD_GET_MODE_SIZE_PcdAcpiS3Enable LibPcdGetExSize(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable)
#define _PCD_SET_MODE_BOOL_PcdAcpiS3Enable(Value)  LibPcdSetExBool(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiS3Enable(Value)  LibPcdSetExBoolS(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress:0 \
  )

#define __PCD_PcdAcpiS3Enable_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable:0 \
  )

#define __PCD_PcdCpuS3DataAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuS3DataAddress(GuidPtr)   __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr) : __PCD_PcdCpuS3DataAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdAcpiS3Enable_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable:0 \
  )
#define _PCD_TOKEN_EX_PcdAcpiS3Enable(GuidPtr)   __PCD_PcdAcpiS3Enable_ADDR_CMP(GuidPtr) ? __PCD_PcdAcpiS3Enable_ADDR_CMP(GuidPtr) : __PCD_PcdAcpiS3Enable_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
CpuS3DataInitialize (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
