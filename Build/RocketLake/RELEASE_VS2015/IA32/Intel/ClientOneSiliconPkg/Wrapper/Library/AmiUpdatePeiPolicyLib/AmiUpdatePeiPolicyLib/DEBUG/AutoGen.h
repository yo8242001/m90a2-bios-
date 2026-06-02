/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_CC0B1677_6153_4d7e_B74D_DBEB3BD78343
#define _AUTOGENH_CC0B1677_6153_4d7e_B74D_DBEB3BD78343

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gTxtBiosAcmPeiFileGuid;
extern EFI_GUID gSiConfigGuid;
extern EFI_GUID gAmiChipsetVariableGuid;
extern EFI_GUID gAmiCpuInternalInfoHobGuid;
extern EFI_GUID gPchConfigHobGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gMemoryConfigGuid;
extern EFI_GUID gMemoryConfigNoCrcGuid;
extern EFI_GUID gSaMiscPeiPreMemConfigGuid;
extern EFI_GUID gHybridGraphicsConfigGuid;
extern EFI_GUID gHostBridgePeiConfigGuid;
extern EFI_GUID gFspHobGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gSerialIoConfigGuid;
extern EFI_GUID gIoApicConfigGuid;
extern EFI_GUID gSmbusPreMemConfigGuid;
extern EFI_GUID gRtcConfigGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gAmiTcgPkgTokenSpaceGuid;
extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gEfiPeiStallPpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gPeiTpmInitializedPpiGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gAmiPeiBeforeMrcGuid;
extern EFI_GUID gAmiPeiAfterMrcGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdFspWrapperEnable  937U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspWrapperEnable 1
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable _PCD_SIZE_PcdFspWrapperEnable
#define _PCD_TOKEN_PcdFspModeSelection  783U
extern const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspModeSelection 0
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection _PCD_SIZE_PcdFspModeSelection
#define _PCD_TOKEN_PcdSerialIoUartNumber  971U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartNumber;
#define _PCD_GET_MODE_8_PcdSerialIoUartNumber  _gPcd_FixedAtBuild_PcdSerialIoUartNumber
//#define _PCD_SET_MODE_8_PcdSerialIoUartNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartNumber 2
#define _PCD_SIZE_PcdSerialIoUartNumber 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartNumber _PCD_SIZE_PcdSerialIoUartNumber
#define _PCD_TOKEN_PcdSmbusArpSupport  549U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSmbusArpSupport;
#define _PCD_GET_MODE_BOOL_PcdSmbusArpSupport  _gPcd_FixedAtBuild_PcdSmbusArpSupport
//#define _PCD_SET_MODE_BOOL_PcdSmbusArpSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbusArpSupport 0x0
#define _PCD_SIZE_PcdSmbusArpSupport 1
#define _PCD_GET_MODE_SIZE_PcdSmbusArpSupport _PCD_SIZE_PcdSmbusArpSupport
#define _PCD_TOKEN_PcdAmiOemUsbPerPortDisableSupport  547U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdAmiOemUsbPerPortDisableSupport;
#define _PCD_GET_MODE_BOOL_PcdAmiOemUsbPerPortDisableSupport  _gPcd_FixedAtBuild_PcdAmiOemUsbPerPortDisableSupport
//#define _PCD_SET_MODE_BOOL_PcdAmiOemUsbPerPortDisableSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAmiOemUsbPerPortDisableSupport 1
#define _PCD_SIZE_PcdAmiOemUsbPerPortDisableSupport 1
#define _PCD_GET_MODE_SIZE_PcdAmiOemUsbPerPortDisableSupport _PCD_SIZE_PcdAmiOemUsbPerPortDisableSupport
#define _PCD_TOKEN_PcdFspmUpdDataAddress  304U
#define _PCD_GET_MODE_32_PcdFspmUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspmUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspmUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspmUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))
#define _PCD_TOKEN_PcdFspsUpdDataAddress  305U
#define _PCD_GET_MODE_32_PcdFspsUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspsUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress  5U
#define _PCD_TOKEN_PcdCpuMicrocodePatchAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize  6U
#define _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchRegionSize  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchRegionSize LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))
#define _PCD_TOKEN_PcdAmiTpm2CurrentIrqNum  12U
#define _PCD_GET_MODE_32_PcdAmiTpm2CurrentIrqNum  LibPcdGet32(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum)
#define _PCD_GET_MODE_SIZE_PcdAmiTpm2CurrentIrqNum  LibPcdGetSize(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum)
#define _PCD_SET_MODE_32_PcdAmiTpm2CurrentIrqNum(Value)  LibPcdSet32(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum, (Value))
#define _PCD_SET_MODE_32_S_PcdAmiTpm2CurrentIrqNum(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum, (Value))
#define _PCD_TOKEN_PcdTpm2CurrentIrqNum  299U
#define _PCD_GET_MODE_32_PcdTpm2CurrentIrqNum  LibPcdGet32(_PCD_TOKEN_PcdTpm2CurrentIrqNum)
#define _PCD_GET_MODE_SIZE_PcdTpm2CurrentIrqNum  LibPcdGetSize(_PCD_TOKEN_PcdTpm2CurrentIrqNum)
#define _PCD_SET_MODE_32_PcdTpm2CurrentIrqNum(Value)  LibPcdSet32(_PCD_TOKEN_PcdTpm2CurrentIrqNum, (Value))
#define _PCD_SET_MODE_32_S_PcdTpm2CurrentIrqNum(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTpm2CurrentIrqNum, (Value))
#define _PCD_TOKEN_PcdAmiOrgSaDebugHook  3U
#define _PCD_GET_MODE_32_PcdAmiOrgSaDebugHook  LibPcdGet32(_PCD_TOKEN_PcdAmiOrgSaDebugHook)
#define _PCD_GET_MODE_SIZE_PcdAmiOrgSaDebugHook  LibPcdGetSize(_PCD_TOKEN_PcdAmiOrgSaDebugHook)
#define _PCD_SET_MODE_32_PcdAmiOrgSaDebugHook(Value)  LibPcdSet32(_PCD_TOKEN_PcdAmiOrgSaDebugHook, (Value))
#define _PCD_SET_MODE_32_S_PcdAmiOrgSaDebugHook(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAmiOrgSaDebugHook, (Value))
#define _PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc  4U
#define _PCD_GET_MODE_32_PcdAmiOrgSaMrcReturnFromSmc  LibPcdGet32(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc)
#define _PCD_GET_MODE_SIZE_PcdAmiOrgSaMrcReturnFromSmc  LibPcdGetSize(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc)
#define _PCD_SET_MODE_32_PcdAmiOrgSaMrcReturnFromSmc(Value)  LibPcdSet32(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc, (Value))
#define _PCD_SET_MODE_32_S_PcdAmiOrgSaMrcReturnFromSmc(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc, (Value))
#define _PCD_TOKEN_PcdSiliconInitTempMemBaseAddr  980U
extern const UINT32 _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr;
#define _PCD_GET_MODE_32_PcdSiliconInitTempMemBaseAddr  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr
//#define _PCD_SET_MODE_32_PcdSiliconInitTempMemBaseAddr  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempMemBaseAddr 0xFE600000
#define _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 4
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempMemBaseAddr _PCD_SIZE_PcdSiliconInitTempMemBaseAddr
#define _PCD_TOKEN_PcdIpuEnable  944U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdIpuEnable;
#define _PCD_GET_MODE_BOOL_PcdIpuEnable  _gPcd_FixedAtBuild_PcdIpuEnable
//#define _PCD_SET_MODE_BOOL_PcdIpuEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdIpuEnable 0
#define _PCD_SIZE_PcdIpuEnable 1
#define _PCD_GET_MODE_SIZE_PcdIpuEnable _PCD_SIZE_PcdIpuEnable
#define _PCD_TOKEN_PcdBiosGuardEnable  914U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBiosGuardEnable 1
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable _PCD_SIZE_PcdBiosGuardEnable

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress:0 \
  )

#define __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize:0 \
  )

#define __PCD_PcdCpuMicrocodePatchAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMicrocodePatchAddress(GuidPtr)   __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMicrocodePatchAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuMicrocodePatchRegionSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMicrocodePatchRegionSize(GuidPtr)   __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMicrocodePatchRegionSize_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
