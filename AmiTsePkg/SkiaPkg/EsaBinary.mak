#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**              5555 Oakbrook Pkwy, Norcorss, GA 30093             **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************
#**********************************************************************
#<AMI_FHDR_START>
#
# Name:	EsaBinary.mak
#
# Description:	AMI ESA module makefile for Aptio.
#
#<AMI_FHDR_END>
#**********************************************************************
define \n

endef

ifeq ($(Frontpage_SUPPORT), 1)
Prepare :  $(BUILD_DIR)/ESAElinks1.h $(BUILD_DIR)/ESAElinks2.h $(BUILD_DIR)/ESAElinks3.h $(BUILD_DIR)/ESAElinks4.h $(BUILD_DIR)/ESASetupAttribElinks1.h $(BUILD_DIR)/ESASetupAttribElinks2.h $(BUILD_DIR)/ESASetupAttribElinks3.h $(BUILD_DIR)/ESABBSElinks.h $(BUILD_DIR)/HotKeyElinks.h $(BUILD_DIR)/HotClickElinks.h $(BUILD_DIR)/AMITSEOem.h $(BUILD_DIR)/AMITSEStrTokens.h  $(BUILD_DIR)/PWDElinks.h  $(BUILD_DIR)/PWDElinks1.h $(BUILD_DIR)/DBGElinks.h $(BUILD_DIR)/DBGElinks1.h $(BUILD_DIR)/DBGElinks2.h $(BUILD_DIR)/MsgBoxElinks.h $(BUILD_DIR)/BootPathElinks.h $(BUILD_DIR)/BootOptionNodeAttribElinks.h $(BUILD_DIR)/FrontPageElinks.h $(BUILD_DIR)/FrontPageElinks1.h $(BUILD_DIR)/EsaCustomizationMappingElinks.h $(BUILD_DIR)/FontElinks.h $(BUILD_DIR)/ProgressBarNodesElinks.h $(BUILD_DIR)/FileBrowserNodeElinks2.h $(BUILD_DIR)/FileBrowserNodeElinks1.h $(BUILD_DIR)/FileBrowserNodeElinks3.h $(BUILD_DIR)/POSTPWDElinks1.h $(BUILD_DIR)/ESAHookElinks.h $(BUILD_DIR)/AMIESAOem.h EsaAsDriver $(BUILD_DIR)/InfoBoxNodesElinks.h  $(BUILD_DIR)/TextBoxNodesElinks.h $(BUILD_DIR)/ESASkipPagesElinks.h $(BUILD_DIR)/EsaAutoId.h 
else
Prepare :  $(BUILD_DIR)/ESAElinks1.h $(BUILD_DIR)/ESAElinks2.h $(BUILD_DIR)/ESAElinks3.h $(BUILD_DIR)/ESAElinks4.h $(BUILD_DIR)/ESASetupAttribElinks1.h $(BUILD_DIR)/ESASetupAttribElinks2.h $(BUILD_DIR)/ESASetupAttribElinks3.h $(BUILD_DIR)/HotKeyElinks.h $(BUILD_DIR)/HotClickElinks.h $(BUILD_DIR)/AMITSEOem.h $(BUILD_DIR)/AMITSEStrTokens.h  $(BUILD_DIR)/PWDElinks.h  $(BUILD_DIR)/PWDElinks1.h $(BUILD_DIR)/DBGElinks.h $(BUILD_DIR)/DBGElinks1.h $(BUILD_DIR)/DBGElinks2.h $(BUILD_DIR)/MsgBoxElinks.h $(BUILD_DIR)/BootPathElinks.h $(BUILD_DIR)/EsaCustomizationMappingElinks.h $(BUILD_DIR)/FontElinks.h $(BUILD_DIR)/ProgressBarNodesElinks.h $(BUILD_DIR)/FileBrowserNodeElinks2.h $(BUILD_DIR)/FileBrowserNodeElinks1.h $(BUILD_DIR)/FileBrowserNodeElinks3.h $(BUILD_DIR)/POSTPWDElinks1.h $(BUILD_DIR)/ESAHookElinks.h $(BUILD_DIR)/AMIESAOem.h EsaAsDriver $(BUILD_DIR)/InfoBoxNodesElinks.h  $(BUILD_DIR)/TextBoxNodesElinks.h $(BUILD_DIR)/ESASkipPagesElinks.h $(BUILD_DIR)/EsaAutoId.h 
endif

EsaAsDriver : $(BUILD_DIR)/Esa.inf

#Prepare: $(BUILD_DIR)/Esa.inf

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

ifneq ($(ESA_TSE_SOURCE_FILES),"")
TSE_FILES += $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(ESA_TSE_SOURCE_FILES)))$(EOL)
endif
ifneq ($(TSE_SOURCE_FILES),"")
TSE_FILES += $(patsubst %,../%,$(subst $(SPACE),$(EOL)$(SPACE),$(TSE_SOURCE_FILES)))$(EOL)
endif
TSE_FILES +=../$(TSEBIN_DIR)/CommonHelper.c$(EOL)
TSE_FILES +=../$(TSEBIN_DIR)/commonoem.c$(EOL)
TSE_FILES +=../$(TSEBIN_DIR)/HookList.c$(EOL)
TSE_FILES +=../$(TSEBIN_DIR)/bootflow.c$(EOL)
TSE_FILES +=../$(ESA_BIN_DIR)/EsaHelper.c$(EOL)
TSE_FILES +=../$(ESA_BIN_DIR)/EsaCppHelper.cpp$(EOL)

ADDITIONAL_ESA_Lib=EsaBin$(EOL)
ADDITIONAL_ESA_Lib+=Uefi21Bin$(EOL)

