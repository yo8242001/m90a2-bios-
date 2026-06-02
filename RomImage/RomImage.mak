#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

#<AMI_FHDR_START>
#-----------------------------------------------------------------------
#
# Name:         RomImage.mak
#
# Description:
#
#-----------------------------------------------------------------------
#<AMI_FHDR_END>

.PHONY : OverrideFwUpdateLib DelAmiCrbMeRoms CheckAndGenKey BUILD_ME ExecuteFit

Prepare : OverrideFwUpdateLib DelAmiCrbMeRoms CheckAndGenKey OempMacro

OverrideFwUpdateLib: DefaultFwUpdateLib
ifeq ($(wildcard  $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib), $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib)
	$(RM) $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib
endif
	$(CP) $(ROMIMAGE_FW_UPDATE_LIB_FILE) $(BUILD_DIR)$(PATH_SLASH)FwUpdateEfiLib.lib

DelAmiCrbMeRoms:
#
# Clean build AmiCrbMeRoms folder
#
ifneq ("$(wildcard  $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms )", "")
	$(RMDIR) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms
endif


ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))

LOCAL_CRB_PRIVATE_KEY := $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys$(PATH_SLASH)ami_crb_priv_key.pem
CALL := call

ifneq ($(ROMIMAGE_BUILD_PATHS), NULL)
#
# Generate oemp.bin
#
#define GenOempMacro
#Prepare: $(1)$(PATH_SLASH)Components$(PATH_SLASH)AmiCrbOEMP.bin
#$(1)$(PATH_SLASH)Components$(PATH_SLASH)AmiCrbOEMP.bin: $(LOCAL_CRB_PRIVATE_KEY) $(BUILD_DIR)/Token.mak
#	$(CALL_GENOEMP_TEMPLATE)
define GenOempMacro
OempMacro: $(1)$(PATH_SLASH)Components$(PATH_SLASH)AmiCrbOEMP.bin
$(1)$(PATH_SLASH)Components$(PATH_SLASH)AmiCrbOEMP.bin: $(LOCAL_CRB_PRIVATE_KEY) $(BUILD_DIR)/Token.mak
	$(CALL_GENOEMP_TEMPLATE)

endef
endif #ifneq ($(ROMIMAGE_BUILD_PATHS), NULL)

ifneq ($(FIT_XML_FILES), NULL)
#
# Update XML and Generate CRB ME ROM
#
define UpdateXmlAndGenMeRomMacro
	$(CALL) $(ROM_IMAGE_DIR)$(PATH_SLASH)ChangeDataToXml.exe \
	-f $(1) \
	-h $(dir $(1))Components$(PATH_SLASH)ami_crb_pub_key.txt \
	-p $(Boot_Guard_Profile_Number) \
	-t $(Txt_Supported_Setting) \
	--ptt $(PttPwrUpState_Setting)
	$(CALL) $(ROM_IMAGE_DIR)$(PATH_SLASH)GenBiosBinary.bat $(1)

endef
endif #ifneq ($(FIT_XML_FILES), NULL)


CheckAndGenKey:
#
# Remove read-only attribute from RomImage folder
#
	attrib -r "$(ROM_IMAGE_DIR)$(PATH_SLASH)*.*" /s /d

