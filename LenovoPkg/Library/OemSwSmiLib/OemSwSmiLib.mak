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

Prepare : $(BUILD_DIR)/LnvOemSwSmiLib.inf

#----------------------------------------------------------------------------
#           Create LnvOemSwSmiLib module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/LnvOemSwSmiLib.inf : $(BUILD_DIR)/token.h $(LNV_OEM_SWSMI_LIB_DIR)/OemSwSmiLib.mak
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
  BASE_NAME                      = LnvOemSwSmiLib$(EOL)\
  MODULE_TYPE                    = BASE$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  LIBRARY_CLASS                  = LnvOemSwSmiLib | DXE_SMM_DRIVER SMM_CORE$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(LNV_OEM_SWSMI_LIB_SOURCES)))$(EOL)\
  ../$(LNV_OEM_SWSMI_LIB_DIR)/OemSwSmiLib.c$(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  SmmServicesTableLib$(EOL)\
  DebugLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LNV_OEM_SWSMI_LIB_LIBRARIES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LNV_OEM_SWSMI_LIB_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LNV_OEM_SWSMI_LIB_GUIDS))$(EOL)\
  $(EOL)\
[Packages] $(EOL)\
  AmiCompatibilityPkg\AmiCompatibilityPkg.dec$(EOL)\
  MdePkg\MdePkg.dec$(EOL)\
  LenovoPkg\LenovoPkg.dec$(EOL)\
  AmiModulePkg\AmiModulePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(LNV_OEM_SWSMI_LIB_PACKAGES))$(EOL)\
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
> $(BUILD_DIR)/LnvOemSwSmiLib.inf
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