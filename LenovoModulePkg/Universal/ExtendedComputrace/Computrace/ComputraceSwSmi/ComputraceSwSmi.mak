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

Prepare : $(BUILD_DIR)/ComputraceSwSmi.inf

#----------------------------------------------------------------------------
#           Create 534D0040 module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/ComputraceSwSmi.inf : $(BUILD_DIR)/token.h $(COMPUTRACE_SWSMI_DIR)/ComputraceSwSmi.mak 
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
  BASE_NAME                      = CptSwSmi$(EOL)\
  FILE_GUID                      = 75189FA6-7BCF-4f4f-81BD-A4F1C3BEA95A$(EOL)\
  MODULE_TYPE                    = DXE_SMM_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  ENTRY_POINT                    = CptSwSmi_EntryPoint$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(COMPUTRACE_SWSMI_SOURCES)))$(EOL)\
  ../$(COMPUTRACE_SWSMI_DIR)/ComputraceSwSmi.c$(EOL)\
  ../$(COMPUTRACE_SWSMI_DIR)/ComputraceSwSmi.h$(EOL)\
[Packages] $(EOL)\
  AmiCompatibilityPkg\AmiCompatibilityPkg.dec$(EOL)\
  MdePkg\MdePkg.dec$(EOL)\
  LenovoPkg\LenovoPkg.dec$(EOL)\
  IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
  $(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  AmiDxeLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  OEMEMLib$(EOL)\
  AmiBufferValidationLib$(EOL)\
  LEMComputraceLib$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gEfiOemSwSmiDispatchProtocolGuid$(EOL)\
  gAssetIDSmmProtocolGuid$(EOL)\
  gEfiLenovoPasswordEncodeSmmProtocolGuid$(EOL)\
  gRomHoleReplacementSmmProtocolGuid$(EOL)\
  gLemPasswordSmmStoreProtocolGuid$(EOL)\
  gLEMComputraceSmmProtocolGuid$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  gAmiTseSetupVarGuid$(EOL)\
  gLenovoGlobalVariableGuid$(EOL)\
  $(EOL)\
[Depex.common.DXE_SMM_DRIVER]$(EOL)\
  gEfiOemSwSmiDispatchProtocolGuid AND$(EOL)\
  gAssetIDSmmProtocolGuid$(EOL)\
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
> $(BUILD_DIR)/ComputraceSwSmi.inf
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