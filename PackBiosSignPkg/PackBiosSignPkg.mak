
.PHONY : PreparePackBiosSignPkg PackBiosSignPkgStart StartPackBiosSignPkg SignData

Prepare: PreparePackBiosSignPkg

ifeq ($(INTEL_FIT_SUPPORT), 1)
FitFirstEnd : StartPackBiosSignPkg
else
End : StartPackBiosSignPkg
endif
End : $(BiosSignPkg_DIR)/SignKey.bat SignData DeleteunnecessaryFile

DEFAULT_PYTHON_DIR=C:\Python27
ifndef PYTHON_DIR
	PYTHON_DIR=$(DEFAULT_PYTHON_DIR)
endif

ifndef SEMICOLON
	SEMICOLON=;
endif
ifndef PERCENT_SIGN
	PERCENT_SIGN=%
endif
ifndef DOUBLE_RIGHT_ARROW
DOUBLE_RIGHT_ARROW=>>
endif

ifndef OUTPUT_FV_DIR
OUTPUT_FV_DIR=$(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV
endif

FV_BB_FV=NONE
BIOS_SIGN_FV_BB_OFFESET=0
FV_BB_BACKUP_FV=NONE
BIOS_SIGN_FV_BB__BACKUP_OFFESET=0

ifeq ($(INTEL_FIT_SUPPORT), 1)
BTGFITPATH=AmiChipsetModulePkg\FIT
BTGFitFirstPATH=AmiChipsetModulePkg\FIT\FitFirstEnd
endif

ifeq ($(BiosGuard_SUPPORT), 1)
BiosGuardHeaderPath=$(subst /,$(PATH_SLASH),$(PLATFORM_RC_PACKAGE))
FV_BB_FV=$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV\FV_BB.Fv.txt
ifeq ($(AMI_CRB_INTEL_TOP_SWAP2_SUPPORT), 1)
BIOS_SIGN_FV_BB_OFFESET=$(FV_BB_OFFSET)
else
BIOS_SIGN_FV_BB_OFFESET=$(FIT_FV_BB_OFFSET)
endif
ifeq ($(BUILD_TIME_BACKUP), 1)
ifeq ($(FtRecovery_SUPPORT), 1)
BIOS_SIGN_FV_BB__BACKUP_OFFESET=$(FIT_FV_BB_BACKUP_OFFSET)
FV_BB_BACKUP_FV=$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV\FV_BB_BACKUP.Fv.txt
endif
endif
endif

ifeq ($(SecureMod_SUPPORT), 1)
ifeq ($(INTEL_FIT_SUPPORT), 1)
ifeq ($(AMI_CRB_INTEL_TOP_SWAP2_SUPPORT), 1)
BIOS_SIGN_FV_BB_OFFESET=$(FV_BB_OFFSET)
else
BIOS_SIGN_FV_BB_OFFESET=$(FIT_FV_BB_OFFSET)
endif	
FV_BB_FV=$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV\FV_BB.Fv.txt
ifeq ($(BUILD_TIME_BACKUP), 1)
ifeq ($(FtRecovery_SUPPORT), 1)
BIOS_SIGN_FV_BB__BACKUP_OFFESET=$(FIT_FV_BB_BACKUP_OFFSET)
FV_BB_BACKUP_FV=$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV\FV_BB_BACKUP.Fv.txt
endif
endif
endif
endif

ifeq ($(AMI_CRB_INTEL_TOP_SWAP2_SUPPORT), 1)
FSP_BIN_PATH=$(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(subst Fsp.fd,,$(FSP_BINARY_NAME))
FSP_TOOL_PATH=$(INTEL_ROYAL_PARK_PKG_DIR)$(PATH_SLASH)Edk2$(PATH_SLASH)IntelFsp2Pkg$(PATH_SLASH)Tools
endif

#####===================================================
#####   Prepare PackBiosSignPkg folder
#####===================================================
PreparePackBiosSignPkg : $(BUILD_DIR)/Token.mak
	if exist  $(BiosSignPkg_DIR) $(RMDIR) $(BiosSignPkg_DIR)
	if not exist $(BiosSignPkg_DIR) $(MKDIR) $(BiosSignPkg_DIR)
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR)) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR))
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)SignedImage $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)SignedImage
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)tools $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)tools
ifneq ( $(wildcard $(BiosSignPkg_DIR)$(PATH_SLASH)SignKey.bat), "")
	$(RM) $(BiosSignPkg_DIR)$(PATH_SLASH)SignKey.bat
