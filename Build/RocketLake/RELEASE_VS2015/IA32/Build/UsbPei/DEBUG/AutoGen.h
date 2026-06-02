/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_39E8CA1A_7A69_4a73_834A_D06381933286
#define _AUTOGENH_39E8CA1A_7A69_4a73_834A_D06381933286

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x39E8CA1A, 0x7A69, 0x4a73, {0x83, 0x4A, 0xD0, 0x63, 0x81, 0x93, 0x32, 0x86}}

// Guids
extern EFI_GUID gAmiUsbPkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gPeiUsbIoPpiGuid;
extern EFI_GUID gPeiUsbHostControllerPpiGuid;
extern EFI_GUID gPeiUsbControllerPpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEfiPeiCpuIoPpiInstalledGuid;
extern EFI_GUID gEfiPeiVirtualBlockIoPpiGuid;
extern EFI_GUID gEfiPeiStallPpiGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gEdkiiIoMmuPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gAmiUsbPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport  74U
#define _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiEdkiiIommuPpiSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiEdkiiIommuPpiSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiEdkiiIommuPpiSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiEdkiiIommuPpiSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciSupport  76U
#define _PCD_TOKEN_AmiPcdUsbPeiUhciSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiUhciSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiUhciSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiUhciSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiUhciSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciSupport, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciSupport  77U
#define _PCD_TOKEN_AmiPcdUsbPeiOhciSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiOhciSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiOhciSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiOhciSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiOhciSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciSupport, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciSupport  79U
#define _PCD_TOKEN_AmiPcdUsbPeiEhciSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiEhciSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiEhciSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiEhciSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiEhciSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciSupport, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciSupport  80U
#define _PCD_TOKEN_AmiPcdUsbPeiXhciSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiXhciSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiXhciSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiXhciSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiXhciSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciSupport, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciIoBase  81U
#define _PCD_TOKEN_AmiPcdUsbPeiUhciIoBase  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciIoBase
#define _PCD_GET_MODE_16_AmiPcdUsbPeiUhciIoBase  LibPcdGetEx16(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciIoBase)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiUhciIoBase LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciIoBase)
#define _PCD_SET_MODE_16_AmiPcdUsbPeiUhciIoBase(Value)  LibPcdSetEx16(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciIoBase, (Value))
#define _PCD_SET_MODE_16_S_AmiPcdUsbPeiUhciIoBase(Value)  LibPcdSetEx16S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciIoBase, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciPciDev  82U
#define _PCD_TOKEN_AmiPcdUsbPeiUhciPciDev  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciPciDev
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiUhciPciDev  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciPciDev)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiUhciPciDev LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciPciDev)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiUhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciPciDev, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiUhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiUhciPciDev, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciPciDev  83U
#define _PCD_TOKEN_AmiPcdUsbPeiEhciPciDev  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciPciDev
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiEhciPciDev  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciPciDev)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiEhciPciDev LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciPciDev)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiEhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciPciDev, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiEhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciPciDev, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciIoBase  84U
#define _PCD_TOKEN_AmiPcdUsbPeiEhciIoBase  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciIoBase
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiEhciIoBase  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciIoBase)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiEhciIoBase LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciIoBase)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiEhciIoBase(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciIoBase, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiEhciIoBase(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEhciIoBase, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciIoBase  85U
#define _PCD_TOKEN_AmiPcdUsbPeiOhciIoBase  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciIoBase
#define _PCD_GET_MODE_32_AmiPcdUsbPeiOhciIoBase  LibPcdGetEx32(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciIoBase)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiOhciIoBase LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciIoBase)
#define _PCD_SET_MODE_32_AmiPcdUsbPeiOhciIoBase(Value)  LibPcdSetEx32(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciIoBase, (Value))
#define _PCD_SET_MODE_32_S_AmiPcdUsbPeiOhciIoBase(Value)  LibPcdSetEx32S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciIoBase, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciIoBase  86U
#define _PCD_TOKEN_AmiPcdUsbPeiXhciIoBase  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciIoBase
#define _PCD_GET_MODE_32_AmiPcdUsbPeiXhciIoBase  LibPcdGetEx32(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciIoBase)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiXhciIoBase LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciIoBase)
#define _PCD_SET_MODE_32_AmiPcdUsbPeiXhciIoBase(Value)  LibPcdSetEx32(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciIoBase, (Value))
#define _PCD_SET_MODE_32_S_AmiPcdUsbPeiXhciIoBase(Value)  LibPcdSetEx32S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciIoBase, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciMmioSize  87U
#define _PCD_TOKEN_AmiPcdUsbPeiXhciMmioSize  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciMmioSize
#define _PCD_GET_MODE_32_AmiPcdUsbPeiXhciMmioSize  LibPcdGetEx32(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciMmioSize)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiXhciMmioSize LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciMmioSize)
#define _PCD_SET_MODE_32_AmiPcdUsbPeiXhciMmioSize(Value)  LibPcdSetEx32(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciMmioSize, (Value))
#define _PCD_SET_MODE_32_S_AmiPcdUsbPeiXhciMmioSize(Value)  LibPcdSetEx32S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciMmioSize, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciDev  88U
#define _PCD_TOKEN_AmiPcdUsbPeiXhciPciDev  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciDev
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiXhciPciDev  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciDev)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiXhciPciDev LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciDev)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiXhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciDev, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiXhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciDev, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciRegVal  89U
#define _PCD_TOKEN_AmiPcdUsbPeiXhciPciRegVal  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciRegVal
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiXhciPciRegVal  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciRegVal)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiXhciPciRegVal LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciRegVal)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiXhciPciRegVal(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciRegVal, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiXhciPciRegVal(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiXhciPciRegVal, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqRet  90U
#define _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqRet  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqRet
#define _PCD_GET_MODE_8_AmiPcdUsbPeiRecoveryReqRet  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqRet)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiRecoveryReqRet LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqRet)
#define _PCD_SET_MODE_8_AmiPcdUsbPeiRecoveryReqRet(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqRet, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdUsbPeiRecoveryReqRet(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqRet, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqTimeout  91U
#define _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqTimeout  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqTimeout
#define _PCD_GET_MODE_8_AmiPcdUsbPeiRecoveryReqTimeout  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqTimeout)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiRecoveryReqTimeout LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqTimeout)
#define _PCD_SET_MODE_8_AmiPcdUsbPeiRecoveryReqTimeout(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqTimeout, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdUsbPeiRecoveryReqTimeout(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecoveryReqTimeout, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyModifierValue  92U
#define _PCD_TOKEN_AmiPcdUsbPeiKeyModifierValue  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyModifierValue
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiKeyModifierValue  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyModifierValue)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiKeyModifierValue LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyModifierValue)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiKeyModifierValue(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyModifierValue, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiKeyModifierValue(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyModifierValue, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecScanCode  93U
#define _PCD_TOKEN_AmiPcdUsbPeiRecScanCode  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecScanCode
#define _PCD_GET_MODE_8_AmiPcdUsbPeiRecScanCode  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecScanCode)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiRecScanCode LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecScanCode)
#define _PCD_SET_MODE_8_AmiPcdUsbPeiRecScanCode(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecScanCode, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdUsbPeiRecScanCode(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiRecScanCode, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardNumlock  94U
#define _PCD_TOKEN_AmiPcdUsbPeiKeyboardNumlock  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardNumlock
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiKeyboardNumlock  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardNumlock)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiKeyboardNumlock LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardNumlock)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiKeyboardNumlock(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardNumlock, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiKeyboardNumlock(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardNumlock, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiInS3Support  95U
#define _PCD_TOKEN_AmiPcdUsbPeiInS3Support  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiInS3Support
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiInS3Support  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiInS3Support)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiInS3Support LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiInS3Support)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiInS3Support(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiInS3Support, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiInS3Support(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiInS3Support, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciDev  96U
#define _PCD_TOKEN_AmiPcdUsbPeiOhciPciDev  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciDev
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiOhciPciDev  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciDev)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiOhciPciDev LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciDev)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiOhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciDev, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiOhciPciDev(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciDev, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciRegVal  97U
#define _PCD_TOKEN_AmiPcdUsbPeiOhciPciRegVal  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciRegVal
#define _PCD_GET_MODE_PTR_AmiPcdUsbPeiOhciPciRegVal  LibPcdGetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciRegVal)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiOhciPciRegVal LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciRegVal)
#define _PCD_SET_MODE_PTR_AmiPcdUsbPeiOhciPciRegVal(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciRegVal, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_AmiPcdUsbPeiOhciPciRegVal(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiOhciPciRegVal, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardSupport  98U
#define _PCD_TOKEN_AmiPcdUsbPeiKeyboardSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiKeyboardSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiKeyboardSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiKeyboardSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiKeyboardSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKeyboardSupport, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiDevConnectTimeout  99U
#define _PCD_TOKEN_AmiPcdUsbPeiDevConnectTimeout  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiDevConnectTimeout
#define _PCD_GET_MODE_8_AmiPcdUsbPeiDevConnectTimeout  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiDevConnectTimeout)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiDevConnectTimeout LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiDevConnectTimeout)
#define _PCD_SET_MODE_8_AmiPcdUsbPeiDevConnectTimeout(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiDevConnectTimeout, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdUsbPeiDevConnectTimeout(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiDevConnectTimeout, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKbConnectDelay  100U
#define _PCD_TOKEN_AmiPcdUsbPeiKbConnectDelay  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKbConnectDelay
#define _PCD_GET_MODE_8_AmiPcdUsbPeiKbConnectDelay  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKbConnectDelay)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiKbConnectDelay LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKbConnectDelay)
#define _PCD_SET_MODE_8_AmiPcdUsbPeiKbConnectDelay(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKbConnectDelay, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdUsbPeiKbConnectDelay(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiKbConnectDelay, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiMassSupportPolicy  101U
#define _PCD_TOKEN_AmiPcdUsbPeiMassSupportPolicy  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiMassSupportPolicy
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiMassSupportPolicy  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiMassSupportPolicy)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiMassSupportPolicy LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiMassSupportPolicy)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiMassSupportPolicy(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiMassSupportPolicy, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiMassSupportPolicy(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiMassSupportPolicy, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiHostErrorSupport  102U
#define _PCD_TOKEN_AmiPcdUsbPeiHostErrorSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiHostErrorSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiHostErrorSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiHostErrorSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiHostErrorSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiHostErrorSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiHostErrorSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiHostErrorSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiHostErrorSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiHostErrorSupport, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiUhciSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiOhciSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiEhciSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiXhciSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiUhciIoBase_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciIoBase:0 \
  )

#define __PCD_AmiPcdUsbPeiUhciPciDev_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciPciDev:0 \
  )

