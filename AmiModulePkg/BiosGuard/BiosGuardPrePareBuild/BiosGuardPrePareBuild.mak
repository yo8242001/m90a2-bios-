#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************
#<AMI_FHDR_START>
#
# Name: BiosGuardPubKey.mak
#
# Description: Make for BiosGuardPubKey
#
#<AMI_FHDR_END>
#*************************************************************************

ifeq ($(BUILD_OS),$(BUILD_OS_LINUX)) # Below is for developer environment in Linux OS
Prepare: \
DEL_BS_IMAGS\
BIOS_GUARD_GENERATE_KEYS \
$(BUILD_DIR)$(PATH_SLASH)BiosGuardPubKeyhash_FdfFileStatement.txt \
$(BIOS_GUARD_NAME2)\
$(BUILD_DIR)$(PATH_SLASH)BuildPSL.sh \
$(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardVariable.sh\
$(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h

IsWineSupport = $(shell wine --version)
IS_BIOS_FLASH_SIZE_ALIGN_1MB:
ifeq ($(BiosGuard_SUPPORT), 1)
ifeq ($(IS_BIOS_FLASH_SIZE_ALIGNMENT1MB), 0)
	$(error FLASH_SIZE must to align 1MB for Bios Guard, this is limitation of CPU RC in the BiosGuardService.c)
endif
endif

#IMAGE_SIZE_CHECK:
#ifeq ($(BIOS_GUARD_MEUD_SUPPORT), 1)
#ifeq ($(BIOSGUARD_RECOVERY_IMAGE_SIZE), $(BIOSGUARD_MEUD_RECOVERY_IMAGE_SIZE))
#	$(error BIOSGUARD_RECOVERY_IMAGE_SIZE cannot equal to BIOSGUARD_MEUD_RECOVERY_IMAGE_SIZE. Please change FV_MEFW_CAPSULE_SIZE.)
#endif
#endif

BIOS_GUARD_PRIVATE_KEY = $(BIOS_GUARD_PRIKEY)
BIOS_GUARD_PUBLIC_KEY = $(BIOS_GUARD_PUBKEY)
BIOS_GUARD_VKEY_EXP = $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH).BiosGuardVkeyExp
BIOS_GUARD_PUBLIC_KEY_HASH = $(BUILD_DIR)$(PATH_SLASH)BiosGuardPubKeyhash.bin

BIOS_GUARD_PUB_KEY_FFS_FILE_GUID = 8E295870-D377-4b75-BFDC-9AE2F6DBDE22

AMI_BIOS_GUARD_RELATED_FILE = $(wildcard AMI_BIOS_GUARD_*)
AMI_GEN_BIOS_GUARD_FILE = $(wildcard $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)BiosGuard$(PATH_SLASH)*.*)

DEL_BS_IMAGS:
	$(RM) $(AMI_GEN_BIOS_GUARD_FILE)

BIOS_GUARD_GENERATE_KEYS:
	$(RM) $(AMI_BIOS_GUARD_RELATED_FILE)
ifneq ("$(wildcard $(BIOS_GUARD_PUBLIC_KEY_HASH))","")  
	$(RM) $(BIOS_GUARD_PUBLIC_KEY_HASH)
endif
ifeq ($(wildcard $(BIOS_GUARD_PRIKEY)),$(BIOS_GUARD_PRIKEY))
	chmod +x $(BIOS_GUARD_CRYPTOCON)
	$(BIOS_GUARD_CRYPTOCON) -z -w -k $(BIOS_GUARD_PRIVATE_KEY) -f $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH)dummy.bin -s
	cat .out_key $(BIOS_GUARD_VKEY_EXP) > $(BIOS_GUARD_PUBLIC_KEY_HASH)
ifneq ("$(wildcard .out_key)","")  
	 $(RM) .out_key
endif
ifneq ("$(wildcard .out_PfatCer)","")  
	 $(RM) .out_PfatCer
endif
	chmod +x $(BIOS_GUARD_CRYPTOCON)
	$(BIOS_GUARD_CRYPTOCON) -h2 -f $(BIOS_GUARD_PUBLIC_KEY_HASH) -o $(BIOS_GUARD_PUBLIC_KEY_HASH)
else # else - ifeq ($(wildcard $(BIOS_GUARD_PRIKEY)),$(BIOS_GUARD_PRIKEY))
	$(CP) $(BIOS_GUARD_VKEY_EXP)  $(BIOS_GUARD_PUBLIC_KEY_HASH)
	@$(ECHO) "$(EOL)WARNING!!! Missing RSA private key '$(BIOS_GUARD_PRIKEY)' to sign BIOS image, so BIOS Guard binary don't be generated"