ifeq ($(wildcard  $(AMI_CRB_PRIVATE_KEY)), $(AMI_CRB_PRIVATE_KEY))
ifneq ($(AMI_CRB_PRIVATE_KEY), $(LOCAL_CRB_PRIVATE_KEY))
ifneq ($(wildcard $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys),$(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys)
	$(MKDIR) $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys
endif
	$(CP) $(AMI_CRB_PRIVATE_KEY) $(LOCAL_CRB_PRIVATE_KEY)
endif
endif

#
# Remove read-only attribute from RomImage folder again for server build AmiCrbKey
#
	attrib -r "$(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys$(PATH_SLASH)*.*" /s /d

#
# Check and generate key
#
	$(CALL) $(ROM_IMAGE_DIR)$(PATH_SLASH)CheckAndGenKey.bat $(ROM_IMAGE_DIR)

#
# GenOemp
#
ifneq ($(ROMIMAGE_BUILD_PATHS), NULL)
$(foreach var,$(ROMIMAGE_BUILD_PATHS),$(eval $(call GenOempMacro, $(var))))
endif

ifeq ($(USE_FIT_ME_FILE), 1)
BUILD_ME: ExecuteFit ReGenMeudCap
else
BUILD_ME: ExecuteFit
endif

ifeq ($(NonBIOS_Validation), 1)
BUILD_ME: GenWholeSignedImage
endif
ifeq ($(BiosGuard_SUPPORT), 1)
BUILD_ME: GenBiosGuardImage
endif
BUILD_ME: CleanUp

CleanUp:
	$(CALL) $(ROM_IMAGE_DIR)$(PATH_SLASH)CleanUp.bat

ExecuteFit:
#
# Copy a BIOS rom to the build folder for Fit packaging.
#
ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
	$(CP) $(UNSIGNED_BIOS_ROM)  $(BUILD_DIR)$(PATH_SLASH)FITc_BIOS.rom
else
	$(CP) $(BUILD_DIR)$(PATH_SLASH)AMIBIOS.rom  $(BUILD_DIR)$(PATH_SLASH)FITc_BIOS.rom
endif #ifeq ($(FWCAPSULE_FILE_FORMAT), 1)

#***************************************************************************
#**                                                                       **
#**                Intel Management Engine Firmware 16.0                  **
#**                                                                       **
#***************************************************************************
ifneq ($(FIT_XML_FILES), NULL)
	$(foreach var,$(FIT_XML_FILES),$(call UpdateXmlAndGenMeRomMacro,$(var)))
endif #//ifneq ($(FIT_XML_FILES), NULL)

	$(ECHO) "RomImage module: Build environment is Windows."


else #//ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))

LOCAL_CRB_PRIVATE_KEY := $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys$(PATH_SLASH)ami_crb_priv_key.pem
LOCAL_CRB_PUBLIC_KEY := $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys$(PATH_SLASH)ami_crb_pub_key.pem
ROMIMAGE_OPENSSL_TOOL := $(ROM_IMAGE_DIR)$(PATH_SLASH)openssl$(PATH_SLASH)openssl
FILE_COMPARE_COMMAND := cmp
OPENSSL_SIZE := 3072

ifneq ($(ROMIMAGE_BUILD_PATHS), NULL)
define LinuxGenOempMacro
OempMacro: $(1)$(PATH_SLASH)Components$(PATH_SLASH)AmiCrbOEMP.bin
$(1)$(PATH_SLASH)Components$(PATH_SLASH)AmiCrbOEMP.bin: $(LOCAL_CRB_PRIVATE_KEY) $(BUILD_DIR)/Token.mak
#
# Gen KeyHash
#
	$(1)$(PATH_SLASH)MEU$(PATH_SLASH)meu \
      -cfg $(1)$(PATH_SLASH)MEU$(PATH_SLASH)MeuXmlFiles$(PATH_SLASH)meu_config.xml \
      -stp $(ROMIMAGE_OPENSSL_TOOL) \
      -keyhash $(1)$(PATH_SLASH)MEU$(PATH_SLASH)ami_crb_pub_key \
      -key $(LOCAL_CRB_PUBLIC_KEY)
#
# Check if we need to regenerate AmiCrbOEMP.bin?
# If needed, generate new AmiCrbOEMP.bin and re-sign ISHC.bin
#
	@$(FILE_COMPARE_COMMAND) \
      $(1)$(PATH_SLASH)MEU$(PATH_SLASH)ami_crb_pub_key.txt \
      $(1)$(PATH_SLASH)Components$(PATH_SLASH)ami_crb_pub_key.txt \
      &> /dev/null || \
    ( \
    echo "Re-generate OEMP.bin" ; \
    $(1)$(PATH_SLASH)MEU$(PATH_SLASH)meu \
      -cfg $(1)$(PATH_SLASH)MEU$(PATH_SLASH)MeuXmlFiles$(PATH_SLASH)meu_config.xml \
      -f $(1)$(PATH_SLASH)MEU$(PATH_SLASH)MeuXmlFiles$(PATH_SLASH)OEMKeyManifest.xml \
      -stp $(ROMIMAGE_OPENSSL_TOOL) \
      -o $(1)$(PATH_SLASH)MEU$(PATH_SLASH)AmiCrbOEMP.bin \
      -key $(LOCAL_CRB_PRIVATE_KEY) \
      -u1 $(1)$(PATH_SLASH)MEU ; \
    echo "Re-sign ISHC.bin" ; \
    $(1)$(PATH_SLASH)MEU$(PATH_SLASH)meu \
      -cfg $(1)$(PATH_SLASH)MEU$(PATH_SLASH)MeuXmlFiles$(PATH_SLASH)meu_config.xml \
      -stp $(ROMIMAGE_OPENSSL_TOOL) \
      -resign -f $(1)$(PATH_SLASH)Components$(PATH_SLASH)ISHC.bin \
      -o $(1)$(PATH_SLASH)MEU$(PATH_SLASH)SISHC.bin \
      -key $(LOCAL_CRB_PRIVATE_KEY) ; \
    $(CP) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)ami_crb_pub_key.bin $(1)$(PATH_SLASH)Components$(PATH_SLASH)ami_crb_pub_key.bin ; \
    $(CP) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)ami_crb_pub_key.txt $(1)$(PATH_SLASH)Components$(PATH_SLASH)ami_crb_pub_key.txt ; \
    $(CP) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)AmiCrbOEMP.bin $(1)$(PATH_SLASH)Components$(PATH_SLASH)AmiCrbOEMP.bin ; \
    $(CP) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)SISHC.bin $(1)$(PATH_SLASH)Components$(PATH_SLASH)ISHC.bin ; \
    $(RM) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)SISHC.bin ; \
    $(RM) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)AmiCrbOEMP.bin ; \
    )
	@$(RM) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)ami_crb_pub_key.bin
	@$(RM) $(1)$(PATH_SLASH)MEU$(PATH_SLASH)ami_crb_pub_key.txt
	@$(RM) meu.log
