#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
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
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	EsaFull.mak
#
# Description:	EsaFull module makefile for Aptio. Builds EsaFull.efi driver
#
#<AMI_FHDR_END>
#**********************************************************************

ifeq ($(Frontpage_SUPPORT), 1)
Prepare :  $(BUILD_DIR)/ESAElinks1.h $(BUILD_DIR)/ESAElinks2.h $(BUILD_DIR)/ESAElinks3.h $(BUILD_DIR)/ESAElinks4.h $(BUILD_DIR)/ESASetupAttribElinks1.h $(BUILD_DIR)/ESASetupAttribElinks2.h $(BUILD_DIR)/ESASetupAttribElinks3.h $(BUILD_DIR)/ESABBSElinks.h $(BUILD_DIR)/HotKeyElinks.h $(BUILD_DIR)/HotClickElinks.h $(BUILD_DIR)/AMITSEOem.h $(BUILD_DIR)/AMITSEStrTokens.h  $(BUILD_DIR)/PWDElinks.h  $(BUILD_DIR)/PWDElinks1.h $(BUILD_DIR)/DBGElinks.h $(BUILD_DIR)/DBGElinks1.h $(BUILD_DIR)/DBGElinks2.h $(BUILD_DIR)/MsgBoxElinks.h $(BUILD_DIR)/BootPathElinks.h $(BUILD_DIR)/BootOptionNodeAttribElinks.h $(BUILD_DIR)/FrontPageElinks.h $(BUILD_DIR)/FrontPageElinks1.h $(BUILD_DIR)/EsaCustomizationMappingElinks.h $(BUILD_DIR)/FontElinks.h $(BUILD_DIR)/ProgressBarNodesElinks.h $(BUILD_DIR)/FileBrowserNodeElinks2.h $(BUILD_DIR)/FileBrowserNodeElinks1.h $(BUILD_DIR)/FileBrowserNodeElinks3.h $(BUILD_DIR)/POSTPWDElinks1.h $(BUILD_DIR)/ESAHookElinks.h $(BUILD_DIR)/AMIESAOem.h $(BUILD_DIR)/InfoBoxNodesElinks.h  $(BUILD_DIR)/TextBoxNodesElinks.h $(BUILD_DIR)/ESASkipPagesElinks.h $(BUILD_DIR)/EsaAutoId.h 
else
Prepare :  $(BUILD_DIR)/ESAElinks1.h $(BUILD_DIR)/ESAElinks2.h $(BUILD_DIR)/ESAElinks3.h $(BUILD_DIR)/ESAElinks4.h $(BUILD_DIR)/ESASetupAttribElinks1.h $(BUILD_DIR)/ESASetupAttribElinks2.h $(BUILD_DIR)/ESASetupAttribElinks3.h $(BUILD_DIR)/HotKeyElinks.h $(BUILD_DIR)/HotClickElinks.h $(BUILD_DIR)/AMITSEOem.h $(BUILD_DIR)/AMITSEStrTokens.h  $(BUILD_DIR)/PWDElinks.h  $(BUILD_DIR)/PWDElinks1.h $(BUILD_DIR)/DBGElinks.h $(BUILD_DIR)/DBGElinks1.h $(BUILD_DIR)/DBGElinks2.h $(BUILD_DIR)/MsgBoxElinks.h $(BUILD_DIR)/BootPathElinks.h $(BUILD_DIR)/EsaCustomizationMappingElinks.h $(BUILD_DIR)/FontElinks.h $(BUILD_DIR)/ProgressBarNodesElinks.h $(BUILD_DIR)/FileBrowserNodeElinks2.h $(BUILD_DIR)/FileBrowserNodeElinks1.h $(BUILD_DIR)/FileBrowserNodeElinks3.h $(BUILD_DIR)/POSTPWDElinks1.h $(BUILD_DIR)/ESAHookElinks.h $(BUILD_DIR)/AMIESAOem.h $(BUILD_DIR)/InfoBoxNodesElinks.h  $(BUILD_DIR)/TextBoxNodesElinks.h $(BUILD_DIR)/ESASkipPagesElinks.h $(BUILD_DIR)/EsaAutoId.h 
endif