endif # end - ifeq ($(wildcard $(BIOS_GUARD_PRIKEY)),$(BIOS_GUARD_PRIKEY))
	
$(BUILD_DIR)$(PATH_SLASH)BiosGuardPubKeyhash_FdfFileStatement.txt: $(BIOS_GUARD_PUBLIC_KEY_HASH)
	$(ECHO)  \
        FILE FREEFORM = $(BIOS_GUARD_PUB_KEY_FFS_FILE_GUID) {\$(EOL)\
        SECTION RAW = $< \$(EOL)}> $@
	
$(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h: $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h
ifneq ("$(wildcard $(BUILD_BIOS_MAP))","")
	$(RM) $(BUILD_BIOS_MAP)
endif
ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)
	chmod +x $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --BiosMap -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -b $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink.h -o $(BUILD_BIOS_MAP)
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --SfamRang -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -s $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h -o $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h
else
ifeq ($(IsWineSupport), ) 
	chmod +x $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --BiosMap -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -b $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink.h -o $(BUILD_BIOS_MAP)
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --SfamRang -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -s $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h -o $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h
else
	chmod +x $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe
	wine $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe --BiosMap -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -b $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink.h -o $(BUILD_BIOS_MAP)
	wine $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe --SfamRang -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -s $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h -o $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h
endif #ifeq ($(IsWineSupport), ) 
endif

$(BIOS_GUARD_NAME2):
ifeq ($(SecureMod_SUPPORT), 1)
ifeq ($(wildcard $(FWpriv)), $(FWpriv))
ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
	$(ECHO) $(subst \,/,$(BUILD_DIR)$(PATH_SLASH)FITc_BIOS.rom) > $@
else
	$(ECHO) $(subst \,/,$(FWCAPSULE_FILE)) > $@
endif #ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
else
	$(ECHO) $(ROM_FILE_NAME) > $@
endif
else
	$(ECHO) $(ROM_FILE_NAME) > $@
endif

$(BUILD_DIR)$(PATH_SLASH)BuildPSL.sh: $(BUILD_DIR)$(PATH_SLASH)Token.mak
	$(ECHO) "$(BUILD_PSL_SET)" > $@
	chmod +x $@
	$@
	$(ECHO) "$(BUILD_PSL_SET2)" > $@
	chmod +x $@
	$@

$(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardVariable.sh: $(BUILD_DIR)$(PATH_SLASH)Token.mak
	$(ECHO) "$(BUILD_BIOS_GUARD_VARIABLE_SET)" > $@
	chmod +x $@
	$@

else # Below is for developer environment in Windows OS
Prepare: \
DEL_BS_IMAGS\
BIOS_GUARD_GENERATE_KEYS\
$(BUILD_DIR)$(PATH_SLASH)BiosGuardPubKeyhash_FdfFileStatement.txt\
$(BIOS_GUARD_NAME2)\
$(BUILD_DIR)$(PATH_SLASH)BuildPSL.bat\
$(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardVariable.bat\
$(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h

IS_BIOS_FLASH_SIZE_ALIGN_1MB:
ifeq ($(BiosGuard_SUPPORT), 1)
ifeq ($(IS_BIOS_FLASH_SIZE_ALIGNMENT1MB), 0)
	$(error FLASH_SIZE must to align 1MB for Bios Guard, this is limitation of CPU RC in the BiosGuardService.c)
endif
endif

#IMAGE_SIZE_CHECK:
#ifeq ($(BIOS_GUARD_MEUD_SUPPORT), 1)
#ifeq ($(BIOSGUARD_RECOVERY_IMAGE_SIZE), $(BIOSGUARD_MEUD_RECOVERY_IMAGE_SIZE))
#	$(error BIOSGUARD_RECOVERY_IMAGE_SIZE cannot equal to BIOSGUARD_MEUD_RECOVERY_IMAGE_SIZE. Please change FV_MEFW_CAPSULE_SIZE.)
#endif
#endif

BIOS_GUARD_PRIVATE_KEY = $(BIOS_GUARD_PRIKEY)
BIOS_GUARD_PUBLIC_KEY = $(BIOS_GUARD_PUBKEY)
BIOS_GUARD_VKEY_EXP = $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH).BiosGuardVkeyExp
BIOS_GUARD_PUBLIC_KEY_HASH = $(BUILD_DIR)$(PATH_SLASH)BiosGuardPubKeyhash.bin

BIOS_GUARD_PUB_KEY_FFS_FILE_GUID = 8E295870-D377-4b75-BFDC-9AE2F6DBDE22

DEL_BS_IMAGS:
	if exist $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)BiosGuard $(RMDIR) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)BiosGuard

