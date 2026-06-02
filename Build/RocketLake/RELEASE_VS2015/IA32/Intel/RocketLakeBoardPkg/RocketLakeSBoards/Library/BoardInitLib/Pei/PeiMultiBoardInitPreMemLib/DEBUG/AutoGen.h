/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_EA05BD43_136F_45EE_BBBA_27D75817574F
#define _AUTOGENH_EA05BD43_136F_45EE_BBBA_27D75817574F

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gFspNonVolatileStorageHobGuid;
extern GUID gEfiMemoryOverwriteControlDataGuid;
extern GUID gSetupVariableGuid;
extern GUID gSaSetupVariableGuid;
extern GUID gCpuSetupVariableGuid;
extern GUID gPchSetupVariableGuid;
extern GUID gMeSetupVariableGuid;
extern GUID gSiSetupVariableGuid;
extern GUID gBoardModuleTokenSpaceGuid;
extern GUID gEfiMdeModulePkgTokenSpaceGuid;
extern GUID gIntelFsp2PkgTokenSpaceGuid;
extern GUID gPlatformModuleTokenSpaceGuid;
extern GUID gSiPkgTokenSpaceGuid;

// PPIs
extern GUID gPatchConfigurationDataPreMemPpiGuid;
extern GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern GUID gSetupVariablesReadyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern GUID gBoardModuleTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdLpcSioConfigDefaultPort  613U
extern const UINT16 _gPcd_FixedAtBuild_PcdLpcSioConfigDefaultPort;
#define _PCD_GET_MODE_16_PcdLpcSioConfigDefaultPort  _gPcd_FixedAtBuild_PcdLpcSioConfigDefaultPort
//#define _PCD_SET_MODE_16_PcdLpcSioConfigDefaultPort  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdLpcSioConfigDefaultPort 0x164E
#define _PCD_SIZE_PcdLpcSioConfigDefaultPort 2
#define _PCD_GET_MODE_SIZE_PcdLpcSioConfigDefaultPort _PCD_SIZE_PcdLpcSioConfigDefaultPort
#define _PCD_TOKEN_PcdMrcSpdData  121U
#define _PCD_GET_MODE_32_PcdMrcSpdData  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_SET_MODE_32_PcdMrcSpdData(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_TOKEN_PcdMrcSpdData00  122U
#define _PCD_GET_MODE_32_PcdMrcSpdData00  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData00)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData00  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData00)
#define _PCD_SET_MODE_32_PcdMrcSpdData00(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData00, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData00(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData00, (Value))
#define _PCD_TOKEN_PcdMrcSpdData01  123U
#define _PCD_GET_MODE_32_PcdMrcSpdData01  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData01)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData01  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData01)
#define _PCD_SET_MODE_32_PcdMrcSpdData01(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData01, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData01(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData01, (Value))
#define _PCD_TOKEN_PcdMrcSpdData10  124U
#define _PCD_GET_MODE_32_PcdMrcSpdData10  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData10)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData10  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData10)
#define _PCD_SET_MODE_32_PcdMrcSpdData10(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData10, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData10(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData10, (Value))
#define _PCD_TOKEN_PcdMrcSpdData11  125U
#define _PCD_GET_MODE_32_PcdMrcSpdData11  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData11)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData11  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData11)
#define _PCD_SET_MODE_32_PcdMrcSpdData11(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData11, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData11(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData11, (Value))
#define _PCD_TOKEN_PcdMrcSpdDataSize  126U
#define _PCD_GET_MODE_16_PcdMrcSpdDataSize  LibPcdGet16(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdDataSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_SET_MODE_16_PcdMrcSpdDataSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcSpdDataSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable0  105U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable0  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable0)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable0  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable0)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable0(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable0, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable0(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable0, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable1  106U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable1  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable1)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable1  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable1)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable1(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable1, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable1(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable1, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable2  113U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable2  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable2)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable2  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable2)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable2(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable2, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable2(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable2, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable3  114U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable3  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable3)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable3  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable3)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable3(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable3, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable3(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable3, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable4  115U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable4  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable4)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable4  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable4)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable4(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable4, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable4(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable4, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable5  116U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable5  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable5)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable5  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable5)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable5(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable5, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable5(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable5, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable6  117U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable6  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable6)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable6  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable6)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable6(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable6, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable6(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable6, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable7  118U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable7  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable7)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable7  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable7)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable7(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable7, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable7(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable7, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable8  119U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable8  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable8)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable8  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable8)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable8(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable8, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable8(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable8, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable9  120U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable9  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable9)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable9  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable9)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable9(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable9, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable9(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable9, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable10  107U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable10  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable10)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable10  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable10)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable10(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable10, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable10(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable10, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable11  108U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable11  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable11)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable11  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable11)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable11(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable11, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable11(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable11, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable12  109U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable12  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable12)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable12  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable12)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable12(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable12, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable12(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable12, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable13  110U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable13  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable13)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable13  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable13)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable13(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable13, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable13(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable13, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable14  111U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable14  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable14)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable14  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable14)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable14(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable14, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable14(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable14, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable15  112U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable15  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable15)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable15  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable15)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable15(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable15, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable15(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable15, (Value))
#define _PCD_TOKEN_PcdMrcDqByteMap  95U
#define _PCD_GET_MODE_32_PcdMrcDqByteMap  LibPcdGet32(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMap  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_SET_MODE_32_PcdMrcDqByteMap(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqByteMap, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqByteMap(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqByteMap, (Value))
#define _PCD_TOKEN_PcdMrcDqByteMapSize  96U
#define _PCD_GET_MODE_16_PcdMrcDqByteMapSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMapSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_SET_MODE_16_PcdMrcDqByteMapSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqByteMapSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))
#define _PCD_TOKEN_PcdMrcRcompResistor  103U
#define _PCD_GET_MODE_32_PcdMrcRcompResistor  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompResistor  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_SET_MODE_32_PcdMrcRcompResistor(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompResistor, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompResistor(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompResistor, (Value))
#define _PCD_TOKEN_PcdMrcRcompTarget  104U
#define _PCD_GET_MODE_32_PcdMrcRcompTarget  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompTarget  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_SET_MODE_32_PcdMrcRcompTarget(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompTarget(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_TOKEN_PcdMrcDqPinsInterleavedControl  100U
#define _PCD_GET_MODE_BOOL_PcdMrcDqPinsInterleavedControl  LibPcdGetBool(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl)
#define _PCD_GET_MODE_SIZE_PcdMrcDqPinsInterleavedControl  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl)
#define _PCD_SET_MODE_BOOL_PcdMrcDqPinsInterleavedControl(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMrcDqPinsInterleavedControl(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl, (Value))
#define _PCD_TOKEN_PcdMrcDqPinsInterleaved  99U
#define _PCD_GET_MODE_BOOL_PcdMrcDqPinsInterleaved  LibPcdGetBool(_PCD_TOKEN_PcdMrcDqPinsInterleaved)
#define _PCD_GET_MODE_SIZE_PcdMrcDqPinsInterleaved  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqPinsInterleaved)
#define _PCD_SET_MODE_BOOL_PcdMrcDqPinsInterleaved(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMrcDqPinsInterleaved, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMrcDqPinsInterleaved(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMrcDqPinsInterleaved, (Value))
#define _PCD_TOKEN_PcdMrcDqsMapCpu2DramSize  102U
#define _PCD_GET_MODE_16_PcdMrcDqsMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_TOKEN_PcdMrcDqMapCpu2DramSize  98U
#define _PCD_GET_MODE_16_PcdMrcDqMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))
#define _PCD_TOKEN_PcdMrcDqsMapCpu2Dram  101U
#define _PCD_GET_MODE_32_PcdMrcDqsMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_TOKEN_PcdMrcDqMapCpu2Dram  97U
#define _PCD_GET_MODE_32_PcdMrcDqMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))
#define _PCD_TOKEN_PcdMrcCaVrefConfig  94U
#define _PCD_GET_MODE_8_PcdMrcCaVrefConfig  LibPcdGet8(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_GET_MODE_SIZE_PcdMrcCaVrefConfig  LibPcdGetSize(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_SET_MODE_8_PcdMrcCaVrefConfig(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcCaVrefConfig(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))
#define _PCD_TOKEN_PcdSaMiscUserBd  230U
#define _PCD_GET_MODE_8_PcdSaMiscUserBd  LibPcdGet8(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_GET_MODE_SIZE_PcdSaMiscUserBd  LibPcdGetSize(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_SET_MODE_8_PcdSaMiscUserBd(Value)  LibPcdSet8(_PCD_TOKEN_PcdSaMiscUserBd, (Value))
#define _PCD_SET_MODE_8_S_PcdSaMiscUserBd(Value)  LibPcdSet8S(_PCD_TOKEN_PcdSaMiscUserBd, (Value))
#define _PCD_TOKEN_PcdSaDdrFreqLimit  226U
#define _PCD_GET_MODE_16_PcdSaDdrFreqLimit  LibPcdGet16(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_GET_MODE_SIZE_PcdSaDdrFreqLimit  LibPcdGetSize(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_SET_MODE_16_PcdSaDdrFreqLimit(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))
#define _PCD_SET_MODE_16_S_PcdSaDdrFreqLimit(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))
#define _PCD_TOKEN_PcdRecoveryModeGpio  220U
#define _PCD_GET_MODE_64_PcdRecoveryModeGpio  LibPcdGet64(_PCD_TOKEN_PcdRecoveryModeGpio)
#define _PCD_GET_MODE_SIZE_PcdRecoveryModeGpio  LibPcdGetSize(_PCD_TOKEN_PcdRecoveryModeGpio)
#define _PCD_SET_MODE_64_PcdRecoveryModeGpio(Value)  LibPcdSet64(_PCD_TOKEN_PcdRecoveryModeGpio, (Value))
#define _PCD_SET_MODE_64_S_PcdRecoveryModeGpio(Value)  LibPcdSet64S(_PCD_TOKEN_PcdRecoveryModeGpio, (Value))
#define _PCD_TOKEN_PcdOddPowerInitEnable  131U
#define _PCD_GET_MODE_BOOL_PcdOddPowerInitEnable  LibPcdGetBool(_PCD_TOKEN_PcdOddPowerInitEnable)
#define _PCD_GET_MODE_SIZE_PcdOddPowerInitEnable  LibPcdGetSize(_PCD_TOKEN_PcdOddPowerInitEnable)
#define _PCD_SET_MODE_BOOL_PcdOddPowerInitEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdOddPowerInitEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdOddPowerInitEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdOddPowerInitEnable, (Value))
#define _PCD_TOKEN_PcdPc8374SioKbcPresent  132U
#define _PCD_GET_MODE_BOOL_PcdPc8374SioKbcPresent  LibPcdGetBool(_PCD_TOKEN_PcdPc8374SioKbcPresent)
#define _PCD_GET_MODE_SIZE_PcdPc8374SioKbcPresent  LibPcdGetSize(_PCD_TOKEN_PcdPc8374SioKbcPresent)
#define _PCD_SET_MODE_BOOL_PcdPc8374SioKbcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPc8374SioKbcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPc8374SioKbcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPc8374SioKbcPresent, (Value))
#define _PCD_TOKEN_PcdSmbusAlertEnable  234U
#define _PCD_GET_MODE_BOOL_PcdSmbusAlertEnable  LibPcdGetBool(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_GET_MODE_SIZE_PcdSmbusAlertEnable  LibPcdGetSize(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_SET_MODE_BOOL_PcdSmbusAlertEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSmbusAlertEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))
#define _PCD_TOKEN_PcdWakeupType  281U
#define _PCD_GET_MODE_8_PcdWakeupType  LibPcdGet8(_PCD_TOKEN_PcdWakeupType)
#define _PCD_GET_MODE_SIZE_PcdWakeupType  LibPcdGetSize(_PCD_TOKEN_PcdWakeupType)
#define _PCD_SET_MODE_8_PcdWakeupType(Value)  LibPcdSet8(_PCD_TOKEN_PcdWakeupType, (Value))
#define _PCD_SET_MODE_8_S_PcdWakeupType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWakeupType, (Value))
#define _PCD_TOKEN_PcdSetupEnable  618U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSetupEnable;
#define _PCD_GET_MODE_BOOL_PcdSetupEnable  _gPcd_FixedAtBuild_PcdSetupEnable
//#define _PCD_SET_MODE_BOOL_PcdSetupEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSetupEnable 1
#define _PCD_SIZE_PcdSetupEnable 1
#define _PCD_GET_MODE_SIZE_PcdSetupEnable _PCD_SIZE_PcdSetupEnable
#define _PCD_TOKEN_PcdUsb2OverCurrentPinTable  255U
#define _PCD_GET_MODE_32_PcdUsb2OverCurrentPinTable  LibPcdGet32(_PCD_TOKEN_PcdUsb2OverCurrentPinTable)
#define _PCD_GET_MODE_SIZE_PcdUsb2OverCurrentPinTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb2OverCurrentPinTable)
#define _PCD_SET_MODE_32_PcdUsb2OverCurrentPinTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb2OverCurrentPinTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb2OverCurrentPinTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb2OverCurrentPinTable, (Value))
#define _PCD_TOKEN_PcdUsb3OverCurrentPinTable  257U
#define _PCD_GET_MODE_32_PcdUsb3OverCurrentPinTable  LibPcdGet32(_PCD_TOKEN_PcdUsb3OverCurrentPinTable)
#define _PCD_GET_MODE_SIZE_PcdUsb3OverCurrentPinTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb3OverCurrentPinTable)
#define _PCD_SET_MODE_32_PcdUsb3OverCurrentPinTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb3OverCurrentPinTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb3OverCurrentPinTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb3OverCurrentPinTable, (Value))
#define _PCD_TOKEN_PcdCpuUsb30PortEnable  56U
#define _PCD_GET_MODE_8_PcdCpuUsb30PortEnable  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30PortEnable)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30PortEnable  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30PortEnable)
#define _PCD_SET_MODE_8_PcdCpuUsb30PortEnable(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30PortEnable, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30PortEnable(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30PortEnable, (Value))
#define _PCD_TOKEN_PcdPlatformGeneration  211U
#define _PCD_GET_MODE_8_PcdPlatformGeneration  LibPcdGet8(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_GET_MODE_SIZE_PcdPlatformGeneration  LibPcdGetSize(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_SET_MODE_8_PcdPlatformGeneration(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformGeneration, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformGeneration(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformGeneration, (Value))
#define _PCD_TOKEN_PcdSpdPresent  237U
#define _PCD_GET_MODE_BOOL_PcdSpdPresent  LibPcdGetBool(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_GET_MODE_SIZE_PcdSpdPresent  LibPcdGetSize(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_SET_MODE_BOOL_PcdSpdPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSpdPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSpdPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSpdPresent, (Value))
#define _PCD_TOKEN_PcdDockAttached  61U
#define _PCD_GET_MODE_BOOL_PcdDockAttached  LibPcdGetBool(_PCD_TOKEN_PcdDockAttached)
#define _PCD_GET_MODE_SIZE_PcdDockAttached  LibPcdGetSize(_PCD_TOKEN_PcdDockAttached)
#define _PCD_SET_MODE_BOOL_PcdDockAttached(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDockAttached, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDockAttached(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDockAttached, (Value))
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
#define _PCD_TOKEN_PcdBoardRev  32U
#define _PCD_GET_MODE_16_PcdBoardRev  LibPcdGet16(_PCD_TOKEN_PcdBoardRev)
#define _PCD_GET_MODE_SIZE_PcdBoardRev  LibPcdGetSize(_PCD_TOKEN_PcdBoardRev)
#define _PCD_SET_MODE_16_PcdBoardRev(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardRev, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardRev(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardRev, (Value))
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
#define _PCD_TOKEN_PcdBoardType  34U
#define _PCD_GET_MODE_8_PcdBoardType  LibPcdGet8(_PCD_TOKEN_PcdBoardType)
#define _PCD_GET_MODE_SIZE_PcdBoardType  LibPcdGetSize(_PCD_TOKEN_PcdBoardType)
#define _PCD_SET_MODE_8_PcdBoardType(Value)  LibPcdSet8(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_SET_MODE_8_S_PcdBoardType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_TOKEN_PcdBoardName  30U
#define _PCD_GET_MODE_PTR_PcdBoardName  LibPcdGetPtr(_PCD_TOKEN_PcdBoardName)
#define _PCD_GET_MODE_SIZE_PcdBoardName  LibPcdGetSize(_PCD_TOKEN_PcdBoardName)
#define _PCD_SET_MODE_PTR_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_TOKEN_PcdAcpiDefaultOemTableId  295U
#define _PCD_GET_MODE_64_PcdAcpiDefaultOemTableId  LibPcdGet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemTableId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_SET_MODE_64_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_SET_MODE_64_S_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64S(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_TOKEN_PcdCpuRatio  49U
#define _PCD_GET_MODE_8_PcdCpuRatio  LibPcdGet8(_PCD_TOKEN_PcdCpuRatio)
#define _PCD_GET_MODE_SIZE_PcdCpuRatio  LibPcdGetSize(_PCD_TOKEN_PcdCpuRatio)
#define _PCD_SET_MODE_8_PcdCpuRatio(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuRatio, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuRatio(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuRatio, (Value))
#define _PCD_TOKEN_PcdBiosGuard  17U
#define _PCD_GET_MODE_8_PcdBiosGuard  LibPcdGet8(_PCD_TOKEN_PcdBiosGuard)
#define _PCD_GET_MODE_SIZE_PcdBiosGuard  LibPcdGetSize(_PCD_TOKEN_PcdBiosGuard)
#define _PCD_SET_MODE_8_PcdBiosGuard(Value)  LibPcdSet8(_PCD_TOKEN_PcdBiosGuard, (Value))
#define _PCD_SET_MODE_8_S_PcdBiosGuard(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBiosGuard, (Value))
#define _PCD_TOKEN_PcdTemporaryRamBase  775U
extern const UINT32 _gPcd_FixedAtBuild_PcdTemporaryRamBase;
#define _PCD_GET_MODE_32_PcdTemporaryRamBase  _gPcd_FixedAtBuild_PcdTemporaryRamBase
//#define _PCD_SET_MODE_32_PcdTemporaryRamBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTemporaryRamBase 0xFEF00000
#define _PCD_SIZE_PcdTemporaryRamBase 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryRamBase _PCD_SIZE_PcdTemporaryRamBase
#define _PCD_TOKEN_PcdTemporaryRamSize  776U
extern const UINT32 _gPcd_FixedAtBuild_PcdTemporaryRamSize;
#define _PCD_GET_MODE_32_PcdTemporaryRamSize  _gPcd_FixedAtBuild_PcdTemporaryRamSize
//#define _PCD_SET_MODE_32_PcdTemporaryRamSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTemporaryRamSize 0x00080000
#define _PCD_SIZE_PcdTemporaryRamSize 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryRamSize _PCD_SIZE_PcdTemporaryRamSize
#define _PCD_TOKEN_PcdFspTemporaryRamSize  773U
extern const UINT32 _gPcd_FixedAtBuild_PcdFspTemporaryRamSize;
#define _PCD_GET_MODE_32_PcdFspTemporaryRamSize  _gPcd_FixedAtBuild_PcdFspTemporaryRamSize
//#define _PCD_SET_MODE_32_PcdFspTemporaryRamSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspTemporaryRamSize 0x00040000
#define _PCD_SIZE_PcdFspTemporaryRamSize 4
#define _PCD_GET_MODE_SIZE_PcdFspTemporaryRamSize _PCD_SIZE_PcdFspTemporaryRamSize
#define _PCD_TOKEN_PcdFspReservedBufferSize  772U
extern const UINT32 _gPcd_FixedAtBuild_PcdFspReservedBufferSize;
#define _PCD_GET_MODE_32_PcdFspReservedBufferSize  _gPcd_FixedAtBuild_PcdFspReservedBufferSize
//#define _PCD_SET_MODE_32_PcdFspReservedBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspReservedBufferSize 0x100
#define _PCD_SIZE_PcdFspReservedBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdFspReservedBufferSize _PCD_SIZE_PcdFspReservedBufferSize
#define _PCD_TOKEN_PcdStackBase  238U
#define _PCD_GET_MODE_32_PcdStackBase  LibPcdGet32(_PCD_TOKEN_PcdStackBase)
#define _PCD_GET_MODE_SIZE_PcdStackBase  LibPcdGetSize(_PCD_TOKEN_PcdStackBase)
#define _PCD_SET_MODE_32_PcdStackBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdStackBase, (Value))
#define _PCD_SET_MODE_32_S_PcdStackBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdStackBase, (Value))
#define _PCD_TOKEN_PcdStackSize  239U
#define _PCD_GET_MODE_32_PcdStackSize  LibPcdGet32(_PCD_TOKEN_PcdStackSize)
#define _PCD_GET_MODE_SIZE_PcdStackSize  LibPcdGetSize(_PCD_TOKEN_PcdStackSize)
#define _PCD_SET_MODE_32_PcdStackSize(Value)  LibPcdSet32(_PCD_TOKEN_PcdStackSize, (Value))
#define _PCD_SET_MODE_32_S_PcdStackSize(Value)  LibPcdSet32S(_PCD_TOKEN_PcdStackSize, (Value))
#define _PCD_TOKEN_PcdNvsBufferPtr  130U
#define _PCD_GET_MODE_32_PcdNvsBufferPtr  LibPcdGet32(_PCD_TOKEN_PcdNvsBufferPtr)
#define _PCD_GET_MODE_SIZE_PcdNvsBufferPtr  LibPcdGetSize(_PCD_TOKEN_PcdNvsBufferPtr)
#define _PCD_SET_MODE_32_PcdNvsBufferPtr(Value)  LibPcdSet32(_PCD_TOKEN_PcdNvsBufferPtr, (Value))
#define _PCD_SET_MODE_32_S_PcdNvsBufferPtr(Value)  LibPcdSet32S(_PCD_TOKEN_PcdNvsBufferPtr, (Value))
#define _PCD_TOKEN_PcdCleanMemory  41U
#define _PCD_GET_MODE_8_PcdCleanMemory  LibPcdGet8(_PCD_TOKEN_PcdCleanMemory)
#define _PCD_GET_MODE_SIZE_PcdCleanMemory  LibPcdGetSize(_PCD_TOKEN_PcdCleanMemory)
#define _PCD_SET_MODE_8_PcdCleanMemory(Value)  LibPcdSet8(_PCD_TOKEN_PcdCleanMemory, (Value))
#define _PCD_SET_MODE_8_S_PcdCleanMemory(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCleanMemory, (Value))
#define _PCD_TOKEN_PcdRootPortIndex  225U
#define _PCD_GET_MODE_8_PcdRootPortIndex  LibPcdGet8(_PCD_TOKEN_PcdRootPortIndex)
#define _PCD_GET_MODE_SIZE_PcdRootPortIndex  LibPcdGetSize(_PCD_TOKEN_PcdRootPortIndex)
#define _PCD_SET_MODE_8_PcdRootPortIndex(Value)  LibPcdSet8(_PCD_TOKEN_PcdRootPortIndex, (Value))
#define _PCD_SET_MODE_8_S_PcdRootPortIndex(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRootPortIndex, (Value))
#define _PCD_TOKEN_PcdPcieSlot1GpioSupport  176U
#define _PCD_GET_MODE_8_PcdPcieSlot1GpioSupport  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1GpioSupport)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1GpioSupport  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1GpioSupport)
#define _PCD_SET_MODE_8_PcdPcieSlot1GpioSupport(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1GpioSupport, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1GpioSupport(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1GpioSupport, (Value))
#define _PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo  177U
#define _PCD_GET_MODE_8_PcdPcieSlot1HoldRstExpanderNo  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstExpanderNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo)
#define _PCD_SET_MODE_8_PcdPcieSlot1HoldRstExpanderNo(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1HoldRstExpanderNo(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo  178U
#define _PCD_GET_MODE_32_PcdPcieSlot1HoldRstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity  179U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo  180U
#define _PCD_GET_MODE_8_PcdPcieSlot1PwrEnableExpanderNo  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableExpanderNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo)
#define _PCD_SET_MODE_8_PcdPcieSlot1PwrEnableExpanderNo(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1PwrEnableExpanderNo(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo  181U
#define _PCD_GET_MODE_32_PcdPcieSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity  182U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo  187U
#define _PCD_GET_MODE_32_PcdPcieSsd2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSsd2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSsd2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo, (Value))
#define _PCD_TOKEN_PcdPcieSsd2RstGpioNo  189U
#define _PCD_GET_MODE_32_PcdPcieSsd2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSsd2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSsd2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSsd2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSsd2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSsd2RstGpioNo, (Value))
#define _PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity  188U
#define _PCD_GET_MODE_BOOL_PcdPcieSsd2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPcieSsd2RstGpioPolarity  190U
#define _PCD_GET_MODE_BOOL_PcdPcieSsd2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSsd2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSsd2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo  192U
#define _PCD_GET_MODE_32_PcdPegSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo, (Value))
#define _PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity  193U
#define _PCD_GET_MODE_BOOL_PcdPegSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPegSlot1RstGpioNo  195U
#define _PCD_GET_MODE_32_PcdPegSlot1RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot1RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1RstGpioNo, (Value))
#define _PCD_TOKEN_PcdPegSlot1RstGpioPolarity  196U
#define _PCD_GET_MODE_BOOL_PcdPegSlot1RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot1RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot1RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPegSlot1WakeGpioPin  197U
#define _PCD_GET_MODE_32_PcdPegSlot1WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot1WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1WakeGpioPin, (Value))
#define _PCD_TOKEN_PcdPegSlot1RootPort  194U
#define _PCD_GET_MODE_8_PcdPegSlot1RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot1RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot1RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot1RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot1RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot1RootPort, (Value))
#define _PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo  198U
#define _PCD_GET_MODE_32_PcdPegSlot2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo, (Value))
#define _PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity  199U
#define _PCD_GET_MODE_BOOL_PcdPegSlot2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPegSlot2RstGpioNo  201U
#define _PCD_GET_MODE_32_PcdPegSlot2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2RstGpioNo, (Value))
#define _PCD_TOKEN_PcdPegSlot2RstGpioPolarity  202U
#define _PCD_GET_MODE_BOOL_PcdPegSlot2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPegSlot2WakeGpioPin  203U
#define _PCD_GET_MODE_32_PcdPegSlot2WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot2WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2WakeGpioPin, (Value))
#define _PCD_TOKEN_PcdPegSlot2RootPort  200U
#define _PCD_GET_MODE_8_PcdPegSlot2RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot2RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot2RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot2RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot2RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot2RootPort, (Value))
#define _PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo  204U
#define _PCD_GET_MODE_32_PcdPegSlot3PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot3PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo, (Value))
#define _PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity  205U
#define _PCD_GET_MODE_BOOL_PcdPegSlot3PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot3PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot3PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPegSlot3RstGpioNo  207U
#define _PCD_GET_MODE_32_PcdPegSlot3RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot3RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3RstGpioNo, (Value))
#define _PCD_TOKEN_PcdPegSlot3RstGpioPolarity  208U
#define _PCD_GET_MODE_BOOL_PcdPegSlot3RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot3RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot3RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPegSlot3WakeGpioPin  209U
#define _PCD_GET_MODE_32_PcdPegSlot3WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot3WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3WakeGpioPin, (Value))
#define _PCD_TOKEN_PcdPegSlot3RootPort  206U
#define _PCD_GET_MODE_8_PcdPegSlot3RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot3RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot3RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot3RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot3RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot3RootPort, (Value))
#define _PCD_TOKEN_PcdPcieClock0  160U
#define _PCD_GET_MODE_64_PcdPcieClock0  LibPcdGet64(_PCD_TOKEN_PcdPcieClock0)
#define _PCD_GET_MODE_SIZE_PcdPcieClock0  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock0)
#define _PCD_SET_MODE_64_PcdPcieClock0(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock0, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock0(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock0, (Value))
#define _PCD_TOKEN_PcdPcieClock1  161U
#define _PCD_GET_MODE_64_PcdPcieClock1  LibPcdGet64(_PCD_TOKEN_PcdPcieClock1)
#define _PCD_GET_MODE_SIZE_PcdPcieClock1  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock1)
#define _PCD_SET_MODE_64_PcdPcieClock1(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock1, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock1(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock1, (Value))
#define _PCD_TOKEN_PcdPcieClock2  168U
#define _PCD_GET_MODE_64_PcdPcieClock2  LibPcdGet64(_PCD_TOKEN_PcdPcieClock2)
#define _PCD_GET_MODE_SIZE_PcdPcieClock2  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock2)
#define _PCD_SET_MODE_64_PcdPcieClock2(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock2, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock2(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock2, (Value))
#define _PCD_TOKEN_PcdPcieClock3  169U
#define _PCD_GET_MODE_64_PcdPcieClock3  LibPcdGet64(_PCD_TOKEN_PcdPcieClock3)
#define _PCD_GET_MODE_SIZE_PcdPcieClock3  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock3)
#define _PCD_SET_MODE_64_PcdPcieClock3(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock3, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock3(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock3, (Value))
#define _PCD_TOKEN_PcdPcieClock4  170U
#define _PCD_GET_MODE_64_PcdPcieClock4  LibPcdGet64(_PCD_TOKEN_PcdPcieClock4)
#define _PCD_GET_MODE_SIZE_PcdPcieClock4  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock4)
#define _PCD_SET_MODE_64_PcdPcieClock4(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock4, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock4(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock4, (Value))
#define _PCD_TOKEN_PcdPcieClock5  171U
#define _PCD_GET_MODE_64_PcdPcieClock5  LibPcdGet64(_PCD_TOKEN_PcdPcieClock5)
#define _PCD_GET_MODE_SIZE_PcdPcieClock5  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock5)
#define _PCD_SET_MODE_64_PcdPcieClock5(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock5, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock5(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock5, (Value))
#define _PCD_TOKEN_PcdPcieClock6  172U
#define _PCD_GET_MODE_64_PcdPcieClock6  LibPcdGet64(_PCD_TOKEN_PcdPcieClock6)
#define _PCD_GET_MODE_SIZE_PcdPcieClock6  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock6)
#define _PCD_SET_MODE_64_PcdPcieClock6(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock6, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock6(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock6, (Value))
#define _PCD_TOKEN_PcdPcieClock7  173U
#define _PCD_GET_MODE_64_PcdPcieClock7  LibPcdGet64(_PCD_TOKEN_PcdPcieClock7)
#define _PCD_GET_MODE_SIZE_PcdPcieClock7  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock7)
#define _PCD_SET_MODE_64_PcdPcieClock7(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock7, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock7(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock7, (Value))
#define _PCD_TOKEN_PcdPcieClock8  174U
#define _PCD_GET_MODE_64_PcdPcieClock8  LibPcdGet64(_PCD_TOKEN_PcdPcieClock8)
#define _PCD_GET_MODE_SIZE_PcdPcieClock8  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock8)
#define _PCD_SET_MODE_64_PcdPcieClock8(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock8, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock8(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock8, (Value))
#define _PCD_TOKEN_PcdPcieClock9  175U
#define _PCD_GET_MODE_64_PcdPcieClock9  LibPcdGet64(_PCD_TOKEN_PcdPcieClock9)
#define _PCD_GET_MODE_SIZE_PcdPcieClock9  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock9)
#define _PCD_SET_MODE_64_PcdPcieClock9(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock9, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock9(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock9, (Value))
#define _PCD_TOKEN_PcdPcieClock10  162U
#define _PCD_GET_MODE_64_PcdPcieClock10  LibPcdGet64(_PCD_TOKEN_PcdPcieClock10)
#define _PCD_GET_MODE_SIZE_PcdPcieClock10  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock10)
#define _PCD_SET_MODE_64_PcdPcieClock10(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock10, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock10(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock10, (Value))
#define _PCD_TOKEN_PcdPcieClock11  163U
#define _PCD_GET_MODE_64_PcdPcieClock11  LibPcdGet64(_PCD_TOKEN_PcdPcieClock11)
#define _PCD_GET_MODE_SIZE_PcdPcieClock11  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock11)
#define _PCD_SET_MODE_64_PcdPcieClock11(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock11, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock11(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock11, (Value))
#define _PCD_TOKEN_PcdPcieClock12  164U
#define _PCD_GET_MODE_64_PcdPcieClock12  LibPcdGet64(_PCD_TOKEN_PcdPcieClock12)
#define _PCD_GET_MODE_SIZE_PcdPcieClock12  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock12)
#define _PCD_SET_MODE_64_PcdPcieClock12(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock12, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock12(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock12, (Value))
#define _PCD_TOKEN_PcdPcieClock13  165U
#define _PCD_GET_MODE_64_PcdPcieClock13  LibPcdGet64(_PCD_TOKEN_PcdPcieClock13)
#define _PCD_GET_MODE_SIZE_PcdPcieClock13  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock13)
#define _PCD_SET_MODE_64_PcdPcieClock13(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock13, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock13(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock13, (Value))
#define _PCD_TOKEN_PcdPcieClock14  166U
#define _PCD_GET_MODE_64_PcdPcieClock14  LibPcdGet64(_PCD_TOKEN_PcdPcieClock14)
#define _PCD_GET_MODE_SIZE_PcdPcieClock14  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock14)
#define _PCD_SET_MODE_64_PcdPcieClock14(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock14, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock14(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock14, (Value))
#define _PCD_TOKEN_PcdPcieClock15  167U
#define _PCD_GET_MODE_64_PcdPcieClock15  LibPcdGet64(_PCD_TOKEN_PcdPcieClock15)
#define _PCD_GET_MODE_SIZE_PcdPcieClock15  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock15)
#define _PCD_SET_MODE_64_PcdPcieClock15(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock15, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock15(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock15, (Value))
#define _PCD_TOKEN_PcdUsb2PhyTuningTable  256U
#define _PCD_GET_MODE_32_PcdUsb2PhyTuningTable  LibPcdGet32(_PCD_TOKEN_PcdUsb2PhyTuningTable)
#define _PCD_GET_MODE_SIZE_PcdUsb2PhyTuningTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb2PhyTuningTable)
#define _PCD_SET_MODE_32_PcdUsb2PhyTuningTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb2PhyTuningTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb2PhyTuningTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb2PhyTuningTable, (Value))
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
#define _PCD_TOKEN_PcdWwanFullCardPowerOffGpio  286U
#define _PCD_GET_MODE_32_PcdWwanFullCardPowerOffGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanFullCardPowerOffGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_SET_MODE_32_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))
#define _PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity  287U
#define _PCD_GET_MODE_BOOL_PcdWwanFullCardPowerOffGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanFullCardPowerOffGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdWwanFullCardPowerOffGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdWwanFullCardPowerOffGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity, (Value))
#define _PCD_TOKEN_PcdWwanBbrstGpio  284U
#define _PCD_GET_MODE_32_PcdWwanBbrstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_SET_MODE_32_PcdWwanBbrstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanBbrstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))
#define _PCD_TOKEN_PcdWwanBbrstGpioPolarity  285U
#define _PCD_GET_MODE_BOOL_PcdWwanBbrstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdWwanBbrstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdWwanBbrstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdWwanBbrstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdWwanBbrstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdWwanBbrstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdWwanPerstGpio  289U
#define _PCD_GET_MODE_32_PcdWwanPerstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_SET_MODE_32_PcdWwanPerstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanPerstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanPerstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanPerstGpio, (Value))
#define _PCD_TOKEN_PcdWwanPerstGpioPolarity  290U
#define _PCD_GET_MODE_8_PcdWwanPerstGpioPolarity  LibPcdGet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_SET_MODE_8_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))
#define _PCD_SET_MODE_8_S_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdWwanWakeGpio  292U
#define _PCD_GET_MODE_32_PcdWwanWakeGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanWakeGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanWakeGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanWakeGpio)
#define _PCD_SET_MODE_32_PcdWwanWakeGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanWakeGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanWakeGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanWakeGpio, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem  1342177303U
#define _PCD_TOKEN_PcdBoardGpioTablePreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem
#define _PCD_GET_MODE_PTR_PcdBoardGpioTablePreMem  LibPcdGetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTablePreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem)
#define _PCD_SET_MODE_PTR_PcdBoardGpioTablePreMem(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardGpioTablePreMem(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem  277U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem
#define _PCD_GET_MODE_32_PcdBoardGpioTableWwanOnEarlyPreMem  LibPcdGetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOnEarlyPreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem)
#define _PCD_SET_MODE_32_PcdBoardGpioTableWwanOnEarlyPreMem(Value)  LibPcdSetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableWwanOnEarlyPreMem(Value)  LibPcdSetEx32S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize  278U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize
#define _PCD_GET_MODE_16_PcdBoardGpioTableWwanOnEarlyPreMemSize  LibPcdGetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOnEarlyPreMemSize LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableWwanOnEarlyPreMemSize(Value)  LibPcdSetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableWwanOnEarlyPreMemSize(Value)  LibPcdSetEx16S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem  279U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem
#define _PCD_GET_MODE_32_PcdBoardGpioTableWwanOffEarlyPreMem  LibPcdGetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOffEarlyPreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem)
#define _PCD_SET_MODE_32_PcdBoardGpioTableWwanOffEarlyPreMem(Value)  LibPcdSetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableWwanOffEarlyPreMem(Value)  LibPcdSetEx32S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize  280U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize
#define _PCD_GET_MODE_16_PcdBoardGpioTableWwanOffEarlyPreMemSize  LibPcdGetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOffEarlyPreMemSize LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableWwanOffEarlyPreMemSize(Value)  LibPcdSetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableWwanOffEarlyPreMemSize(Value)  LibPcdSetEx16S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize, (Value))
#define _PCD_TOKEN_PcdSaDisplayConfigTable  227U
#define _PCD_GET_MODE_32_PcdSaDisplayConfigTable  LibPcdGet32(_PCD_TOKEN_PcdSaDisplayConfigTable)
#define _PCD_GET_MODE_SIZE_PcdSaDisplayConfigTable  LibPcdGetSize(_PCD_TOKEN_PcdSaDisplayConfigTable)
#define _PCD_SET_MODE_32_PcdSaDisplayConfigTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdSaDisplayConfigTable, (Value))
#define _PCD_SET_MODE_32_S_PcdSaDisplayConfigTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdSaDisplayConfigTable, (Value))
#define _PCD_TOKEN_PcdSaDisplayConfigTableSize  228U
#define _PCD_GET_MODE_16_PcdSaDisplayConfigTableSize  LibPcdGet16(_PCD_TOKEN_PcdSaDisplayConfigTableSize)
#define _PCD_GET_MODE_SIZE_PcdSaDisplayConfigTableSize  LibPcdGetSize(_PCD_TOKEN_PcdSaDisplayConfigTableSize)
#define _PCD_SET_MODE_16_PcdSaDisplayConfigTableSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaDisplayConfigTableSize, (Value))
#define _PCD_SET_MODE_16_S_PcdSaDisplayConfigTableSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaDisplayConfigTableSize, (Value))
#define _PCD_TOKEN_PcdDesktopLpcSioDataDefaultPort  855U
extern const UINT16 _gPcd_FixedAtBuild_PcdDesktopLpcSioDataDefaultPort;
#define _PCD_GET_MODE_16_PcdDesktopLpcSioDataDefaultPort  _gPcd_FixedAtBuild_PcdDesktopLpcSioDataDefaultPort
//#define _PCD_SET_MODE_16_PcdDesktopLpcSioDataDefaultPort  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDesktopLpcSioDataDefaultPort 0x2F
#define _PCD_SIZE_PcdDesktopLpcSioDataDefaultPort 2
#define _PCD_GET_MODE_SIZE_PcdDesktopLpcSioDataDefaultPort _PCD_SIZE_PcdDesktopLpcSioDataDefaultPort
#define _PCD_TOKEN_PcdDesktopLpcSioIndexDefaultPort  856U
extern const UINT16 _gPcd_FixedAtBuild_PcdDesktopLpcSioIndexDefaultPort;
#define _PCD_GET_MODE_16_PcdDesktopLpcSioIndexDefaultPort  _gPcd_FixedAtBuild_PcdDesktopLpcSioIndexDefaultPort
//#define _PCD_SET_MODE_16_PcdDesktopLpcSioIndexDefaultPort  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDesktopLpcSioIndexDefaultPort 0x2E
#define _PCD_SIZE_PcdDesktopLpcSioIndexDefaultPort 2
#define _PCD_GET_MODE_SIZE_PcdDesktopLpcSioIndexDefaultPort _PCD_SIZE_PcdDesktopLpcSioIndexDefaultPort
#define _PCD_TOKEN_PcdEmbeddedEnable  932U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp  281U
#define _PCD_TOKEN_PcdEcFailSafeActionCpuTemp  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp
#define _PCD_GET_MODE_8_PcdEcFailSafeActionCpuTemp  LibPcdGetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp)
#define _PCD_GET_MODE_SIZE_PcdEcFailSafeActionCpuTemp LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp)
#define _PCD_SET_MODE_8_PcdEcFailSafeActionCpuTemp(Value)  LibPcdSetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp, (Value))
#define _PCD_SET_MODE_8_S_PcdEcFailSafeActionCpuTemp(Value)  LibPcdSetEx8S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm  282U
#define _PCD_TOKEN_PcdEcFailSafeActionFanPwm  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm
#define _PCD_GET_MODE_8_PcdEcFailSafeActionFanPwm  LibPcdGetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm)
#define _PCD_GET_MODE_SIZE_PcdEcFailSafeActionFanPwm LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm)
#define _PCD_SET_MODE_8_PcdEcFailSafeActionFanPwm(Value)  LibPcdSetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm, (Value))
#define _PCD_SET_MODE_8_S_PcdEcFailSafeActionFanPwm(Value)  LibPcdSetEx8S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdBoardGpioTablePreMem_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize:0 \
  )

