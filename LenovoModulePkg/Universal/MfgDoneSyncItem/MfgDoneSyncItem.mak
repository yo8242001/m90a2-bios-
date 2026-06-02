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
# $Header: LenovoPkg\Universal\MfgDoneSyncItem.mak $
#
# $Revision: $
#
# $Date: $
#*************************************************************************
#<AMI_FHDR_START>
#
# Name:	MfgDoneSyncItem.mak
#
# Description:	Make file 
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : $(BUILD_DIR)/MfgDoneSyncItem.inf

#----------------------------------------------------------------------------
#           Create LEMBIOSLock module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/MfgDoneSyncItem.inf : $(BUILD_DIR)/token.h $(MfgDoneSyncItem_DIR)/MfgDoneSyncItem.mak 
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
  BASE_NAME                      = MfgDoneSyncItem$(EOL)\
  FILE_GUID                      = 1a4d88c8-015e-42c2-9d4a-c4212bd881ac$(EOL)\
  MODULE_TYPE                    = DXE_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  ENTRY_POINT                    = MfgDoneSyncItem_EntryPoint$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(MfgDoneSyncItem_SOURCES)))$(EOL)\
  ../$(MfgDoneSyncItem_DIR)/MfgDoneSyncItem.c$(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  AmiDxeLib$(EOL)\
  LEMBSPLib$(EOL)\
  OEMEMLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(MfgDoneSyncItem_LIBRARIES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gEfiLEMPostFlagProtocolGuid$(EOL)\
  gEfiPciRootBridgeIoProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(MfgDoneSyncItem_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(MfgDoneSyncItem_GUIDS))$(EOL)\
  $(EOL)\
[Packages] $(EOL)\
  MdePkg\MdePkg.dec$(EOL)\
  LenovoPkg\LenovoPkg.dec$(EOL)\
  AmiCompatibilityPkg\AmiCompatibilityPkg.dec$(EOL)\
  AmiModulePkg\AmiModulePkg.dec$(EOL)\
  AmiTsePkg\AmiTsePkg.dec$(EOL)\
  AmiTsePkg/AmiTsePrivatePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(MfgDoneSyncItem_PACKAGES))$(EOL)\
  $(EOL)\
[Depex.common.DXE_DRIVER]$(EOL)\
  gAmiConInStartedProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(MfgDoneSyncItem_DEPEX))$(EOL)\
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
> $(BUILD_DIR)/MfgDoneSyncItem.inf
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