#*************************************************************************
#*************************************************************************
#**                                                                     **
#**  (C)Copyright 1985-2019, American Megatrends International LLC.     **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30071           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************

#**********************************************************************
#<AMI_FHDR_START>
#
# Name: FitFirstEnd.mak
#
# Description: This make file Updates the final ROM file
#
#<AMI_FHDR_END>
#**********************************************************************
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
BPMKMGENTOOL=BpmKmGen
FITUTILTOOL=FitUtil
else
BPMKMGENTOOL=BpmKmGen.exe
FITUTILTOOL=FitUtil.exe
endif

Prepare: LINUX_TOOLS_RIGHTS

LINUX_TOOLS_RIGHTS:
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	chmod +x $(FitTable_DIR)$(PATH_SLASH)FitUtil
	chmod +x $(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen
	chmod +x $(FIT_TOOLS_DIR)$(PATH_SLASH)openssl
	chmod +x $(FIT_TOOLS_DIR)$(PATH_SLASH)CutRom
	chmod +x $(FIT_TOOLS_DIR)$(PATH_SLASH)CryptoCon
	chmod +x $(FIT_TOOLS_DIR)$(PATH_SLASH)RomAlignment
	chmod +x $(FIT_TOOLS_DIR)$(PATH_SLASH)SignScript_Cryptocon.sh
else
endif

RomPatch : FitFirstEnd

.PHONY : FitFirstEnd

FitFirstEnd:
	$(ECHO) Inside FitFirstEnd.mak
ifeq ($(BOOT_GUARD_BUILD_TIME_BACKUP), 1)
	$(FitTable_DIR)$(PATH_SLASH)$(FITUTILTOOL) $(FitFirstEndPatchBIOSRomPath) $(FV_FIT_SEARCH) $(FV_FIT_ADDR_UPDATE) $(FV_UCODE_SEARCH) $(FV_ACM_SEARCH) $(FV_BPMKM_SEARCH) -SETFIT $(FIT_INPUT_CMD)
	$(FitTable_DIR)$(PATH_SLASH)$(FITUTILTOOL) $(FitFirstEndPatchBIOSRomPath) $(FV_BAK_FIT_SEARCH) $(FV_BAK_FIT_ADDR_UPDATE) $(FV_BAK_UCODE_SEARCH) $(FV_BAK_ACM_SEARCH) $(FV_BAK_BPMKM_SEARCH) -SETFIT $(FIT_BAK_INPUT_CMD) 
else
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FitTable_DIR)$(PATH_SLASH)FitUtil $(FitFirstEndPatchBIOSRomPath) $(FIT_FV_BB_OFFSET) $(FIT_FV_BB_BACKUP_OFFSET) $(FIT_FV_BB_BACKUP_SUPPORT_TOPSWAP) $(FIT_DATA_FV_OFFSET) $(FIT_DATA_FV_BACKUP_OFFSET) $(BOOT_GUARD_BUILD_TIME_BACKUP) $(FIT_INPUT_CMD) 
else
	$(FitTable_DIR)$(PATH_SLASH)FitUtil.exe $(FitFirstEndPatchBIOSRomPath) $(FIT_FV_BB_OFFSET) $(FIT_FV_BB_BACKUP_OFFSET) $(FIT_FV_BB_BACKUP_SUPPORT_TOPSWAP) $(FIT_DATA_FV_OFFSET) $(FIT_DATA_FV_BACKUP_OFFSET) $(BOOT_GUARD_BUILD_TIME_BACKUP) $(FIT_INPUT_CMD)
