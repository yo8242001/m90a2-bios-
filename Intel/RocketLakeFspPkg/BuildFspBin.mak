#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

EXT_BUILD_FLAGS = -D BIOS_SIZE_OPTION=$(FLASH_SIZE)
OUT_DIR = $(BUILD_DIR)
BD_MACRO = -D CFG_OUTDIR=$(OUT_DIR) -D TARGET=$(TARGET) $(EXT_BUILD_FLAGS)

FSP_PKG_NAME = RocketLakeFspPkg

FV_DIR_FSP_T_UPD_TOOL_GUID = \
$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)$(FSP_T_UPD_TOOL_GUID)
FV_DIR_FSP_M_UPD_TOOL_GUID = \
$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)$(FSP_M_UPD_TOOL_GUID)
FV_DIR_FSP_S_UPD_TOOL_GUID = \
$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)$(FSP_S_UPD_TOOL_GUID)

BPDG_TOOL := $(EFI_TOOLS_DIR)$(PATH_SLASH)BPDG

ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
GENCFGOPT_TOOL := $(FSP_TOOLS_DIR)$(PATH_SLASH)GenCfgOpt.exe
PATCHFV_TOOL := $(FSP_TOOLS_DIR)$(PATH_SLASH)PatchFv.exe
SET_WRITE_ATTR := attrib -r
else
GENCFGOPT_TOOL := python $(FSP_TOOLS_DIR)$(PATH_SLASH)GenCfgOpt.py
PATCHFV_TOOL := python 	$(FSP_TOOLS_DIR)$(PATH_SLASH)PatchFv.py
SET_WRITE_ATTR := chmod +w
endif

#FSP can't use FWBUILD to show ROM information
FWBUILD :=
export FWBUILD 

.PHONY : BUILD_CFG_OPT DelFspUpdBins RunPatchFv

Prepare : DelFspUpdBins BUILD_CFG_OPT

End : RunPatchFv

DelFspUpdBins:
ifeq ($(GEN_CFG_OPT_SUPPORT), 1)
#  $(info CFG_OPT start)
  ifneq ("$(wildcard $(FV_DIR_FSP_T_UPD_TOOL_GUID).txt)","")
	$(info $(FV_DIR_FSP_T_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_T_UPD_TOOL_GUID).txt
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_T_UPD_TOOL_GUID).map)","")
	$(info $(FV_DIR_FSP_T_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_T_UPD_TOOL_GUID).map
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_T_UPD_TOOL_GUID).bin)","")
	$(info $(FV_DIR_FSP_T_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_T_UPD_TOOL_GUID).bin
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_M_UPD_TOOL_GUID).txt)","")
	$(info $(FV_DIR_FSP_M_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_M_UPD_TOOL_GUID).txt
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_M_UPD_TOOL_GUID).map)","")
	$(info $(FV_DIR_FSP_M_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_M_UPD_TOOL_GUID).map
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_M_UPD_TOOL_GUID).bin)","")
	$(info $(FV_DIR_FSP_M_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_M_UPD_TOOL_GUID).bin
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_S_UPD_TOOL_GUID).txt)","")
	$(info $(FV_DIR_FSP_S_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_S_UPD_TOOL_GUID).txt
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_S_UPD_TOOL_GUID).map)","")
	$(info $(FV_DIR_FSP_S_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_S_UPD_TOOL_GUID).map
  endif
  ifneq ("$(wildcard $(FV_DIR_FSP_S_UPD_TOOL_GUID).bin)","")
	$(info $(FV_DIR_FSP_S_UPD_TOOL_GUID).txt is existing)
	$(RM) $(FV_DIR_FSP_S_UPD_TOOL_GUID).bin
  endif
endif

BUILD_CFG_OPT:
# create a FV folder in Build folder.
  ifeq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV)","")
	$(MKDIR) $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV
  endif
# using GenCfgOpt.exe (UPDTXT)
	$(ECHO) GenCfgOpt: Start of PreBuild ...
	$(GENCFGOPT_TOOL) UPDTXT \
		$(FSP_SOURCE_PKG_DIR)$(PATH_SLASH)$(FSP_DSC) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV \
		$(BD_MACRO)
	$(ECHO) GenCfgOpt: UPD TXT file was generated successfully !
	$(ECHO) GenCfgOpt: Generate VPD Header File ...
