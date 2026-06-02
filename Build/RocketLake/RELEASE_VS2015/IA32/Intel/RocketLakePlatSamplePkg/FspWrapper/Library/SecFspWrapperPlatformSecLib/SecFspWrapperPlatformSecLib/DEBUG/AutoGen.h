/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_4E1C4F95_90EA_47de_9ACC_B8920189A1F5
#define _AUTOGENH_4E1C4F95_90EA_47de_9ACC_B8920189A1F5

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2PkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiSecPlatformInformationPpiGuid;
extern EFI_GUID gPeiSecPerformancePpiGuid;
extern EFI_GUID gTopOfTemporaryRamPpiGuid;
extern EFI_GUID gEfiPeiCoreFvLocationPpiGuid;
extern EFI_GUID gFspTempRamExitPpiGuid;
extern EFI_GUID gFsptUpdLocationPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdCpuMicrocodePatchAddress  777U
extern const UINT64 _gPcd_FixedAtBuild_PcdCpuMicrocodePatchAddress;
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchAddress  _gPcd_FixedAtBuild_PcdCpuMicrocodePatchAddress
//#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuMicrocodePatchAddress 0xffc80400
#define _PCD_SIZE_PcdCpuMicrocodePatchAddress 8
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchAddress _PCD_SIZE_PcdCpuMicrocodePatchAddress
#define _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize  778U
extern const UINT64 _gPcd_FixedAtBuild_PcdCpuMicrocodePatchRegionSize;
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchRegionSize  _gPcd_FixedAtBuild_PcdCpuMicrocodePatchRegionSize
//#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchRegionSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuMicrocodePatchRegionSize 0xbfc00
#define _PCD_SIZE_PcdCpuMicrocodePatchRegionSize 8
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchRegionSize _PCD_SIZE_PcdCpuMicrocodePatchRegionSize
#define _PCD_TOKEN_PcdFlashMicrocodeOffset  781U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeOffset  _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashMicrocodeOffset 0
#define _PCD_SIZE_PcdFlashMicrocodeOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeOffset _PCD_SIZE_PcdFlashMicrocodeOffset
#define _PCD_TOKEN_PcdFlashCodeCacheAddress  779U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashCodeCacheAddress;
#define _PCD_GET_MODE_32_PcdFlashCodeCacheAddress  _gPcd_FixedAtBuild_PcdFlashCodeCacheAddress
//#define _PCD_SET_MODE_32_PcdFlashCodeCacheAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashCodeCacheAddress 0xff000000
#define _PCD_SIZE_PcdFlashCodeCacheAddress 4
#define _PCD_GET_MODE_SIZE_PcdFlashCodeCacheAddress _PCD_SIZE_PcdFlashCodeCacheAddress
#define _PCD_TOKEN_PcdFlashCodeCacheSize  780U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashCodeCacheSize;
#define _PCD_GET_MODE_32_PcdFlashCodeCacheSize  _gPcd_FixedAtBuild_PcdFlashCodeCacheSize
//#define _PCD_SET_MODE_32_PcdFlashCodeCacheSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashCodeCacheSize 0x1000000
#define _PCD_SIZE_PcdFlashCodeCacheSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashCodeCacheSize _PCD_SIZE_PcdFlashCodeCacheSize
#define _PCD_TOKEN_PcdFaultToleranceOffset  864U
extern const UINT32 _gPcd_FixedAtBuild_PcdFaultToleranceOffset;
#define _PCD_GET_MODE_32_PcdFaultToleranceOffset  _gPcd_FixedAtBuild_PcdFaultToleranceOffset
//#define _PCD_SET_MODE_32_PcdFaultToleranceOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFaultToleranceOffset 0x00000000
#define _PCD_SIZE_PcdFaultToleranceOffset 4
#define _PCD_GET_MODE_SIZE_PcdFaultToleranceOffset _PCD_SIZE_PcdFaultToleranceOffset
#define _PCD_TOKEN_PcdFtCpuMicrocodePatchAddress  866U
extern const UINT32 _gPcd_FixedAtBuild_PcdFtCpuMicrocodePatchAddress;
#define _PCD_GET_MODE_32_PcdFtCpuMicrocodePatchAddress  _gPcd_FixedAtBuild_PcdFtCpuMicrocodePatchAddress
//#define _PCD_SET_MODE_32_PcdFtCpuMicrocodePatchAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFtCpuMicrocodePatchAddress 0x00000000
#define _PCD_SIZE_PcdFtCpuMicrocodePatchAddress 4
#define _PCD_GET_MODE_SIZE_PcdFtCpuMicrocodePatchAddress _PCD_SIZE_PcdFtCpuMicrocodePatchAddress
#define _PCD_TOKEN_PcdFspModeSelection  783U
extern const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspModeSelection 0
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection _PCD_SIZE_PcdFspModeSelection
#define _PCD_TOKEN_PcdSerialIoUartDebugEnable  965U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable;
#define _PCD_GET_MODE_8_PcdSerialIoUartDebugEnable  _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable
//#define _PCD_SET_MODE_8_PcdSerialIoUartDebugEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartDebugEnable 0
#define _PCD_SIZE_PcdSerialIoUartDebugEnable 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDebugEnable _PCD_SIZE_PcdSerialIoUartDebugEnable
#define _PCD_TOKEN_PcdSerialIoUartNumber  971U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartNumber;
#define _PCD_GET_MODE_8_PcdSerialIoUartNumber  _gPcd_FixedAtBuild_PcdSerialIoUartNumber
//#define _PCD_SET_MODE_8_PcdSerialIoUartNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartNumber 2
#define _PCD_SIZE_PcdSerialIoUartNumber 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartNumber _PCD_SIZE_PcdSerialIoUartNumber
#define _PCD_TOKEN_PcdSerialIoUartMode  970U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartMode;
#define _PCD_GET_MODE_8_PcdSerialIoUartMode  _gPcd_FixedAtBuild_PcdSerialIoUartMode
//#define _PCD_SET_MODE_8_PcdSerialIoUartMode  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartMode 2
#define _PCD_SIZE_PcdSerialIoUartMode 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartMode _PCD_SIZE_PcdSerialIoUartMode
#define _PCD_TOKEN_PcdSerialIoUartBaudRate  962U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartBaudRate;
#define _PCD_GET_MODE_32_PcdSerialIoUartBaudRate  _gPcd_FixedAtBuild_PcdSerialIoUartBaudRate
//#define _PCD_SET_MODE_32_PcdSerialIoUartBaudRate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartBaudRate 115200
#define _PCD_SIZE_PcdSerialIoUartBaudRate 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartBaudRate _PCD_SIZE_PcdSerialIoUartBaudRate
#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress
#define _PCD_TOKEN_PcdTemporaryPciExpressRegionLength  1005U
extern const UINT32 _gPcd_FixedAtBuild_PcdTemporaryPciExpressRegionLength;
#define _PCD_GET_MODE_32_PcdTemporaryPciExpressRegionLength  _gPcd_FixedAtBuild_PcdTemporaryPciExpressRegionLength
//#define _PCD_SET_MODE_32_PcdTemporaryPciExpressRegionLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTemporaryPciExpressRegionLength 0x10000000
#define _PCD_SIZE_PcdTemporaryPciExpressRegionLength 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryPciExpressRegionLength _PCD_SIZE_PcdTemporaryPciExpressRegionLength
#define _PCD_TOKEN_PcdSerialIoUartParity  972U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartParity;
#define _PCD_GET_MODE_8_PcdSerialIoUartParity  _gPcd_FixedAtBuild_PcdSerialIoUartParity
//#define _PCD_SET_MODE_8_PcdSerialIoUartParity  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartParity 1
#define _PCD_SIZE_PcdSerialIoUartParity 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartParity _PCD_SIZE_PcdSerialIoUartParity
#define _PCD_TOKEN_PcdSerialIoUartDataBits  964U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartDataBits;
#define _PCD_GET_MODE_8_PcdSerialIoUartDataBits  _gPcd_FixedAtBuild_PcdSerialIoUartDataBits
//#define _PCD_SET_MODE_8_PcdSerialIoUartDataBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartDataBits 8
#define _PCD_SIZE_PcdSerialIoUartDataBits 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDataBits _PCD_SIZE_PcdSerialIoUartDataBits
#define _PCD_TOKEN_PcdSerialIoUartStopBits  975U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartStopBits;
#define _PCD_GET_MODE_8_PcdSerialIoUartStopBits  _gPcd_FixedAtBuild_PcdSerialIoUartStopBits
//#define _PCD_SET_MODE_8_PcdSerialIoUartStopBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartStopBits 1
#define _PCD_SIZE_PcdSerialIoUartStopBits 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartStopBits _PCD_SIZE_PcdSerialIoUartStopBits
#define _PCD_TOKEN_PcdSerialIoUartAutoFlow  961U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartAutoFlow;
#define _PCD_GET_MODE_8_PcdSerialIoUartAutoFlow  _gPcd_FixedAtBuild_PcdSerialIoUartAutoFlow
//#define _PCD_SET_MODE_8_PcdSerialIoUartAutoFlow  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartAutoFlow 0
#define _PCD_SIZE_PcdSerialIoUartAutoFlow 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartAutoFlow _PCD_SIZE_PcdSerialIoUartAutoFlow
#define _PCD_TOKEN_PcdSerialIoUartRxPinMux  974U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartRxPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartRxPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartRxPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartRxPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartRxPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartRxPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartRxPinMux _PCD_SIZE_PcdSerialIoUartRxPinMux
#define _PCD_TOKEN_PcdSerialIoUartTxPinMux  977U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartTxPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartTxPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartTxPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartTxPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartTxPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartTxPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartTxPinMux _PCD_SIZE_PcdSerialIoUartTxPinMux
#define _PCD_TOKEN_PcdSerialIoUartRtsPinMux  973U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartRtsPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartRtsPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartRtsPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartRtsPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartRtsPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartRtsPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartRtsPinMux _PCD_SIZE_PcdSerialIoUartRtsPinMux
#define _PCD_TOKEN_PcdSerialIoUartCtsPinMux  963U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartCtsPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartCtsPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartCtsPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartCtsPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartCtsPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartCtsPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartCtsPinMux _PCD_SIZE_PcdSerialIoUartCtsPinMux
#define _PCD_TOKEN_PcdSerialIoUartDebugMmioBase  966U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartDebugMmioBase;
#define _PCD_GET_MODE_32_PcdSerialIoUartDebugMmioBase  _gPcd_FixedAtBuild_PcdSerialIoUartDebugMmioBase
//#define _PCD_SET_MODE_32_PcdSerialIoUartDebugMmioBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartDebugMmioBase 0xFE036000
#define _PCD_SIZE_PcdSerialIoUartDebugMmioBase 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDebugMmioBase _PCD_SIZE_PcdSerialIoUartDebugMmioBase
#define _PCD_TOKEN_PcdLpcUartDebugEnable  947U
extern const UINT8 _gPcd_FixedAtBuild_PcdLpcUartDebugEnable;
#define _PCD_GET_MODE_8_PcdLpcUartDebugEnable  _gPcd_FixedAtBuild_PcdLpcUartDebugEnable
//#define _PCD_SET_MODE_8_PcdLpcUartDebugEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdLpcUartDebugEnable 0x1
#define _PCD_SIZE_PcdLpcUartDebugEnable 1
#define _PCD_GET_MODE_SIZE_PcdLpcUartDebugEnable _PCD_SIZE_PcdLpcUartDebugEnable
#define _PCD_TOKEN_PcdDebugInterfaceFlags  929U
extern const UINT8 _gPcd_FixedAtBuild_PcdDebugInterfaceFlags;
#define _PCD_GET_MODE_8_PcdDebugInterfaceFlags  _gPcd_FixedAtBuild_PcdDebugInterfaceFlags
//#define _PCD_SET_MODE_8_PcdDebugInterfaceFlags  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDebugInterfaceFlags 0x02
#define _PCD_SIZE_PcdDebugInterfaceFlags 1
#define _PCD_GET_MODE_SIZE_PcdDebugInterfaceFlags _PCD_SIZE_PcdDebugInterfaceFlags
#define _PCD_TOKEN_PcdSerialDebugLevel  960U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialDebugLevel;
#define _PCD_GET_MODE_8_PcdSerialDebugLevel  _gPcd_FixedAtBuild_PcdSerialDebugLevel
//#define _PCD_SET_MODE_8_PcdSerialDebugLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialDebugLevel 3
#define _PCD_SIZE_PcdSerialDebugLevel 1
#define _PCD_GET_MODE_SIZE_PcdSerialDebugLevel _PCD_SIZE_PcdSerialDebugLevel
#define _PCD_TOKEN_PcdIsaSerialUartBase  945U
extern const UINT8 _gPcd_FixedAtBuild_PcdIsaSerialUartBase;
#define _PCD_GET_MODE_8_PcdIsaSerialUartBase  _gPcd_FixedAtBuild_PcdIsaSerialUartBase
//#define _PCD_SET_MODE_8_PcdIsaSerialUartBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdIsaSerialUartBase 0x0
#define _PCD_SIZE_PcdIsaSerialUartBase 1
#define _PCD_GET_MODE_SIZE_PcdIsaSerialUartBase _PCD_SIZE_PcdIsaSerialUartBase
#define _PCD_TOKEN_PcdTopMemoryCacheSize  1008U
extern const UINT32 _gPcd_FixedAtBuild_PcdTopMemoryCacheSize;
#define _PCD_GET_MODE_32_PcdTopMemoryCacheSize  _gPcd_FixedAtBuild_PcdTopMemoryCacheSize
//#define _PCD_SET_MODE_32_PcdTopMemoryCacheSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTopMemoryCacheSize 0x0
#define _PCD_SIZE_PcdTopMemoryCacheSize 4
#define _PCD_GET_MODE_SIZE_PcdTopMemoryCacheSize _PCD_SIZE_PcdTopMemoryCacheSize
#define _PCD_TOKEN_PcdBiosAreaBaseAddress  913U
extern const UINT32 _gPcd_FixedAtBuild_PcdBiosAreaBaseAddress;
#define _PCD_GET_MODE_32_PcdBiosAreaBaseAddress  _gPcd_FixedAtBuild_PcdBiosAreaBaseAddress
//#define _PCD_SET_MODE_32_PcdBiosAreaBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBiosAreaBaseAddress 0xff000000
#define _PCD_SIZE_PcdBiosAreaBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdBiosAreaBaseAddress _PCD_SIZE_PcdBiosAreaBaseAddress
#define _PCD_TOKEN_PcdFlashFvFspMOffset  797U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFspMOffset;
#define _PCD_GET_MODE_32_PcdFlashFvFspMOffset  _gPcd_FixedAtBuild_PcdFlashFvFspMOffset
//#define _PCD_SET_MODE_32_PcdFlashFvFspMOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvFspMOffset 0xe69000
#define _PCD_SIZE_PcdFlashFvFspMOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFspMOffset _PCD_SIZE_PcdFlashFvFspMOffset
#define _PCD_TOKEN_PcdPeiTemporaryRamStackSize  1052U
extern const UINT32 _gPcd_FixedAtBuild_PcdPeiTemporaryRamStackSize;
#define _PCD_GET_MODE_32_PcdPeiTemporaryRamStackSize  _gPcd_FixedAtBuild_PcdPeiTemporaryRamStackSize
//#define _PCD_SET_MODE_32_PcdPeiTemporaryRamStackSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPeiTemporaryRamStackSize 0
#define _PCD_SIZE_PcdPeiTemporaryRamStackSize 4
#define _PCD_GET_MODE_SIZE_PcdPeiTemporaryRamStackSize _PCD_SIZE_PcdPeiTemporaryRamStackSize
#define _PCD_TOKEN_PcdFsptBaseAddress  785U
extern const UINT32 _gPcd_FixedAtBuild_PcdFsptBaseAddress;
#define _PCD_GET_MODE_32_PcdFsptBaseAddress  _gPcd_FixedAtBuild_PcdFsptBaseAddress
//#define _PCD_SET_MODE_32_PcdFsptBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFsptBaseAddress 0xfff39000
#define _PCD_SIZE_PcdFsptBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFsptBaseAddress _PCD_SIZE_PcdFsptBaseAddress
#define _PCD_TOKEN_PcdFspTemporaryRamSize  773U
extern const UINT32 _gPcd_FixedAtBuild_PcdFspTemporaryRamSize;
#define _PCD_GET_MODE_32_PcdFspTemporaryRamSize  _gPcd_FixedAtBuild_PcdFspTemporaryRamSize
//#define _PCD_SET_MODE_32_PcdFspTemporaryRamSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspTemporaryRamSize 0x00040000
#define _PCD_SIZE_PcdFspTemporaryRamSize 4
#define _PCD_GET_MODE_SIZE_PcdFspTemporaryRamSize _PCD_SIZE_PcdFspTemporaryRamSize
#define _PCD_TOKEN_PcdTcoBaseAddress  1004U
extern const UINT16 _gPcd_FixedAtBuild_PcdTcoBaseAddress;
#define _PCD_GET_MODE_16_PcdTcoBaseAddress  _gPcd_FixedAtBuild_PcdTcoBaseAddress
//#define _PCD_SET_MODE_16_PcdTcoBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTcoBaseAddress 0x400
#define _PCD_SIZE_PcdTcoBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdTcoBaseAddress _PCD_SIZE_PcdTcoBaseAddress


#ifdef __cplusplus
}
#endif

#endif
