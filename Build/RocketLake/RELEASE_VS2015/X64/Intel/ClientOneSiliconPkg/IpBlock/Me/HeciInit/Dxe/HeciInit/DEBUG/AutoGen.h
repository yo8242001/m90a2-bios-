/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_55E76644_78A5_4a82_A900_7126A5798892
#define _AUTOGENH_55E76644_78A5_4a82_A900_7126A5798892

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x55E76644, 0x78A5, 0x4a82, {0xA9, 0x00, 0x71, 0x26, 0xA5, 0x79, 0x88, 0x92}}

// Guids
extern EFI_GUID gMePlatformReadyToBootGuid;
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gEfiEventExitBootServicesGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gPchConfigHobGuid;
extern EFI_GUID gMeFspErrorTypeEop;
extern EFI_GUID gMeFspErrorTypeCallerId;
extern EFI_GUID gMeEDebugHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiVTUTF8Guid;
extern EFI_GUID gEfiVT100Guid;
extern EFI_GUID gEfiVT100PlusGuid;
extern EFI_GUID gEfiPcAnsiGuid;
extern EFI_GUID gEfiUartDevicePathGuid;
extern EFI_GUID gEfiSasDevicePathGuid;
extern EFI_GUID gEfiVirtualDiskGuid;
extern EFI_GUID gEfiVirtualCdGuid;
extern EFI_GUID gEfiPersistentVirtualDiskGuid;
extern EFI_GUID gEfiPersistentVirtualCdGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gEfiStatusCodeDataTypeStringGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeDxeConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gFspErrorInfoHobGuid;
extern EFI_GUID gStatusCodeDataTypeFspErrorGuid;

// Protocols
extern EFI_GUID gHeciProtocolGuid;
extern EFI_GUID gAmtReadyToBootProtocolGuid;
extern EFI_GUID gEfiSmbiosProtocolGuid;
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gHeciFlowProtocolGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetHandlerProtocolGuid;
extern EFI_GUID gMeSendEopInFspProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiDriverBindingProtocolGuid;
extern EFI_GUID gEfiSimpleTextOutProtocolGuid;
extern EFI_GUID gEfiGraphicsOutputProtocolGuid;
extern EFI_GUID gEfiHiiFontProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gEfiUgaDrawProtocolGuid;
extern EFI_GUID gEfiComponentNameProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gHeciAccessProtocolGuid;
extern EFI_GUID gHeciControlProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gHeciAccessSmmProtocolGuid;
extern EFI_GUID gHeciControlSmmProtocolGuid;
extern EFI_GUID gSmmHeciProtocolGuid;
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;
extern EFI_GUID gEfiS3SaveStateProtocolGuid;
extern EFI_GUID gDxeMePolicyGuid;
extern EFI_GUID gPlatformMeHookProtocolGuid;
extern EFI_GUID gMeEopDoneProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdFwStsSmbiosType  824U
#define _PCD_PATCHABLE_VALUE_PcdFwStsSmbiosType  ((UINT8)0xDBU)
extern volatile   UINT8  _gPcd_BinaryPatch_PcdFwStsSmbiosType;
#define _PCD_GET_MODE_8_PcdFwStsSmbiosType  _gPcd_BinaryPatch_PcdFwStsSmbiosType
#define _PCD_PATCHABLE_PcdFwStsSmbiosType_SIZE 1
#define _PCD_GET_MODE_SIZE_PcdFwStsSmbiosType  _gPcd_BinaryPatch_Size_PcdFwStsSmbiosType 
extern UINTN _gPcd_BinaryPatch_Size_PcdFwStsSmbiosType; 
#define _PCD_SET_MODE_8_PcdFwStsSmbiosType(Value)  (_gPcd_BinaryPatch_PcdFwStsSmbiosType = (Value))
#define _PCD_SET_MODE_8_S_PcdFwStsSmbiosType(Value)  ((_gPcd_BinaryPatch_PcdFwStsSmbiosType = (Value)), RETURN_SUCCESS) 

#define _PCD_TOKEN_PcdFspWrapperEnable  822U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
InitializeHeci (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