# using BPDG to generate binary
	$(BPDG_TOOL) \
		$(FV_DIR_FSP_T_UPD_TOOL_GUID).txt \
		-o $(FV_DIR_FSP_T_UPD_TOOL_GUID).bin \
		-m $(FV_DIR_FSP_T_UPD_TOOL_GUID).map 
	$(BPDG_TOOL) \
		$(FV_DIR_FSP_M_UPD_TOOL_GUID).txt \
		-o $(FV_DIR_FSP_M_UPD_TOOL_GUID).bin \
		-m $(FV_DIR_FSP_M_UPD_TOOL_GUID).map 
	$(BPDG_TOOL) \
		$(FV_DIR_FSP_S_UPD_TOOL_GUID).txt \
		-o $(FV_DIR_FSP_S_UPD_TOOL_GUID).bin \
		-m $(FV_DIR_FSP_S_UPD_TOOL_GUID).map 
# using GenCfgOpt.exe (HEADER)
	$(GENCFGOPT_TOOL) HEADER \
		$(FSP_SOURCE_PKG_DIR)$(PATH_SLASH)$(FSP_DSC) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV \
		$(CLINETONESILICON_FSP_SOURCE_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)BootLoaderPlatformData.h \
		$(BD_MACRO)
	$(ECHO) GenCfgOpt: Vpd header file was generated successfully !
	$(ECHO) GenCfgOpt: Generate BSF File ...

ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
	if exist $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BSF_NAME) $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BSF_NAME)
else
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BSF_NAME))","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BSF_NAME)
  endif
endif

# using GenCfgOpt.exe (GENBSF)
	$(GENCFGOPT_TOOL) GENBSF \
		$(FSP_SOURCE_PKG_DIR)$(PATH_SLASH)$(FSP_DSC) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BSF_NAME) \
		$(BD_MACRO)
	$(ECHO) GenCfgOpt: BSF file was generated successfully !
