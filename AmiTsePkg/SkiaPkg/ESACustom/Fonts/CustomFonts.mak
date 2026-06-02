#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

#**********************************************************************
# $Header: /Alaska/Tools/template.mak 6     1/13/10 2:13p Felixp $
#
# $Revision: 6 $
#
# $Date: 1/13/10 2:13p $
#**********************************************************************
# Revision History
# ----------------
# $Log: /Alaska/Tools/template.mak $
# 
# 6     1/13/10 2:13p Felixp
# 
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	<ComponentName>.mak
#
# Description:	
#
#<AMI_FHDR_END>
#**********************************************************************
BeforeGenFds : ESACustomFont

#ESAFontTool:
#	$(ECHO) "$(EOL).PHONY : ESAFontTool$(EOL)all: ESAFontTool$(EOL)ESAFontTool :$(EOL)$(TAB)\
#	$(foreach EACH_LIST,$(FONT_LIST_NAME),$(CP) $(GLOS_APP_FONTS_DIR)\$(FONT_LIST_DIR)$(EACH_LIST) $(OUTPUT_DIR_PATH_SLASH)\$(notdir $(EACH_LIST))$(EOL)$(TAB))\
#	$(foreach EACH_LIST,$(FONT_LIST_NAME),FontTool  /T $(FONT_TOOL_TMP_FILE)  /TTF  $(ABS_OUTPUT_DIR)\$(notdir $(EACH_LIST)) /O  $(ABS_OUTPUT_DIR)\$(notdir $(EACH_LIST))$(EOL)$(TAB))\
#	$(foreach EACH_LIST,$(FONT_LIST_NAME),$(CP) /y  $(OUTPUT_DIR_PATH_SLASH)\$(notdir $(EACH_LIST)) $(GLOS_APP_FONTS_DIR)$(EOL)$(TAB))">> $(BUILD_DIR)/BeforeGenFds.mak

ESACustomFont :
	$(ECHO) "$(EOL).PHONY : ESACustomFont$(EOL)all: ESACustomFont$(EOL)ESACustomFont :$(EOL)$(TAB)\
	$(foreach EACH_LIST,$(CUSTOM_FONT_LIST),$(CP) $(EACH_LIST) $(OUTPUT_DIR_PATH_SLASH)\$(notdir $(EACH_LIST))$(EOL)$(TAB))\
	$(foreach EACH_LIST,$(CUSTOM_FONT_LIST),FontTool  /T $(FONT_TOOL_TMP_FILE)  /TTF  $(ABS_OUTPUT_DIR)\$(notdir $(EACH_LIST)) /O  $(ABS_OUTPUT_DIR)\$(notdir $(EACH_LIST))$(EOL)$(TAB))\
	$(foreach EACH_LIST,$(CUSTOM_FONT_LIST),$(CP) /y  $(OUTPUT_DIR_PATH_SLASH)\$(notdir $(EACH_LIST)) $(GLOS_APP_FONTS_DIR)$(EOL)$(TAB))">> $(BUILD_DIR)/BeforeGenFds.mak


#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************