endif
ifneq ( $(wildcard $(BiosSignPkg_DIR)$(PATH_SLASH)Sign.mak), "")
	$(RM) $(BiosSignPkg_DIR)$(PATH_SLASH)Sign.mak
endif
ifneq ( $(wildcard $(BiosSignPkg_DIR)$(PATH_SLASH)SignList.mak), "")
	$(RM) $(BiosSignPkg_DIR)$(PATH_SLASH)SignList.mak
endif
ifneq ( $(wildcard $(BiosSignPkg_DIR)$(PATH_SLASH)CopyKey.mak), "")
	$(RM) $(BiosSignPkg_DIR)$(PATH_SLASH)CopyKey.mak
endif
	
#####===================================================
#####   Pack All needed Data/File for any sign process
#####===================================================
StartPackBiosSignPkg: $(BUILD_DIR)/Token.mak
	$(ECHO) "***** PackBiosSignPkg START *****"
	$(CP) $(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR))*.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR)) /Y
	$(CP) $(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR))*.txt $(BiosSignPkg_DIR)$(PATH_SLASH)$(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR)) /Y
	$(CP) $(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR))*.lds $(BiosSignPkg_DIR)$(PATH_SLASH)$(subst /,$(PATH_SLASH),$(CONFIGURATION_DIR)) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Token.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
