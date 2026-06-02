/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0E76D398_7F7A_489D_834D_58E687A6583F
#define _AUTOGENH_0E76D398_7F7A_489D_834D_58E687A6583F

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gHybridGraphicsInfoHobGuid;
extern EFI_GUID gHgAcpiTablePchStorageGuid;
extern EFI_GUID gHgAcpiTableStorageGuid;
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gSiConfigHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gSaNvsAreaProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_TOKEN_PcdHgEnable  825U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdHgEnable;
#define _PCD_GET_MODE_BOOL_PcdHgEnable  _gPcd_FixedAtBuild_PcdHgEnable
//#define _PCD_SET_MODE_BOOL_PcdHgEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdHgEnable 1
#define _PCD_SIZE_PcdHgEnable 1
#define _PCD_GET_MODE_SIZE_PcdHgEnable _PCD_SIZE_PcdHgEnable

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )

#define __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdSiPciExpressBaseAddress(GuidPtr)   __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
