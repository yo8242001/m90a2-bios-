#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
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
#<AMI_FHDR_START>
#
# Name:	
#
# Description:	Make file 
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : $(BUILD_DIR)/SetupLoadDefault.inf

#----------------------------------------------------------------------------
#           Create SetupLoadDefault module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/SetupLoadDefault.inf : $(BUILD_DIR)/token.h $(SETUP_LOAD_DEFAULT_DIR)/SetupLoadDefault.mak 
	$(ECHO)  \
" #**********************************************************************$(EOL)\
#**********************************************************************$(EOL)\
#**                                                                  **$(EOL)\
#**        (C)Copyright 1985-2012, American Megatrends, Inc.         **$(EOL)\
#**                                                                  **$(EOL)\
#**                       All Rights Reserved.                       **$(EOL)\
#**                                                                  **$(EOL)\
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **$(EOL)\
#**                                                                  **$(EOL)\
#**                       Phone: (770)-246-8600                      **$(EOL)\
#**                                                                  **$(EOL)\
#**********************************************************************$(EOL)\
#**********************************************************************$(EOL)\
$(EOL)\
$(EOL)\
 [Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = SetupLoadDefault$(EOL)\
  FILE_GUID                      = A46D9EE7-C6B4-42c0-8378-6E4BDC50406B$(EOL)\
  MODULE_TYPE                    = DXE_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  ENTRY_POINT                    = SetupLoadDefaultEntryPoint$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  ../$(SETUP_LOAD_DEFAULT_DIR)/SetupLoadDefault.c$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(SETUP_LOAD_DEFAULT_SOURCES)))$(EOL)\
$(EOL)\
[Packages] $(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  LenovoPkg/LenovoPkg.dec$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  AmiTsePkg/AmiTsePrivatePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SETUP_LOAD_DEFAULT_PACKAGES))$(EOL)\
  $(EOL)\
[LibraryClasses]$(EOL)\
  AmiDxeLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  LEMPostFlagLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SETUP_LOAD_DEFAULT_LIBRARIES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gEfiResetArchProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SETUP_LOAD_DEFAULT_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  gLenovoGlobalVariableGuid$(EOL)\
  gExBootManagerGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SETUP_LOAD_DEFAULT_GUIDS))$(EOL)\
  $(EOL)\
[Depex.common.DXE_DRIVER]$(EOL)\
  gEfiVariableArchProtocolGuid  AND$(EOL)\
  gEfiVariableWriteArchProtocolGuid  AND$(EOL)\
  gEfiResetArchProtocolGuid$(EOL)\
$(EOL)\
#**********************************************************************$(EOL)\
#**********************************************************************$(EOL)\
#**                                                                  **$(EOL)\
#**        (C)Copyright 1985-2012, American Megatrends, Inc.         **$(EOL)\
#**                                                                  **$(EOL)\
#**                       All Rights Reserved.                       **$(EOL)\
#**                                                                  **$(EOL)\
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **$(EOL)\
#**                                                                  **$(EOL)\
#**                       Phone: (770)-246-8600                      **$(EOL)\
#**                                                                  **$(EOL)\
#**********************************************************************$(EOL)\
#**********************************************************************$(EOL)"\
  $(EOL)\
> $(BUILD_DIR)/SetupLoadDefault.inf
#*************************************************************************
#*************************************************************************
#**                                                                     **
#**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
#**                                                                     **
#**                       All Rights Reserved.                          **
#**                                                                     **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
#**                                                                     **
#**                       Phone: (770)-246-8600                         **
#**                                                                     **
#*************************************************************************
#*************************************************************************