EQUALTO = =
ifeq ($(ESA_BUILD_AS_SEPARATE_DRIVER), 1)
ESA_MODULE_TYPE = DXE_DRIVER
DRIVER_SUPPRESS = ENTRY_POINT
ENTRY_POINT = ESAEntryPoint
else
ESA_MODULE_TYPE = BASE
DRIVER_SUPPRESS = LIBRARY_CLASS
ENTRY_POINT = ESA
endif

$(BUILD_DIR)/Esa.inf:$(BUILD_DIR)/Token.mak
	@$(ECHO) \
"$(EOL)\
[Defines]$(EOL)\
INF_VERSION 	= 0x00010015$(EOL)\
BASE_NAME 		= Esa$(EOL)\
FILE_GUID 		= A2DF5376-C2ED-49C0-90FF-8B173B0FD066$(EOL)\
MODULE_TYPE 	= $(ESA_MODULE_TYPE)$(EOL)\
VERSION_STRING 	= 1.0$(EOL)\
$(DRIVER_SUPPRESS) $(EQUALTO) $(ENTRY_POINT)$(EOL)\
$(EOL)\
UEFI_HII_RESOURCE_SECTION      = TRUE$(EOL)\
$(EOL)\
[Sources]$(EOL)\
$(TSE_FILES)$(EOL)\
"> $(BUILD_DIR)/Esa.inf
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
AmiModulePkg/AmiModulePkg.dec$(EOL)\
MdeModulePkg/MdeModulePkg.dec$(EOL)\
IntelFrameworkModulePkg/IntelFrameworkModulePkg.dec$(EOL)\
IntelFrameworkPkg/IntelFrameworkPkg.dec$(EOL)\
$(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_Packages))$(EOL)\
">> $(BUILD_DIR)/Esa.inf
##
## LibraryClasses Section
##
	@$(ECHO) \
"$(EOL)\
[LibraryClasses]$(EOL)\
$(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_LibraryClasses))$(EOL)\
$(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_ESA_LibraryClasses))$(EOL)\
$(ADDITIONAL_ESA_Lib)$(EOL)\
GraphicsLib$(EOL)\
UefiDriverEntryPoint$(EOL)\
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
PcdLib$(EOL)\
">> $(BUILD_DIR)/Esa.inf
##
## Protocols Section
##
	@$(ECHO) \
"$(EOL)\
[Protocols]$(EOL)\
gEfiUnicodeCollation2ProtocolGuid$(EOL)\
gEfiUnicodeCollationProtocolGuid$(EOL)\
gEfiOEMBadgingProtocolGuid$(EOL)\
gEfiSimpleFileSystemProtocolGuid$(EOL)\
gEfiUnicodeCollation2ProtocolGuid$(EOL)\
gEfiUnicodeCollationProtocolGuid$(EOL)\
gEfiBlockIoProtocolGuid$(EOL)\
gEfiFirmwareVolumeProtocolGuid$(EOL)\
gEfiSimpleTextInProtocolGuid$(EOL)\
gEfiLoadedImageProtocolGuid$(EOL)\
gEfiDriverHealthProtocolGuid$(EOL)\
gAmiPostManagerProtocolGuid$(EOL)\
gEfiLegacyBiosProtocolGuid$(EOL)\
gEfiConsoleControlProtocolGuid$(EOL)\
gEfiFormBrowser2ProtocolGuid$(EOL)\
gEsaInterfacesForTseProtocolGuid$(EOL)\
gTSEInvalidateBgrtStatusProtocolGuid$(EOL)\
gDataSourceProtocolGuid$(EOL)\
$(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_Protocols))$(EOL)\
">> $(BUILD_DIR)/Esa.inf
##
## Guids Section
##
	@$(ECHO) \
"$(EOL)\
[Guids]$(EOL)\
gEfiConsoleOutDeviceGuid$(EOL)\
gAmiTseEventBeforeBootGuid$(EOL)\
gAmiTseEventAfterBootGuid$(EOL)\
gAmiTseBeforeTimeOutGuid$(EOL)\
gAmiTseAfterTimeOutGuid$(EOL)\
gAmiTseSetupEnterGuid$(EOL)\
gAmiTsePasswordPromptEnterGuid$(EOL)\
gAmiTsePasswordPromptExitGuid$(EOL)\
gAmiTseAfterFirstBootOptionGuid$(EOL)\
gNvramPreserveStatusGuid$(EOL)\
$(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_Guids))$(EOL)\
[Pcd]$(EOL)\
$(EOL)\
  gEfiIntelFrameworkModulePkgTokenSpaceGuid.PcdShellFile$(EOL)\
  $(subst $(SPACE),$(EOL)$(SPACE),$(ADDITIONAL_AMITSE_PCDs))$(EOL)\
[Depex]$(EOL)\
TRUE$(EOL)\
">> $(BUILD_DIR)/Esa.inf
##
## BuildOptions Section
##
	@$(ECHO) \
"$(EOL)\
[BuildOptions]$(EOL)\
MSFT:*_*_*_CC_FLAGS = /DTSE_FOR_APTIO_4_50$(EOL)\
GCC:*_*_*_CC_FLAGS = -fno-exceptions -nodefaultlibs -DTSE_FOR_APTIO_4_50$(EOL)\
*_*_*_BUILD_FLAGS=-s$(EOL)"\
>> $(BUILD_DIR)/Esa.inf

#**********************************************************************
#**********************************************************************
#**                                                                  **
#**        (C)Copyright 1985-2011, American Megatrends, Inc.         **
#**                                                                  **
#**                       All Rights Reserved.                       **
#**                                                                  **
#**             5555 Oakbrook Pkwy, Norcross, Georgia 30093          **
#**                                                                  **
#**                       Phone: (770)-246-8600                      **
#**                                                                  **
#**********************************************************************
#**********************************************************************
