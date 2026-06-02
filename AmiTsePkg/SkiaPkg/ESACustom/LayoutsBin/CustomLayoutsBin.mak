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
# $Header: 
#
# $Revision: 
#
# $Date:
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	CustomLayoutsBin.mak
#
# Description:
#
#<AMI_FHDR_END>
#**********************************************************************
Prepare: $(BUILD_DIR)/CustomESAElinks1.h

$(BUILD_DIR)/CustomESAElinks1.h:
	$(ECHO) \
"#define ESA_HII_CONTROL_LABEL_FOR_MAIN_PAGE_MAP $(ESA_HII_CONTROL_LABEL_FOR_MAIN_PAGE_MAP)$(EOL)\
#define ESA_HII_CONTROL_VALUE_FOR_MAIN_PAGE_MAP $(ESA_HII_CONTROL_VALUE_FOR_MAIN_PAGE_MAP)$(EOL)\
#define MSGBOX_CALLBACK_TYPE_USE_QUESTION_MARK_LIST $(MSGBOX_CALLBACK_TYPE_USE_QUESTION_MARK_LIST)$(EOL)"\
>$(BUILD_DIR)/CustomESAElinks1.h
