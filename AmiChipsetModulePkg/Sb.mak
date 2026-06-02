#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

Prepare : $(BUILD_DIR)/SbInc.h $(BUILD_DIR)/SbDxeInitElink.h $(BUILD_DIR)/SbPeiInitElink.h $(BUILD_DIR)/SbPlatformOverride.h

AMI_CSP_LIB_INCLUDE_FILES := $(BUILD_DIR)/SbInc.h \
$(AMI_CSP_LIB_INCLUDE_FILES)

$(BUILD_DIR)/SbInc.h : $(SB_INCLUDE_DIR)/Sb.h $(SB_LIBRARY_INCLUDE_DIR)/SbCspLib.h $(AmiChipsetModulePkg_DIR)/Sb.mak
	$(ECHO) \
"// Don't delete this line$(EOL)\
#include <$(SB_INCLUDE_DIR)/Sb.h>$(EOL)\
#include <$(SB_LIBRARY_INCLUDE_DIR)/SbCspLib.h>$(EOL)\
#include <$(MDEPKG_DIR)/Include/Library/PciLib.h>$(EOL)\
// Don't delete this line$(EOL)"\
> $@
$(BUILD_DIR)/SbDxeInitElink.h : $(BUILD_DIR)/Token.mak
	$(ECHO) \
"#ifndef __SB_DXE_INIT_ELINK__ $(EOL)\
#define __SB_DXE_INIT_ELINK__ $(EOL)\
#define OEM_SPI_VSCC_TABLE $(OEM_SPI_VSCC_TABLE)$(EOL)\
#define SAVE_RESTORE_CALLBACK_LIST $(SbTimerSaveRestoreRegistersCallbacks)$(EOL)\
#endif // End of __SB_DXE_INIT_ELINK__ $(EOL)"\
> $@

$(BUILD_DIR)/SbPeiInitElink.h : $(BUILD_DIR)/Token.h
	$(ECHO) \
"#ifndef __SB_PEI_INIT_ELINK__ $(EOL)\
#define __SB_PEI_INIT_ELINK__ $(EOL)\
#define OEM_HDA_VERB_TABLE_CONTENT $(OEM_HDA_VERB_TABLE_CONTENT)$(EOL)\
#define OEM_HDA_VERB_TABLE $(OEM_HDA_VERB_TABLE)$(EOL)\
#define SB_OEM_ADJUST_GPIO_LIST $(SB_OEM_ADJUST_GPIO_LIST) $(EOL)\
#endif // End of __SB_PEI_INIT_ELINK__ $(EOL)"\
> $@

$(BUILD_DIR)/SbPlatformOverride.h : $(BUILD_DIR)/Token.mak
	$(ECHO) \
"#ifndef __SB_PLATFORM_OVERRIDE__ $(EOL)\
#define __SB_PLATFORM_OVERRIDE__ $(EOL)\
#define PLATFORM_OVERRIDE_GUIDS_FOR_SB $(PlatformOverrideGuidsforSb)$(EOL)\
#endif // End of __SB_PLATFORM_OVERRIDE__ $(EOL)"\
> $@

