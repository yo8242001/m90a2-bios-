#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

.PHONY : DefaultFwUpdateLib
Prepare : DefaultFwUpdateLib

DefaultFwUpdateLib:
ifeq ($(wildcard  $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib), $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib)
	$(RM) $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib
endif
	$(CP) $(FWUPDATE_FILE_PATH)$(PATH_SLASH)FwUpdateEfiLib.lib $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib