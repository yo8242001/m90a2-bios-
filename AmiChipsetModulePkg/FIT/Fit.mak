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
# Name: Fit.mak
#
# Description: This make file Updates the final ROM file
#
#<AMI_FHDR_END>
#**********************************************************************
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
BPMKMGENTOOL=BpmKmGen
ROMALIGNTOOL=RomAlignment
else
BPMKMGENTOOL=BpmKmGen.exe
ROMALIGNTOOL=RomAlignment.exe
endif

Prepare: IS_FV_BB_SIZE_VALID

IS_FV_BB_SIZE_VALID: LINUX_TOOLS_RIGHTS
ifeq ($(INTEL_BOOT_GUARD_SUPPORT), 1)
	$(FIT_TOOLS_DIR)$(PATH_SLASH)$(ROMALIGNTOOL) $(ReserveBinary_DIR)$(PATH_SLASH)Reserve.bin $(ReserveBinary_DIR)$(PATH_SLASH)ReserveBpmTable.bin $(RESERVE_BPM_BIN_SIZE)
	$(FIT_TOOLS_DIR)$(PATH_SLASH)$(ROMALIGNTOOL) $(ReserveBinary_DIR)$(PATH_SLASH)Reserve.bin $(ReserveBinary_DIR)$(PATH_SLASH)ReserveKmTable.bin $(RESERVE_KM_BIN_SIZE)
endif
ifeq ($(BOOT_GUARD_SPECIFICATION_VERSION), 11)
	$(FIT_TOOLS_DIR)$(PATH_SLASH)$(ROMALIGNTOOL) $(BOOT_GUARD_ACM_DIR)$(PATH_SLASH)$(MODIFY_ACMSIZE_FILENAME) $(BOOT_GUARD_ACM_DIR)$(PATH_SLASH)ModifyCNLACMSize.bin $(MODIFY_ACMSIZE)
endif

End : Fit

.PHONY : Fit

Fit:
	$(ECHO) Inside Fit.mak

#########
#########
######### Input BOOT_GUARD_BPM_KEY_FILENAME/BOOT_GUARD_KM_KEY_FILENAME
#########
#########
ifeq ($(INTEL_BOOT_GUARD_SUPPORT), 1)
ifeq ($(wildcard $(BOOT_GUARD_BPM_KEY_FILENAME)),$(BOOT_GUARD_BPM_KEY_FILENAME))
ifeq ($(wildcard $(BOOT_GUARD_KM_KEY_FILENAME)),$(BOOT_GUARD_KM_KEY_FILENAME))
	
ifeq ($(MULTI_KM_HASH_SUPPORT), 1)
	$(FIT_TOOLS_DIR)$(PATH_SLASH)$(BPMKMGENTOOL) -BPMKMHASH $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_KM_KEY_FILENAME) $(KMHASH_1_USAGE) $(KMHASH_1_HASH_ALG) $(KMHASH_1_KEY) $(KMHASH_2_USAGE) $(KMHASH_2_HASH_ALG) $(KMHASH_2_KEY) $(KMHASH_3_USAGE) $(KMHASH_3_HASH_ALG) $(KMHASH_3_KEY) $(KMHASH_4_USAGE) $(KMHASH_4_HASH_ALG) $(KMHASH_4_KEY) $(BPMKMGEN_INPUT_BPMKMHASH_CMD)
else
	$(FIT_TOOLS_DIR)$(PATH_SLASH)$(BPMKMGENTOOL) -SBPMKM $(FitFirstEndPatchBIOSRomPath) $(FIT_TOOLS_DIR) $(BOOT_GUARD_BPM_KEY_FILENAME) $(BOOT_GUARD_KM_KEY_FILENAME) $(MULTIPLE_KM_TOKENS) $(BPMKMGEN_INPUT_SBPMKM_CMD)
endif
	$(FIT_TOOLS_DIR)$(PATH_SLASH)$(BPMKMGENTOOL) -BPMKMSIZE $(FitFirstEndPatchBIOSRomPath) $(RESERVE_BPM_BIN_SIZE) $(RESERVE_KM_BIN_SIZE)
endif
endif
	$(RM) $(ReserveBinary_DIR)$(PATH_SLASH)ReserveBpmTable.bin
	$(RM) $(ReserveBinary_DIR)$(PATH_SLASH)ReserveKmTable.bin
endif

ifeq ($(BOOT_GUARD_SPECIFICATION_VERSION), 11)
	$(RM) $(BOOT_GUARD_ACM_DIR)$(PATH_SLASH)ModifyCNLACMSize.bin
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