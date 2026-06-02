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

#**********************************************************************
# $Header: \Library\OEMBSPLib\OEMBSPLib.mak $
#
# $Revision: 1 $
#
# $Date: 2013/2/18 10:32:00 $
#**********************************************************************
# Revision History
# ----------------
# $Log: $
# 
# 
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	LEMBSPLib.mak
#
# Description:	
#
#<AMI_FHDR_END>
#**********************************************************************
Prepare : $(BUILD_DIR)\LemCspLib.inf  $(BUILD_DIR)\LemCspLib32.inf 

ifneq ($(LEMCSP_LIB_FILES),"")
LEMCSP_LIB_BUILD_FILES += $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(LEMCSP_LIB_FILES)))$(EOL)
endif


$(BUILD_DIR)\LemCspLib.inf : $(BUILD_DIR)/token.mak  $(LEMCSPLib_DIR)\LemCspLibFiles\LemCspLibFiles.mak
	@$(ECHO) \
"[Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = LemCspLib$(EOL)\
  FILE_GUID                      = B1DA0AEF-4F77-4070-A88E-BFFE1C60529A$(EOL)\
  MODULE_TYPE                    = BASE$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  LIBRARY_CLASS					 = LemCspLib$(EOL)\
[Sources]$(EOL)\
  ..\$(LEMCSPLib_DIR)\LemCspLibFiles\LEMCspCommon.C$(EOL)\
  $(LEMCSP_LIB_BUILD_FILES)$(EOL)\
  $(EOL)\
[Packages]$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  AmiChipsetModulePkg\AmiChipsetModulePkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  MdeModulePkg/MdeModulePkg.dec$(EOL)\
  IntelFrameworkModulePkg/IntelFrameworkModulePkg.dec$(EOL)\
  IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  LenovoPkg/LenovoPkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_LEMCspLib_Packages))$(EOL)\
  $(EOL)\
[LibraryClasses]$(EOL)\
  AmiShadowLib$(EOL)\
  AmiSbMiscLib$(EOL)\
  LEMBSPLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_LEMCspLib_LibraryClasss))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gAmiPostManagerProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_LEMCspLib_Protocols))$(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_LEMCspLib_Guids))$(EOL)\
[Depex]$(EOL)\
  TRUE$(EOL)\
[BuildOptions]$(EOL)\
MSFT:*_*_*_CC_FLAGS = /D TSE_FOR_APTIO_4_50 /D BUILD_LEMCSP_DXE_LIB$(EOL)\
$(EOL)"\
> $(BUILD_DIR)\LemCspLib.inf

##{E63334C3-E2B6-414f-B2A8-1781949EC5BA}

$(BUILD_DIR)\LemCspLib32.inf : $(BUILD_DIR)/token.mak  $(LEMCSPLib_DIR)\LemCspLibFiles\LemCspLibFiles.mak
	@$(ECHO) \
"[Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = LemCspLib32$(EOL)\
  FILE_GUID                      = E63334C3-E2B6-414f-B2A8-1781949EC5BA$(EOL)\
  MODULE_TYPE                    = BASE$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  LIBRARY_CLASS					 = LemCspLib32$(EOL)\
[Sources]$(EOL)\
  ..\$(LEMCSPLib_DIR)\LemCspLibFiles\LEMCspCommon.C$(EOL)\
  $(LEMCSP_LIB_BUILD_FILES)$(EOL)\
  $(EOL)\
[Packages]$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  AmiChipsetModulePkg\AmiChipsetModulePkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  MdeModulePkg/MdeModulePkg.dec$(EOL)\
  IntelFrameworkModulePkg/IntelFrameworkModulePkg.dec$(EOL)\
  IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  LenovoPkg/LenovoPkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_LEMCspLib_Packages))$(EOL)\
  $(EOL)\
[LibraryClasses]$(EOL)\
  AmiShadowLib$(EOL)\
  AmiSbMiscLib$(EOL)\
  LEMBSPLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_LEMCspLib_LibraryClasss))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_LEMCspLib_Guids))$(EOL)\
[Depex]$(EOL)\
  TRUE$(EOL)\
[BuildOptions]$(EOL)\
MSFT:*_*_*_CC_FLAGS = /D TSE_FOR_APTIO_4_50 /D BUILD_LEMCSP_PEI_LIB$(EOL)\
$(EOL)"\
> $(BUILD_DIR)\LemCspLib32.inf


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