#   Prepare Veb Tools	
##	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)make.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)echo.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)gawk.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)cat.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)FWBuild.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)Bin$(PATH_SLASH)Win32$(PATH_SLASH)Split.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
ifeq ($(MEUD_SUPPORT), 1)
ifeq ($(AUTO_MEUD_SUPPORT), 1)		
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)Bin$(PATH_SLASH)Win32$(PATH_SLASH)GenFv.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)Bin$(PATH_SLASH)Win32$(PATH_SLASH)GenSec.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)Bin$(PATH_SLASH)Win32$(PATH_SLASH)LzmaCompress.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)Bin$(PATH_SLASH)Win32$(PATH_SLASH)GenFfs.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools /Y
endif
endif
#   Prepare Crypto Tools
ifeq ($(CryptoUtils_SUPPORT), 1)
	$(ECHO) "**** Prepare Crypto Tools ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(CryptoUtils_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(CryptoUtils_DIR)
	$(CP) $(CryptoUtils_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(CryptoUtils_DIR)$(PATH_SLASH) /Y
else
    $(error ERROR!!! No Crypto Tools !!! Stop to Pack Bios Sign package_1)
endif
#   Prepare Bios Rom File
	$(ECHO) "**** Copy $(ROM_FILE_NAME) ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(OUTPUT_FV_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(OUTPUT_FV_DIR)
	$(CP) $(ROM_FILE_NAME) $(BiosSignPkg_DIR)$(PATH_SLASH)AMIROM.fd /Y
ifeq ($(AMI_CRB_INTEL_TOP_SWAP2_SUPPORT), 1)	
	$(ECHO) "**** Copy $(BAK_FILE_NAME) ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(OUTPUT_FV_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(OUTPUT_FV_DIR)
	$(CP) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM2.fd $(BiosSignPkg_DIR)$(PATH_SLASH)AMIROM2.fd /Y
endif
#   Prepare Platform.fdf File
	$(ECHO) "**** Copy $(BUILD_DIR)$(PATH_SLASH)Platform.fdf ****"
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Platform.fdf $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
#   Prepare Boot Guard Sign package
ifeq ($(INTEL_FIT_SUPPORT), 1)
	$(ECHO) "**** Prepare Boot Guard BiosSign Package ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BTGFitFirstPATH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BTGFitFirstPATH)
	$(CP) $(BTGFitFirstPATH)$(PATH_SLASH)FitFirstEnd.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(BTGFitFirstPATH)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BTGFITPATH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BTGFITPATH)
	$(CP) $(BTGFITPATH)$(PATH_SLASH)Fit.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(BTGFITPATH)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(FitTable_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(FitTable_DIR)
	$(CP) $(FitTable_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(FitTable_DIR)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(FIT_TOOLS_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(FIT_TOOLS_DIR)
	$(CP) $(FIT_TOOLS_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(FIT_TOOLS_DIR)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(ReserveBinary_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(ReserveBinary_DIR)
	$(CP) $(ReserveBinary_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(ReserveBinary_DIR)$(PATH_SLASH) /Y
ifeq ($(BOOT_GUARD_SPECIFICATION_VERSION), 11)
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BOOT_GUARD_ACM_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BOOT_GUARD_ACM_DIR)
	$(CP) $(BOOT_GUARD_ACM_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(BOOT_GUARD_ACM_DIR)$(PATH_SLASH) /Y
ifeq ($(AMI_CRB_INTEL_TOP_SWAP2_SUPPORT), 1)
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(CRB_DIR)$(PATH_SLASH)AmiCrbIntelTopSwap2 $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(CRB_DIR)$(PATH_SLASH)AmiCrbIntelTopSwap2
	$(CP) $(CRB_DIR)$(PATH_SLASH)AmiCrbIntelTopSwap2$(PATH_SLASH)AmiCrbIntelTopSwap2.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(CRB_DIR)$(PATH_SLASH)AmiCrbIntelTopSwap2 /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased*.fd $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_BIN_PKG_TOOLS_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_BIN_PKG_TOOLS_DIR)
	$(CP) $(FSP_BIN_PKG_TOOLS_DIR)$(PATH_SLASH)RebaseFspBinBaseAddress.exe $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_BIN_PKG_TOOLS_DIR) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)FspRebasedFdf.fdf $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_BIN_PATH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_BIN_PATH)
	$(CP) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BINARY_NAME) $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_BIN_PATH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_TOOL_PATH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_TOOL_PATH)
	$(CP) $(FSP_TOOL_PATH)$(PATH_SLASH)SplitFspBin.exe $(BiosSignPkg_DIR)$(PATH_SLASH)$(FSP_TOOL_PATH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)MICROCODE_BACKUP.BIN $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR) /Y
endif
endif
endif
#   Prepare SecureFlash Sign package
ifeq ($(SecureMod_SUPPORT), 1)
	$(ECHO) "**** Prepare SecureFlash BiosSign Package ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(SecureMod_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(SecureMod_DIR)
	$(CP) $(SecureMod_DIR)$(PATH_SLASH)SecureFlash.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(SecureMod_DIR)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(FWKey_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(FWKey_DIR)
	$(CP) $(FWKey_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(FWKey_DIR)$(PATH_SLASH) /Y	
endif
#   Prepare BiosGuard Sign package
ifeq ($(BiosGuard_SUPPORT), 1)
	$(ECHO) "**** Prepare BiosGuard BiosSign Package ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_BIOS_PATH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_BIOS_PATH)
	$(CP) $(BUILD_BIOS_PATH)$(PATH_SLASH)BiosGuard.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_BIOS_PATH)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BIOSGUARD_TOOLS_PATH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BIOSGUARD_TOOLS_PATH)
	$(CP) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_BIOS_GUARD_TEMP) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_BIOS_GUARD_TEMP)
	$(CP) $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BIOS_GUARD_PREPARE_PATH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BIOS_GUARD_PREPARE_PATH)
	$(CP) $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BuildBiosAreaPSL.bat $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardPSL.bat $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardVariable.bat $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BiosGuardVariable.txt $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BiosMap.map $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardMemapElink.h $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y	
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BiosGuardName2.txt $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BiosGuardPubKeyhash_FdfFileStatement.txt $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink.h $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
#	BiosGuard Ver17 Add
ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink1.h)", "")
	$(CP) $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink1.h $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
