#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************

Prepare : $(BUILD_DIR)/EzFmpUpdElinks.h EzFmpUpdInfFile $(BUILD_DIR)/EzFmpUpdSdDummyFile.sd

$(BUILD_DIR)/EzFmpUpdElinks.h : $(BUILD_DIR)/Token.mak
	$(ECHO) \
"#if defined(EZ_FMP_FW_UPDATE_SD_COMPILER_ONLY)$(EOL)\
#define EZFMPUPD_OEM_SETUP_SD_DEVICE_TYPES $(EZFMPUPD_OEM_SETUP_SD_DEVICE_TYPES_LIST)$(EOL)\
#endif //defined(EZ_FMP_FW_UPDATE_SD_COMPILER_ONLY)$(EOL)\
">$(BUILD_DIR)/EzFmpUpdElinks.h
	$(ECHO) \
"#if !defined(EZ_FMP_FW_UPDATE_SD_COMPILER_ONLY)$(EOL)\
#ifndef __EZ_FMP_UPD_ELINKS__H__$(EOL)\
#define __EZ_FMP_UPD_ELINKS__H__$(EOL)\
#define EZFMPUPD_OEM_FUNCTIONS $(EZFMPUPD_OEM_FUNCTIONS)$(EOL)\
#define EZFMPUPD_DEVTYPE_FUNCTIONS $(EZFMPUPD_DEVTYPE_FUNCTIONS)$(EOL)\
#define EZFMPUPD_DEVTYPE_FUNCTION_DISP_TBL $(EZFMPUPD_DEVTYPE_FUNCTION_DISP_TBL)$(EOL)\
#define DEF_PROV_FMP_DRV_FILE_NAME L\"$(subst \,\\,$(DEF_PROV_FMP_DRV_FILE_NAME))\"$(EOL)\
#define DEF_PROV_FMP_BIN_FILE_NAME L\"$(subst \,\\,$(DEF_PROV_FMP_BIN_FILE_NAME))\"$(EOL)\
typedef enum {$(EOL)\
    En_EzFmpUpdNone = 0,        // None$(EOL)\
    $(EZ_FMP_ENUM_DEV_TYPE)$(EOL)\
    En_EzFmpUpdDummyEnd$(EOL)\
    } EN_EZ_FMP_DEVICE_TYPE;$(EOL)\
#endif // __EZ_FMP_UPD_ELINKS__H__ $(EOL)\
#endif //!defined(EZ_FMP_FW_UPDATE_SD_COMPILER_ONLY)$(EOL)\
">> $(BUILD_DIR)/EzFmpUpdElinks.h

$(BUILD_DIR)/EzFmpUpdSdDummyFile.sd : $(BUILD_DIR)/EzFmpUpdElinks.h
	$(ECHO) \
"$(EOL)\
#ifdef DECLARE_EZFMPOPT_USING_HII_TOKEN$(EOL)\
#define EZFMPUPD_OEM_SETUP_SD_DUMMY_TOKEN $(EZFMPUPD_OEM_SETUP_SD_DEVICE_TYPES_LIST)$(EOL)\
#endif$(EOL)\
"\
>$(BUILD_DIR)/EzFmpUpdSdDummyFile.sd

EzFmpUpdInfFile : $(BUILD_DIR)/EzFmpFwUpdate.inf

$(BUILD_DIR)/EzFmpFwUpdate.inf : $(BUILD_DIR)/Token.mak
	@$(ECHO) \
"## @file$(EOL)\
#   The [Sources] section for this file is auto-generated from ELINKs:$(EOL)\
##$(EOL)\
$(EOL)\
[Defines]$(EOL)\
  INF_VERSION                    = 0x00010005$(EOL)\
  BASE_NAME                      = EzFmpFwUpdate$(EOL)\
  FILE_GUID                      = 56CD6FEF-9038-49da-8275-1B2F5B9791A9$(EOL)\
  MODULE_TYPE                    = DXE_DRIVER$(EOL)\
  PI_SPECIFICATION_VERSION       = 0x0001000A$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  ENTRY_POINT                    = EzFmpFwUpdateEntryPoint$(EOL)\
$(EOL)\
[Sources]$(EOL)\
  ../$(EzFmpFwUpdate_DIR)/EzFmpFwUpdate.h       $(EOL)\
  ../$(EzFmpFwUpdate_DIR)/EzFmpFwUpdate.c       $(EOL)\
  ../$(EzFmpFwUpdate_DIR)/EzFmpFwUpdateAux.c    $(EOL)\
  ../$(EzFmpFwUpdate_DIR)/EzFmpFwUpdateAux.h    $(EOL)\
  ../$(EzFmpFwUpdate_DIR)/FmpFwUpdAuxFunc.c     $(EOL)\
"> $(BUILD_DIR)/EzFmpFwUpdate.inf
ifneq ($(EzOemDevFmpUpdFiles),"")
	@$(ECHO) \
" $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(EzOemDevFmpUpdFiles)))$(EOL)\
">> $(BUILD_DIR)/EzFmpFwUpdate.inf
endif
	@$(ECHO) \
"$(EOL)\
[Packages]$(EOL)\
  MdePkg/MdePkg.dec                             $(EOL)\
  MdeModulePkg/MdeModulePkg.dec                 $(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec	$(EOL)\
  AmiModulePkg/AmiModulePkg.dec                 $(EOL)\
  AmiTsePkg/AmiTsePkg.dec						$(EOL)\
$(EOL)\
[LibraryClasses]$(EOL)\
  UefiLib					$(EOL)\
  UefiDriverEntryPoint      $(EOL)\
  DevicePathLib             $(EOL)\
  BaseMemoryLib				$(EOL)\
  UefiBootServicesTableLib	$(EOL)\
  UefiRuntimeServicesTableLib	$(EOL)\
  BaseLib					$(EOL)\
  IoLib						$(EOL)\
  HobLib					$(EOL)\
[Protocols]$(EOL)\
  gEfiFirmwareVolume2ProtocolGuid       $(EOL)\
  gEfiSimpleFileSystemProtocolGuid      $(EOL)\
">> $(BUILD_DIR)/EzFmpFwUpdate.inf
	@$(ECHO) \
"$(EOL)\
[Depex]$(EOL)\
  TRUE                      $(EOL)\
">> $(BUILD_DIR)/EzFmpFwUpdate.inf

#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************