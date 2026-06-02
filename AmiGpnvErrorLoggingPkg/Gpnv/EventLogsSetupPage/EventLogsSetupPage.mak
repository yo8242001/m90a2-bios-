#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

## @file EventLogsSetupPage.mak
#    Make file for EventLogsSetupPage Modular part
##

Prepare : EventLogsSetupFiles

EventLogsSetupFiles : $(BUILD_DIR)/EventLogsAutoId.h $(BUILD_DIR)/EventLogsSetupPageStrTokens.h

$(BUILD_DIR)/EventLogsAutoId.h : $(EventLogsSetupPage_DIR)/EventLogsSetupPage.vfr $(EVENT_LOG_SETUP_DEFINITIONS) $(BUILD_DIR)/Token.mak
	$(VFRID) /s$(GPNV_EVENTLOG_SETUP_LOWEST_AUTOID_NUMBER) /o$(BUILD_DIR)/EventLogsAutoId.h $(EventLogsSetupPage_DIR)/EventLogsSetupPage.vfr $(EVENT_LOG_SETUP_DEFINITIONS)
	@$(ECHO) \
"#ifndef AUTO_ID$(EOL)\
#define AUTO_ID(x) x$(EOL)\
#endif$(EOL)" >> $(BUILD_DIR)/EventLogsAutoId.h

$(BUILD_DIR)/EventLogsSetupPageStrTokens.h : $(EventLogsSetupPage_DIR)/EventLogsSetupPage.mak
	$(ECHO) \
"#include <$(BUILD_DIR)$(PATH_SLASH)$(PLATFORM_NAME)$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)$(DXE_ARCHITECTURE)/Build/EventLogsSetupPage/DEBUG/EventLogsSetupPageStrDefs.h>$(EOL)"\
 >$(BUILD_DIR)/EventLogsSetupPageStrTokens.h
#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************
