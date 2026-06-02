#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

SETUP_DEFINITIONS := $(foreach DIR, $(notdir $(filter %.vfi %.hfr, $(subst \,/,$(SETUP_DEFINITIONS)))), $(BUILD_DIR)/$(DIR)) $(filter-out %.vfi %.hfr,$(subst \,/,$(SETUP_DEFINITIONS)))
# Let Main.hfr to the latest for Setup Main menu.
SETUP_DEFINITIONS := $(filter-out %Main.hfr,$(SETUP_DEFINITIONS)) $(filter %Main.hfr,$(SETUP_DEFINITIONS))

AMI_LIST_OF_VfI:=$(foreach DIR, $(notdir $(filter %.vfi %.hfr, $(subst \,/,$(SETUP_DEFINITIONS)))), $(BUILD_DIR)$(PATH_SLASH)$(DIR))
AMI_LIST_OF_PreVfI:=$(foreach DIR, $(notdir $(filter %.vfi %.hfr, $(subst \,/,$(SETUP_DEFINITIONS)))), $(VFR_PREPARSER_RCSETUP)$(PATH_SLASH)$(DIR))
AMI_LIST_OF_VfI2:=$(foreach DIR, $(notdir $(filter %.vfi %.hfr, $(subst \,/,$(SETUP_DEFINITIONS)))), $(RC_SETUP_DIR)$(PATH_SLASH)$(DIR))

ifneq ($(DSC_SIPKG_FEATURE_BUILD_OPTIONS),"")
### Set SiPkg Build Option Arguments ###
export DSC_SIPKG_FEATURE_BUILD_OPTIONS
endif

ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
VFR_PARSER_TOOL_PATH=$(VFR_PARSER)$(PATH_SLASH)Win
VFR_PRE_PARSER_TOOL=VfrPreprocessor.exe
VFR_OS_COMPILER="$(CCX64DIR)"\cl.exe /nologo /EP /TC /FIToken.h
VFR_PARSER_TOOL=VfrParser.exe
VFR_DIR_CP=$(CP)
VFR_WRITE_ACCESS=attrib -r
else
VFR_PARSER_TOOL_PATH=$(VFR_PARSER)$(PATH_SLASH)Linux
VFR_PRE_PARSER_TOOL=VfrPreprocessor
VFR_OS_COMPILER=-gcc -x c -E -P -include $(VFR_PREPARSER_RCSETUP)$(PATH_SLASH)Token.h
VFR_PARSER_TOOL=VfrParser
VFR_DIR_CP=$(CP) -r
VFR_WRITE_ACCESS=chmod ugo+w -R
endif

Prepare: $(AMI_LIST_OF_PreVfI) $(AMI_LIST_OF_VfI)

define ProcessVfrPreParser

	$(VFR_PARSER_TOOL_PATH)$(PATH_SLASH)$(VFR_PRE_PARSER_TOOL) $(VFR_RULE_FILE) $(1)
	$(VFR_OS_COMPILER) $(VFR_BUILD_OPTIONS) $(DSC_SIPKG_FEATURE_BUILD_OPTIONS) $(subst .hfr,.hfrtg,$(1)) > $(subst .hfr,.iii,$(1))
	$(VFR_PARSER_TOOL_PATH)$(PATH_SLASH)$(VFR_PRE_PARSER_TOOL) -D $(subst .hfr,.iii,$(1))
endef

define ProcessVfrParser

	$(VFR_PARSER_TOOL_PATH)$(PATH_SLASH)$(VFR_PARSER_TOOL) $(1) -o$(BUILD_DIR)$(PATH_SLASH) -i$(2) -c
endef

$(AMI_LIST_OF_PreVfI): $(AMI_LIST_OF_VfI2) $(BUILD_DIR)/Token.h $(VFR_PARSER)/VfrParser.mak
ifneq ($(BUILD_OS), $(BUILD_OS_LINUX))
	if not exist $(VFR_PREPARSER_RCSETUP) $(MKDIR) $(VFR_PREPARSER_RCSETUP)
else
	if [ ! -f "$(VFR_PREPARSER_RCSETUP)" ]; then $(MKDIR) $(VFR_PREPARSER_RCSETUP); fi
endif
	$(VFR_DIR_CP) $(RC_SETUP_DIR)$(PATH_SLASH)* $(VFR_PREPARSER_RCSETUP)$(PATH_SLASH)
	$(CP) $(BUILD_DIR)$(PATH_SLASH)Token.h $(VFR_PREPARSER_RCSETUP)$(PATH_SLASH)
	$(VFR_WRITE_ACCESS) $(VFR_PREPARSER_RCSETUP)$(PATH_SLASH)
ifneq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
	chmod +x $(VFR_PARSER_TOOL_PATH)$(PATH_SLASH)$(VFR_PRE_PARSER_TOOL)
endif
	$(foreach DIR, $(notdir $(filter %.vfi %.hfr, $(subst \,/,$(SETUP_DEFINITIONS)))), $(call ProcessVfrPreParser, $(VFR_PREPARSER_RCSETUP)$(PATH_SLASH)$(DIR)))

$(AMI_LIST_OF_VfI): $(AMI_LIST_OF_PreVfI)
	$(ECHO) $(VFR_FILES_OF_READY_TOTRANSLATE_LIST) > $(BUILD_DIR)$(PATH_SLASH)FileMapping.txt 
ifneq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
	chmod +x $(VFR_PARSER_TOOL_PATH)$(PATH_SLASH)$(VFR_PARSER_TOOL)
endif
	$(foreach DIR, $(notdir $(filter %.vfi %.hfr, $(subst \,/,$(SETUP_DEFINITIONS)))), $(call ProcessVfrParser,$(VFR_PREPARSER_RCSETUP)$(PATH_SLASH)$(DIR),$(BUILD_DIR)$(PATH_SLASH)FileMapping.txt))

