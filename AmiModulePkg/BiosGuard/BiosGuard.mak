#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

#/** @file BiosGuard.mak
#    Make file for the BiosGuard header file.
#
#
#*/

Prepare :   $(BUILD_DIR)$(PATH_SLASH)AmiBiosGuardHeader.h BIOSGUARD_TOOL2_COPY
.PHONY : GenBiosGuardImage BUILD_BIOSGUARD CreateBiosGuardBin CreateBiosGuardToGO

ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
        CALL := call
else
ifdef WINECONSOLE
        CALL := $(WINECONSOLE)
else
        CALL := wineconsole
endif #ifdef WINECONSOLE
endif #ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))

define BGCopyFiles

	$(CP) $(FIT_IMAGE_PATH)$(PATH_SLASH)$(notdir $(1)) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)$(notdir $(1))
endef

define BGToolsCopyFiles

	$(CP) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)$(notdir $(1)) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools$(PATH_SLASH)$(notdir $(1))
endef

define GenBGImageMacro

	$(CP) $(FIT_IMAGE_PATH)$(PATH_SLASH)$(notdir $(1)) $(FITC_ME_MAP)
	$(ECHO) $(FIT_IMAGE_PATH)$(PATH_SLASH)$(notdir $(subst .map,.bin,$(1))) $(notdir $(subst .map,.bin,$(1))) > $(BIOS_GUARD_NAME)
	$(CALL) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe --MeBiosMap -b $(BUILD_BIOS_MAP) -f $(FITC_ME_MAP) -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP)
	$(CALL) $(BUILD_BIOS_GUARD_PSL)
endef

define GenBGImageMacroPY

	$(CP) $(FIT_IMAGE_PATH)$(PATH_SLASH)$(notdir $(1)) $(FITC_ME_MAP)
	$(ECHO) $(FIT_IMAGE_PATH)$(PATH_SLASH)$(notdir $(subst .map,.bin,$(1))) $(notdir $(subst .map,.bin,$(1))) > $(BIOS_GUARD_NAME)
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --MeBiosMap -b $(BUILD_BIOS_MAP) -f $(FITC_ME_MAP) -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP)
	$(BUILD_BIOS_GUARD_PSL)
endef

