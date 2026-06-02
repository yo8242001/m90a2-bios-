#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************

#*************************************************************************
# $Header: \LenovoPkg\Universal\SetupItemLinkage\SetupItemLinkage.mak $
#
# $Revision: $
#
# $Date: $
#*************************************************************************
#<AMI_FHDR_START>
#
# Name:	SetupItemLinkage.mak
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : $(BUILD_DIR)/SetupItemLinkageInc.h

#----------------------------------------------------------------------------
#           Create SetupItemLinkageInc header file
#----------------------------------------------------------------------------
SETUP_ITEM_LINKAGE_INCLUDE_FILES1 = $(subst \,/,$(subst +,$(space),$(SETUP_ITEM_LINKAGE_INCLUDE_FILES)))

$(BUILD_DIR)/SetupItemLinkageInc.h : $(SETUP_ITEM_LINKAGE_INCLUDE_FILES1)
	$(CAT) $(SETUP_ITEM_LINKAGE_INCLUDE_FILES1) > $(BUILD_DIR)/SetupItemLinkageInc.h

#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************