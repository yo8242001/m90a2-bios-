#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

#**********************************************************************
# $Header:$
#
# $Revision:  $
#
# $Date: $
#**********************************************************************
# Revision History
# ----------------
# $Log: $
# 
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	GenericMakeBuild.mak
#
# Description:  
#
#
#<AMI_FHDR_END>
#**********************************************************************

###Below commmand line will generate lenovo style bios rom file....


SetupFiles : $(BUILD_DIR)/SetupStrTokens.h

$(BUILD_DIR)/SetupStrTokens.h : 
	@$(ECHO) \
"#include <$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)\X64\Build\Setup\DEBUG\SetupStrDefs.h>$(EOL)" >$(BUILD_DIR)/SetupStrTokens.h



End : LemCopyRomFile

.PHONY : LemCopyRomFile
LemCopyRomFile:
	@if exist $(LENOVO_ROM)  @del $(LENOVO_ROM)
ifeq ($(SecureMod_SUPPORT), 1)
    ifeq ($(wildcard $(FWpriv)), $(FWpriv))
	@$(ECHO) ROM IMAGE: Generate The Lenovo Style Signed ROM IMAGE....
	@if exist $(FWCAPSULE_FILE_NAME) $(CP) $(FWCAPSULE_FILE_NAME) $(LENOVO_ROM)
    else
	@$(ECHO) ROM IMAGE: Generate The Lenovo Style NON-Signed ROM IMAGE....
	$(CP) $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd $(LENOVO_ROM)
    endif
else
	@$(ECHO) ROM IMAGE: Generate The Lenovo Style NON-Signed ROM IMAGE....
	$(CP) $(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd $(LENOVO_ROM)
endif
	@$(ECHO) ROM IMAGE: Generate The Lenovo Style Recovery ROM IMAGE....
	@if exist $(LENOVO_ROM) $(CP) $(LENOVO_ROM)  $(LENOVO_RECOVERY_ROM)
	@$(ECHO) Lenovo Style Rom Image generated successfully.
	
ifeq ($(Project_Type), 2)
	@$(ECHO) OEM IMGAE: Generate The OEM Style ROM IMAGE....
	if exist M930z2_$(OEM_BIN_FILE) rd /Q /S M930z2_$(OEM_BIN_FILE)
	$(MKDIR) M930z2_$(OEM_BIN_FILE)
	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RKL_Corporate_A_OEM_M930z2.bin M930z2_$(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RocketLake_Corp_A_M40z(1).bin $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE)(1).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RocketLake_Corp_A_M40z(2).bin $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE)(2).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RocketLake_Corp_A_FWUpdate.bin M940z_$(OEM_BIN_FILE)$(PATH_SLASH)\FWUpdate_$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)\CometLake\Nvram.bin $(OEM_BIN_FILE)$(PATH_SLASH)\Nvram_$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\BiosGuard\BIOS.cap $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE).cap
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\BiosGuard\BIOS.cap $(OEM_BIN_FILE)$(PATH_SLASH)$(LENOVO_RECOVERY_ROM)
#	@$(ECHO) OEM IMGAE: Generate The OEM Style Recovery IMAGE....
#	$(CP) $(OEM_BIN_FILE).bin $(OEM_RECOVERY_BIN_FILE)
endif
ifeq ($(Project_Type), 1)
	@$(ECHO) OEM IMGAE: Generate The OEM Style ROM IMAGE....
	if exist M838z2_$(OEM_BIN_FILE) rd /Q /S M838z2_$(OEM_BIN_FILE)
	$(MKDIR) M838z2_$(OEM_BIN_FILE)
	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)RKL_Consumer_A_OEM_M838z2.bin M838z2_$(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RocketLake_Corp_A_M838(1).bin $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE)(1).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RocketLake_Corp_A_M838(2).bin $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE)(2).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RocketLake_Corp_A_FWUpdate.bin M848z_$(OEM_BIN_FILE)$(PATH_SLASH)\FWUpdate_$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)\CometLake\Nvram.bin $(OEM_BIN_FILE)$(PATH_SLASH)\Nvram_$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\BiosGuard\BIOS.cap $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE).cap
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\BiosGuard\BIOS.cap $(OEM_BIN_FILE)$(PATH_SLASH)$(LENOVO_RECOVERY_ROM)
#	@$(ECHO) OEM IMGAE: Generate The OEM Style Recovery IMAGE....
endif
ifeq ($(Project_Type), 0)
	@$(ECHO) OEM IMGAE: Generate The OEM Style ROM IMAGE....
	if exist M90a2_$(OEM_BIN_FILE) rd /Q /S M90a2_$(OEM_BIN_FILE)
	$(MKDIR) M90a2_$(OEM_BIN_FILE)
	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RKL_Corporate_A_OEM_M90a2.bin M90a2_$(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\BiosGuard\AMI_BIOS_GUARD_RKL_Corporate_A_OEM_M90a2.bin M90a2_$(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE)_BG.bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RKL_Corporate_A_OEM_M90a2(1).bin $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE)(1).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RKL_Corporate_A_OEM_M90a2(2).bin $(OEM_BIN_FILE)$(PATH_SLASH)$(OEM_BIN_FILE)(2).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RocketLake_Corp_A_FWUpdate.bin M90a2_$(OEM_BIN_FILE)$(PATH_SLASH)\FWUpdate_$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)\CometLake\Nvram.bin $(OEM_BIN_FILE)$(PATH_SLASH)\Nvram_$(OEM_BIN_FILE).bin
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\BiosGuard\BIOS.cap M90a2_$(OEM_BIN_FILE)$(PATH_SLASH)bios.cap
#	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\BiosGuard\BIOS.cap M90a2_$(OEM_BIN_FILE)$(PATH_SLASH)$(FWCAPSULE_FILE_NAME)
ifeq ($(Odm_Test_String_Support), 1)
	if exist M90a2_TestBIOS rd /Q /S M90a2_TestBIOS
	$(MKDIR) M90a2_TestBIOS
	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)\RKL_Corporate_A_OEM_M90a2.bin M90a2_TestBIOS$(PATH_SLASH)M90a2_TestBIOS.bin
endif
#	@$(ECHO) OEM IMGAE: Generate The OEM Style Recovery IMAGE....
endif
#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************