#define __PCD_AmiPcdUsbPeiEhciPciDev_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciPciDev:0 \
  )

#define __PCD_AmiPcdUsbPeiEhciIoBase_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciIoBase:0 \
  )

#define __PCD_AmiPcdUsbPeiOhciIoBase_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciIoBase:0 \
  )

#define __PCD_AmiPcdUsbPeiXhciIoBase_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciIoBase:0 \
  )

#define __PCD_AmiPcdUsbPeiXhciMmioSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciMmioSize:0 \
  )

#define __PCD_AmiPcdUsbPeiXhciPciDev_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciDev:0 \
  )

#define __PCD_AmiPcdUsbPeiXhciPciRegVal_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciRegVal:0 \
  )

#define __PCD_AmiPcdUsbPeiRecoveryReqRet_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqRet:0 \
  )

#define __PCD_AmiPcdUsbPeiRecoveryReqTimeout_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqTimeout:0 \
  )

#define __PCD_AmiPcdUsbPeiKeyModifierValue_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyModifierValue:0 \
  )

#define __PCD_AmiPcdUsbPeiRecScanCode_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecScanCode:0 \
  )

#define __PCD_AmiPcdUsbPeiKeyboardNumlock_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardNumlock:0 \
  )

#define __PCD_AmiPcdUsbPeiInS3Support_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiInS3Support:0 \
  )

