#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

Prepare : 

AMI_CSP_LIB_INCLUDE_FILES := $(BUILD_DIR)/NbInc.h \
$(AMI_CSP_LIB_INCLUDE_FILES)

Prepare : $(BUILD_DIR)/NbInc.h $(BUILD_DIR)/NbPlatformOverride.h

$(BUILD_DIR)/NbInc.h: $(NB_INCLUDE_DIR)/Nb.h $(NB_INCLUDE_DIR)/NbSetupData.h $(NB_LIBRARY_INCLUDE_DIR)/NbCspLib.h $(AmiChipsetModulePkg_DIR)/Nb.mak
	$(ECHO) \
"// Don't delete this line$(EOL)\
#include <$(NB_INCLUDE_DIR)/Nb.h>$(EOL)\
#include <$(NB_INCLUDE_DIR)/NbSetupData.h>$(EOL)\
#include <$(NB_LIBRARY_INCLUDE_DIR)/NbCspLib.h>$(EOL)\
// Don't delete this line$(EOL)"\
> $@

$(BUILD_DIR)/NbPlatformOverride.h : $(BUILD_DIR)/Token.mak
	$(ECHO) \
"#ifndef __NB_PLATFORM_OVERRIDE__ $(EOL)\
#define __NB_PLATFORM_OVERRIDE__ $(EOL)\
#define PLATFORM_OVERRIDE_GUIDS_FOR_NB $(PlatformOverrideGuidsforNb)$(EOL)\
#endif // End of __NB_PLATFORM_OVERRIDE__ $(EOL)"\
> $@

