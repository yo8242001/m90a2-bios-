/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_D2A312C4_FBBD_4451_8465_A34B5B003ABF
#define _AUTOGENH_D2A312C4_FBBD_4451_8465_A34B5B003ABF

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiUsbPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiUsbProtocolGuid;
extern EFI_GUID gEfiSmmControl2ProtocolGuid;
extern EFI_GUID gEfiUsb2HcProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gAmiUsbPkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHidDevCount  46U
#define _PCD_TOKEN_AmiPcdMaxHidDevCount  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHidDevCount
#define _PCD_GET_MODE_8_AmiPcdMaxHidDevCount  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHidDevCount)
#define _PCD_GET_MODE_SIZE_AmiPcdMaxHidDevCount LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHidDevCount)
#define _PCD_SET_MODE_8_AmiPcdMaxHidDevCount(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHidDevCount, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdMaxHidDevCount(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHidDevCount, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHubDevCount  47U
#define _PCD_TOKEN_AmiPcdMaxHubDevCount  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHubDevCount
#define _PCD_GET_MODE_8_AmiPcdMaxHubDevCount  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHubDevCount)
#define _PCD_GET_MODE_SIZE_AmiPcdMaxHubDevCount LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHubDevCount)
#define _PCD_SET_MODE_8_AmiPcdMaxHubDevCount(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHubDevCount, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdMaxHubDevCount(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxHubDevCount, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxMassDevCount  48U
#define _PCD_TOKEN_AmiPcdMaxMassDevCount  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxMassDevCount
#define _PCD_GET_MODE_8_AmiPcdMaxMassDevCount  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxMassDevCount)
#define _PCD_GET_MODE_SIZE_AmiPcdMaxMassDevCount LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxMassDevCount)
#define _PCD_SET_MODE_8_AmiPcdMaxMassDevCount(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxMassDevCount, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdMaxMassDevCount(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxMassDevCount, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxCcidDevCount  49U
#define _PCD_TOKEN_AmiPcdMaxCcidDevCount  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxCcidDevCount
#define _PCD_GET_MODE_8_AmiPcdMaxCcidDevCount  LibPcdGetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxCcidDevCount)
#define _PCD_GET_MODE_SIZE_AmiPcdMaxCcidDevCount LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxCcidDevCount)
#define _PCD_SET_MODE_8_AmiPcdMaxCcidDevCount(Value)  LibPcdSetEx8(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxCcidDevCount, (Value))
#define _PCD_SET_MODE_8_S_AmiPcdMaxCcidDevCount(Value)  LibPcdSetEx8S(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdMaxCcidDevCount, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_AmiPcdMaxHidDevCount_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHidDevCount:0 \
  )

#define __PCD_AmiPcdMaxHubDevCount_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHubDevCount:0 \
  )

#define __PCD_AmiPcdMaxMassDevCount_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxMassDevCount:0 \
  )

#define __PCD_AmiPcdMaxCcidDevCount_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxCcidDevCount:0 \
  )

#define __PCD_AmiPcdMaxHidDevCount_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHidDevCount:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdMaxHidDevCount(GuidPtr)   __PCD_AmiPcdMaxHidDevCount_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdMaxHidDevCount_ADDR_CMP(GuidPtr) : __PCD_AmiPcdMaxHidDevCount_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdMaxHubDevCount_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxHubDevCount:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdMaxHubDevCount(GuidPtr)   __PCD_AmiPcdMaxHubDevCount_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdMaxHubDevCount_ADDR_CMP(GuidPtr) : __PCD_AmiPcdMaxHubDevCount_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdMaxMassDevCount_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxMassDevCount:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdMaxMassDevCount(GuidPtr)   __PCD_AmiPcdMaxMassDevCount_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdMaxMassDevCount_ADDR_CMP(GuidPtr) : __PCD_AmiPcdMaxMassDevCount_VAL_CMP(GuidPtr)  

#define __PCD_AmiPcdMaxCcidDevCount_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdMaxCcidDevCount:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdMaxCcidDevCount(GuidPtr)   __PCD_AmiPcdMaxCcidDevCount_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdMaxCcidDevCount_ADDR_CMP(GuidPtr) : __PCD_AmiPcdMaxCcidDevCount_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
