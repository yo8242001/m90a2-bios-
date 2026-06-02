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
#
#**********************************************************************
# $Header:$
#
# $Revision: 01 $
#
# $Depend: GenrricSetupDataScript.txt 01 $
#
# $Date: 2016/05/30 $
#**********************************************************************
# Revision History
# ----------------
# $Log: $
# 
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	GenericSetupDataScript.mak
#
# Description: The script parse SETUP_DATA Struct and then make is read
#              easily. it should work with GenericSetupDataScript.txt
#
# Assumption: SETUP_DATA begin with { and end with }. the first struct of
#             Setup.Types file is SETUP_DATA.
#
#<AMI_FHDR_END>
#**********************************************************************

include  $(WORKSPACE)\Build\Token.mak

ifeq ($(DEBUG_MODE), 1)
 TARGET	= DEBUG
else
 TARGET	= RELEASE
endif	#ifeq ($(DEBUG_MODE), 1)

SETUPCC := $(WORKSPACE)\$(SETUPCC)
KS_SETUP_DATA_FILE := $(WORKSPACE)\$(KS_SETUP_DATA_FILE)
LAST_OEM_SETUP_DATA_FILE := $(WORKSPACE)\$(LAST_OEM_SETUP_DATA_FILE)
LAST_NVRAM_BIN_FILE := $(WORKSPACE)\$(LAST_NVRAM_BIN_FILE)
OUTPUT_DIRECTORY := $(WORKSPACE)\$(subst /,\,$(OUTPUT_DIRECTORY))
CRB_SETUP_DATA := $(OUTPUT_DIRECTORY)\$(TARGET)_$(TOOL_CHAIN_TAG)\X64\Build\Setup\OUTPUT\AmiCompatibilityPkg\Setup\Setup.Types
LEN_SETUP_SCRIPT := $(WORKSPACE)\$(Lenovo_Module_PKG_DIR)\Generic\SetupData\GenericSetupDataScript.txt

SetupDataPrepare : BUILD_SETUP_DATA COMPARE_SETUP_DATA #COMPARE_NVRAM_SETUP

#**********************************************************************
# Generate SETUP_DATA layout
#**********************************************************************
BUILD_SETUP_DATA :
	gawk -f $(LEN_SETUP_SCRIPT) $(CRB_SETUP_DATA)> $(KS_SETUP_DATA_FILE)

#**********************************************************************
# Compare SETUP_DATA structure
#**********************************************************************
COMPARE_SETUP_DATA :
ifeq ($(FIXED_SETUP_DATA_SUPPORT), 0)		
	@if exist $(LAST_OEM_SETUP_DATA_FILE)	DEL $(LAST_OEM_SETUP_DATA_FILE)
else		
	@if exist $(LAST_OEM_SETUP_DATA_FILE)   $(SETUPCC) 3 $(KS_SETUP_DATA_FILE) $(LAST_OEM_SETUP_DATA_FILE) $(ONLY_COMPARE_OLD_SETUP)
	@if not exist $(LAST_OEM_SETUP_DATA_FILE)	@copy /y $(KS_SETUP_DATA_FILE) $(LAST_OEM_SETUP_DATA_FILE)
endif
         
#**********************************************************************
# Compare NVRAM BIN
#**********************************************************************
COMPARE_NVRAM_SETUP :
ifeq ($(FIXED_SETUP_DATA_SUPPORT), 0)
	@if exist ($(LAST_NVRAM_BIN_FILE))    DEL $(LAST_NVRAM_BIN_FILE)
else
	@if exist ($(LAST_NVRAM_BIN_FILE))    $(SETUPCC) 4 $(OUTPUT_DIRECTORY)\NVRAM.bin $(LAST_NVRAM_BIN_FILE)
	@if not exist $(LAST_NVRAM_BIN_FILE)    @copy /y $(OUTPUT_DIRECTORY)\NVRAM.bin $(LAST_NVRAM_BIN_FILE)
endif

##################################################################
#FIXED_SUPPORT?    LAST_EXIST?    COPY?    DEL?    COMPARE?
#    0                0             O       O         O
#    0                1             O       Y         O
#    1                0             Y       O         O
#    1                1             O       O         Y
##################################################################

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