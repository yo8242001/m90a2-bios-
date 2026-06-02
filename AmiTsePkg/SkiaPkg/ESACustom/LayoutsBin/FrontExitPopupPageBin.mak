#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**              5555 Oak brook Pkwy, Norcorss, GA 30093             **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

#**********************************************************************

#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	FrontExitPopupPageBin.mak
#
# Description:	Front exit popup page module makefile for Aptio.
#
#<AMI_FHDR_END>
#**********************************************************************
define \n


endef
Prepare :	$(BUILD_DIR)/FrontExitPopupPageElinks.h

$(BUILD_DIR)/FrontExitPopupPageElinks.h :
	$(ECHO) \
"#define FRONT_EXIT_POPUPPAGE_NODE_LIST $(FRONT_EXIT_POPUPPAGE_NODE_LIST)$(EOL)"\
>$(BUILD_DIR)/FrontExitPopupPageElinks.h

#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**             5555 Oakbrook Pkwy, Norcross, Georgia 30093          **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************
