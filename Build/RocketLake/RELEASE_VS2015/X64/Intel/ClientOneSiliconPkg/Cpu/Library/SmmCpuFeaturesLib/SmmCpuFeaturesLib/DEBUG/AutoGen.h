/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C462F62F_ACCA_49d1_8C98_3E62212DFB2A
#define _AUTOGENH_C462F62F_ACCA_49d1_8C98_3E62212DFB2A

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gMsegSmramGuid;
extern EFI_GUID gTxtInfoHobGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiSmmAccess2ProtocolGuid;
extern EFI_GUID gEfiMpServiceProtocolGuid;
extern EFI_GUID gEfiSmmEndOfDxeProtocolGuid;
extern EFI_GUID gEfiSmMonitorInitProtocolGuid;
extern EFI_GUID gSmmResourceConfigProtocolGuid;
extern EFI_GUID gDxeCpuPolicyProtocolGuid;
extern EFI_GUID gEdkiiSmmMemoryAttributeProtocolGuid;
extern EFI_GUID gEfiSmmReadyToLockProtocolGuid;
extern EFI_GUID gSpsRing3ExceptionHandlerProtocolGuid;
extern EFI_GUID gEfiSpaLogOutputProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdCpuSmmDebug  895U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuSmmDebug;
#define _PCD_GET_MODE_BOOL_PcdCpuSmmDebug  _gPcd_FixedAtBuild_PcdCpuSmmDebug
//#define _PCD_SET_MODE_BOOL_PcdCpuSmmDebug  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_TOKEN_PcdCpuSmmStackGuard  904U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuSmmStackGuard;
#define _PCD_GET_MODE_BOOL_PcdCpuSmmStackGuard  _gPcd_FixedAtBuild_PcdCpuSmmStackGuard
//#define _PCD_SET_MODE_BOOL_PcdCpuSmmStackGuard  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_TOKEN_PcdCpuSmmFeatureControlMsrLock  897U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuSmmFeatureControlMsrLock;
#define _PCD_GET_MODE_BOOL_PcdCpuSmmFeatureControlMsrLock  _gPcd_FixedAtBuild_PcdCpuSmmFeatureControlMsrLock
//#define _PCD_SET_MODE_BOOL_PcdCpuSmmFeatureControlMsrLock  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber  2U
#define _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber
#define _PCD_GET_MODE_32_PcdCpuMaxLogicalProcessorNumber  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_GET_MODE_SIZE_PcdCpuMaxLogicalProcessorNumber LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_SET_MODE_32_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_TOKEN_PcdCpuSmmProtectedModeEnable  809U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuSmmProtectedModeEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuSmmProtectedModeEnable  _gPcd_FixedAtBuild_PcdCpuSmmProtectedModeEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuSmmProtectedModeEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuSmmProtectedModeEnable 0
#define _PCD_SIZE_PcdCpuSmmProtectedModeEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuSmmProtectedModeEnable _PCD_SIZE_PcdCpuSmmProtectedModeEnable
#define _PCD_TOKEN_PcdCpuSmmSmrr2Base  810U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuSmmSmrr2Base;
#define _PCD_GET_MODE_32_PcdCpuSmmSmrr2Base  _gPcd_FixedAtBuild_PcdCpuSmmSmrr2Base
//#define _PCD_SET_MODE_32_PcdCpuSmmSmrr2Base  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuSmmSmrr2Base 0
#define _PCD_SIZE_PcdCpuSmmSmrr2Base 4
#define _PCD_GET_MODE_SIZE_PcdCpuSmmSmrr2Base _PCD_SIZE_PcdCpuSmmSmrr2Base
#define _PCD_TOKEN_PcdCpuSmmSmrr2Size  812U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuSmmSmrr2Size;
#define _PCD_GET_MODE_32_PcdCpuSmmSmrr2Size  _gPcd_FixedAtBuild_PcdCpuSmmSmrr2Size
//#define _PCD_SET_MODE_32_PcdCpuSmmSmrr2Size  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuSmmSmrr2Size 0
#define _PCD_SIZE_PcdCpuSmmSmrr2Size 4
#define _PCD_GET_MODE_SIZE_PcdCpuSmmSmrr2Size _PCD_SIZE_PcdCpuSmmSmrr2Size
#define _PCD_TOKEN_PcdCpuSmmSmrr2CacheType  811U
extern const UINT8 _gPcd_FixedAtBuild_PcdCpuSmmSmrr2CacheType;
#define _PCD_GET_MODE_8_PcdCpuSmmSmrr2CacheType  _gPcd_FixedAtBuild_PcdCpuSmmSmrr2CacheType
//#define _PCD_SET_MODE_8_PcdCpuSmmSmrr2CacheType  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuSmmSmrr2CacheType 5
#define _PCD_SIZE_PcdCpuSmmSmrr2CacheType 1
#define _PCD_GET_MODE_SIZE_PcdCpuSmmSmrr2CacheType _PCD_SIZE_PcdCpuSmmSmrr2CacheType
#define _PCD_TOKEN_PcdCpuMsegSize  890U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuMsegSize;
#define _PCD_GET_MODE_32_PcdCpuMsegSize  _gPcd_FixedAtBuild_PcdCpuMsegSize
//#define _PCD_SET_MODE_32_PcdCpuMsegSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuMsegSize 0xFA000
#define _PCD_SIZE_PcdCpuMsegSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuMsegSize _PCD_SIZE_PcdCpuMsegSize
#define _PCD_TOKEN_PcdPpamEnable  832U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPpamEnable;
#define _PCD_GET_MODE_BOOL_PcdPpamEnable  _gPcd_FixedAtBuild_PcdPpamEnable
//#define _PCD_SET_MODE_BOOL_PcdPpamEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPpamEnable 1
#define _PCD_SIZE_PcdPpamEnable 1
#define _PCD_GET_MODE_SIZE_PcdPpamEnable _PCD_SIZE_PcdPpamEnable
#define _PCD_TOKEN_PcdCpuSmmShadowStackSize  903U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuSmmShadowStackSize;
#define _PCD_GET_MODE_32_PcdCpuSmmShadowStackSize  _gPcd_FixedAtBuild_PcdCpuSmmShadowStackSize
//#define _PCD_SET_MODE_32_PcdCpuSmmShadowStackSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuSmmShadowStackSize 0x2000
#define _PCD_SIZE_PcdCpuSmmShadowStackSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuSmmShadowStackSize _PCD_SIZE_PcdCpuSmmShadowStackSize
#define _PCD_TOKEN_PcdSmmTestRsvMemorySize  859U
extern const UINT32 _gPcd_FixedAtBuild_PcdSmmTestRsvMemorySize;
#define _PCD_GET_MODE_32_PcdSmmTestRsvMemorySize  _gPcd_FixedAtBuild_PcdSmmTestRsvMemorySize
//#define _PCD_SET_MODE_32_PcdSmmTestRsvMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmmTestRsvMemorySize 0x0
#define _PCD_SIZE_PcdSmmTestRsvMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdSmmTestRsvMemorySize _PCD_SIZE_PcdSmmTestRsvMemorySize
#define _PCD_TOKEN_PcdControlFlowEnforcementPropertyMask  673U
extern const UINT32 _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask;
#define _PCD_GET_MODE_32_PcdControlFlowEnforcementPropertyMask  _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask
//#define _PCD_SET_MODE_32_PcdControlFlowEnforcementPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdControlFlowEnforcementPropertyMask 0x0
#define _PCD_SIZE_PcdControlFlowEnforcementPropertyMask 4
#define _PCD_GET_MODE_SIZE_PcdControlFlowEnforcementPropertyMask _PCD_SIZE_PcdControlFlowEnforcementPropertyMask
#define _PCD_TOKEN_PcdSpsBinFile  864U
extern const UINT8 _gPcd_FixedAtBuild_PcdSpsBinFile[];
#define _PCD_GET_MODE_PTR_PcdSpsBinFile  (VOID *)_gPcd_FixedAtBuild_PcdSpsBinFile
//#define _PCD_SET_MODE_PTR_PcdSpsBinFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpsBinFile (VOID *)_gPcd_FixedAtBuild_PcdSpsBinFile
#define _PCD_SIZE_PcdSpsBinFile 16
#define _PCD_GET_MODE_SIZE_PcdSpsBinFile _PCD_SIZE_PcdSpsBinFile
#define _PCD_TOKEN_PcdSpaBinFile  861U
extern const UINT8 _gPcd_FixedAtBuild_PcdSpaBinFile[];
#define _PCD_GET_MODE_PTR_PcdSpaBinFile  (VOID *)_gPcd_FixedAtBuild_PcdSpaBinFile
//#define _PCD_SET_MODE_PTR_PcdSpaBinFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpaBinFile (VOID *)_gPcd_FixedAtBuild_PcdSpaBinFile
#define _PCD_SIZE_PcdSpaBinFile 16
#define _PCD_GET_MODE_SIZE_PcdSpaBinFile _PCD_SIZE_PcdSpaBinFile
#define _PCD_TOKEN_PcdSpsSmmEntryPointBinFile  865U
extern const UINT8 _gPcd_FixedAtBuild_PcdSpsSmmEntryPointBinFile[];
#define _PCD_GET_MODE_PTR_PcdSpsSmmEntryPointBinFile  (VOID *)_gPcd_FixedAtBuild_PcdSpsSmmEntryPointBinFile
//#define _PCD_SET_MODE_PTR_PcdSpsSmmEntryPointBinFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpsSmmEntryPointBinFile (VOID *)_gPcd_FixedAtBuild_PcdSpsSmmEntryPointBinFile
#define _PCD_SIZE_PcdSpsSmmEntryPointBinFile 16
#define _PCD_GET_MODE_SIZE_PcdSpsSmmEntryPointBinFile _PCD_SIZE_PcdSpsSmmEntryPointBinFile
#define _PCD_TOKEN_PcdSmmEntryPointBinFile  858U
extern const UINT8 _gPcd_FixedAtBuild_PcdSmmEntryPointBinFile[];
#define _PCD_GET_MODE_PTR_PcdSmmEntryPointBinFile  (VOID *)_gPcd_FixedAtBuild_PcdSmmEntryPointBinFile
//#define _PCD_SET_MODE_PTR_PcdSmmEntryPointBinFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmmEntryPointBinFile (VOID *)_gPcd_FixedAtBuild_PcdSmmEntryPointBinFile
#define _PCD_SIZE_PcdSmmEntryPointBinFile 16
#define _PCD_GET_MODE_SIZE_PcdSmmEntryPointBinFile _PCD_SIZE_PcdSmmEntryPointBinFile
#define _PCD_TOKEN_PcdSpaSmmEntryPointBinFile  863U
extern const UINT8 _gPcd_FixedAtBuild_PcdSpaSmmEntryPointBinFile[];
#define _PCD_GET_MODE_PTR_PcdSpaSmmEntryPointBinFile  (VOID *)_gPcd_FixedAtBuild_PcdSpaSmmEntryPointBinFile
//#define _PCD_SET_MODE_PTR_PcdSpaSmmEntryPointBinFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpaSmmEntryPointBinFile (VOID *)_gPcd_FixedAtBuild_PcdSpaSmmEntryPointBinFile
#define _PCD_SIZE_PcdSpaSmmEntryPointBinFile 16
#define _PCD_GET_MODE_SIZE_PcdSpaSmmEntryPointBinFile _PCD_SIZE_PcdSpaSmmEntryPointBinFile
#define _PCD_TOKEN_PcdCpuSmmStackSize  905U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuSmmStackSize;
#define _PCD_GET_MODE_32_PcdCpuSmmStackSize  _gPcd_FixedAtBuild_PcdCpuSmmStackSize
//#define _PCD_SET_MODE_32_PcdCpuSmmStackSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuSmmStackSize 0x20000
#define _PCD_SIZE_PcdCpuSmmStackSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuSmmStackSize _PCD_SIZE_PcdCpuSmmStackSize
#define _PCD_TOKEN_VtdEngine1BaseAddeess  872U
extern const UINT32 _gPcd_FixedAtBuild_VtdEngine1BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine1BaseAddeess  _gPcd_FixedAtBuild_VtdEngine1BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine1BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_VtdEngine1BaseAddeess 0xFED90000
#define _PCD_SIZE_VtdEngine1BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine1BaseAddeess _PCD_SIZE_VtdEngine1BaseAddeess
#define _PCD_TOKEN_VtdEngine4BaseAddeess  875U
extern const UINT32 _gPcd_FixedAtBuild_VtdEngine4BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine4BaseAddeess  _gPcd_FixedAtBuild_VtdEngine4BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine4BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_VtdEngine4BaseAddeess 0xFED84000
#define _PCD_SIZE_VtdEngine4BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine4BaseAddeess _PCD_SIZE_VtdEngine4BaseAddeess
#define _PCD_TOKEN_PcdSoftwareGuardEnable  860U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSoftwareGuardEnable 0
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable _PCD_SIZE_PcdSoftwareGuardEnable
#define _PCD_TOKEN_PcdSpsStateSaveEnable  866U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSpsStateSaveEnable;
#define _PCD_GET_MODE_BOOL_PcdSpsStateSaveEnable  _gPcd_FixedAtBuild_PcdSpsStateSaveEnable
//#define _PCD_SET_MODE_BOOL_PcdSpsStateSaveEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpsStateSaveEnable 0
#define _PCD_SIZE_PcdSpsStateSaveEnable 1
#define _PCD_GET_MODE_SIZE_PcdSpsStateSaveEnable _PCD_SIZE_PcdSpsStateSaveEnable
#define _PCD_TOKEN_PcdSpaEnable  862U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSpaEnable;
#define _PCD_GET_MODE_BOOL_PcdSpaEnable  _gPcd_FixedAtBuild_PcdSpaEnable
//#define _PCD_SET_MODE_BOOL_PcdSpaEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpaEnable 0
#define _PCD_SIZE_PcdSpaEnable 1
#define _PCD_GET_MODE_SIZE_PcdSpaEnable _PCD_SIZE_PcdSpaEnable
#define _PCD_TOKEN_PcdCpuSmmRestrictedMemoryAccess  902U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuSmmRestrictedMemoryAccess;
#define _PCD_GET_MODE_BOOL_PcdCpuSmmRestrictedMemoryAccess  _gPcd_FixedAtBuild_PcdCpuSmmRestrictedMemoryAccess
//#define _PCD_SET_MODE_BOOL_PcdCpuSmmRestrictedMemoryAccess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuSmmRestrictedMemoryAccess 1
#define _PCD_SIZE_PcdCpuSmmRestrictedMemoryAccess 1
#define _PCD_GET_MODE_SIZE_PcdCpuSmmRestrictedMemoryAccess _PCD_SIZE_PcdCpuSmmRestrictedMemoryAccess

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )

#define __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMaxLogicalProcessorNumber(GuidPtr)   __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  

EFI_STATUS
EFIAPI
SmmCpuFeaturesLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
