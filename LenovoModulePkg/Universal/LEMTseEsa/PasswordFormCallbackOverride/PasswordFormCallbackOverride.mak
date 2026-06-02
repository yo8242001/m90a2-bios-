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
# $Header:\LenovoPkg\Protocol\PasswordFormCallbackOverride\PasswordFormCallbackOverride.mak 14  2012/12/4 11:00:11 lucifer $
#
# $Revision: 14 $
#
# $Date: 12/05/11 1:48p $
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	PasswordFormCallbackOverride.mak
#
# Description:	
#
#<AMI_FHDR_END>
#**********************************************************************
Prepare : $(BUILD_DIR)\PasswordFormCallbackOverrideHook.h

$(BUILD_DIR)\PasswordFormCallbackOverrideHook.h : $(PASSWORD_FORM_CALLBACK_OVERRIDE_DIR)\PasswordFormCallbackOverride.mak
	@$(ECHO) \
"$(EOL)\
#define PASSWORD_FORM_CALLBACK_ELIST $(PasswordFormCallbackHook)$(EOL)\
" > $(BUILD_DIR)\PasswordFormCallbackOverrideHook.h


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