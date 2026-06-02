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
# $Header: LenovoPkg\Universal\ErrorMessage\ErrorMessage.mak $
#
# $Revision: $
#
# $Date: $
#*************************************************************************
#<AMI_FHDR_START>
#
# Name:	ErrorMessage
#
# Description:	Make file 
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : $(BUILD_DIR)/ErrorMessage.inf $(BUILD_DIR)/ErrorMessage.h

$(BUILD_DIR)/ErrorMessage.h :  $(BUILD_DIR)/token.mak
	$(ECHO) \
"#define PROGRAM_ERROR_MESSAGE_FUNCTIONS_CALLBACK $(PROGRAM_ERROR_MESSAGE_FUNCTIONS) $(EOL)"\
 > $(BUILD_DIR)/ErrorMessage.h

#----------------------------------------------------------------------------
#           Create ErrorMessage module inf file
#----------------------------------------------------------------------------
$(BUILD_DIR)/ErrorMessage.inf : $(BUILD_DIR)/token.h $(ERROR_MESSAGE_DIR)/ErrorMessage.mak 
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
  BASE_NAME                      = ErrorMessage$(EOL)\
  FILE_GUID                      = 3FEDD4A3-8112-4534-8DB2-E886EB35075E$(EOL)\
  MODULE_TYPE                    = DXE_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  ENTRY_POINT                    = ErrorMessageEntry$(EOL)\
  UEFI_HII_RESOURCE_SECTION 		 = TRUE$(EOL)\
$(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
#$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(ERROR_MESSAGE_SOURCES)))$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/ErrorMessage.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/MicrocodeErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/ManufactureErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/ChassisErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/ATAConfigErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/KBDiskErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/FanErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/StuckKeyErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/MemorySizeErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/SysPwdRetryErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/SysAssetIdErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/SysBootOrderErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/UnauthorBIOSUpdateErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/SetupDataChecksumErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/UnauthorSecDataChangeErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/UnauthorBIOSUpdateSetFlag.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/CheckFingerPrintError.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/TpmErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/OtherErrorLog.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/WLNErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/OpROMNoSpaceErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/PciBusOutofResourcesErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/PSUOverloadErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/DustFilterErr.c$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/ErrorMessageStr.uni$(EOL)\
  ../$(ERROR_MESSAGE_DIR)/PostErrorCollect.c$(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  AmiDxeLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  LEMCSPLib$(EOL)\
  OEMEMLib$(EOL)\
  LnvBeepLib$(EOL)\
  LnvSmbiosLib$(EOL)\
  LEMBoardIdsLib$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ERROR_MESSAGE_LIBRARIES))$(EOL)\
  $(EOL)\
[Protocols]$(EOL)\
  gEfiDiskInfoProtocolGuid$(EOL)\
  gEfiUsbProtocolGuid$(EOL)\
  gEfiHiiStringProtocolGuid$(EOL)\
  gEfiHiiDatabaseProtocolGuid$(EOL)\
  gEfiSimpleTextInProtocolGuid$(EOL)\
  gEfiLEMDiskRelatedProtocolGuid$(EOL)\
  gEfiLEMSataPortOverrideProtocolGuid$(EOL)\
  gEfiLEMSataPortOverride2ProtocolGuid$(EOL)\
  gEfiDevicePathProtocolGuid$(EOL)\
  gEfiLEMPostFlagProtocolGuid$(EOL)\
  gAssetIDProtocolGuid$(EOL)\
  gLEMDeviceInfoProtocolGuid$(EOL)\
  gAmiSmbiosProtocolGuid$(EOL)\
  gEfiNvmExpressPassThruProtocolGuid$(EOL)\
  gEfiLEMDiskRelated2ProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ERROR_MESSAGE_PROTOCOLS))$(EOL)\
  $(EOL)\
[Guids]$(EOL)\
  gLenovoGlobalVariableGuid$(EOL)\
  gLemTseSetupSaveAndResetEventGuid$(EOL)\
  gLEMPostErrorDetectGuid$(EOL)\
  gEfiManufactureModeVarGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ERROR_MESSAGE_GUIDS))$(EOL)\
  $(EOL)\
[Packages] $(EOL)\
  IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  LenovoPkg/LenovoPkg.dec$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  AmiTsePkg/AmiTsePrivatePkg.dec$(EOL)\
  AmiModulePkg/AmiModulePkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ERROR_MESSAGE_PACKAGES))$(EOL)\
  $(EOL)\
[Depex.common.DXE_DRIVER]$(EOL)\
  gAmiConInStartedProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ERROR_MESSAGE_DEPEX))$(EOL)\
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
> $(BUILD_DIR)/ErrorMessage.inf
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