# copy header to Include folder
ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
	if exist  $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h $(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h \
		$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
	if exist  $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h $(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h \
		$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
	if exist  $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h $(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h \
		$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
	if exist $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h $(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
	if exist $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h \
		$(CP) \
		$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h \
		$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
	if exist  $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h $(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h \
		$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
	if exist  $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)IndustryStandard$(PATH_SLASH)FirmwareVersionInfo.h $(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)IndustryStandard$(PATH_SLASH)FirmwareVersionInfo.h
	if exist  $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FirmwareVersionInfo.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FirmwareVersionInfo.h
	if exist  $(EDK2_PLATFORM_INTELSILICONPLG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)IndustryStandard$(PATH_SLASH)FirmwareVersionInfo.h \
		$(CP) \
		$(EDK2_PLATFORM_INTELSILICONPLG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)IndustryStandard$(PATH_SLASH)FirmwareVersionInfo.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FirmwareVersionInfo.h
else#ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h)","")
	$(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h \
	$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h)","")
	$(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h \
	$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h)","")
	$(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h \
	$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h)","")
	$(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h)","")
	$(CP) \
	$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h \
	$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h)","")
	$(SET_WRITE_ATTR) $(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h \
	$(CLIENT_ONE_SI_PKG_WRAPPER_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
  endif
  ifneq ("$(wildcard $(EDK2_PLATFORM_INTELSILICONPLG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)IndustryStandard$(PATH_SLASH)FirmwareVersionInfo.h)","")
	$(CP) \
	$(EDK2_PLATFORM_INTELSILICONPLG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)IndustryStandard$(PATH_SLASH)FirmwareVersionInfo.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FirmwareVersionInfo.h
  endif
endif#ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))

RunPatchFv:
	$(ECHO) Patch FD Image ...
	$(ECHO) Copy a temp FD Image ...
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)TMP._d
	$(ECHO) ----- AMI FSP Binary set Timestamp as: 000000000000 to distinguish from Intel FSP Binary.-----
	$(ECHO) ----- Patch FSP-T Image Start -----
	$(PATCHFV_TOOL) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV \
		FSP_T:AMIROM \
		"0x0000,            _BASE_FSP_T_,                                                                                       @Temporary Base" \
     	"<[0x0000]>+0x00AC, [<[0x0000]>+0x0020],                                                                                @FSP-T Size" \
     	"<[0x0000]>+0x00B0, [0x0000],                                                                                           @FSP-T Base" \
     	"<[0x0000]>+0x00B4, ([<[0x0000]>+0x00B4] & 0xFFFFFFFF) | 0x0001,                                                        @FSP-T Image Attribute" \
     	"<[0x0000]>+0x00B6, ([<[0x0000]>+0x00B6] & 0xFFFF0FFC) | 0x1000 | $(FSP_BUILD_TYPE) | $(FSP_RELEASE_TYPE),                @FSP-T Component Attribute" \
     	"<[0x0000]>+0x00B8, 70BCF6A5-FFB1-47D8-B1AE-EFE5508E23EA:0x1C - <[0x0000]>,                                             @FSP-T CFG Offset" \
     	"<[0x0000]>+0x00BC, [70BCF6A5-FFB1-47D8-B1AE-EFE5508E23EA:0x14] & 0xFFFFFF - 0x001C,                                    @FSP-T CFG Size" \
     	"<[0x0000]>+0x00C4, FspSecCoreT:_TempRamInitApi - [0x0000],                                                             @TempRamInit API" \
     	"<[0x0000]>+0x0100, 0x0,                                                                                                @BuildTimeStamp" \
     	"<[0x0000]>+0x0104, 0x0,                                                                                                @BuildTimeStamp" \
     	"<[0x0000]>+0x0108, 0x0,                                                                                                @BuildTimeStamp" \
     	"0x0000,            0x00000000,                                                                                         @Restore the value" \
     	"FspSecCoreT:_FspInfoHeaderRelativeOff, FspSecCoreT:_AsmGetFspInfoHeader - {912740BE-2284-4734-B971-84B027353F0C:0x1C}, @FSP-T Header Offset"\
		"FspSecCoreT:_SiFspInfoHeaderRelativeOff, FspSecCoreT:_SiAsmGetFspInfoHeader - {912740BE-2284-4734-B971-84B027353F0C:0x1C}, @FSP-T Header Offset"
	$(ECHO) ----- Patch FSP-T Image End -----

	$(ECHO) ----- Patch FSP-M Image Start -----
	$(PATCHFV_TOOL) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV \
		FSP_M:AMIROM \
     	"0x0000,            _BASE_FSP_M_,                                                                                       @Temporary Base" \
     	"<[0x0000]>+0x00AC, [<[0x0000]>+0x0020],                                                                                @FSP-M Size" \
     	"<[0x0000]>+0x00B0, [0x0000],                                                                                           @FSP-M Base" \
	    "<[0x0000]>+0x00B4, ([<[0x0000]>+0x00B4] & 0xFFFFFFFF) | 0x0001,                                                        @FSP-M Image Attribute" \
     	"<[0x0000]>+0x00B6, ([<[0x0000]>+0x00B6] & 0xFFFF0FFC) | 0x2000 | $(FSP_BUILD_TYPE) | $(FSP_RELEASE_TYPE),                @FSP-M Component Attribute" \
     	"<[0x0000]>+0x00B8, D5B86AEA-6AF7-40D4-8014-982301BC3D89:0x1C - <[0x0000]>,                                             @FSP-M CFG Offset" \
     	"<[0x0000]>+0x00BC, [D5B86AEA-6AF7-40D4-8014-982301BC3D89:0x14] & 0xFFFFFF - 0x001C,                                    @FSP-M CFG Size" \
     	"<[0x0000]>+0x00D0, FspSecCoreM:_FspMemoryInitApi - [0x0000],                                                           @MemoryInitApi API" \
     	"<[0x0000]>+0x00D4, FspSecCoreM:_TempRamExitApi - [0x0000],                                                             @TempRamExit API" \
     	"<[0x0000]>+0x0100, 0x0,                                                                                                @BuildTimeStamp" \
     	"<[0x0000]>+0x0104, 0x0,                                                                                                @BuildTimeStamp" \
     	"<[0x0000]>+0x0108, 0x0,                                                                                                @BuildTimeStamp" \
     	"FspSecCoreM:_FspPeiCoreEntryOff, PeiCore:__ModuleEntryPoint - [0x0000],                                                @PeiCore Entry" \
     	"0x0000,            0x00000000,                                                                                         @Restore the value" \
     	"FspSecCoreM:_FspInfoHeaderRelativeOff, FspSecCoreM:_AsmGetFspInfoHeader - {912740BE-2284-4734-B971-84B027353F0C:0x1C}, @FSP-M Header Offset"\
		"FspGlobalDataInitPei:_FspInfoHeaderRelativeOff, FspGlobalDataInitPei:_AsmGetFspInfoHeader - {912740BE-2284-4734-B971-84B027353F0C:0x1C}, @FSP-M Header Offset"
	$(ECHO) ----- Patch FSP-M Image End -----
	
	$(ECHO) ----- Patch FSP-S Image Start -----
	$(PATCHFV_TOOL) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV \
		FSP_S:AMIROM \
     	"0x0000,            _BASE_FSP_S_,                                                                                       @Temporary Base" \
     	"<[0x0000]>+0x00AC, [<[0x0000]>+0x0020],                                                                                @FSP-S Size" \
     	"<[0x0000]>+0x00B0, [0x0000],                                                                                           @FSP-S Base" \
     	"<[0x0000]>+0x00B4, ([<[0x0000]>+0x00B4] & 0xFFFFFFFF) | 0x0001,                                                        @FSP-S Image Attribute" \
     	"<[0x0000]>+0x00B6, ([<[0x0000]>+0x00B6] & 0xFFFF0FFC) | 0x3000 | $(FSP_BUILD_TYPE) | $(FSP_RELEASE_TYPE),                @FSP-S Component Attribute" \
     	"<[0x0000]>+0x00B8, E3CD9B18-998C-4F76-B65E-98B154E5446F:0x1C - <[0x0000]>,                                             @FSP-S CFG Offset" \
     	"<[0x0000]>+0x00BC, [E3CD9B18-998C-4F76-B65E-98B154E5446F:0x14] & 0xFFFFFF - 0x001C,                                    @FSP-S CFG Size" \
     	"<[0x0000]>+0x00D8, Fsp22SecCoreS:_FspSiliconInitApi - [0x0000],                                                        @SiliconInit API" \
     	"<[0x0000]>+0x00CC, Fsp22SecCoreS:_NotifyPhaseApi - [0x0000],                                                           @NotifyPhase API" \
     	"<[0x0000]>+0x00DC, Fsp22SecCoreS:_FspMultiPhaseSiInitApi - [0x0000],                                                   @FspMultiPhaseSiInitApi API" \
     	"<[0x0000]>+0x0100, 0x0,                                                                                                @BuildTimeStamp" \
     	"<[0x0000]>+0x0104, 0x0,                                                                                                @BuildTimeStamp" \
     	"<[0x0000]>+0x0108, 0x0,                                                                                                @BuildTimeStamp" \
     	"0x0000,            0x00000000,                                                                                         @Restore the value" \
	    "Fsp22SecCoreS:_FspInfoHeaderRelativeOff, Fsp22SecCoreS:_AsmGetFspInfoHeader - {912740BE-2284-4734-B971-84B027353F0C:0x1C}, @FSP-S Header Offset"
	$(ECHO) ----- Patch FSP-S Image End -----	
		
	$(ECHO) Delete the temp file ...
	$(RM) $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)TMP._d
	$(ECHO) Clone FSP binary to RocketLakeFspBinPkg
# copy hader to Include folder
ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
	if exist  $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BINARY_NAME) $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BINARY_NAME)
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BINARY_NAME)
	if exist  $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
	if exist  $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
	if exist  $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
	if exist  $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
	if exist  $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h \
		$(CP) \
		$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
	if exist $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
	if exist $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h \
		$(CP) \
		$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
	if exist $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h
	if exist $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h \
		$(CP) \
		$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h
	if exist $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h
	if exist $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h \
		$(CP) \
		$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h
	if exist $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h $(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h
	if exist $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h \
		$(CP) \
		$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h \
		$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h
else#ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BINARY_NAME))","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BINARY_NAME)
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)$(FSP_BINARY_NAME)
  endif
  ifneq ($(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h),"")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspmUpd.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspmUpd.h
  endif
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h)","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspsUpd.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspsUpd.h
  endif
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h)","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FsptUpd.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FsptUpd.h
  endif
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h)","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
  endif
  ifneq ("$(wildcard $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h)","")
	$(CP) \
	$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)FspUpd.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)FspUpd.h
  endif
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h)","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h)","")
	$(CP) \
	$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)SystemAgent$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)MemInfoHob.h
  endif
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h)","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h)","")
	$(CP) \
	$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosCacheInfoHob.h
  endif
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h)","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h)","")
	$(CP) \
	$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)SmbiosProcessorInfoHob.h
  endif
  ifneq ("$(wildcard $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h)","")
	$(SET_WRITE_ATTR) $(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h
  endif
  ifneq ("$(wildcard $(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h)","")
	$(CP) \
	$(CLIENT_ONE_SI_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h \
	$(FSP_BIN_PKG_DIR)$(PATH_SLASH)Include$(PATH_SLASH)HobUsageDataHob.h
  endif
endif#ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