endef
endif #ifneq ($(ROMIMAGE_BUILD_PATHS), NULL)

ifneq ($(FIT_XML_FILES), NULL)
#
# Generate CRB ME ROM
#
define LinuxUpdateXmlAndGenMeRomMacro
	python $(ROM_IMAGE_DIR)$(PATH_SLASH)ChangeDataToXml.py \
      -f $(1) \
      -h $(dir $(1))Components$(PATH_SLASH)ami_crb_pub_key.txt \
      -p $(Boot_Guard_Profile_Number) \
      -t $(Txt_Supported_Setting) \
      --ptt $(PttPwrUpState_Setting)
	cd $(dir $(1)) && ./fit \
      -o "$(WORKSPACE)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)$(basename $(shell basename $(1))).bin" \
      -ofwu "$(WORKSPACE)$(PATH_SLASH)$(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)$(basename $(shell basename $(1)))_FWUpdate.bin" \
      -f $(shell basename $(1)) \
      -b
	$(RM) $(dir $(1))fit.log
	$(RMDIR) $(dir $(1))CSME_FW_*
	$(RMDIR) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)Int

endef
endif #ifneq ($(FIT_XML_FILES), NULL)

CheckAndGenKey:
#
# Remove read-only attribute from RomImage folder
#
	chmod -R ugo+w $(ROM_IMAGE_DIR)
	chmod ugo+x $(ROMIMAGE_OPENSSL_TOOL)
	chmod ugo+x $(ROM_IMAGE_DIR)$(PATH_SLASH)*$(PATH_SLASH)MEU$(PATH_SLASH)meu
	chmod ugo+x $(ROM_IMAGE_DIR)$(PATH_SLASH)*$(PATH_SLASH)fit