ifeq ($(OPTIMIZED_FONT_SUPPORT),1)
BeforeGenFds : ESAFontTool
ABS_OUTPUT_DIR_PATH_SLASH:=$(subst /,$(PATH_SLASH),$(WORKSPACE))$(PATH_SLASH)$(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))
ABS_OUTPUT_DIR:=$(WORKSPACE)$(PATH_SLASH)$(OUTPUT_DIRECTORY)
GLOS_APP_FONTS_DIR_SLASH = $(subst /,$(PATH_SLASH),$(WORKSPACE))$(PATH_SLASH)$(GLOS_APP_FONTS_DIR)
OUTPUT_DIR_PATH_SLASH:=$(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))
ESAFontTool:
	$(ECHO) "$(EOL).PHONY : ESAFontTool$(EOL)all: ESAFontTool$(EOL)ESAFontTool :$(EOL)$(TAB)\
	$(foreach EACH_LIST,$(FONT_LIST_NAME),$(CP) $(GLOS_APP_FONTS_DIR)\$(FONT_LIST_DIR)$(EACH_LIST) $(OUTPUT_DIR_PATH_SLASH)\$(notdir $(EACH_LIST))$(EOL)$(TAB))\
	$(foreach EACH_LIST,$(FONT_LIST_NAME),FontTool  /T $(FONT_TOOL_TMP_FILE)  /TTF  $(ABS_OUTPUT_DIR)\$(notdir $(EACH_LIST)) /O  $(ABS_OUTPUT_DIR)\$(notdir $(EACH_LIST))$(EOL)$(TAB))\
	$(foreach EACH_LIST,$(FONT_LIST_NAME),$(CP) /y  $(OUTPUT_DIR_PATH_SLASH)\$(notdir $(EACH_LIST)) $(GLOS_APP_FONTS_DIR)$(EOL)$(TAB))">> $(BUILD_DIR)/BeforeGenFds.mak
endif

$(BUILD_DIR)/ESAElinks1.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define LAYOUT_NODE_LIST $(LAYOUT_NODE_LIST)$(EOL)"\
>$(BUILD_DIR)/ESAElinks1.h

