#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************
#<AMI_FHDR_START>
#
# Name: BiosGuardBinary.mak
#
# Description: Make for BiosGuardBinary
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare: BIOSGUARD_TOOL_COPY
.PHONY : BUILD_BIOSGUARD

BIOSGUARD_TOOL_COPY:
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	if not exist $(BUILD_BIOS_GUARD_TEMP) $(MKDIR) $(BUILD_BIOS_GUARD_TEMP)
else
	if [ ! -f "$(BUILD_BIOS_GUARD_TEMP)" ]; then $(MKDIR) $(BUILD_BIOS_GUARD_TEMP); fi
endif
	$(CP) $(PLATFORM_BIOS_GUARD_PB) $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH)$(BIOS_GUARD_PB)
	$(CP) $(PLATFORM_BIOS_GUARD_SL2BIN) $(BUILD_BIOS_GUARD_TEMP)$(PATH_SLASH)$(BIOS_GUARD_SL2BIN)
ifeq ($(wildcard AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)Tools$(PATH_SLASH)AutoCreateBiosGuard.exe),AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)Tools$(PATH_SLASH)AutoCreateBiosGuard.exe)
	$(ECHO) "Find Tools "
	$(CP) AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)Tools$(PATH_SLASH)AutoCreateBiosGuard.exe AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)BiosGuardPrePareBuild$(PATH_SLASH)AutoCreateBiosGuard.exe
	$(CP) AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)Tools$(PATH_SLASH)AutoCreateBiosGuard.py AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)BiosGuardPrePareBuild$(PATH_SLASH)AutoCreateBiosGuard.py
endif	

ifeq ($(wildcard AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)Tools$(PATH_SLASH)AutoCreateBiosGuard.exe),AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)Tools$(PATH_SLASH)AutoCreateBiosGuard.exe)
BUILD_BIOSGUARD: FOR_OLD_ROMIMAGE
FOR_OLD_ROMIMAGE:
	$(RM) AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)BiosGuardPrePareBuild$(PATH_SLASH)AutoCreateBiosGuard.exe
	$(RM) AmiModulePkg$(PATH_SLASH)BiosGuard$(PATH_SLASH)BiosGuardPrePareBuild$(PATH_SLASH)AutoCreateBiosGuard.py
endif

#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************
