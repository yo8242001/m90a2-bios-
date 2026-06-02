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
# $Header: LenovoPkg\Universal\SwSmi\BiosSwSmi/534D0040.mak $
#
# $Revision: $
#
# $Date: $
#*************************************************************************
#<AMI_FHDR_START>
#
# Name:	534D0040.mak
#
# Description:	Make file 
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : $(BUILD_DIR)/SwSmi534D0040.inf

#----------------------------------------------------------------------------
#           Create 534D0040 module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/SwSmi534D0040.inf : $(BUILD_DIR)/token.h $(SWSMI_534D0040_DIR)/SwSmi534D0040.mak 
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
  BASE_NAME                      = SwSmi534D0040$(EOL)\
  FILE_GUID                      = B6E17DD5-5CA0-4e3a-858C-A14345AE0B83$(EOL)\
  MODULE_TYPE                    = DXE_SMM_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  ENTRY_POINT                    = BiosSwSmi534D0040EntryPoint$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D0040_SOURCES)))$(EOL)\
  ../$(BiosSwSmi_DIR)/BiosSwSmiCommon.c$(EOL)\
  ../$(BiosSwSmi_DIR)/BiosSwSmiCommon.h$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/SwSmi534D0040.c$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/SetupLoadDefault.c$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/StoreRestoreSetup.c$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/ComputeandUpdateNvRamCheckSum.c$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/SwSmi534D0040.h$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/ChangeBootSequence.c$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/ChangeValueofSetupItems.c$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/HdpEraseUnitAppSmi.c$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D0040/SwSmi534D0040.c$(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  AmiDxeLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  OEMEMLib$(EOL)\
  LEMBSPLib$(EOL)\
  LEMCSPLib$(EOL)\
  LnvOemSwSmiLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D0040_LIBRARIES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gEfiSmmBase2ProtocolGuid$(EOL)\
  gEfiOemSwSmiDispatchProtocolGuid$(EOL)\
  gLemPasswordSmmStoreProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D0040_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  gLenovoGlobalVariableGuid$(EOL)\
  gAmiTseSetupVarGuid$(EOL)\
  gExBootManagerGuid$(EOL)\
  gEfiGlobalVariableGuid$(EOL)\
  gLenovoGlobalSmiFlashSaveVarGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D0040_GUIDS))$(EOL)\
  $(EOL)\
[Packages] $(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  LenovoPkg/LenovoPkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  AmiNetworkPkg/AmiNetworkPkg.dec$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  AmiTsePkg/AmiTsePrivatePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D0040_PACKAGES))$(EOL)\
  $(EOL)\
[Depex.common.DXE_SMM_DRIVER]$(EOL)\
  gEfiSmmBase2ProtocolGuid AND$(EOL)\
  gEfiOemSwSmiDispatchProtocolGuid$(EOL)\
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
> $(BUILD_DIR)/SwSmi534D0040.inf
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