endif
endif
ifeq ($(INTEL_BOOT_GUARD_SUPPORT), 1)
ifeq ($(INTEL_BOOT_GUARD_SAVE_DATA_ON_THE_ROM_SUPPORT), 1)
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -SRDATA $(FitFirstEndPatchBIOSRomPath) $(BootGuardSaveTokenValue1_PartA) $(BootGuardSaveTokenValue1_PartB) $(BPM_IBB_SEGMENTS_2_to_8) $(BootGuardSaveTokenValue2) $(BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -SRDATA $(FitFirstEndPatchBIOSRomPath) $(BootGuardSaveTokenValue1_PartA) $(BootGuardSaveTokenValue1_PartB) $(BPM_IBB_SEGMENTS_2_to_8) $(BootGuardSaveTokenValue2) $(BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
endif
ifeq ($(BOOT_GUARD_BUILD_TIME_BACKUP), 1)
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -DUALSAV $(FitFirstEndPatchBIOSRomPath) $(BAK_BootGuardSaveTokenValue1_PartA) $(BAK_BootGuardSaveTokenValue1_PartB) $(BAK_BPM_IBB_SEGMENTS_2_to_8) $(BAK_BootGuardSaveTokenValue2) $(BAK_BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -DUALSAV $(FitFirstEndPatchBIOSRomPath) $(BAK_BootGuardSaveTokenValue1_PartA) $(BAK_BootGuardSaveTokenValue1_PartB) $(BAK_BPM_IBB_SEGMENTS_2_to_8) $(BAK_BootGuardSaveTokenValue2) $(BAK_BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
endif
endif
endif
endif

ifeq ($(wildcard $(BOOT_GUARD_BPM_KEY_FILENAME)),$(BOOT_GUARD_BPM_KEY_FILENAME))
ifeq ($(wildcard $(BOOT_GUARD_KM_KEY_FILENAME)),$(BOOT_GUARD_KM_KEY_FILENAME))
ifeq ($(INTEL_BOOT_GUARD_SUPPORT), 1)

ifeq ($(INTEL_BOOT_GUARD_SAVE_DATA_ON_THE_ROM_SUPPORT), 0)
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -DATAOUT $(FitFirstEndPatchBIOSRomPath) $(BootGuardSaveTokenValue1_PartA) $(BootGuardSaveTokenValue1_PartB) $(BPM_IBB_SEGMENTS_2_to_8) $(BootGuardSaveTokenValue2) $(BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -DATAOUT $(FitFirstEndPatchBIOSRomPath) $(BootGuardSaveTokenValue1_PartA) $(BootGuardSaveTokenValue1_PartB) $(BPM_IBB_SEGMENTS_2_to_8) $(BootGuardSaveTokenValue2) $(BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
endif
ifeq ($(BOOT_GUARD_BUILD_TIME_BACKUP), 1)
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -DUALOUT $(FitFirstEndPatchBIOSRomPath) $(BAK_BootGuardSaveTokenValue1_PartA) $(BAK_BootGuardSaveTokenValue1_PartB) $(BAK_BPM_IBB_SEGMENTS_2_to_8) $(BAK_BootGuardSaveTokenValue2) $(BAK_BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -DUALOUT $(FitFirstEndPatchBIOSRomPath) $(BAK_BootGuardSaveTokenValue1_PartA) $(BAK_BootGuardSaveTokenValue1_PartB) $(BAK_BPM_IBB_SEGMENTS_2_to_8) $(BAK_BootGuardSaveTokenValue2) $(BAK_BPM_IBB_SEGMENTS_FLAG_1_to_8) $(BPM_BSI_SEGMENTS_DATA_STRUCTER) $(BPM_MIN_CPU_LLC_SIZE) $(BootGuardSignInterLockTokens)
endif
endif
endif

ifeq ($(INTEL_BOOT_GUARD_CHAIN_OF_TRUST_SUPPORT), 1)
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -PFVMAIN $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BIOS_STARTING_ADDRESS) $(DXE_SEGMENT_BASE) $(DXE_SEGMENT_SIZE) $(SUPPORT_BUILD_TIME_FV_BB_OFFSET) $(BPMKMGEN_INPUT_PFVMAIN_CMD)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -PFVMAIN $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BIOS_STARTING_ADDRESS) $(DXE_SEGMENT_BASE) $(DXE_SEGMENT_SIZE) $(SUPPORT_BUILD_TIME_FV_BB_OFFSET) $(BPMKMGEN_INPUT_PFVMAIN_CMD)
endif
endif

ifeq ($(FV_BB_VERIFY_FV_AFTER_MEMORY), 1)
ifeq ($(FV_BB_VERIFY_FV_AFTER_MEMORY_SUPPORT_TOPSWAP), 1)
ifeq ($(INPUT_FV_AFTER_MEMORY_BACKUP_BINARY), 1)
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -PFVBBAMSWB $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_FV_AM_KEY_FILENAME) $(BIOS_STARTING_ADDRESS) $(FV_BB_AFTER_MEMORY_SEGMENT_BASE) $(FV_BB_AFTER_MEMORY_SEGMENT_SIZE) $(FV_AFTER_MEMORY_BACKUP_ADDRESS) $(INPUT_FV_AFTER_MEMORY_BACKUP_BINARY_LOCATION)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -PFVBBAMSWB $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_FV_AM_KEY_FILENAME) $(BIOS_STARTING_ADDRESS) $(FV_BB_AFTER_MEMORY_SEGMENT_BASE) $(FV_BB_AFTER_MEMORY_SEGMENT_SIZE) $(FV_AFTER_MEMORY_BACKUP_ADDRESS) $(INPUT_FV_AFTER_MEMORY_BACKUP_BINARY_LOCATION)
endif
else
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -PFVBBAMSW $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_FV_AM_KEY_FILENAME) $(BIOS_STARTING_ADDRESS) $(FV_BB_AFTER_MEMORY_SEGMENT_BASE) $(FV_BB_AFTER_MEMORY_SEGMENT_SIZE) $(FV_AFTER_MEMORY_BACKUP_ADDRESS) $(SUPPORT_BUILD_TIME_FV_BB_OFFSET) $(BPMKMGEN_INPUT_PFVBBAMSW_CMD)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -PFVBBAMSW $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_FV_AM_KEY_FILENAME) $(BIOS_STARTING_ADDRESS) $(FV_BB_AFTER_MEMORY_SEGMENT_BASE) $(FV_BB_AFTER_MEMORY_SEGMENT_SIZE) $(FV_AFTER_MEMORY_BACKUP_ADDRESS) $(SUPPORT_BUILD_TIME_FV_BB_OFFSET)  $(BPMKMGEN_INPUT_PFVBBAMSW_CMD)
endif
endif	
else
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -PFVBBAM $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_FV_AM_KEY_FILENAME) $(BIOS_STARTING_ADDRESS) $(FV_BB_AFTER_MEMORY_SEGMENT_BASE) $(FV_BB_AFTER_MEMORY_SEGMENT_SIZE) $(BPMKMGEN_INPUT_PFVBBAM_CMD)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -PFVBBAM $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_FV_AM_KEY_FILENAME) $(BIOS_STARTING_ADDRESS) $(FV_BB_AFTER_MEMORY_SEGMENT_BASE) $(FV_BB_AFTER_MEMORY_SEGMENT_SIZE) $(BPMKMGEN_INPUT_PFVBBAM_CMD)
endif
endif
endif

ifeq ($(FV_BB_VERIFY_FV_AREA), 1)
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen -PFVAREA $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BIOS_STARTING_ADDRESS) $(FV_BB_VERIFY_FV_AREA_START_ADDRESS) $(FV_BB_VERIFY_FV_AREA_SIZE) $(SUPPORT_BUILD_TIME_FV_BB_OFFSET) $(BPMKMGEN_INPUT_PFVAREA_CMD)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)BpmKmGen.exe -PFVAREA $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BIOS_STARTING_ADDRESS) $(FV_BB_VERIFY_FV_AREA_START_ADDRESS) $(FV_BB_VERIFY_FV_AREA_SIZE) $(SUPPORT_BUILD_TIME_FV_BB_OFFSET) $(BPMKMGEN_INPUT_PFVAREA_CMD)
endif
endif

endif
endif
endif
#*************************************************************************
#*************************************************************************
#**                                                                     **
#**  (C)Copyright 1985-2019, American Megatrends International LLC.     **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30071           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************
