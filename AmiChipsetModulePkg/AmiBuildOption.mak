#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

.PHONY : SetPackagesPath

Prepare : SetPackagesPath

SetPackagesPath:
ifneq ($(PACKAGES_PATH),"")
### Set PACKAGES_PATH for supporting multiple workspaces ###
ifeq ($(BUILD_OS), $(BUILD_OS_LINUX))
PACKAGES_PATH :=$(subst ;,:,$(PACKAGES_PATH))
endif
export PACKAGES_PATH
endif

