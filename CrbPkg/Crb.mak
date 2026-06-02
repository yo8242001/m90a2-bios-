#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

.PHONY : CopyRomFile

AMI_CSP_LIB_INCLUDE_FILES := $(CRB_DIR)/Include/Library/CrbLib.h  \
$(AMI_CSP_LIB_INCLUDE_FILES)

Prepare : DelROMFiles $(BUILD_DIR)$(PATH_SLASH)$(CHIPSET_REF_DEC_NAME) SetSioBuildOption

ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
DelROMFiles:
    ifneq ("$(wildcard  $(PROJECT_TAG)*.cap)", "")
		$(RM)  $(PROJECT_TAG)*.cap
    endif
    ifneq ("$(wildcard  $(PROJECT_TAG).bin)", "")
		$(RM)  $(PROJECT_TAG).bin
    endif
    ifneq ("$(wildcard  $(PROJECT_TAG)*.rom)", "")
		$(RM)  $(PROJECT_TAG)*.rom
    endif        
    ifneq ("$(wildcard  AMIBIOS.rom)", "")
		$(RM)  AMIBIOS.rom
    endif
    ifneq ("$(wildcard  $(PLATFORM_ASL_COMPILER))", "")
	    chmod +x $(PLATFORM_ASL_COMPILER)
    endif
else
DelROMFiles:
    ifneq ("$(wildcard  $(PROJECT_TAG)*.cap)", "")
		@del /q $(PROJECT_TAG)*.cap
    endif
    ifneq ("$(wildcard  $(PROJECT_TAG).bin)", "")
		@del /q $(PROJECT_TAG).bin
    endif
    ifneq ("$(wildcard  $(PROJECT_TAG)*.rom)", "")
		@del /q $(PROJECT_TAG)*.rom
    endif        
    ifneq ("$(wildcard  AMIBIOS.rom)", "")
		@del /q AMIBIOS.rom
    endif
endif
ifeq ($(LLC_SIZE_TOO_SMALL_FLAG), 1)
    ifeq ($(FSP_WRAPPER_ENABLE), 1)
        $(error ERROR!! the available size of cache is smaller than FV_BB + FSP_M_T.)
    else
        $(error ERROR!! the available size of cache is smaller than FV_BB.)
    endif
endif

$(BUILD_DIR)$(PATH_SLASH)$(CHIPSET_REF_DEC_NAME): $(CHIPSET_REF_DEC_PATH)
	$(ECHO) \
	"{$(EOL)\
	gsub(/DEFINE REF_CODE_PATH = ./,\"DEFINE REF_CODE_PATH = ../$(PLATFORM_RC_PACKAGE)\",$(DOUBLEDOLLAR)0)$(EOL)\
	print $(DOUBLEDOLLAR)0$(EOL)\
	}"$(EOL)\
> $(BUILD_DIR)/CrbPatchfile.txt
	$(GAWK) -f $(BUILD_DIR)/CrbPatchfile.txt $(CHIPSET_REF_DEC_PATH) > $@
   
SetSioBuildOption:
ifeq ($(SIO_SUPPORT), 1)
    ifneq ($(SIO_BUILD_OPTIONS),"")
        ### Set SIO Build Option Arguments ###
        export SIO_BUILD_OPTIONS
    endif
endif

ifeq ($(LenovoSelfhealingEC_RoT_SUPPORT), 1)
End : CopyRomFile BUILD_ECROT_SIG
else
End : CopyRomFile
endif

CopyRomFile:
ifeq ($(SecureMod_SUPPORT), 1)
    ifeq ($(wildcard $(FWpriv)), $(FWpriv))
		@$(ECHO) "----- Copy Signed BIOS Image file to AMIBIOS.rom for RomImage."
		$(CP) $(FWCAPSULE_FILE) AMIBIOS.rom
    else
		@$(ECHO) "----- Copy Unsigned BIOS Image file to AMIBIOS.rom for RomImage."
		$(CP) $(ROM_FILE_NAME) $(AMI_ROM)
		$(CP) $(AMI_ROM) AMIBIOS.rom
    endif
else
	@$(ECHO) "- ----- Copy Unsigned BIOS Image file to AMIBIOS.rom for RomImage."
	$(CP) $(ROM_FILE_NAME) $(AMI_ROM)
	$(CP) $(AMI_ROM) AMIBIOS.rom	
endif
ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)    
	$(CP) AMIBIOS.rom $(BUILD_DIR)$(PATH_SLASH)AMIBIOS.rom
	@$(RM) AMIBIOS.rom
endif
	
ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)
End : BUILD_ME
endif

ifeq ($(BiosGuard_SUPPORT), 1)
End : BUILD_BIOSGUARD
endif

