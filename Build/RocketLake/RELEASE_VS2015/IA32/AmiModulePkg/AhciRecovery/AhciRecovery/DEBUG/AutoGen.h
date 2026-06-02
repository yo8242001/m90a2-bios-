/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_BDAD7D1A_4C48_4c75_B5BC_D002D17F6397
#define _AUTOGENH_BDAD7D1A_4C48_4c75_B5BC_D002D17F6397

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xBDAD7D1A, 0x4C48, 0x4c75, {0xB5, 0xBC, 0xD0, 0x02, 0xD1, 0x7F, 0x63, 0x97}}

// Guids
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiVirtualBlockIoPpiGuid;
extern EFI_GUID gEfiPeiStallPpiGuid;
extern EFI_GUID gEfiPeiVirtualBlockIo2PpiGuid;
extern EFI_GUID gEdkiiIoMmuPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdPeiPciEnumerationLastBusNumber  9U
#define _PCD_GET_MODE_8_AmiPcdPeiPciEnumerationLastBusNumber  LibPcdGet8(_PCD_TOKEN_AmiPcdPeiPciEnumerationLastBusNumber)
#define _PCD_GET_MODE_SIZE_AmiPcdPeiPciEnumerationLastBusNumber  LibPcdGetSize(_PCD_TOKEN_AmiPcdPeiPciEnumerationLastBusNumber)
#define _PCD_SET_MODE_8_AmiPcdPeiPciEnumerationLastBusNumber(Value)  LibPcdSet8(_PCD_TOKEN_AmiPcdPeiPciEnumerationLastBusNumber, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdPeiPciEnumerationLastBusNumber(Value)  LibPcdSet8S(_PCD_TOKEN_AmiPcdPeiPciEnumerationLastBusNumber, (Value))

#define _PCD_TOKEN_AmiPcdPeiPciMmioTopAddress  10U
#define _PCD_GET_MODE_64_AmiPcdPeiPciMmioTopAddress  LibPcdGet64(_PCD_TOKEN_AmiPcdPeiPciMmioTopAddress)
#define _PCD_GET_MODE_SIZE_AmiPcdPeiPciMmioTopAddress  LibPcdGetSize(_PCD_TOKEN_AmiPcdPeiPciMmioTopAddress)
#define _PCD_SET_MODE_64_AmiPcdPeiPciMmioTopAddress(Value)  LibPcdSet64(_PCD_TOKEN_AmiPcdPeiPciMmioTopAddress, (Value))
#define _PCD_SET_MODE_64_S_AmiPcdPeiPciMmioTopAddress(Value)  LibPcdSet64S(_PCD_TOKEN_AmiPcdPeiPciMmioTopAddress, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
AhciRecoveryPeimEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
