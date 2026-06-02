#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

Prepare: \
$(BUILD_DIR)/BiosBackupMap.bat

$(BUILD_DIR)/BiosBackupMap.bat: $(BUILD_DIR)/Token.mak
	$(ECHO) "$(BUILD_BIOS_BACKUP_MAP_SET)" > $@
	call $@