MAP_FILES = $(wildcard $(FIT_IMAGE_PATH)/*.map)
BIN_FILES = $(wildcard $(FIT_IMAGE_PATH)/*.bin)

AMI_BIOSGUARD_INCLUDE_FILES_CLEAN = $(subst +,$(SPACE),$(AMI_BIOSGUARD_INCLUDE_FILES))
#---------------------------------------------------------------------------
#       Generate BiosGuard Header file.
#---------------------------------------------------------------------------
$(BUILD_DIR)$(PATH_SLASH)AmiBiosGuardHeader.h : $(AMI_BIOSGUARD_INCLUDE_FILES_CLEAN)
	$(ECHO) \
"$(if $(AMI_BIOSGUARD_INCLUDE_FILES_CLEAN), $(foreach S_DEF, $(AMI_BIOSGUARD_INCLUDE_FILES_CLEAN),#include<../$(S_DEF)>$(EOL)))"\
> $(BUILD_DIR)$(PATH_SLASH)AmiBiosGuardHeader.h

BIOSGUARD_TOOL2_COPY:
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	if not exist $(BUILD_BIOS_GUARD_TEMP) $(MKDIR) $(BUILD_BIOS_GUARD_TEMP)
	@if exist $(FITC_ME_MAP) $(RM) $(FITC_ME_MAP)
else
	if [ ! -f "$(BUILD_BIOS_GUARD_TEMP)" ]; then $(MKDIR) $(BUILD_BIOS_GUARD_TEMP); fi
	@if [ -f "$(FITC_ME_MAP)" ]; then $(RM) $(FITC_ME_MAP); fi
endif
	$(CP) $(BUILD_BIOS_PATH)$(PATH_SLASH)BiosGuardPrePareBuild$(PATH_SLASH).BiosGuardVkeyExp  $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH).BiosGuardVkeyExp
	$(CP) $(BUILD_BIOS_PATH)$(PATH_SLASH)BiosGuardPrePareBuild$(PATH_SLASH)BiosGuardCertHeader.bin  $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH)BiosGuardCertHeader.bin

BUILD_BIOSGUARD: GENBIOSBIN CreateBiosGuardToGO
GENBIOSBIN:
	$(ECHO) "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@"
	@$(ECHO) "----- Create BiosGuard image."
ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)
	$(BUILD_BIOS_AREA_PSL)
else
ifneq ($(BUILD_OS),$(BUILD_OS_LINUX)) # Below is for developer environment in windows
	$(CALL) $(BUILD_BIOS_AREA_PSL)
endif #ifeq ($(BUILD_OS),$(BUILD_OS_LINUX)) # Below is for developer environment in windows
endif #ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)	

#
# This will Search FIT_IMAGE_PATH for all FIT tool create maps and bins.
# Then use those map and bin to create BiosGuard image.
#
ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)
GenBiosGuardImage: GenBGImage CopyFITImagesBiosGuardToGO
GenBGImage:
	$(ECHO) "===== GenBiosGuard Image Search "$(FIT_IMAGE_PATH)" start ==="
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	@if exist $(FITC_ME_MAP) $(RM) $(FITC_ME_MAP)
else
	@if [ -f "$(FITC_ME_MAP)" ]; then $(RM) $(FITC_ME_MAP); fi
endif

ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)	
	$(foreach var, $(MAP_FILES), $(call GenBGImageMacroPY, $(var)))	
else
	$(foreach var, $(MAP_FILES), $(call GenBGImageMacro, $(var)))	
endif
	$(RM) $(FITC_ME_MAP)
	$(ECHO) "===== GenBiosGuard Image Search "$(FIT_IMAGE_PATH)" END ====="

endif #ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)

#
# This will use Elink FIT_IMAGE_NAME_LIST data to create BiosGuard Image.
# FIT_IMAGE_NAME_LIST format: Path\Name.bin*Path\name.map
# Example as below:
# ELINK
#	Name  = "Build\AmiCrbMeRoms\CML_U_Cons.map*Build\AmiCrbMeRoms\CML_U_Cons.bin"
#	Parent  = "FIT_IMAGE_NAME_LIST"
#	InvokeOrder = AfterParent
# End
#
ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)
define BiosGuardTeampary =
GenBiosGuardImage: IMAGE$(filter %.bin,$(subst *, ,$(1)))
IMAGE$(filter %.bin,$(subst *, ,$(1))):
	$(ECHO) WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW
	$(ECHO) $(filter %.map,$(subst *, ,$(1)))
	$(ECHO) $(filter %.bin,$(subst *, ,$(1)))
	$(CP) $(filter %.map,$(subst *, ,$(1))) $(FITC_ME_MAP)
	$(ECHO) $(filter %.bin,$(subst *, ,$(1))) $(notdir $(filter %.bin,$(subst *, ,$(1)))) > $(BIOS_GUARD_NAME)

ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --MeBiosMap -b $(BUILD_BIOS_MAP) -f $(FITC_ME_MAP) -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP)
	$(BUILD_BIOS_GUARD_PSL)
else
ifneq ($(BUILD_OS),$(BUILD_OS_LINUX)) # Below is for developer environment in windows
	$(CALL) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe --MeBiosMap -b $(BUILD_BIOS_MAP) -f $(FITC_ME_MAP) -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP)
	$(CALL) $(BUILD_BIOS_GUARD_PSL)
endif #ifeq ($(BUILD_OS),$(BUILD_OS_LINUX)) # Below is for developer environment in windows
endif #ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)
	$(RM) $(FITC_ME_MAP)
endef

$(foreach var,$(FIT_IMAGE_NAME_LIST),$(eval $(call BiosGuardTeampary,$(var))) )
endif #ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)

End : CreateBiosGuardBin

CreateBiosGuardBin:
	$(ECHO) @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
	$(ECHO) @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
	$(ECHO) Start Create BiosGuard Bin files
ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)	
	-$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py \
        --BiosGuardMap -b $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink1.h -o $(BG_MAP_File_1)
	-$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)BuildBiosGuardBin.py \
        -m $(BG_MAP_File_1) -w $(BUILD_BIOS_GUARD_TEMP) -b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) \
        -o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB)
else
	-$(CALL) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe \
        --BiosGuardMap -b $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink1.h -o $(BG_MAP_File_1)
	-$(CALL) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)BuildBiosGuardBin.exe \
        -m $(BG_MAP_File_1) -w $(BUILD_BIOS_GUARD_TEMP) -b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) \
        -o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB)
endif
	$(ECHO) @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
	$(ECHO) @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

CreateBiosGuardToGO:
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input
else
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools; fi	
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build; fi
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard; fi
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input; fi
endif
	$(ECHO) !!!!!!!!! Create BiosGuardToGo Pkg !!!!!!!!!!!!
	-$(CP) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)BiosGuardCryptoCon  \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools$(PATH_SLASH)BiosGuardCryptoCon
	$(foreach var, $(wildcard $(BIOSGUARD_TOOLS_PATH)/*.exe), $(call BGToolsCopyFiles, $(var)))
	$(foreach var, $(wildcard $(BIOSGUARD_TOOLS_PATH)/*.py), $(call BGToolsCopyFiles, $(var)))
		

	-$(CP) $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH)$(BIOS_GUARD_PB) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard$(PATH_SLASH)$(BIOS_GUARD_PB)
	-$(CP) $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH)$(BIOS_GUARD_SL2BIN) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard$(PATH_SLASH)$(BIOS_GUARD_SL2BIN)
	-$(CP) $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH).BiosGuardVkeyExp \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard$(PATH_SLASH).BiosGuardVkeyExp
	-$(CP) $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH)BiosGuardCertHeader.bin \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard$(PATH_SLASH)BiosGuardCertHeader.bin

	$(ECHO) PlatformID $(BIOSGUARD_PLATFORM_ID) > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) RecoveryImageSize $(BIOSGUARD_RECOVERY_IMAGE_SIZE) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) MeudBiosSize $(BIOSGUARD_MEUD_BIOS_SIZE) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) ShaFullImageSupport $(SHA256_FULL_IMAGE_WAY) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) FixedOldSHA256HASH $(FIXED_USE_SHA256_FULL_IMAGE) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
ifeq ($(BIOS_GUARD_MEUD_SUPPORT), 1)
	$(ECHO) MeAlignmentSize $(BIOSGUARD_ME_ALIGNMENT_SIZE) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
endif
ifeq ($(BIOS_GUARD_ECFW_UPDATE_SUPPORT), 1)
	$(ECHO) EcFwBinAlignmentSize $(EC_FIRMWARE_BIN_ALIGNMENT_SIZE) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) EcFwBinPath $(EC_FIRMWARE_BIN_PATH) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
endif
ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
	$(ECHO) FwCapsuleImageAlign $(FWCAPSULE_MAX_HDR_SIZE) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) OriginalRomPath $(subst \,/,Input$(PATH_SLASH)$(notdir $(ORIGINAL_ROM_PATH))) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) CertficateHdrPath $(CERTIFICATE_HEADER_PATH) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
ifeq ($(BIOS_GUARD_MEUD_SUPPORT), 1)
	$(ECHO) CertificateAlignSize $(FW_CAPSULE_CERTIFICATE_ALIGNMENT_SIZE) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
endif
endif
	$(ECHO) BiosGuardPriKey BiosGuardPrivate.key >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) GenSignatureSupport $(notdir $(subst \,/,$(BIOS_GUARD_GEN_SIGNATURE))) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) GenSignatureSupport2 $(notdir $(subst \,/,$(BIOS_GUARD_GEN_SIGNATURE2))) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) UseFTU $(BIOS_GUARD_USE_FTU) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
ifeq ($(AUTO_MEUD_SUPPORT), 1)
	$(ECHO) MEFW_CAPSULE Input$(PATH_SLASH)$(notdir $(subst \,/,$(MEFW_CAPSULE_FILE))) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
endif
	$(ECHO) BiosGuard_Cryptocon_Location Tools$(PATH_SLASH)BiosGuardCryptoCon >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) MultiprocessBuildSupport $(MultiProcessSupport) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) BiosGuard_Verbose_Log $(BiosGuard_Verbose_Log) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) ProcessMpNumber $(BGBuildProcessNumber) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) ChasmFalls_Extra_File Input$(PATH_SLASH)$(notdir $(subst \,/,$(ChasmFalls_BackUp_File_PATH))) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) BGUpdateSequenceFile Build$(PATH_SLASH)$(notdir $(subst \,/,$(BiosGuardRunTimerUpdateoderFile))) >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))
	$(ECHO) FitImage.bin FitImage > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(notdir $(BIOS_GUARD_NAME))

# Copy dynamic out files, need to check file exist before copy
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	@if exist $(BUILD_BIOS_MAP) $(CP) $(BUILD_BIOS_MAP) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(BUILD_BIOS_MAP)
	@if exist $(BG_MAP_File_1) $(CP) $(BG_MAP_File_1) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(BG_MAP_File_1)
	@if exist Build$(PATH_SLASH)BuildBiosGuardMemapElink.h $(CP) \
		Build$(PATH_SLASH)BuildBiosGuardMemapElink.h Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuardMemapElink.h
	@if exist Build$(PATH_SLASH)BiosBackupMap.map $(CP) \
		Build$(PATH_SLASH)BiosBackupMap.map Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BiosBackupMap.map
	@if exist $(ChasmFalls_BackUp_File_PATH) $(CP) $(ChasmFalls_BackUp_File_PATH) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)$(notdir $(subst \,/,$(ChasmFalls_BackUp_File_PATH)))	
	@if exist $(BiosGuardRunTimerUpdateoderFile) $(CP) $(BiosGuardRunTimerUpdateoderFile) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(subst \,/,$(BiosGuardRunTimerUpdateoderFile)))	
	@if exist Build$(PATH_SLASH)RomLayoutData.h $(CP) Build$(PATH_SLASH)RomLayoutData.h \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)RomLayoutData.h
else
	@if [ -f "$(BUILD_BIOS_MAP)" ]; then $(CP) $(BUILD_BIOS_MAP) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(BUILD_BIOS_MAP); fi
	@if [ -f "$(BG_MAP_File_1)" ]; then $(CP) $(BG_MAP_File_1) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(BG_MAP_File_1); fi
	@if [ -f "Build$(PATH_SLASH)BuildBiosGuardMemapElink.h" ]; then $(CP) Build$(PATH_SLASH)BuildBiosGuardMemapElink.h Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuardMemapElink.h; fi
	@if [ -f "Build$(PATH_SLASH)BiosBackupMap.map" ]; then $(CP) Build$(PATH_SLASH)BiosBackupMap.map Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BiosBackupMap.map; fi
	@if [ -f "$(ChasmFalls_BackUp_File_PATH)" ]; then $(CP) $(ChasmFalls_BackUp_File_PATH) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)$(notdir $(subst \,/,$(ChasmFalls_BackUp_File_PATH))); fi
	@if [ -f "$(BiosGuardRunTimerUpdateoderFile)" ]; then $(CP) $(BiosGuardRunTimerUpdateoderFile) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)$(notdir $(subst \,/,$(BiosGuardRunTimerUpdateoderFile))); fi
	@if [ -f "Build$(PATH_SLASH)RomLayoutData.h" ]; then $(CP) Build$(PATH_SLASH)RomLayoutData.h Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)RomLayoutData.h; fi
endif

ifeq ($(wildcard $(BIOS_GUARD_PRIKEY)), $(BIOS_GUARD_PRIKEY))
	-$(CP) $(BIOS_GUARD_PRIKEY) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BiosGuardPrivate.key
endif 
ifneq ($(BIOS_GUARD_GEN_SIGNATURE), )	
ifeq ($(wildcard $(BIOS_GUARD_GEN_SIGNATURE)), $(BIOS_GUARD_GEN_SIGNATURE))
	-$(CP) $(BIOS_GUARD_GEN_SIGNATURE) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(notdir $(BIOS_GUARD_GEN_SIGNATURE))
endif
endif
ifneq ($(BIOS_GUARD_GEN_SIGNATURE2), )	
ifeq ($(wildcard $(BIOS_GUARD_GEN_SIGNATURE2)), $(BIOS_GUARD_GEN_SIGNATURE2))
	-$(CP) $(BIOS_GUARD_GEN_SIGNATURE2) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(notdir $(BIOS_GUARD_GEN_SIGNATURE2))
endif
endif

# Copy input files
ifeq ($(SecureMod_SUPPORT), 1)
ifeq ($(wildcard $(FWpriv)), $(FWpriv))
ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
	-$(CP) $(BUILD_DIR)$(PATH_SLASH)FITc_BIOS.rom Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)FITc_BIOS.rom
	-$(CP) $(ORIGINAL_ROM_PATH) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)$(notdir $(ORIGINAL_ROM_PATH))
	$(ECHO) $(subst \,/,Input$(PATH_SLASH)FITc_BIOS.rom) > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(notdir $(BIOS_GUARD_NAME2))
else
	-$(CP) $(FWCAPSULE_FILE) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)$(FWCAPSULE_FILE_NAME)
	$(ECHO) $(subst \,/,Input$(PATH_SLASH)$(FWCAPSULE_FILE_NAME)) > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(notdir $(BIOS_GUARD_NAME2))
endif #ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
ifeq ($(AUTO_MEUD_SUPPORT), 1)
	-$(CP) $(MEFW_CAPSULE_FILE) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)$(notdir $(MEFW_CAPSULE_FILE))
endif
else
	-$(CP) $(ROM_FILE_NAME) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)AMIROM.fd
	$(ECHO) $(subst \,/,Input$(PATH_SLASH)AMIROM.fd) > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(notdir $(BIOS_GUARD_NAME2))
endif
else
	-$(CP) $(ROM_FILE_NAME) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input$(PATH_SLASH)AMIROM.fd
	$(ECHO) $(subst \,/,Input$(PATH_SLASH)AMIROM.fd) > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)$(notdir $(BIOS_GUARD_NAME2))
endif

	$(ECHO) "for %%%%i in (Input$(PATH_SLASH)*.map) do (" > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
	$(ECHO) "    echo %%%%i" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
	$(ECHO) "    echo %%%%~ni" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
	$(ECHO) "    echo Input$(PATH_SLASH)%%%%~ni.bin %%%%~ni.bin > $(notdir $(BIOS_GUARD_NAME))" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)
	$(ECHO) $(BIOSGUARD_PYTHON_LOCATION) Tools$(PATH_SLASH)AutoCreateBiosGuard.py --MeBiosMap -b $(BUILD_BIOS_MAP) -f \
		Input$(PATH_SLASH)%%%%~ni.map -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP) \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
		
	$(ECHO) $(subst $(BUILD_BIOS_PATH)$(PATH_SLASH), ,$(BUILD_PSL_BATCH)) --MeBios -m $(BUILD_MEBIOS_MAP) -w $(BUILD_BIOS_GUARD_TEMP) \
		-b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) -n $(notdir $(BIOS_GUARD_NAME)) \
		-o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB) \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
	$(ECHO) ")" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
	
	$(ECHO) $(subst $(BUILD_BIOS_PATH)$(PATH_SLASH), ,$(BUILD_PSL_BATCH2)) --MeBios -m $(BUILD_BIOS_MAP) -w $(BUILD_BIOS_GUARD_TEMP) \
		-b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) -n $(notdir $(BIOS_GUARD_NAME2)) \
		-o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB) \
		> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBios.bat

	$(ECHO) REM Please modify that $(BG_MAP_File_1), proivde the input files. \
		> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
	$(ECHO) REM then run this bat files. \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
	$(ECHO) REM . \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
	$(ECHO) $(BIOSGUARD_PYTHON_LOCATION) Tools$(PATH_SLASH)BuildBiosGuardBin.py \
        -m $(BG_MAP_File_1) -w $(BUILD_BIOS_GUARD_TEMP) -b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) \
        -o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB) \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
else
	$(ECHO) Tools$(PATH_SLASH)AutoCreateBiosGuard.exe --MeBiosMap -b $(BUILD_BIOS_MAP) -f \
		Input$(PATH_SLASH)%%%%~ni.map -m Build$(PATH_SLASH)BuildBiosGuardMemapElink.h -o $(BUILD_MEBIOS_MAP) \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
	$(ECHO) $(subst $(BUILD_BIOS_PATH)$(PATH_SLASH), ,$(BUILD_PSL_BATCH)) --MeBios -m $(BUILD_MEBIOS_MAP) -w $(BUILD_BIOS_GUARD_TEMP) \
		-b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) -n $(notdir $(BIOS_GUARD_NAME)) \
		-o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB) \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat
	$(ECHO) ")" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBG.bat

	$(ECHO) $(subst $(BUILD_BIOS_PATH)$(PATH_SLASH), ,$(BUILD_PSL_BATCH2)) --MeBios -m $(BUILD_BIOS_MAP) -w $(BUILD_BIOS_GUARD_TEMP) \
		-b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) -n $(notdir $(BIOS_GUARD_NAME2)) \
		-o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB) \
		> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBios.bat

	$(ECHO) REM Please modify that $(BG_MAP_File_1), proivde the input files. \
		> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
	$(ECHO) REM then run this bat files. \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
	$(ECHO) REM . \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
	$(ECHO) Tools$(PATH_SLASH)BuildBiosGuardBin.exe \
        -m $(BG_MAP_File_1) -w $(BUILD_BIOS_GUARD_TEMP) -b $(BIOS_SVN) -s $(BiosGuardMaxSectionSize) \
        -o $(BIOS_GUARD_HEADER) -t1 $(BIOS_GUARD_SL2BIN) -t2 $(BIOS_GUARD_PB) \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)BuildBGBins.bat
endif #ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)	
	$(ECHO) Tools$(PATH_SLASH)BiosGuardCryptoCon.exe -z -w -k BiosGuardPrivate.key \
		> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)CreatePubKeyHash.bat
	$(ECHO) copy /b .out_key + Build$(PATH_SLASH)BuildBiosGuard$(PATH_SLASH).BiosGuardVkeyExp PubKey.bin \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)CreatePubKeyHash.bat
	$(ECHO) if exist .out_key del .out_key >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)CreatePubKeyHash.bat
	$(ECHO) if exist .out_PfatCer del .out_PfatCer >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)CreatePubKeyHash.bat
	$(ECHO) Tools$(PATH_SLASH)BiosGuardCryptoCon.exe -h2 -f PubKey.bin -o PubKeyHash.bin \
		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)CreatePubKeyHash.bat

	$(ECHO) "=====================================================================" > Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "BiosGuardToGOPkg Read Me File"											>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "=====================================================================" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) " User guide"															>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " If change BiosGuard Key in BiosGuardToGOPkg"							>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " please makesure Input Image use same key hash"						>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " Way 1: Put new Biosgaurd key in Project then rebuild."				>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " use this image for BiosGuardToGOPkg."									>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " "																		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " Way 2: Use CreatePubKeyHash.bat get pubkeyhash.bin"					>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " Project enable ENABLE_FIXED_PUBKEYHASH1 token"						>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " Point to Pubkeyhash.bin by this token FIXED_PUBKEYHASH1_FILE" 		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " TOKEN	"																>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "     Name  = FIXED_PUBKEYHASH1_FILE"									>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "     Value  = OemPkg/BiosGuard/pubkeyhash.bin"							>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "     TokenType = Expression"											>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "     TargetMAK = Yes	"												>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "     TargetFDF = Yes "													>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " End"																	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " Then Rebuild Image. Use this image for BiosGuardToGoPkg."				>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) " "																		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt										
	$(ECHO) " "																		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "BuildBGBios.bat" 													  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt
	$(ECHO) "---------------------------------------------------------------------" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  for resign the Bios Image in Input folder." 							>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  Use $(notdir $(BIOS_GUARD_NAME2)) define Input Image name."	 		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  Now only support Bios Image as Input image."       	 			  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  If Oem need to change biosguard setting please change Build\$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  "																  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "BuildBG.bat" 														  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "---------------------------------------------------------------------" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  for resign Fit create Full Image." 									>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  Will scan the Input folder." 									  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  Bin name muse same as map name." 								  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  If Oem need to change biosguard setting please change Build\$(notdir $(BUILD_BIOS_GARD_VARIABLE_TXT))" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  "																  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "BuildBGBins.bat" 													  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "---------------------------------------------------------------------" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  for resign MCU/ACM bin"  										  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  Please ref $(BG_MAP_File_1), modify this file if need." 				>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  Need manual copy Input file to this folder." 					  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  "																  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "CreatePubKeyHash.bat" 										          	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "---------------------------------------------------------------------" >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  for create pubkeyhash.bin." 											>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  BiosGuard private key format PKCS1 1.5"  						  	>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  VKeyMod Modulus of the RSA 2048 verification key (LSB format)" 		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  VKeyExp Exponent of the RSA 2048 verification key (LSB format) "		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  Pubkeyhash will use VkeyMod and VkeyExp to get the hash value." 		>> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 
	$(ECHO) "  PubKeyHash.bin needs to be included in Bios code for BiosGuard ACM." >> Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)ReadMe.txt 

CopyFITImagesBiosGuardToGO:
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build
	if not exist Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input $(MKDIR) \
		Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input
else
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Tools; fi
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build; fi
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Build$(PATH_SLASH)BuildBiosGuard; fi
	if [ ! -f "Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input" ]; then $(MKDIR) Build$(PATH_SLASH)BiosGuardToGO$(PATH_SLASH)Input; fi
endif
	$(ECHO) !!!!!!!!! Copy FIT Images to  BiosGuardToGo Pkg !!!!!!!!!!!!
	$(foreach var, $(MAP_FILES), $(call BGCopyFiles, $(var)))
	$(foreach var, $(BIN_FILES), $(call BGCopyFiles, $(var)))

