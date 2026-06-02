#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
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
# $Header:  $
#
# $Revision:  $
#
# $Date:  $
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:  Whea.mak
#
# Description:
#  Make file for Whea Module
#
#<AMI_FHDR_END>
#**********************************************************************

Prepare : $(BUILD_DIR)/InitWheaNmiHook.h

$(BUILD_DIR)/InitWheaNmiHook.h : $(WHEA_DIR)/Whea.mak
	$(ECHO) \
"// Don't delete this line$(EOL)\
typedef EFI_STATUS (INIT_WHEA_NMI_HOOK)(VOID);$(EOL)\
 extern INIT_WHEA_NMI_HOOK $(INIT_WHEA_NMI_HOOK) EndOfWheaNmiHookList;$(EOL)\
 #define INIT_WHEA_NMI_HOOK_LIST $(INIT_WHEA_NMI_HOOK)$(EOL)\
// Don't delete this line$(EOL)"\
> $(BUILD_DIR)/InitWheaNmiHook.h

#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************