endif
ifeq ($(Microcode_SUPPORT), 1)	
	$(CP) $(BUILD_DIR)$(PATH_SLASH)MICROCODE.BIN $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
endif
endif
#   Prepare Meud Sign package
ifeq ($(MEUD_SUPPORT), 1)
ifeq ($(AUTO_MEUD_SUPPORT), 1)	
	$(ECHO) "**** Prepare Meud BiosSign Package ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)
	$(CP) $(AUTO_MEUD_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwVersion $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwVersion
	$(CP) $(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwVersion$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwVersion$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout
	$(CP) $(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Token.h $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	python $(PackBiosSignPkg_DIR)$(PATH_SLASH)AutoMeudFix.py $(OUTPUT_FV_DIR)$(PATH_SLASH)FV_MEFW_CAPSULE.inf
	$(CP) $(OUTPUT_FV_DIR)$(PATH_SLASH)FV_MEFW_CAPSULE.Fv $(BiosSignPkg_DIR)$(PATH_SLASH)$(OUTPUT_FV_DIR)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout$(PATH_SLASH)MeFwLayout$(PATH_SLASH)OUTPUT$(PATH_SLASH) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout$(PATH_SLASH)MeFwLayout$(PATH_SLASH)OUTPUT$(PATH_SLASH)
	if exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout$(PATH_SLASH)MeFwLayout$(PATH_SLASH)OUTPUT$(PATH_SLASH) $(CP) $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout$(PATH_SLASH)MeFwLayout$(PATH_SLASH)OUTPUT$(PATH_SLASH)MeFwLayout.bin $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)$(PATH_SLASH)$(AUTO_MEUD_DIR)$(PATH_SLASH)MeFwLayout$(PATH_SLASH)MeFwLayout$(PATH_SLASH)OUTPUT$(PATH_SLASH) /Y
endif
endif
#   Prepare CRB package
	$(ECHO) "**** Prepare CRB BiosSign Package ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(CRB_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(CRB_DIR)
	$(CP) $(CRB_DIR)$(PATH_SLASH)Crb.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(CRB_DIR)$(PATH_SLASH) /Y
ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)
#   Prepare RomImage package
	$(ECHO) "**** Prepare RomImage BiosSign Package ****"
ifeq ($(Intel_Board_Id), 1)	
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(ROM_IMAGE_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(ROM_IMAGE_DIR)
	$(CP) $(ROM_IMAGE_DIR)$(PATH_SLASH)*.* $(BiosSignPkg_DIR)$(PATH_SLASH)$(ROM_IMAGE_DIR)$(PATH_SLASH) /Y
	python $(PackBiosSignPkg_DIR)$(PATH_SLASH)CPRomImage.py $(BiosSignPkg_DIR)$(PATH_SLASH) $(ROM_IMAGE_DIR)$(PATH_SLASH)openssl $(ROMIMAGE_BUILD_PATHS)
endif
ifeq ($(Intel_Board_Id), 2)	
	python $(PackBiosSignPkg_DIR)$(PATH_SLASH)CPRomImage.py $(BiosSignPkg_DIR)$(PATH_SLASH) $(ROM_IMAGE_DIR)
endif
endif
#   Prepare EC_ROT Sign package
ifeq ($(LenovoSelfhealingEC_RoT_SUPPORT), 1)
	$(ECHO) "**** Prepare EC_ROT Sign package ****"
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(SELFHEALING_ECROT_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(SELFHEALING_ECROT_DIR)
	$(CP) $(SELFHEALING_ECROT_DIR)$(PATH_SLASH)SelfhealingEcRot.mak $(BiosSignPkg_DIR)$(PATH_SLASH)$(SELFHEALING_ECROT_DIR)$(PATH_SLASH) /Y
	$(CP) $(BUILD_DIR)$(PATH_SLASH)EC_ROT_ROMLAYOUT.bin $(BiosSignPkg_DIR)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH) /Y
	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)tools$(PATH_SLASH)Bin$(PATH_SLASH)Win32 $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)tools$(PATH_SLASH)Bin$(PATH_SLASH)Win32
	$(CP) $(subst /,$(PATH_SLASH),$(TOOLS_DIR))$(PATH_SLASH)Bin$(PATH_SLASH)Win32$(PATH_SLASH)Split.exe $(BiosSignPkg_DIR)$(PATH_SLASH)tools$(PATH_SLASH)Bin$(PATH_SLASH)Win32 /Y
