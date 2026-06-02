#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

#/** @file AmiCspLib.mak
#    Make file for the CSP Library.
#
#    CSP library contains all library
#    functions related to chipset and CPU. The main idea for this library
#    is to consolidate porting hooks related to various components
#    (like CSM, SMM etc) in respective chipset files say NB, SB, CPU etc.
#    This library can be built us a LIB file or as various FFS files.
#    The MACROS and library init functions mask the actual implementation
#    which is controlled by the SDL token
#
#*/

Prepare :   $(BUILD_DIR)/AmiCspLibInc.h $(BUILD_DIR)/AmiCspLibPei.inf $(BUILD_DIR)/AmiCspLibDxe.inf CopySetupHeaderFiles
AMI_CSP_LIB_INCLUDE_FILES_CLEAN = $(subst +,$(SPACE),$(AMI_CSP_LIB_INCLUDE_FILES))
#---------------------------------------------------------------------------
#       Generate CSP Library
#---------------------------------------------------------------------------
$(BUILD_DIR)/AmiCspLibInc.h : $(AMI_CSP_LIB_INCLUDE_FILES_CLEAN)
	$(ECHO) \
"#include \"Token.h\"$(EOL)\
#include \"Pei.h\"$(EOL)\
#include \"AmiCompatibilityPkg/Include/Setup.h\"$(EOL)\
$(if $(AMI_CSP_LIB_INCLUDE_FILES_CLEAN) ,\
$(foreach S_DEF, $(AMI_CSP_LIB_INCLUDE_FILES_CLEAN),#include<$(S_DEF)>$(EOL)))"\
> $(BUILD_DIR)/AmiCspLibInc.h

$(BUILD_DIR)/AmiCspLibPei.inf : $(BUILD_DIR)/Token.h $(AmiCspLib_DIR)/AmiCspLib.mak
	$(ECHO)  \
"[Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = AmiCspLibPei$(EOL)\
  FILE_GUID                      = 4B8F8866-D803-4b13-9A55-44BAEA414905$(EOL)\
  MODULE_TYPE                    = PEIM$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  LIBRARY_CLASS                  = AmiCspLib|PEIM PEI_CORE SEC $(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PEI_SOURCES)))$(EOL)\
  $(EOL)\
[Packages] $(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  AmiChipsetModulePkg/AmiChipsetModulePkg.dec$(EOL)\
  AmiChipsetPkg/AmiChipsetPkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PACKAGES))$(EOL)\
  $(EOL)\
[Pcd.common]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PCD))$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PEI_PCD))$(EOL)\
  $(EOL)\
[Ppis]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PEI_PPIS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PEI_GUIDS))$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_GUIDS))$(EOL)\
  $(EOL)\
[LibraryClasses]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_LIBRARIES))$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PEI_LIBRARIES))$(EOL)"\
> $(BUILD_DIR)/AmiCspLibPei.inf

$(BUILD_DIR)/AmiCspLibDxe.inf : $(BUILD_DIR)/Token.h $(AmiCspLib_DIR)/AmiCspLib.mak
	$(ECHO)  \
"[Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = AmiCspLibDxe$(EOL)\
  FILE_GUID                      = 94F399A7-C224-40AD-B695-FDF7EFDE4805$(EOL)\
  MODULE_TYPE                    = DXE_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  LIBRARY_CLASS                  = AmiCspLib|DXE_DRIVER DXE_CORE DXE_RUNTIME_DRIVER UEFI_DRIVER SMM_CORE DXE_SMM_DRIVER UEFI_APPLICATION$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_DXE_SOURCES)))$(EOL)\
  $(EOL)\
[Pcd.common]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PCD))$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PEI_PCD))$(EOL)\
$(EOL)\
[Packages] $(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  AmiChipsetModulePkg/AmiChipsetModulePkg.dec$(EOL)\
  AmiChipsetPkg/AmiChipsetPkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_PACKAGES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gEfiAcpiTableProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_DXE_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_DXE_GUIDS))$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_GUIDS))$(EOL)\
  $(EOL)\
[LibraryClasses]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_LIBRARIES))$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(AMI_CSP_DXE_LIBRARIES))$(EOL)\
[BuildOptions]$(EOL)\
  MSFT:*_*_*_CC_FLAGS = /D AMI_CSP_DXE_SUPPORT$(EOL)\
  GCC:*_*_*_CC_FLAGS = -DAMI_CSP_DXE_SUPPORT$(EOL)"\
> $(BUILD_DIR)/AmiCspLibDxe.inf

CopySetupHeaderFiles:
ifneq ($(wildcard $(BUILD_DIR)$(PATH_SLASH)Register),$(BUILD_DIR)$(PATH_SLASH)Register)
	$(MKDIR) $(BUILD_DIR)$(PATH_SLASH)Register
endif
	$(CP) Intel$(PATH_SLASH)RocketLakePlatSamplePkg$(PATH_SLASH)Include$(PATH_SLASH)SetupVariable.h $(BUILD_DIR)$(PATH_SLASH)AmiSetupVariable.h
	$(CP) Intel$(PATH_SLASH)ClientOneSiliconPkg$(PATH_SLASH)Pch$(PATH_SLASH)Include$(PATH_SLASH)PchLimits.h $(BUILD_DIR)$(PATH_SLASH)PchLimits.h
	$(CP) Intel$(PATH_SLASH)ClientOneSiliconPkg$(PATH_SLASH)IpBlock$(PATH_SLASH)CpuPcieRp$(PATH_SLASH)Include$(PATH_SLASH)CpuPcieInfo.h $(BUILD_DIR)$(PATH_SLASH)CpuPcieInfo.h
	$(CP) Intel$(PATH_SLASH)ClientOneSiliconPkg$(PATH_SLASH)Fru$(PATH_SLASH)RklCpu$(PATH_SLASH)Include$(PATH_SLASH)TcssInfo.h $(BUILD_DIR)$(PATH_SLASH)TcssInfo.h
	$(CP) Intel$(PATH_SLASH)ClientOneSiliconPkg$(PATH_SLASH)Fru$(PATH_SLASH)RklCpu$(PATH_SLASH)IncludePrivate$(PATH_SLASH)Register$(PATH_SLASH)CpuPcieRegs.h $(BUILD_DIR)$(PATH_SLASH)Register$(PATH_SLASH)CpuPcieRegs.h
	$(CP) Intel$(PATH_SLASH)ClientOneSiliconPkg$(PATH_SLASH)Pch$(PATH_SLASH)Include$(PATH_SLASH)PchResetPlatformSpecific.h $(BUILD_DIR)$(PATH_SLASH)AmiPchResetPlatformSpecific.h

