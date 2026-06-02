#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

#**********************************************************************
#  @file
#  Create PeiModule and DxeModule Tables
#**********************************************************************

Prepare : $(BUILD_DIR)/PeiModuleTable.c $(BUILD_DIR)/DxeModuleTable.c

$(BUILD_DIR)/PeiModuleTable.c: $(DynamicDebug_DIR)/DynamicDebug.mak
	$(ECHO) \
"#include <$(PLATFORM_NAME)/$(TARGET)_$(TOOL_CHAIN_TAG)/PeiModuleTable$(PEI_ARCHITECTURE).c>$(EOL)\
#define NumberofElementsInBuildToolGeneratedPeiModuleTable NumberofElementsInBuildToolGeneratedPeiModule$(PEI_ARCHITECTURE)Table$(EOL)\
#define BuildToolGeneratedPeiModuleTable BuildToolGeneratedPeiModule$(PEI_ARCHITECTURE)Table$(EOL)\
" > $@

$(BUILD_DIR)/DxeModuleTable.c: $(DynamicDebug_DIR)/DynamicDebug.mak
	$(ECHO) \
"#include <$(PLATFORM_NAME)/$(TARGET)_$(TOOL_CHAIN_TAG)/DxeModuleTable$(DXE_ARCHITECTURE).c>$(EOL)\
#define NumberofElementsInBuildToolGeneratedDxeModuleTable NumberofElementsInBuildToolGeneratedDxeModule$(DXE_ARCHITECTURE)Table$(EOL)\
#define BuildToolGeneratedDxeModuleTable BuildToolGeneratedDxeModule$(DXE_ARCHITECTURE)Table$(EOL)\
" > $@

#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************