#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**              5555 Oak brook Pkwy, Norcorss, GA 30093             **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	GraphicsLibBin.mak
#
# Description:	GraphicsLibBin.mak
#
#<AMI_FHDR_END>
#**********************************************************************

End : CopyEsaBinaryLibrary

ifeq ($(X64_SUPPORT),1)
ESA_TARGET_ARCH := x64
else
ESA_TARGET_ARCH :=
endif

ifeq ($(TOOL_CHAIN_TAG),VS2015)
ESA_TOOL_CHAIN_TAG := VS2015
else
ESA_TOOL_CHAIN_TAG :=
endif

#$(WORKSPACE)
ESA_GRAPHICS_LIB_BIN_PATH :=$(WORKSPACE)$(PATH_SLASH)AmiTsePkg$(PATH_SLASH)SkiaPkg$(PATH_SLASH)GraphicsLibBin

ESA_LIB_PATH := $(WORKSPACE)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)$(PATH_SLASH)AmiTsePkg$(PATH_SLASH)SkiaPkg$(PATH_SLASH)
ESA_GRAPHICS_LIB_PATH := $(WORKSPACE)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)$(PATH_SLASH)Build$(PATH_SLASH)GraphicsLib$(PATH_SLASH)

ESA_GRAPHICS_LIB_BAT := $(ESA_BIN_DIR)$(PATH_SLASH)GraphicsLibBin$(PATH_SLASH)GraphicsLibBin.bat 
CopyEsaBinaryLibrary :
	$(ESA_GRAPHICS_LIB_BAT) $(ESA_GRAPHICS_LIB_BIN_PATH) $(WORKSPACE) $(ESA_LIB_PATH) $(ESA_GRAPHICS_LIB_PATH)

	