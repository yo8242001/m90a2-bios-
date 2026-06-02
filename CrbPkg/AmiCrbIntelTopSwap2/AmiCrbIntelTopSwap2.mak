#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

#*************************************************************************
#<AMI_FHDR_START>
#
# Name:         AmiCrbIntelTopSwap2.mak
#
# Description:
#
#<AMI_FHDR_END>
#*************************************************************************

.PHONY : RebaseFspBpBinBaseAddress

ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
MPACK=$(MPACK_WIN)
else
MPACK=$(MPACK_LINUX)
endif

Prepare : RebaseFspBpBinBaseAddress $(BUILD_DIR)/MICROCODE_BACKUP.BIN

RebaseFspBpBinBaseAddress:
# Create FspRebasedFdf.fdf file that only need new FSP offset for rebase purpose.
	$(MKDIR) $(BUILD_DIR)$(PATH_SLASH)FspRebase
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased*.fd $(BUILD_DIR)$(PATH_SLASH)FspRebase
ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
	$(FSP_BIN_PKG_TOOLS_DIR)$(PATH_SLASH)RebaseFspBinBaseAddress.exe $(BUILD_DIR)$(PATH_SLASH)FspRebasedFdf.fdf $(FSP_BIN_PKG_DIR) $(FSP_BINARY_NAME) 0x70
else
	wineconsole $(FSP_BIN_PKG_TOOLS_DIR)$(PATH_SLASH)RebaseFspBinBaseAddress.exe $(BUILD_DIR)$(PATH_SLASH)FspRebasedFdf.fdf $(FSP_BIN_PKG_DIR) $(FSP_BINARY_NAME) 0x70
endif
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased_T.fd $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased_T_BP.fd
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased_M.fd $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased_M_BP.fd
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased_S.fd $(BUILD_DIR)$(PATH_SLASH)Fsp_Rebased_S_BP.fd
	$(CP) $(BUILD_DIR)$(PATH_SLASH)FspRebase$(PATH_SLASH)Fsp_Rebased*.fd $(BUILD_DIR)
	$(RMDIR) $(BUILD_DIR)$(PATH_SLASH)FspRebase
	$(ECHO) "===== GENBACKUP data end ======"
	
$(BUILD_DIR)/MICROCODE_BACKUP.BIN : $(BUILD_DIR)/Token.mak
	$(MPACK) -a $(MICROCODE_ALIGNMENT) -r $(MICROCODE_PAD_SIZE) -o $@ $(MICROCODE_BACKUP_FILES)

FitFirstEnd: GENBACKUP
GENBACKUP:
# Copy FV_BB_BACKUP + FV_FSP_T_BACKUP + FV_FSP_M_BACKUP + FV_FSP_S_BACKUP + FV_BB_AFTER_MEMORY_WRAPPER_BACKUP
	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM2.fd -s $(FV_BB_AFTER_MEMORY_BACKUP_OFFSET) -o $(BUILD_DIR)$(PATH_SLASH)RomTemp1.bin -t $(BUILD_DIR)$(PATH_SLASH)RomTemp2.bin
	Split -f $(BUILD_DIR)$(PATH_SLASH)RomTemp2.bin -s $(FV_BB1_BB_BACKUP_SIZE) -o $(BUILD_DIR)$(PATH_SLASH)AMIROMBbBp.bin -t $(BUILD_DIR)$(PATH_SLASH)RomTemp3.bin
	$(RM) $(BUILD_DIR)$(PATH_SLASH)RomTemp*.bin
	$(CP) $(BOOT_GUARD_ACM_DIR)$(PATH_SLASH)ModifyCNLACMSize.bin $(BUILD_DIR)$(PATH_SLASH)ACM.BIN

CopyRomFile: GENBACKUP2
GENBACKUP2:
ifeq ($(SecureMod_SUPPORT), 1)
ifeq ($(wildcard $(FWpriv)), $(FWpriv))
	@$(ECHO) "----- Create BIOS GUARD ROM for BIOS GUARD Module."
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	$(CP) /y /b $(FWCAPSULE_FILE_NAME)+$(BUILD_DIR)$(PATH_SLASH)AMIROMBbBp.bin $(BIOS_GURAD_ROM_FILE)
else
	$(CAT) $(FWCAPSULE_FILE_NAME) $(BUILD_DIR)$(PATH_SLASH)AMIROMBbBp.bin > $(BIOS_GURAD_ROM_FILE)
endif
endif
endif
