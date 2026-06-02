#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2018, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************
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


#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************