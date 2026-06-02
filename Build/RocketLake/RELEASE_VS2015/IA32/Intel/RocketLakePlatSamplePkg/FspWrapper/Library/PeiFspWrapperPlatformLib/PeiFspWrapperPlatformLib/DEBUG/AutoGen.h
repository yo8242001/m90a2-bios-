/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B1EB436F_9188_4A54_A28C_F019A64ED9EA
#define _AUTOGENH_B1EB436F_9188_4A54_A28C_F019A64ED9EA

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gPchGlobalResetGuid;
extern GUID gMemoryConfigVariableGuid;
extern GUID gS3MemoryVariableGuid;
extern GUID gEfiAcpiVariableCompatiblityGuid;
extern GUID gIntelFsp2PkgTokenSpaceGuid;
extern GUID gEfiMdeModulePkgTokenSpaceGuid;

// PPIs
extern GUID gEfiPeiReadOnlyVariable2PpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdTemporaryRamBase  775U
extern const UINT32 _gPcd_FixedAtBuild_PcdTemporaryRamBase;
#define _PCD_GET_MODE_32_PcdTemporaryRamBase  _gPcd_FixedAtBuild_PcdTemporaryRamBase
//#define _PCD_SET_MODE_32_PcdTemporaryRamBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTemporaryRamBase 0xFEF00000
#define _PCD_SIZE_PcdTemporaryRamBase 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryRamBase _PCD_SIZE_PcdTemporaryRamBase
#define _PCD_TOKEN_PcdTemporaryRamSize  776U
extern const UINT32 _gPcd_FixedAtBuild_PcdTemporaryRamSize;
#define _PCD_GET_MODE_32_PcdTemporaryRamSize  _gPcd_FixedAtBuild_PcdTemporaryRamSize
//#define _PCD_SET_MODE_32_PcdTemporaryRamSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTemporaryRamSize 0x00080000
#define _PCD_SIZE_PcdTemporaryRamSize 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryRamSize _PCD_SIZE_PcdTemporaryRamSize
#define _PCD_TOKEN_PcdFrameworkCompatibilitySupport  646U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFrameworkCompatibilitySupport;
#define _PCD_GET_MODE_BOOL_PcdFrameworkCompatibilitySupport  _gPcd_FixedAtBuild_PcdFrameworkCompatibilitySupport
//#define _PCD_SET_MODE_BOOL_PcdFrameworkCompatibilitySupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD


#ifdef __cplusplus
}
#endif

#endif
