#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

Prepare: SaveRestoreFspConfig

all: FinishRebuildFsp

FSP_BINARY_PLATFORM_NAME := $(PLATFORM_NAME)

.PHONY : SaveRestoreFspConfig FinishRebuildFsp

ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
SaveRestoreFspConfig:
ifeq ($(AMI_FSP_BIN_SUPPORT), 1)
	attrib -r $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl
	$(CP) /b /y $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl
	@$(ECHO)		
	@$(ECHO) !!!!!!!!!!!!! Building FSP Binary !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Building FSP Binary !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Building FSP Binary !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO)	
else
	$(CP) /b /y $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl
	$(RM) $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl
endif

FinishRebuildFsp:
ifeq ($(AMI_FSP_BIN_SUPPORT), 1)
	$(CP) /b /y $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl+$(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.xdl $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl
	@$(ECHO)		
	@$(ECHO) !!!!!!!!!!!!! Go to build FSP Wrapper !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Go to build FSP Wrapper !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Go to build FSP Wrapper !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!		
	@$(ECHO)

ifeq ($(SOURCE_LEVEL_DEBUGGER_AMI_FSP_BIN_SUPPORT), 1)
	@if exist  $(AMI_FSP_BIN_BUILD_TEMP_DIR) $(RMDIR) $(AMI_FSP_BIN_BUILD_TEMP_DIR)
	$(MKDIR) $(AMI_FSP_BIN_BUILD_TEMP_DIR)
	move $(BUILD_DIR)$(PATH_SLASH)$(FSP_BINARY_PLATFORM_NAME) $(AMI_FSP_BIN_BUILD_TEMP_DIR)
endif
	$(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.bat
ifeq ($(SOURCE_LEVEL_DEBUGGER_AMI_FSP_BIN_SUPPORT), 1)	
	move $(AMI_FSP_BIN_BUILD_TEMP_DIR)$(PATH_SLASH)$(FSP_BINARY_PLATFORM_NAME) $(BUILD_DIR)
	$(RMDIR) $(AMI_FSP_BIN_BUILD_TEMP_DIR)
endif
endif	

else
SaveRestoreFspConfig:
ifeq ($(AMI_FSP_BIN_SUPPORT), 1)
	chmod +w $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl
	$(CP) $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl
	@$(ECHO)		
	@$(ECHO) !!!!!!!!!!!!! Building FSP Binary !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Building FSP Binary !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Building FSP Binary !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO)	
else
	$(CP) $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl
	$(RM) $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl
endif

FinishRebuildFsp:
ifeq ($(AMI_FSP_BIN_SUPPORT), 1)
	cat $(REBUILD_FSP_DIR)$(PATH_SLASH)RebuildO.sdl $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.xdl > $(REBUILD_FSP_DIR)$(PATH_SLASH)Rebuild.sdl
	@$(ECHO)		
	@$(ECHO) !!!!!!!!!!!!! Go to build FSP Wrapper !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Go to build FSP Wrapper !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	@$(ECHO) !!!!!!!!!!!!! Go to build FSP Wrapper !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!		
	@$(ECHO)	
	make rebuild
endif	

endif #ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))