endif

##	If no phthon but build in OS , use xcopy
##	if not exist $(BiosSignPkg_DIR)$(PATH_SLASH)$(ROM_IMAGE_DIR) $(MKDIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(ROM_IMAGE_DIR)
##	xcopy $(ROM_IMAGE_DIR) $(BiosSignPkg_DIR)$(PATH_SLASH)$(ROM_IMAGE_DIR) /E
##
##  Do not edit below this line of PackBiosSignPkgStart
##
	$(ECHO) "***** PackBiosSignPkg END *****"
	
#####===================================================
#####   Creat Sign.bat to execute Sign process
#####===================================================
##	For Secure Flash only
ifneq ($(INTEL_FIT_SUPPORT), 1)
ifneq ($(BiosGuard_SUPPORT), 1)
$(BiosSignPkg_DIR)/SignKey.bat:
ifeq ($(LenovoSelfhealingEC_RoT_SUPPORT), 1)
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	$(CP) priKey $(EC_ROT_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(EC_ROT_PUBKEY) /Y$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
else
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
endif
endif
endif
ifneq ($(INTEL_FIT_SUPPORT), 1)
ifeq ($(BiosGuard_SUPPORT), 1)
$(BiosSignPkg_DIR)/SignKey.bat:
ifeq ($(LenovoSelfhealingEC_RoT_SUPPORT), 1)
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	$(CP) priKey $(BIOS_GUARD_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(BIOS_GUARD_PUBKEY) /Y$(EOL)\
	$(CP) priKey $(EC_ROT_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(EC_ROT_PUBKEY) /Y$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
else
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	$(CP) priKey $(BIOS_GUARD_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(BIOS_GUARD_PUBKEY) /Y$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
endif
endif
endif

ifeq ($(INTEL_FIT_SUPPORT), 1)
ifneq ($(BiosGuard_SUPPORT), 1)
ifeq ($(LenovoSelfhealingEC_RoT_SUPPORT), 1)
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_KM_KEY_FILENAME) /Y$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_BPM_KEY_FILENAME) /Y$(EOL)\
	$(CP) priKey $(EC_ROT_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(EC_ROT_PUBKEY) /Y$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
else
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_KM_KEY_FILENAME) /Y$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_BPM_KEY_FILENAME) /Y$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
endif
endif
endif
##	For Intel (BIOS Guard and Boot Guard)
ifeq ($(INTEL_FIT_SUPPORT), 1)
ifeq ($(BiosGuard_SUPPORT), 1)
$(BiosSignPkg_DIR)/SignKey.bat:
ifeq ($(LenovoSelfhealingEC_RoT_SUPPORT), 1)
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_KM_KEY_FILENAME) /Y$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_BPM_KEY_FILENAME) /Y$(EOL)\
	$(CP) priKey $(BIOS_GUARD_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(BIOS_GUARD_PUBKEY) /Y$(EOL)\
	$(CP) priKey $(EC_ROT_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(EC_ROT_PUBKEY) /Y$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
else
	@$(ECHO)\
	"SET TOOLS_DIR=$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET PATH=$(PERCENT_SIGN)$(PERCENT_SIGN)PATH$(PERCENT_SIGN)$(PERCENT_SIGN);$(PERCENT_SIGN)$(PERCENT_SIGN)cd$(PERCENT_SIGN)$(PERCENT_SIGN)$(PATH_SLASH)$(PATH_SLASH)tools$(EOL)\
	SET VEB=Sign.veb$(EOL)\
	SET OS=Windows_NT$(EOL)\
	cls$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_KM_KEY_FILENAME) /Y$(EOL)\
	$(CP) Pri384.key $(BOOT_GUARD_BPM_KEY_FILENAME) /Y$(EOL)\
	$(CP) priKey $(BIOS_GUARD_PRIKEY) /Y$(EOL)\
	$(CP) pubKey $(BIOS_GUARD_PUBKEY) /Y$(EOL)\
	make -f Sign.mak SignStart $>> Sign.log$(EOL)\
	">> $(BiosSignPkg_DIR)/SignKey.bat
endif
endif
endif
#####===================================================
#####   Creat Sign Data/File for any sign process
#####===================================================
SignData: $(BiosSignPkg_DIR)/Sign.mak
	$(ECHO) "***** Creat SignData Start *****"
	python $(PackBiosSignPkg_DIR)$(PATH_SLASH)MakeSignMak.py $(BiosSignPkg_DIR)/Sign.mak $(BiosSignPkg_DIR)/SignList.mak $(FV_BB_FV) $(BIOS_SIGN_FV_BB_OFFESET) $(FV_BB_BACKUP_FV) $(BIOS_SIGN_FV_BB__BACKUP_OFFESET) $(FWKEY_FILE_GUID)
###
###  Do not edit below this line of SignData
###
	$(ECHO) "***** Creat SignData END *****"
	
#####===================================================
#####   Creat Sign.mak Data/File for any sign process
#####   use make -f sign.mak header to start sign procees
#####===================================================
$(BiosSignPkg_DIR)/Sign.mak: $(BUILD_DIR)/Token.mak
	$(ECHO) "***** Creat Sign.mak Start *****"
	@$(ECHO)\
	"$(EOL)\
BUILD_TOOLS_VERSION=$(BUILD_TOOLS_VERSION)$(EOL)\
TARGET=$(TARGET)$(EOL)\
export CONFIGURATION_DIR:=$(CONFIGURATION_DIR)$(EOL)\
$(EOL)\
include $(UTILITIES_MAK)$(EOL)\
include $(TOKEN_MAK)$(EOL)\
include SignList.mak$(EOL)\
$(EOL)\
.PHONY : SignStart $(SignPackageRequest) End Coda$(EOL)\
$(EOL)\
SignStart : $(SignPackagePrepare) FixRom RomPatch End Coda$(EOL)\
$(EOL)\
">> $(BiosSignPkg_DIR)/Sign.mak

###
###  Do not edit below this line of $(BiosSignPkg_DIR)/Sign.mak
###
	$(ECHO) "***** Creat Sign.mak END *****"	
#####===================================================
#####   Delete unnecessary Data/File for any sign process
#####===================================================
DeleteunnecessaryFile:
	$(ECHO) "***** Delete unnecessary Data/File Start *****"
	forfiles /s /p $(BiosSignPkg_DIR) /c "cmd /c (if @EXT==\"sdl\" del @FILE) & (if @EXT==\"cif\" del @FILE) & (if @EXT==\"chm\" del @FILE) & (if @EXT==\"pdf\" del @FILE) & (if @EXT==\"docx\" del @FILE) & (if @EXT==\"doc\" del @FILE)"
###
###  Do not edit below this line of DeleteunnecessaryFile
###
	$(ECHO) "***** Delete unnecessary Data/File END *****"		
