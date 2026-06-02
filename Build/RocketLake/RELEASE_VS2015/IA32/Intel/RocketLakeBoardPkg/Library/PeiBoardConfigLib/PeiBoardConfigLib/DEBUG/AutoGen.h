/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_AA9812A8_1BA6_40AD_A846_50D0BC29C38C
#define _AUTOGENH_AA9812A8_1BA6_40AD_A846_50D0BC29C38C

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gBootStateAfterCapsuleGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gBoardModuleTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdAcpiDefaultOemTableId  295U
#define _PCD_GET_MODE_64_PcdAcpiDefaultOemTableId  LibPcdGet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemTableId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_SET_MODE_64_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_SET_MODE_64_S_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64S(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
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
#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_TOKEN_PcdEcEspiFlashSharingMode  62U
#define _PCD_GET_MODE_8_PcdEcEspiFlashSharingMode  LibPcdGet8(_PCD_TOKEN_PcdEcEspiFlashSharingMode)
#define _PCD_GET_MODE_SIZE_PcdEcEspiFlashSharingMode  LibPcdGetSize(_PCD_TOKEN_PcdEcEspiFlashSharingMode)
#define _PCD_SET_MODE_8_PcdEcEspiFlashSharingMode(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcEspiFlashSharingMode, (Value))
#define _PCD_SET_MODE_8_S_PcdEcEspiFlashSharingMode(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcEspiFlashSharingMode, (Value))
#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_TOKEN_PcdBoardBomId  20U
#define _PCD_GET_MODE_16_PcdBoardBomId  LibPcdGet16(_PCD_TOKEN_PcdBoardBomId)
#define _PCD_GET_MODE_SIZE_PcdBoardBomId  LibPcdGetSize(_PCD_TOKEN_PcdBoardBomId)
#define _PCD_SET_MODE_16_PcdBoardBomId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardBomId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardBomId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardBomId, (Value))
#define _PCD_TOKEN_PcdBoardRev  32U
#define _PCD_GET_MODE_16_PcdBoardRev  LibPcdGet16(_PCD_TOKEN_PcdBoardRev)
#define _PCD_GET_MODE_SIZE_PcdBoardRev  LibPcdGetSize(_PCD_TOKEN_PcdBoardRev)
#define _PCD_SET_MODE_16_PcdBoardRev(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardRev, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardRev(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardRev, (Value))
#define _PCD_TOKEN_PcdSpdPresent  237U
#define _PCD_GET_MODE_BOOL_PcdSpdPresent  LibPcdGetBool(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_GET_MODE_SIZE_PcdSpdPresent  LibPcdGetSize(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_SET_MODE_BOOL_PcdSpdPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSpdPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSpdPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSpdPresent, (Value))
#define _PCD_TOKEN_PcdBoardName  30U
#define _PCD_GET_MODE_PTR_PcdBoardName  LibPcdGetPtr(_PCD_TOKEN_PcdBoardName)
#define _PCD_GET_MODE_SIZE_PcdBoardName  LibPcdGetSize(_PCD_TOKEN_PcdBoardName)
#define _PCD_SET_MODE_PTR_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdBoardType  34U
#define _PCD_GET_MODE_8_PcdBoardType  LibPcdGet8(_PCD_TOKEN_PcdBoardType)
#define _PCD_GET_MODE_SIZE_PcdBoardType  LibPcdGetSize(_PCD_TOKEN_PcdBoardType)
#define _PCD_SET_MODE_8_PcdBoardType(Value)  LibPcdSet8(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_SET_MODE_8_S_PcdBoardType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_TOKEN_PcdDockAttached  61U
#define _PCD_GET_MODE_BOOL_PcdDockAttached  LibPcdGetBool(_PCD_TOKEN_PcdDockAttached)
#define _PCD_GET_MODE_SIZE_PcdDockAttached  LibPcdGetSize(_PCD_TOKEN_PcdDockAttached)
#define _PCD_SET_MODE_BOOL_PcdDockAttached(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDockAttached, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDockAttached(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDockAttached, (Value))
#define _PCD_TOKEN_PcdPlatformGeneration  211U
#define _PCD_GET_MODE_8_PcdPlatformGeneration  LibPcdGet8(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_GET_MODE_SIZE_PcdPlatformGeneration  LibPcdGetSize(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_SET_MODE_8_PcdPlatformGeneration(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformGeneration, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformGeneration(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformGeneration, (Value))
#define _PCD_TOKEN_PcdUsbTypeCSupport  274U
#define _PCD_GET_MODE_BOOL_PcdUsbTypeCSupport  LibPcdGetBool(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCSupport  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_SET_MODE_BOOL_PcdUsbTypeCSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdUsbTypeCSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))
#define _PCD_TOKEN_PcdCapsuleEnable  852U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCapsuleEnable;
#define _PCD_GET_MODE_BOOL_PcdCapsuleEnable  _gPcd_FixedAtBuild_PcdCapsuleEnable
//#define _PCD_SET_MODE_BOOL_PcdCapsuleEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCapsuleEnable 0
#define _PCD_SIZE_PcdCapsuleEnable 1
#define _PCD_GET_MODE_SIZE_PcdCapsuleEnable _PCD_SIZE_PcdCapsuleEnable
#define _PCD_TOKEN_PcdGpioGroupToGpeDw0  79U
#define _PCD_GET_MODE_32_PcdGpioGroupToGpeDw0  LibPcdGet32(_PCD_TOKEN_PcdGpioGroupToGpeDw0)
#define _PCD_GET_MODE_SIZE_PcdGpioGroupToGpeDw0  LibPcdGetSize(_PCD_TOKEN_PcdGpioGroupToGpeDw0)
#define _PCD_SET_MODE_32_PcdGpioGroupToGpeDw0(Value)  LibPcdSet32(_PCD_TOKEN_PcdGpioGroupToGpeDw0, (Value))
#define _PCD_SET_MODE_32_S_PcdGpioGroupToGpeDw0(Value)  LibPcdSet32S(_PCD_TOKEN_PcdGpioGroupToGpeDw0, (Value))
#define _PCD_TOKEN_PcdGpioGroupToGpeDw1  80U
#define _PCD_GET_MODE_32_PcdGpioGroupToGpeDw1  LibPcdGet32(_PCD_TOKEN_PcdGpioGroupToGpeDw1)
#define _PCD_GET_MODE_SIZE_PcdGpioGroupToGpeDw1  LibPcdGetSize(_PCD_TOKEN_PcdGpioGroupToGpeDw1)
#define _PCD_SET_MODE_32_PcdGpioGroupToGpeDw1(Value)  LibPcdSet32(_PCD_TOKEN_PcdGpioGroupToGpeDw1, (Value))
#define _PCD_SET_MODE_32_S_PcdGpioGroupToGpeDw1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdGpioGroupToGpeDw1, (Value))
#define _PCD_TOKEN_PcdGpioGroupToGpeDw2  81U
#define _PCD_GET_MODE_32_PcdGpioGroupToGpeDw2  LibPcdGet32(_PCD_TOKEN_PcdGpioGroupToGpeDw2)
#define _PCD_GET_MODE_SIZE_PcdGpioGroupToGpeDw2  LibPcdGetSize(_PCD_TOKEN_PcdGpioGroupToGpeDw2)
#define _PCD_SET_MODE_32_PcdGpioGroupToGpeDw2(Value)  LibPcdSet32(_PCD_TOKEN_PcdGpioGroupToGpeDw2, (Value))
#define _PCD_SET_MODE_32_S_PcdGpioGroupToGpeDw2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdGpioGroupToGpeDw2, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdDisableVpdGpioTable  1342177301U
#define _PCD_TOKEN_PcdDisableVpdGpioTable  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdDisableVpdGpioTable
#define _PCD_GET_MODE_BOOL_PcdDisableVpdGpioTable  LibPcdGetExBool(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable)
#define _PCD_GET_MODE_SIZE_PcdDisableVpdGpioTable LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable)
#define _PCD_SET_MODE_BOOL_PcdDisableVpdGpioTable(Value)  LibPcdSetExBool(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDisableVpdGpioTable(Value)  LibPcdSetExBoolS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTable  1342177305U
#define _PCD_TOKEN_PcdBoardGpioTable  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTable
#define _PCD_GET_MODE_PTR_PcdBoardGpioTable  LibPcdGetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTable LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable)
#define _PCD_SET_MODE_PTR_PcdBoardGpioTable(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardGpioTable(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem  1342177303U
#define _PCD_TOKEN_PcdBoardGpioTablePreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem
#define _PCD_GET_MODE_PTR_PcdBoardGpioTablePreMem  LibPcdGetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTablePreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem)
#define _PCD_SET_MODE_PTR_PcdBoardGpioTablePreMem(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardGpioTablePreMem(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem, (SizeOfBuffer), (Buffer))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdDisableVpdGpioTable_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdDisableVpdGpioTable:0 \
  )

#define __PCD_PcdBoardGpioTable_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTable:0 \
  )

#define __PCD_PcdBoardGpioTablePreMem_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem:0 \
  )

#define __PCD_PcdDisableVpdGpioTable_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdDisableVpdGpioTable:0 \
  )
#define _PCD_TOKEN_EX_PcdDisableVpdGpioTable(GuidPtr)   __PCD_PcdDisableVpdGpioTable_ADDR_CMP(GuidPtr) ? __PCD_PcdDisableVpdGpioTable_ADDR_CMP(GuidPtr) : __PCD_PcdDisableVpdGpioTable_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTable_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTable:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTable(GuidPtr)   __PCD_PcdBoardGpioTable_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTable_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTable_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTablePreMem_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTablePreMem(GuidPtr)   __PCD_PcdBoardGpioTablePreMem_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTablePreMem_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTablePreMem_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
