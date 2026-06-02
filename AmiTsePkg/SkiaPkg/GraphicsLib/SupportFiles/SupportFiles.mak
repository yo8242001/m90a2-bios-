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
# $Header: /ESA/TSE - ESA Integration/ESA-Binary/EsaBin.mak 2     6/24/13 6:58p Blaines $
#
# $Revision: 2 $
#
# $Date: 6/24/13 6:58p $
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	SupportFiles.mak
#
# Description:	AMI ESA SupportFiles makefile for Aptio.
#
#<AMI_FHDR_END>
#**********************************************************************
ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))

Prepare :  CreateGUIDMappings1 CreateGUIDMappings2

CreateGUIDMappings1 :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define STRINGAIZE(A) #A$(EOL)\
struct _filexref$(EOL)\
{$(EOL)\
	char Filename[80];$(EOL)\
	EFI_GUID ResourceGUID;$(EOL)\
}$(EOL)\
_FILEXREF_ESA[]={$(IMAGE_MAP_ELINK)"\
>$(BUILD_DIR)/GUIDMappings.c

CreateGUIDMappings2 :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"$(IMAGE_MAP_ELINK1);"$(EOL)\
>>$(BUILD_DIR)/GUIDMappings.c

else

Prepare :  CreateGUIDMappings1

CreateGUIDMappings1 :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define STRINGAIZE(A) #A$(EOL)\
struct _filexref$(EOL)\
{$(EOL)\
	char Filename[80];$(EOL)\
	EFI_GUID ResourceGUID;$(EOL)\
}$(EOL)\
_FILEXREF_ESA[]={$(IMAGE_MAP_ELINK)$(IMAGE_MAP_ELINK1);$(EOL)"\
>$(BUILD_DIR)/GUIDMappings.c

endif
	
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
