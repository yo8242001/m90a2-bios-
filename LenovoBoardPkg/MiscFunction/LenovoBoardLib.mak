#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**              5555 Oak brook Pkwy, Norcorss, GA 30093             **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

Prepare : $(BUILD_DIR)\LenovoBoardLib.inf  $(BUILD_DIR)\LenovoBoardPeiLib.inf


ifneq ($(Lenovo_BOARD_LIB_COMMON_FILES),"")
Lenovo_BOARD_COMMON_LIB_BUILD_FILES += $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(Lenovo_BOARD_LIB_COMMON_FILES)))$(EOL)
endif

ifneq ($(Lenovo_BOARD_LIB_FILES),"")
Lenovo_BOARD_LIB_BUILD_FILES += $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(Lenovo_BOARD_LIB_FILES)))$(EOL)
endif

ifneq ($(Lenovo_BOARD_LIB_FILES),"")
Lenovo_BOARD_IA32_LIB_BUILD_FILES += $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(Lenovo_BOARD_IA32_LIB_FILES)))$(EOL)
endif

$(BUILD_DIR)\LenovoBoardLib.inf : $(BUILD_DIR)/token.mak 
	@$(ECHO) \
"[Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = LenovoBoardLib$(EOL)\
  FILE_GUID                      = 4B0201D7-EDC1-4e5b-BB98-7F4F7B19EF43$(EOL)\
  MODULE_TYPE                    = BASE$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  LIBRARY_CLASS					 = LenovoBoardLib$(EOL)\
[Sources.common]$(EOL)\
  $(Lenovo_BOARD_COMMON_LIB_BUILD_FILES)$(EOL)\
  $(EOL)\
[Sources.x64]$(EOL)\
  $(Lenovo_BOARD_LIB_BUILD_FILES)$(EOL)\
  $(EOL)\
[Packages]$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  MdeModulePkg/MdeModulePkg.dec$(EOL)\
  IntelFrameworkModulePkg/IntelFrameworkModulePkg.dec$(EOL)\
  IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_Packages))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_Protocols))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_Guids))$(EOL)\
  $(EOL)\
[LibraryClasses]$(EOL)\
  AmiCspLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_LibraryClasses))$(EOL)\
  $(EOL)\
[Depex]$(EOL)\
  TRUE$(EOL)\
[BuildOptions]$(EOL)\
MSFT:*_*_*_CC_FLAGS = /D BUILD_LEMBOARD_DXE_LIB$(EOL)\
$(EOL)"\
> $(BUILD_DIR)\LenovoBoardLib.inf

#{13542AA3-3C72-4a5c-8849-0A3718EF8574}

######################################################################
$(BUILD_DIR)\LenovoBoardPeiLib.inf : $(BUILD_DIR)/token.mak 
	@$(ECHO) \
"[Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = LenovoBoardPeiLib$(EOL)\
  FILE_GUID                      = 13542AA3-3C72-4a5c-8849-0A3718EF8574$(EOL)\
  MODULE_TYPE                    = BASE$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  LIBRARY_CLASS					 = LenovoBoardPeiLib$(EOL)\
[Sources.Common]$(EOL)\
  $(Lenovo_BOARD_COMMON_LIB_BUILD_FILES)$(EOL)\
  $(EOL)\
[Sources.Ia32]$(EOL)\
  $(Lenovo_BOARD_IA32_LIB_BUILD_FILES)$(EOL)\
  $(EOL)\
[Packages]$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  MdeModulePkg/MdeModulePkg.dec$(EOL)\
  IntelFrameworkModulePkg/IntelFrameworkModulePkg.dec$(EOL)\
  IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_IA32_Packages))$(EOL)\
  $(EOL)\
[Ppis]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_IA32_Ppis))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_IA32_Guids))$(EOL)\
  $(EOL)\
[LibraryClasses]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_MsicFunction_IA32_LibraryClasses))$(EOL)\
  $(EOL)\
[Depex]$(EOL)\
  TRUE$(EOL)\
[BuildOptions]$(EOL)\
MSFT:*_*_*_CC_FLAGS = /D BUILD_LEMBOARD_PEI_LIB$(EOL)\
$(EOL)"\
> $(BUILD_DIR)\LenovoBoardPeiLib.inf

#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**             5555 Oakbrook Pkwy, Norcross, Georgia 30093          **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************