$(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h: $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h
	if exist $(BUILD_BIOS_MAP) del $(BUILD_BIOS_MAP)
ifeq ($(BiosGuard_PYTHON_TOOLS_SUPPORT), 1)
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --BiosMap -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -b $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink.h -o $(BUILD_BIOS_MAP)
	$(BIOSGUARD_PYTHON_LOCATION) $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.py --SfamRang -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -s $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h -o $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h
else
	call $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe --BiosMap -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -b $(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardmapElink.h -o $(BUILD_BIOS_MAP)
	call $(BIOSGUARD_TOOLS_PATH)$(PATH_SLASH)AutoCreateBiosGuard.exe --SfamRang -p $(BUILD_DIR)$(PATH_SLASH)Platform.fdf -s $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfamRangeMapElink.h -o $(BUILD_DIR)$(PATH_SLASH)BiosGuardSfam.h
endif

BIOS_GUARD_GENERATE_KEYS:
ifeq ($(wildcard $(BIOS_GUARD_PRIKEY)),$(BIOS_GUARD_PRIKEY))
	if exist AMI_BIOS_GUARD_*.* $(RM) AMI_BIOS_GUARD_*.*
	if exist $(BIOS_GUARD_PUBLIC_KEY_HASH) del $(BIOS_GUARD_PUBLIC_KEY_HASH)
	$(BIOS_GUARD_CRYPTOCON) -z -w -k $(BIOS_GUARD_PRIVATE_KEY) -f $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH)dummy.bin -s
	copy /b .out_key + $(BIOS_GUARD_VKEY_EXP) $(BIOS_GUARD_PUBLIC_KEY_HASH)
	if exist .out_key del .out_key
	if exist .out_PfatCer del .out_PfatCer
	$(BIOS_GUARD_CRYPTOCON) -h2 -f $(BIOS_GUARD_PUBLIC_KEY_HASH) -o $(BIOS_GUARD_PUBLIC_KEY_HASH)
else # else - ifeq ($(wildcard $(BIOS_GUARD_PRIKEY)),$(BIOS_GUARD_PRIKEY))
	if exist $(BIOS_GUARD_PUBLIC_KEY_HASH) del $(BIOS_GUARD_PUBLIC_KEY_HASH)
	copy $(BIOS_GUARD_VKEY_EXP) $(BIOS_GUARD_PUBLIC_KEY_HASH)
	@$(ECHO) "$(EOL)WARNING!!! Missing RSA private key '$(BIOS_GUARD_PRIKEY)' to sign BIOS image, so BIOS Guard binary don't be generated"
endif # end - ifeq ($(wildcard $(BIOS_GUARD_PRIKEY)),$(BIOS_GUARD_PRIKEY))

$(BUILD_DIR)$(PATH_SLASH)BiosGuardPubKeyhash_FdfFileStatement.txt: $(BIOS_GUARD_PUBLIC_KEY_HASH)
	$(ECHO)  \
	FILE FREEFORM = $(BIOS_GUARD_PUB_KEY_FFS_FILE_GUID) {$(EOL)\
	SECTION RAW = $< $(EOL)}> $@
	
$(BIOS_GUARD_NAME2):
ifeq ($(SecureMod_SUPPORT), 1)
ifeq ($(wildcard $(FWpriv)), $(FWpriv))
ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
	$(ECHO) $(subst \,/,$(BUILD_DIR)$(PATH_SLASH)FITc_BIOS.rom) > $@
else
	$(ECHO) $(subst \,/,$(FWCAPSULE_FILE)) > $@
endif #ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
else
	$(ECHO) $(ROM_FILE_NAME) > $@
endif
else
	$(ECHO) $(ROM_FILE_NAME) > $@
endif

$(BUILD_DIR)$(PATH_SLASH)BuildPSL.bat: $(BUILD_DIR)$(PATH_SLASH)Token.mak
	$(ECHO) "$(BUILD_PSL_SET)" > $@
	call $@
	$(ECHO) "$(BUILD_PSL_SET2)" > $@
	call $@

$(BUILD_DIR)$(PATH_SLASH)BuildBiosGuardVariable.bat: $(BUILD_DIR)$(PATH_SLASH)Token.mak
	$(ECHO) "$(BUILD_BIOS_GUARD_VARIABLE_SET)" > $@
	call $@	
	
endif

