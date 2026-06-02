/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0D1ED2F7_E92B_4562_92DD_5C82EC917EAE
#define _AUTOGENH_0D1ED2F7_E92B_4562_92DD_5C82EC917EAE

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x0D1ED2F7, 0xE92B, 0x4562, {0x92, 0xDD, 0x5C, 0x82, 0xEC, 0x91, 0x7E, 0xAE}}

// Guids
extern EFI_GUID gIntelFitPkgTokenSpaceGuid;
extern EFI_GUID gCrbPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiGlobalVariableGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gAmiPeiCrbInfoPpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gIntelFitPkgTokenSpaceGuid;
extern EFI_GUID gCrbPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag  536870949U
#define _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag  _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag
#define _PCD_GET_MODE_8_PcdFaultTolerancePublishOriFvFlag  LibPcdGetEx8(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag)
#define _PCD_GET_MODE_SIZE_PcdFaultTolerancePublishOriFvFlag LibPcdGetExSize(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag)
#define _PCD_SET_MODE_8_PcdFaultTolerancePublishOriFvFlag(Value)  LibPcdSetEx8(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag, (Value))
#define _PCD_SET_MODE_8_S_PcdFaultTolerancePublishOriFvFlag(Value)  LibPcdSetEx8S(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag, (Value))

#define _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorybaseAddress  16777221U
#define _PCD_TOKEN_PcdFvAfterMemorybaseAddress  _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorybaseAddress
#define _PCD_GET_MODE_32_PcdFvAfterMemorybaseAddress  LibPcdGetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorybaseAddress)
#define _PCD_GET_MODE_SIZE_PcdFvAfterMemorybaseAddress LibPcdGetExSize(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorybaseAddress)
#define _PCD_SET_MODE_32_PcdFvAfterMemorybaseAddress(Value)  LibPcdSetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorybaseAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFvAfterMemorybaseAddress(Value)  LibPcdSetEx32S(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorybaseAddress, (Value))

#define _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorysize  16777222U
#define _PCD_TOKEN_PcdFvAfterMemorysize  _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorysize
#define _PCD_GET_MODE_32_PcdFvAfterMemorysize  LibPcdGetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorysize)
#define _PCD_GET_MODE_SIZE_PcdFvAfterMemorysize LibPcdGetExSize(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorysize)
#define _PCD_SET_MODE_32_PcdFvAfterMemorysize(Value)  LibPcdSetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorysize, (Value))
#define _PCD_SET_MODE_32_S_PcdFvAfterMemorysize(Value)  LibPcdSetEx32S(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvAfterMemorysize, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdFaultTolerancePublishOriFvFlag_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gIntelFitPkgTokenSpaceGuid) ? _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag:0 \
  )

#define __PCD_PcdFvAfterMemorybaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorybaseAddress:0 \
  )

#define __PCD_PcdFvAfterMemorysize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorysize:0 \
  )

#define __PCD_PcdFaultTolerancePublishOriFvFlag_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gIntelFitPkgTokenSpaceGuid) ? _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag:0 \
  )
#define _PCD_TOKEN_EX_PcdFaultTolerancePublishOriFvFlag(GuidPtr)   __PCD_PcdFaultTolerancePublishOriFvFlag_ADDR_CMP(GuidPtr) ? __PCD_PcdFaultTolerancePublishOriFvFlag_ADDR_CMP(GuidPtr) : __PCD_PcdFaultTolerancePublishOriFvFlag_VAL_CMP(GuidPtr)  

#define __PCD_PcdFvAfterMemorybaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorybaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdFvAfterMemorybaseAddress(GuidPtr)   __PCD_PcdFvAfterMemorybaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdFvAfterMemorybaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdFvAfterMemorybaseAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdFvAfterMemorysize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvAfterMemorysize:0 \
  )
#define _PCD_TOKEN_EX_PcdFvAfterMemorysize(GuidPtr)   __PCD_PcdFvAfterMemorysize_ADDR_CMP(GuidPtr) ? __PCD_PcdFvAfterMemorysize_ADDR_CMP(GuidPtr) : __PCD_PcdFvAfterMemorysize_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
CrbPeiInit (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