#define __PCD_AmiPcdUsbPeiOhciPciDev_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciDev:0 \
  )

#define __PCD_AmiPcdUsbPeiOhciPciRegVal_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciRegVal:0 \
  )

#define __PCD_AmiPcdUsbPeiKeyboardSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiDevConnectTimeout_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiDevConnectTimeout:0 \
  )

#define __PCD_AmiPcdUsbPeiKbConnectDelay_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKbConnectDelay:0 \
  )

#define __PCD_AmiPcdUsbPeiMassSupportPolicy_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiMassSupportPolicy:0 \
  )

#define __PCD_AmiPcdUsbPeiHostErrorSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiHostErrorSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiEdkiiIommuPpiSupport(GuidPtr)   __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiUhciSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiUhciSupport(GuidPtr)   __PCD_AmiPcdUsbPeiUhciSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiUhciSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiUhciSupport_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiOhciSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiOhciSupport(GuidPtr)   __PCD_AmiPcdUsbPeiOhciSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiOhciSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiOhciSupport_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiEhciSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiEhciSupport(GuidPtr)   __PCD_AmiPcdUsbPeiEhciSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiEhciSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiEhciSupport_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiXhciSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiXhciSupport(GuidPtr)   __PCD_AmiPcdUsbPeiXhciSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiXhciSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiXhciSupport_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiUhciIoBase_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciIoBase:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiUhciIoBase(GuidPtr)   __PCD_AmiPcdUsbPeiUhciIoBase_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiUhciIoBase_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiUhciIoBase_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiUhciPciDev_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiUhciPciDev:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiUhciPciDev(GuidPtr)   __PCD_AmiPcdUsbPeiUhciPciDev_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiUhciPciDev_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiUhciPciDev_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiEhciPciDev_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciPciDev:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiEhciPciDev(GuidPtr)   __PCD_AmiPcdUsbPeiEhciPciDev_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiEhciPciDev_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiEhciPciDev_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiEhciIoBase_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEhciIoBase:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiEhciIoBase(GuidPtr)   __PCD_AmiPcdUsbPeiEhciIoBase_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiEhciIoBase_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiEhciIoBase_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiOhciIoBase_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciIoBase:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiOhciIoBase(GuidPtr)   __PCD_AmiPcdUsbPeiOhciIoBase_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiOhciIoBase_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiOhciIoBase_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiXhciIoBase_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciIoBase:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiXhciIoBase(GuidPtr)   __PCD_AmiPcdUsbPeiXhciIoBase_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiXhciIoBase_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiXhciIoBase_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiXhciMmioSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciMmioSize:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiXhciMmioSize(GuidPtr)   __PCD_AmiPcdUsbPeiXhciMmioSize_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiXhciMmioSize_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiXhciMmioSize_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiXhciPciDev_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciDev:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiXhciPciDev(GuidPtr)   __PCD_AmiPcdUsbPeiXhciPciDev_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiXhciPciDev_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiXhciPciDev_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiXhciPciRegVal_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiXhciPciRegVal:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiXhciPciRegVal(GuidPtr)   __PCD_AmiPcdUsbPeiXhciPciRegVal_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiXhciPciRegVal_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiXhciPciRegVal_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiRecoveryReqRet_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqRet:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiRecoveryReqRet(GuidPtr)   __PCD_AmiPcdUsbPeiRecoveryReqRet_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiRecoveryReqRet_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiRecoveryReqRet_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiRecoveryReqTimeout_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecoveryReqTimeout:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiRecoveryReqTimeout(GuidPtr)   __PCD_AmiPcdUsbPeiRecoveryReqTimeout_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiRecoveryReqTimeout_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiRecoveryReqTimeout_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiKeyModifierValue_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyModifierValue:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiKeyModifierValue(GuidPtr)   __PCD_AmiPcdUsbPeiKeyModifierValue_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiKeyModifierValue_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiKeyModifierValue_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiRecScanCode_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiRecScanCode:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiRecScanCode(GuidPtr)   __PCD_AmiPcdUsbPeiRecScanCode_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiRecScanCode_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiRecScanCode_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiKeyboardNumlock_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardNumlock:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiKeyboardNumlock(GuidPtr)   __PCD_AmiPcdUsbPeiKeyboardNumlock_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiKeyboardNumlock_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiKeyboardNumlock_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiInS3Support_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiInS3Support:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiInS3Support(GuidPtr)   __PCD_AmiPcdUsbPeiInS3Support_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiInS3Support_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiInS3Support_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiOhciPciDev_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciDev:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiOhciPciDev(GuidPtr)   __PCD_AmiPcdUsbPeiOhciPciDev_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiOhciPciDev_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiOhciPciDev_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiOhciPciRegVal_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiOhciPciRegVal:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiOhciPciRegVal(GuidPtr)   __PCD_AmiPcdUsbPeiOhciPciRegVal_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiOhciPciRegVal_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiOhciPciRegVal_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiKeyboardSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKeyboardSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiKeyboardSupport(GuidPtr)   __PCD_AmiPcdUsbPeiKeyboardSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiKeyboardSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiKeyboardSupport_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiDevConnectTimeout_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiDevConnectTimeout:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiDevConnectTimeout(GuidPtr)   __PCD_AmiPcdUsbPeiDevConnectTimeout_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiDevConnectTimeout_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiDevConnectTimeout_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiKbConnectDelay_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiKbConnectDelay:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiKbConnectDelay(GuidPtr)   __PCD_AmiPcdUsbPeiKbConnectDelay_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiKbConnectDelay_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiKbConnectDelay_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiMassSupportPolicy_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiMassSupportPolicy:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiMassSupportPolicy(GuidPtr)   __PCD_AmiPcdUsbPeiMassSupportPolicy_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiMassSupportPolicy_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiMassSupportPolicy_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdUsbPeiHostErrorSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiHostErrorSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiHostErrorSupport(GuidPtr)   __PCD_AmiPcdUsbPeiHostErrorSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiHostErrorSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiHostErrorSupport_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
UsbPeiEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