#
# Create AmiCrbKeys folder
#
ifneq ($(wildcard $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys),$(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys)
	$(MKDIR) $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys
endif
#
# Check private key, 
# 1. If it is not exist, copy from specific key
# 2. If still not exist, generate it by openssl
#
ifneq ($(wildcard $(LOCAL_CRB_PRIVATE_KEY)),$(LOCAL_CRB_PRIVATE_KEY))
ifeq ($(wildcard  $(AMI_CRB_PRIVATE_KEY)), $(AMI_CRB_PRIVATE_KEY))
	$(ECHO) There is no private key. Copy from "$(AMI_CRB_PRIVATE_KEY)".
	$(CP) $(AMI_CRB_PRIVATE_KEY) $(LOCAL_CRB_PRIVATE_KEY)
else
	$(ECHO) No private key exist, generate by openssl.
	$(ROMIMAGE_OPENSSL_TOOL) genrsa -passout pass:P@ssw0rd -out $(LOCAL_CRB_PRIVATE_KEY) $(OPENSSL_SIZE)
endif
else #ifneq ($(wildcard $(LOCAL_CRB_PRIVATE_KEY)),$(LOCAL_CRB_PRIVATE_KEY))
ifneq ($(AMI_CRB_PRIVATE_KEY), $(LOCAL_CRB_PRIVATE_KEY))
ifeq ($(wildcard  $(AMI_CRB_PRIVATE_KEY)), $(AMI_CRB_PRIVATE_KEY))
	$(ECHO) Private key already exist. Delete it and copy new key from "$(AMI_CRB_PRIVATE_KEY)".
	$(RM) $(LOCAL_CRB_PRIVATE_KEY)
	$(CP) $(AMI_CRB_PRIVATE_KEY) $(LOCAL_CRB_PRIVATE_KEY)
else
	$(ECHO) Specific key not exist, Keep using "$(LOCAL_CRB_PRIVATE_KEY)".
endif
else 
	$(ECHO) No specific key, Keep using "$(LOCAL_CRB_PRIVATE_KEY)".
endif
endif #ifneq ($(wildcard $(LOCAL_CRB_PRIVATE_KEY)),$(LOCAL_CRB_PRIVATE_KEY))
#
# Avoid the key copy from outside is Read-Only.
#
	chmod -R ugo+w $(ROM_IMAGE_DIR)$(PATH_SLASH)AmiCrbKeys
#
# Check private key format, if not pem format convert it to pem format then generate public key
#
	$(ROMIMAGE_OPENSSL_TOOL) rsa -in $(LOCAL_CRB_PRIVATE_KEY) -check || $(ROMIMAGE_OPENSSL_TOOL) rsa -inform der -in $(LOCAL_CRB_PRIVATE_KEY) -outform pem -out $(LOCAL_CRB_PRIVATE_KEY)
	$(ROMIMAGE_OPENSSL_TOOL) rsa -in $(LOCAL_CRB_PRIVATE_KEY) -pubout -out $(LOCAL_CRB_PUBLIC_KEY)
#
# If BtG key and RomImage key are different, show warning message.
#
ifeq ($(wildcard $(BOOT_GUARD_KM_KEY_FILENAME)),$(BOOT_GUARD_KM_KEY_FILENAME))
	@$(FILE_COMPARE_COMMAND) $(LOCAL_CRB_PRIVATE_KEY) $(BOOT_GUARD_KM_KEY_FILENAME)  &> /dev/null || \
      echo !!!!!!WARNING!!!!!! Private keys are different between BtG and RomImage.
endif

#
# Check key hash value is changed or not.
# If changed, re-generate OEMP.bin and re-sign ISHC.bin
#
ifneq ($(ROMIMAGE_BUILD_PATHS), NULL)
$(foreach var,$(ROMIMAGE_BUILD_PATHS),$(eval $(call LinuxGenOempMacro, $(var))))
endif

ifeq ($(USE_FIT_ME_FILE), 1)
BUILD_ME: ExecuteFit ReGenMeudCap
else
BUILD_ME: ExecuteFit
endif

ifeq ($(NonBIOS_Validation), 1)
BUILD_ME: GenWholeSignedImage
endif
ifeq ($(BiosGuard_SUPPORT), 1)
BUILD_ME: GenBiosGuardImage
endif

ExecuteFit:
#
# Copy a BIOS rom to the build folder for Fit packaging.
#
ifeq ($(FWCAPSULE_FILE_FORMAT), 1)
	$(CP) $(UNSIGNED_BIOS_ROM)  $(BUILD_DIR)$(PATH_SLASH)FITc_BIOS.rom
else
	$(CP) $(BUILD_DIR)$(PATH_SLASH)AMIBIOS.rom  $(BUILD_DIR)$(PATH_SLASH)FITc_BIOS.rom
endif #ifeq ($(FWCAPSULE_FILE_FORMAT), 1)

#***************************************************************************
#**                                                                       **
#**                Intel Management Engine Firmware 15.0                  **
#**                                                                       **
#***************************************************************************
ifneq ($(FIT_XML_FILES), NULL)
	$(foreach var,$(FIT_XML_FILES),$(call LinuxUpdateXmlAndGenMeRomMacro,$(var)))
endif #//ifneq ($(FIT_XML_FILES), NULL)

	$(ECHO) "RomImage module: Build environment is Linux."

endif #//ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