#define __PCD_PcdEcFailSafeActionCpuTemp_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp:0 \
  )

#define __PCD_PcdEcFailSafeActionFanPwm_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm:0 \
  )

#define __PCD_PcdBoardGpioTablePreMem_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTablePreMem(GuidPtr)   __PCD_PcdBoardGpioTablePreMem_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTablePreMem_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTablePreMem_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOnEarlyPreMem(GuidPtr)   __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOnEarlyPreMemSize(GuidPtr)   __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOffEarlyPreMem(GuidPtr)   __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOffEarlyPreMemSize(GuidPtr)   __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_VAL_CMP(GuidPtr)  

#define __PCD_PcdEcFailSafeActionCpuTemp_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp:0 \
  )
#define _PCD_TOKEN_EX_PcdEcFailSafeActionCpuTemp(GuidPtr)   __PCD_PcdEcFailSafeActionCpuTemp_ADDR_CMP(GuidPtr) ? __PCD_PcdEcFailSafeActionCpuTemp_ADDR_CMP(GuidPtr) : __PCD_PcdEcFailSafeActionCpuTemp_VAL_CMP(GuidPtr)  

#define __PCD_PcdEcFailSafeActionFanPwm_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm:0 \
  )
#define _PCD_TOKEN_EX_PcdEcFailSafeActionFanPwm(GuidPtr)   __PCD_PcdEcFailSafeActionFanPwm_ADDR_CMP(GuidPtr) ? __PCD_PcdEcFailSafeActionFanPwm_ADDR_CMP(GuidPtr) : __PCD_PcdEcFailSafeActionFanPwm_VAL_CMP(GuidPtr)  

RETURN_STATUS
EFIAPI
PeiRklSMultiBoardInitPreMemLibConstructor (
  VOID
  );


#ifdef __cplusplus
}
#endif

#endif
