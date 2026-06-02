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
#<AMI_FHDR_START>
#
# Name:	LEMDeviceInfoProtocol.mak
#
# Description:	Make file 
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : $(BUILD_DIR)/LEMDeviceInfoProtocol.inf

#----------------------------------------------------------------------------
#           Create LEMDeviceInfoProtocol module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/LEMDeviceInfoProtocol.inf : $(BUILD_DIR)/token.h $(LEM_DEVICE_INFO_PROTOCOL_DIR)/LEMDeviceInfoProtocol.mak 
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
  BASE_NAME                      = LEMDeviceInfoProtocol$(EOL)\
  FILE_GUID                      = CCB16BA4-B0D5-401a-B047-E091B1C6467B$(EOL)\
  MODULE_TYPE                    = DXE_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  ENTRY_POINT                    = LEMDeviceInfoProtocolEntry$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(LEMDeviceInfoProtocol_SOURCES)))$(EOL)\
  ../$(LEM_DEVICE_INFO_PROTOCOL_DIR)/LEMDeviceInfoProtocol.c$(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  AmiDxeLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LEMDeviceInfoProtocol_LIBRARIES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gLEMDeviceInfoProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LEMDeviceInfoProtocol_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  gLenovoGlobalVariableGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LEMDeviceInfoProtocol_GUIDS))$(EOL)\
  $(EOL)\
[Packages] $(EOL)\
  AmiCompatibilityPkg\AmiCompatibilityPkg.dec$(EOL)\
  MdePkg\MdePkg.dec$(EOL)\
  LenovoPkg\LenovoPkg.dec$(EOL)\
  AmiModulePkg\AmiModulePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LEMDeviceInfoProtocol_PACKAGES))$(EOL)\
  $(EOL)\
[Depex.common.DXE_DRIVER]$(EOL)\
  TRUE$(EOL)\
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
> $(BUILD_DIR)/LEMDeviceInfoProtocol.inf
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