/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_16271FCA_55D9_4a33_93FC_5A3EB128DEB6
#define _AUTOGENH_16271FCA_55D9_4a33_93FC_5A3EB128DEB6

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x16271FCA, 0x55D9, 0x4a33, {0x93, 0xFC, 0x5A, 0x3E, 0xB1, 0x28, 0xDE, 0xB6}}

// Guids
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gAmiBoardIdHobGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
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
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;

// Protocols
extern EFI_GUID gAmiEfiCrbInfoProtocolGuid;
extern EFI_GUID gAmiSmbiosProtocolGuid;
extern EFI_GUID gAmiHddSecurityEndProtocolGuid;
extern EFI_GUID gAmiAhciBusProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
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
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))

#define _PCD_TOKEN_PcdEcSmiGpio  73U
#define _PCD_GET_MODE_32_PcdEcSmiGpio  LibPcdGet32(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_GET_MODE_SIZE_PcdEcSmiGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_SET_MODE_32_PcdEcSmiGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcSmiGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcSmiGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcSmiGpio, (Value))

#define _PCD_TOKEN_PcdEcLowPowerExitGpio  69U
#define _PCD_GET_MODE_32_PcdEcLowPowerExitGpio  LibPcdGet32(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_GET_MODE_SIZE_PcdEcLowPowerExitGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_SET_MODE_32_PcdEcLowPowerExitGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcLowPowerExitGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))

#define _PCD_TOKEN_PcdPciReservedMemAbove4GBBase  309U
#define _PCD_GET_MODE_64_PcdPciReservedMemAbove4GBBase  LibPcdGet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemAbove4GBBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase)
#define _PCD_SET_MODE_64_PcdPciReservedMemAbove4GBBase(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedMemAbove4GBBase(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase, (Value))

#define _PCD_TOKEN_PcdPciReservedMemAbove4GBLimit  310U
#define _PCD_GET_MODE_64_PcdPciReservedMemAbove4GBLimit  LibPcdGet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemAbove4GBLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit)
#define _PCD_SET_MODE_64_PcdPciReservedMemAbove4GBLimit(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedMemAbove4GBLimit(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemAbove4GBBase  313U
#define _PCD_GET_MODE_64_PcdPciReservedPMemAbove4GBBase  LibPcdGet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemAbove4GBBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase)
#define _PCD_SET_MODE_64_PcdPciReservedPMemAbove4GBBase(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedPMemAbove4GBBase(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit  314U
#define _PCD_GET_MODE_64_PcdPciReservedPMemAbove4GBLimit  LibPcdGet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemAbove4GBLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit)
#define _PCD_SET_MODE_64_PcdPciReservedPMemAbove4GBLimit(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedPMemAbove4GBLimit(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit, (Value))

#define _PCD_TOKEN_PcdPciReservedMemBase  311U
#define _PCD_GET_MODE_32_PcdPciReservedMemBase  LibPcdGet32(_PCD_TOKEN_PcdPciReservedMemBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemBase)
#define _PCD_SET_MODE_32_PcdPciReservedMemBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedMemBase, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedMemBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedMemBase, (Value))

#define _PCD_TOKEN_PcdPciReservedMemLimit  312U
#define _PCD_GET_MODE_32_PcdPciReservedMemLimit  LibPcdGet32(_PCD_TOKEN_PcdPciReservedMemLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemLimit)
#define _PCD_SET_MODE_32_PcdPciReservedMemLimit(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedMemLimit, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedMemLimit(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedMemLimit, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemBase  315U
#define _PCD_GET_MODE_32_PcdPciReservedPMemBase  LibPcdGet32(_PCD_TOKEN_PcdPciReservedPMemBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemBase)
#define _PCD_SET_MODE_32_PcdPciReservedPMemBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedPMemBase, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedPMemBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedPMemBase, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemLimit  316U
#define _PCD_GET_MODE_32_PcdPciReservedPMemLimit  LibPcdGet32(_PCD_TOKEN_PcdPciReservedPMemLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemLimit)
#define _PCD_SET_MODE_32_PcdPciReservedPMemLimit(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedPMemLimit, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedPMemLimit(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedPMemLimit, (Value))

#define _PCD_TOKEN_PcdVTdPolicyPropertyMask  307U
#define _PCD_GET_MODE_8_PcdVTdPolicyPropertyMask  LibPcdGet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_GET_MODE_SIZE_PcdVTdPolicyPropertyMask  LibPcdGetSize(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_SET_MODE_8_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_SET_MODE_8_S_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8S(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))

#define _PCD_TOKEN_PcdEcMajorRevision  70U
#define _PCD_GET_MODE_8_PcdEcMajorRevision  LibPcdGet8(_PCD_TOKEN_PcdEcMajorRevision)
#define _PCD_GET_MODE_SIZE_PcdEcMajorRevision  LibPcdGetSize(_PCD_TOKEN_PcdEcMajorRevision)
#define _PCD_SET_MODE_8_PcdEcMajorRevision(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcMajorRevision, (Value))
#define _PCD_SET_MODE_8_S_PcdEcMajorRevision(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcMajorRevision, (Value))

#define _PCD_TOKEN_PcdEcMinorRevision  71U
#define _PCD_GET_MODE_8_PcdEcMinorRevision  LibPcdGet8(_PCD_TOKEN_PcdEcMinorRevision)
#define _PCD_GET_MODE_SIZE_PcdEcMinorRevision  LibPcdGetSize(_PCD_TOKEN_PcdEcMinorRevision)
#define _PCD_SET_MODE_8_PcdEcMinorRevision(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcMinorRevision, (Value))
#define _PCD_SET_MODE_8_S_PcdEcMinorRevision(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcMinorRevision, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
CrbDxeInit (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
