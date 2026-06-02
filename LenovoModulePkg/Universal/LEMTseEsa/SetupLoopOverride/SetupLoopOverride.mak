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
# $Header: \LenovoPkg\Protocol\SetupLoopOverride\SetupLoopOverride.mak 14  2012/12/4 11:00:11 lucifer $
#
# $Revision: 14 $
#
# $Date: 12/05/11 1:48p $
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	SetupLoopOverride.mak
#
# Description:	
#
#<AMI_FHDR_END>
#**********************************************************************
Prepare : $(BUILD_DIR)\SetupLoopOverrideHook.h

$(BUILD_DIR)\SetupLoopOverrideHook.h : $(SETUPLOOP_OVERRIDE_DIR)\SetupLoopOverride.mak
	@$(ECHO) \
"$(EOL)\
#define LEM_PRE_SETUPLOOP_ELIST $(LenovoPreSetupLoopHook)$(EOL)\
" > $(BUILD_DIR)\SetupLoopOverrideHook.h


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