$(BUILD_DIR)/ESAElinks2.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define LAYOUT_ATTRIBUTE_LIST $(LAYOUT_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/ESAElinks2.h

$(BUILD_DIR)/ESAElinks3.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define LAYOUT_ATTRIBUTE_LIST1 $(LAYOUT_ATTRIBUTE_LIST1)$(EOL)"\
>$(BUILD_DIR)/ESAElinks3.h

$(BUILD_DIR)/ESAElinks4.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define ESA_HII_CONTROL_MAP $(ESA_HII_CONTROL_MAP)$(EOL)"\
>$(BUILD_DIR)/ESAElinks4.h

$(BUILD_DIR)/ESASetupAttribElinks1.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define SETUP_ATTRIBUTE_LIST1 $(SETUP_ATTRIBUTE_LIST1)$(EOL)"\
>$(BUILD_DIR)/ESASetupAttribElinks1.h

$(BUILD_DIR)/ESASetupAttribElinks2.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define SETUP_ATTRIBUTE_LIST2 $(SETUP_ATTRIBUTE_LIST2)$(EOL)"\
>$(BUILD_DIR)/ESASetupAttribElinks2.h

$(BUILD_DIR)/ESASetupAttribElinks3.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define SETUP_ATTRIBUTE_LIST3 $(SETUP_ATTRIBUTE_LIST3)$(EOL)"\
>$(BUILD_DIR)/ESASetupAttribElinks3.h
$(BUILD_DIR)/ESABBSElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define BBS_MENU_PAGE_NODE_LIST $(BBS_MENU_PAGE_NODE_LIST)$(EOL)\
#define BBS_MENU_PAGE_ATTRIBUTE_LIST $(BBS_MENU_PAGE_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/ESABBSElinks.h

$(BUILD_DIR)/PWDElinks.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define POP_UP_PASSWORD_NODE_LIST $(POP_UP_PASSWORD_NODE_LIST)$(EOL)"\
>$(BUILD_DIR)/PWDElinks.h

$(BUILD_DIR)/PWDElinks1.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define POP_UP_PASSWORD_ATTRIBUTE_LIST $(POP_UP_PASSWORD_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/PWDElinks1.h

$(BUILD_DIR)/DBGElinks.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define DEBUG_MESSAGEBOX_NODE_LIST $(DEBUG_MESSAGEBOX_NODE_LIST)$(EOL)"\
>$(BUILD_DIR)/DBGElinks.h

$(BUILD_DIR)/DBGElinks1.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define DEBUG_MESSAGEBOX_ATTRIBUTE_LIST $(DEBUG_MESSAGEBOX_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/DBGElinks1.h

$(BUILD_DIR)/DBGElinks2.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define DEBUG_MESSAGEBOX_ATTRIBUTE_LIST2 $(DEBUG_MESSAGEBOX_ATTRIBUTE_LIST2)$(EOL)"\
>$(BUILD_DIR)/DBGElinks2.h


$(BUILD_DIR)/MsgBoxElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define MESSAGE_BOX_NODE_LIST $(MESSAGE_BOX_NODE_LIST)$(EOL)\
#define MSG_BOX_ATTRIBUTE_LIST $(MSG_BOX_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/MsgBoxElinks.h

$(BUILD_DIR)/BootPathElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define LIST_CONTROL_ADD_PATH $(LIST_CONTROL_ADD_PATH)$(EOL)\
#define LIST_CONTROL_ADD_PATH_ATTRIBUTE_LIST $(LIST_CONTROL_ADD_PATH_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/BootPathElinks.h

$(BUILD_DIR)/BootOptionNodeAttribElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define BOOT_OPTIONS_PAGE_NODE_LIST $(BOOT_OPTIONS_PAGE_NODE_LIST)$(EOL)\
#define BOOT_OPTIONS_PAGE_ATTRIBUTE_LIST $(BOOT_OPTIONS_PAGE_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/BootOptionNodeAttribElinks.h

$(BUILD_DIR)/FrontPageElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define FRONT_PAGE_NODE_LIST $(FRONT_PAGE_NODE_LIST)$(EOL)\
#define ATTRIBUTE_LIST $(ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/FrontPageElinks.h

$(BUILD_DIR)/FrontPageElinks1.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define ATTRIBUTE_LIST1 $(ATTRIBUTE_LIST1)$(EOL)"\
>$(BUILD_DIR)/FrontPageElinks1.h

$(BUILD_DIR)/FontElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define FONT_LIST $(FONT_LIST)$(EOL)\
#define FONT_LIST_ORDER $(FONT_LIST_ORDER)$(EOL)"\
>$(BUILD_DIR)/FontElinks.h

$(BUILD_DIR)/FileBrowserNodeElinks2.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define FILE_BROWSER_POP_UP_NODE_LIST $(FILE_BROWSER_POP_UP_NODE_LIST)$(EOL)"\
>$(BUILD_DIR)/FileBrowserNodeElinks2.h

$(BUILD_DIR)/FileBrowserNodeElinks1.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define FILE_BROWSER_POP_UP_ATTRIBUTE_LIST $(FILE_BROWSER_POP_UP_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/FileBrowserNodeElinks1.h

$(BUILD_DIR)/FileBrowserNodeElinks3.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define FILE_BROWSER_POP_UP_ATTRIBUTE_LIST1 $(FILE_BROWSER_POP_UP_ATTRIBUTE_LIST1)$(EOL)"\
>$(BUILD_DIR)/FileBrowserNodeElinks3.h

$(BUILD_DIR)/ProgressBarNodesElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define PROGRESS_BAR_NODE_LIST $(PROGRESS_BAR_NODE_LIST)$(EOL)\
#define PROGRESS_BAR_NODE_ATTRIBUTE_LIST $(PROGRESS_BAR_NODE_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/ProgressBarNodesElinks.h

$(BUILD_DIR)/ESAHookElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define ESA_HOOK_LIST_FROM_ELINKS $(ESA_Hooks)$(EOL)"\
$(BUILD_DIR)/ESAHookElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define ESA_HOOK_LIST_FROM_ELINKS $(ESA_Hooks)$(EOL)"\
>$(BUILD_DIR)/ESAHookElinks.h

$(BUILD_DIR)/POSTPWDElinks1.h  :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define POST_PASSWORD_NODE_LIST $(POST_PASSWORD_NODE_LIST)$(EOL)\
#define POST_PASSWORD_ATTRIBUTE_LIST $(POST_PASSWORD_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/POSTPWDElinks1.h

$(BUILD_DIR)/ESASkipPagesElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define ESA_POPUP_PAGES $(ESA_POPUP_PAGES)$(EOL)\
#define ESA_SKIP_PAGES_FOR_ANIMATION $(ESA_SKIP_PAGES_FOR_ANIMATION)$(EOL)\
#define ESA_SKIP_PAGES_FOR_SOFTKBD $(ESA_SKIP_PAGES_FOR_SOFTKBD)$(EOL)"\
>$(BUILD_DIR)/ESASkipPagesElinks.h

$(BUILD_DIR)/AMIESAOem.h : $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"$(if $(AMIESA_OEM_HEADER_LIST), $(foreach S_DEF, $(AMIESA_OEM_HEADER_LIST),#include<$(S_DEF)>$(EOL)))"\
>$(BUILD_DIR)/AMIESAOem.h

$(BUILD_DIR)/InfoBoxNodesElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define INFOBOX_NODE_LIST $(INFOBOX_NODE_LIST)$(EOL)\
#define INFOBOX_NODE_ATTRIBUTE_LIST $(INFOBOX_NODE_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/InfoBoxNodesElinks.h


$(BUILD_DIR)/TextBoxNodesElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define TEXTBOX_NODE_LIST $(TEXTBOX_NODE_LIST)$(EOL)\
#define TEXTBOX_NODE_ATTRIBUTE_LIST $(TEXTBOX_NODE_ATTRIBUTE_LIST)$(EOL)"\
>$(BUILD_DIR)/TextBoxNodesElinks.h


$(BUILD_DIR)/EsaCustomizationMappingElinks.h :  $(BUILD_DIR)/Token.mak $(TSEBIN_DIR)/AMITSE.mak
	$(ECHO) \
"#define ESA_CONTROL_MAP_LIST $(ESA_CONTROL_MAP_LIST)$(EOL)\
#define ESA_NEW_ATTRIBUTE_MAP_LIST $(ESA_NEW_ATTRIBUTE_MAP_LIST)$(EOL)\
#define MENU_DISPLAY_LIST $(MENU_DISPLAY_LIST)$(EOL)\
#define ESA_CUSTOM_AUTOID_LIST $(ESA_CUSTOM_AUTOID_LIST)$(EOL)"\
>$(BUILD_DIR)/EsaCustomizationMappingElinks.h


$(BUILD_DIR)/EsaAutoId.h : $(BUILD_DIR)/Token.mak  $(TSEBIN_DIR)/AMITSE.mak
	$(VFRID) /s$(ESA_CUSTOM_BASE) /o$(BUILD_DIR)/EsaAutoId.h $(BUILD_DIR)/EsaCustomizationMappingElinks.h $(AMIESA_OEM_HEADER_LIST)
	@$(ECHO) \
"#ifndef AUTO_ID$(EOL)\
#define AUTO_ID(x) x$(EOL)\
#endif$(EOL)" >> $(BUILD_DIR)/EsaAutoId.h


Prepare: $(BUILD_DIR)/EsaFull.inf

TSE_LIB1=TseAdvancedBin
TSE_LIB2=TseLiteBin
TSE_LIB3=StyleHookBin
TSE_LIB4=Uefi21Bin
TSE_LIB5=EzportBin
TSE_LIB6=TseLite
TSE_LIB7=StyleHook
TSE_LIB8=Uefi21
TSE_LIB9=Ezport
TSE_LIB10=TseAdvanced
ifneq ($(ADDITIONAL_AMITSE_LibraryClasses),"")
TSE_LIB_FOR_ESA1 = $(patsubst $(TSE_LIB1),$(SPACE),$(ADDITIONAL_AMITSE_LibraryClasses))
TSE_LIB_FOR_ESA2 = $(patsubst $(TSE_LIB2),$(SPACE),$(TSE_LIB_FOR_ESA1))
TSE_LIB_FOR_ESA3 = $(patsubst $(TSE_LIB3),$(SPACE),$(TSE_LIB_FOR_ESA2))
TSE_LIB_FOR_ESA4 = $(patsubst $(TSE_LIB4),$(SPACE),$(TSE_LIB_FOR_ESA3))
TSE_LIB_FOR_ESA5 = $(patsubst $(TSE_LIB5),$(SPACE),$(TSE_LIB_FOR_ESA4))
TSE_LIB_FOR_ESA6 = $(patsubst $(TSE_LIB6),$(SPACE),$(TSE_LIB_FOR_ESA5))
TSE_LIB_FOR_ESA7 = $(patsubst $(TSE_LIB7),$(SPACE),$(TSE_LIB_FOR_ESA6))
TSE_LIB_FOR_ESA8 = $(patsubst $(TSE_LIB8),$(SPACE),$(TSE_LIB_FOR_ESA7))
TSE_LIB_FOR_ESA9 = $(patsubst $(TSE_LIB9),$(SPACE),$(TSE_LIB_FOR_ESA8))
TSE_LIB_FOR_ESA  = $(patsubst $(TSE_LIB10),$(SPACE),$(TSE_LIB_FOR_ESA9))
endif

################################################################################
###	Creating EsaFull.inf file
################################################################################
$(BUILD_DIR)/EsaFull.inf : $(BUILD_DIR)/Token.mak $(TSEESA_BIN_DIR)/EsaFull.mak
	@$(ECHO) \
"$(EOL)\
## @file$(EOL)\
#   The [Sources] section for this file is auto-generated from ELINKs:$(EOL)\
#   SETUP_DEFINITIONS, SETUP_FORMSETS, SetupStringFiles, and SetupCallbackFiles$(EOL)\
##$(EOL)\
$(EOL)\
[Defines]$(EOL)\
  INF_VERSION                    = 0x00010015$(EOL)\
  BASE_NAME                      = EsaFull$(EOL)\
  FILE_GUID                      = A2DF5376-C2ED-49C0-90FF-8B173B0FD066$(EOL)\
  MODULE_TYPE                    = DXE_DRIVER$(EOL)\
  VERSION_STRING                 = 1.0$(EOL)\
  ENTRY_POINT                    = MiniSetupApplication$(EOL)\
#$(EOL)\
#  This flag specifies whether HII resource section is generated into PE image.$(EOL)\
#$(EOL)\
  UEFI_HII_RESOURCE_SECTION      = TRUE$(EOL)\
  $(EOL)\
#$(EOL)\
# The following information is for reference only and not required by the build tools.$(EOL)\
#$(EOL)\
#  VALID_ARCHITECTURES           = IA32 X64 IPF EBC$(EOL)\
"> $(BUILD_DIR)/EsaFull.inf
##
## Sources Sections
##
	@$(ECHO) \
"$(EOL)\
[Sources]$(EOL)\
../$(TSEBIN_DIR)/bootflow.c$(EOL)\
../$(TSEBIN_DIR)/bootflow.h$(EOL)\
../$(TSEBIN_DIR)/commonoem.h$(EOL)\
../$(TSEBIN_DIR)/FakeTokens.c$(EOL)\
../$(TSEBIN_DIR)/Inc/boot.h$(EOL)\
../$(TSEBIN_DIR)/Inc/HiiLib.h$(EOL)\
../$(TSEBIN_DIR)/Inc/LogoLib.h$(EOL)\
../$(TSEBIN_DIR)/Inc/mem.h$(EOL)\
../$(TSEBIN_DIR)/Inc/PwdLib.h$(EOL)\
../$(TSEBIN_DIR)/Inc/variable.h$(EOL)\
../$(TSEBIN_DIR)/Inc/HookAnchor.h$(EOL)\
../$(TSEBIN_DIR)/HookList.c$(EOL)\
../$(TSEBIN_DIR)/Keymon.c$(EOL)\
../$(TSEBIN_DIR)/Keymon.h$(EOL)\
../$(TSEBIN_DIR)/Inc/TseElinks.h$(EOL)\
../$(TSEBIN_DIR)/Inc/TseCommon.h$(EOL)\
../$(TSEBIN_DIR)/Inc/setupdata.h$(EOL)\
../$(TSEBIN_DIR)/TseDrvHealth.h$(EOL)\
../$(TSEBIN_DIR)/setupdbg.h$(EOL)\
../AmiTsePkg/SkiaPkg/EsaHelper.c$(EOL)\
../AmiTsePkg/SkiaPkg/EsaCppHelper.cpp$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf

#################################################################################################
##
##	Adding TSE_SOURCE_FILE, TSE_CONSUMER_LIST, TSE_STRING_FILES file entries in Sources Section
##
#################################################################################################

ifneq ($(ESA_TSE_SOURCE_FILES),"")
	@$(ECHO) \
"  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(ESA_TSE_SOURCE_FILES)))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
endif
ifneq ($(TSE_SOURCE_FILES),"")
	@$(ECHO) \
"  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(TSE_SOURCE_FILES)))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
endif

ifneq ($(TSE_STRING_FILES),"")
	@$(ECHO) \
"  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(TSE_STRING_FILES)))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
endif

ifneq ($(TSE_STRING_CONSUMERS_LIST),"")
	@$(ECHO) \
"  $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(TSE_STRING_CONSUMERS_LIST)))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
endif


##
## Packages Section
##
	@$(ECHO) \
"$(EOL)\
[Packages]$(EOL)\
  AmiTsePkg/AmiTsePkg.dec$(EOL)\
  AmiTsePkg/AmiTsePrivatePkg.dec$(EOL)\
  AmiTsePkg/SkiaPkg/SkiaPkg.dec$(EOL)\
  AmiCompatibilityPkg/AmiCompatibilityPkg.dec$(EOL)\
  MdePkg/MdePkg.dec$(EOL)\
  MdeModulePkg/MdeModulePkg.dec$(EOL)\
  IntelFrameworkModulePkg/IntelFrameworkModulePkg.dec$(EOL)\
  IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_Packages))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
##
## LibraryClasses Section
##
	@$(ECHO) \
"$(EOL)\
[LibraryClasses]$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(TSE_LIB_FOR_ESA))$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_ESA_LibraryClasses))$(EOL)\
  AmiDxeLib$(EOL)\
  MemoryAllocationLib$(EOL)\
  BaseLib$(EOL)\
  BaseMemoryLib$(EOL)\
  PerformanceLib$(EOL)\
  DevicePathLib$(EOL)\
  DebugLib$(EOL)\
  UefiLib$(EOL)\
  PrintLib$(EOL)\
  ReportStatusCodeLib$(EOL)\
  UefiDriverEntryPoint$(EOL)\
  PcdLib$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
##
## Protocols Section
##
	@$(ECHO) \
"$(EOL)\
[Protocols]$(EOL)\
  gEfiConsoleControlProtocolGuid$(EOL)\
  gEfiFirmwareVolume2ProtocolGuid$(EOL)\
  gEfiUnicodeCollation2ProtocolGuid$(EOL)\
  gEfiUnicodeCollationProtocolGuid$(EOL)\
  gEfiOEMBadgingProtocolGuid$(EOL)\
  gEfiSimpleFileSystemProtocolGuid$(EOL)\
  gEfiUnicodeCollation2ProtocolGuid$(EOL)\
  gEfiUnicodeCollationProtocolGuid$(EOL)\
  gEfiBlockIoProtocolGuid$(EOL)\
  gEfiLegacyBiosProtocolGuid$(EOL)\
  gEfiFirmwareVolumeProtocolGuid$(EOL)\
  gEfiSimpleTextInProtocolGuid$(EOL)\
  gEfiLoadedImageProtocolGuid$(EOL)\
  gEfiFirmwareVolume2ProtocolGuid$(EOL)\
  gAmiPostManagerProtocolGuid$(EOL)\
  gTSEInvalidateBgrtStatusProtocolGuid$(EOL)\
  gEsaInterfacesForTseProtocolGuid$(EOL)\
  gDataSourceProtocolGuid$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_Protocols))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
##
## GUIDs Section
##
	@$(ECHO) \
"$(EOL)\
[Guids]$(EOL)\
   gAmiTseSetupEnterGuid$(EOL)\
   gAmiTseAfterFirstBootOptionGuid$(EOL)\
   gAmiTseEventBeforeBootGuid$(EOL)\
   gAmiTseEventAfterBootGuid$(EOL)\
   gAmiTseBootOrderChangeGuid$(EOL)\
   gAmiTseNVRAMUpdateGuid$(EOL)\
   gAmiTsePasswordPromptEnterGuid$(EOL)\
   gAmiTsePasswordPromptExitGuid$(EOL)\
   gAmiTseUserPasswordValidGuid$(EOL)\
   gAmiTseAdminPasswordValidGuid$(EOL)\
   gAmiTseInvalidPasswordGuid$(EOL)\
   gAmiTseBeforeTimeOutGuid$(EOL)\
   gAmiTseAfterTimeOutGuid$(EOL)\
   gAmiTseOemTSEVarGuid$(EOL)\
   gAmiTseOemPortingVar1Guid$(EOL)\
   gAmiTseOemPortingVar2Guid$(EOL)\
   gAmiTseOemPortingVar3Guid$(EOL)\
   gAmiTseOemPortingVar4Guid$(EOL)\
   gAmiTseOemPortingVar5Guid$(EOL)\
   gAmiTseOemPortingGuid1$(EOL)\
   gAmiTseOemPortingGuid2$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_Guids))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
##
## PCD Section
##
	@$(ECHO) \
"$(EOL)\
[Pcd]$(EOL)\
$(EOL)\
  gEfiIntelFrameworkModulePkgTokenSpaceGuid.PcdShellFile$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_PCDs))$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
##
## DEPEX Section
##
	@$(ECHO) \
"$(EOL)\
[Depex]$(EOL)\
  TRUE$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf
##
## BuildOptions Section
##
	@$(ECHO) \
"$(EOL)\
[BuildOptions]$(EOL)\
  MSFT:*_*_*_CC_FLAGS = /DTSE_FOR_APTIO_4_50 /DBUILD_FOR_ESA$(EOL)\
  GCC:*_*_*_CC_FLAGS = -fno-exceptions -nodefaultlibs -DTSE_FOR_APTIO_4_50 -DBUILD_FOR_ESA$(EOL)\
  *_*_*_BUILD_FLAGS=-s$(EOL)\
">> $(BUILD_DIR)/EsaFull.inf


#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2015, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**             5555 Oakbrook Pkwy, Norcross, Georgia 30093          **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************
