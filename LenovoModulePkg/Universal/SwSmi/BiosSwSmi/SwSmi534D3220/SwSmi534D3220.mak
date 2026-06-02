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
# $Header: LenovoPkg\Universal\SwSmi\BiosSwSmi/534D3220.mak $
#
# $Revision: $
#
# $Date: $
#*************************************************************************
#<AMI_FHDR_START>
#
# Name:	534D3220.mak
#
# Description:	Make file 
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : $(BUILD_DIR)/SwSmi534D3220.inf

#----------------------------------------------------------------------------
#           Create 534D3220 module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/SwSmi534D3220.inf : $(BUILD_DIR)/token.h $(SWSMI_534D3220_DIR)/SwSmi534D3220.mak 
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
  BASE_NAME                      = SwSmi534D3220$(EOL)\
  FILE_GUID                      = F6C5CE3D-2668-402a-952E-270786150DFB$(EOL)\
  MODULE_TYPE                    = DXE_SMM_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  ENTRY_POINT                    = BiosSwSmi534D3220EntryPoint$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D3220_SOURCES)))$(EOL)\
  ../$(BiosSwSmi_DIR)/SwSmi534D3220/SwSmi534D3220.c$(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  AmiDxeLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  OEMEMLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D3220_LIBRARIES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gEfiOemSwSmiDispatchProtocolGuid$(EOL)\
  gLemPasswordSmmStoreProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D3220_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D3220_GUIDS))$(EOL)\
  $(EOL)\
[Packages] $(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  LenovoPkg/LenovoPkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(SWSMI_534D3220_PACKAGES))$(EOL)\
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
> $(BUILD_DIR)/SwSmi534D3220.inf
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