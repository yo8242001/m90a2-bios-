import os
import sys

filename = sys.argv[3]
HashBinBBaddress = 0
FWKeyaddress = 0

if "NONE" not in filename:
	file = open(filename, "r+")
	line = file.readlines()

	for GUID in line:
		if "8E295870-D377-4B75-BFDC-9AE2F6DBDE22" in GUID:
			address = GUID[2:10]
	
			versionstr = sys.version[0:3]
			version = float(versionstr)
			if version < 3.0:
				addressbyte = address.decode("hex")	
				addressHex = addressbyte.encode('hex')
				HashBinBBaddress = int(addressHex,16) + int(sys.argv[4])
			else:
				addressbyte = bytes.fromhex(address)
				addressHex = addressbyte.hex()
				HashBinBBaddress = int(addressHex,16) + int(sys.argv[4])
			break
	
	for FWKeyGUID in line:
		if "5B85965C-455D-4CC6-9C4C-7F086967D2B0" in FWKeyGUID:
			address = FWKeyGUID[2:10]

			versionstr = sys.version[0:3]
			version = float(versionstr)
			if version < 3.0:
				FWKeyaddressbyte = address.decode("hex")		
				FWKeyaddressHex = FWKeyaddressbyte.encode('hex')
				FWKeyaddress = int(FWKeyaddressHex,16) + 28 + int(sys.argv[4])
			else:
				FWKeyaddressbyte = bytes.fromhex(address)		
				FWKeyaddressHex = FWKeyaddressbyte.hex()
				FWKeyaddress = int(FWKeyaddressHex,16) + 28 + int(sys.argv[4])
			break
	file.close()
	
filename = sys.argv[5]
HashBinBBBakcupddress = 0
FWKeyBBBakcupddress = 0
if "NONE" not in filename:
	file = open(filename, "r+")
	line = file.readlines()
	for GUID in line:
		if "8E295870-D377-4B75-BFDC-9AE2F6DBDE22" in GUID:
			address = GUID[2:10]

			versionstr = sys.version[0:3]
			version = float(versionstr)
			if version < 3.0:
				addressbyte = address.decode("hex")
				addressHex = addressbyte.encode('hex')
				HashBinBBBakcupddress = int(addressHex,16) + int(sys.argv[6])
			else:
				addressbyte = bytes.fromhex(address)
				addressHex = addressbyte.hex()
				HashBinBBBakcupddress = int(addressHex,16) + int(sys.argv[6])
			break
	for FWKeyGUID in line:
		if "5B85965C-455D-4CC6-9C4C-7F086967D2B0" in FWKeyGUID:
			address = FWKeyGUID[2:10]

			versionstr = sys.version[0:3]
			version = float(versionstr)
			if version < 3.0:
				FWKeyaddressbyte = address.decode("hex")
				FWKeyaddressHex = FWKeyaddressbyte.encode('hex')
				FWKeyBBBakcupddress = int(FWKeyaddressHex,16) + 28 + int(sys.argv[6])
			else:
				FWKeyaddressbyte = bytes.fromhex(address)
				FWKeyaddressHex = FWKeyaddressbyte.hex()
				FWKeyBBBakcupddress = int(FWKeyaddressHex,16) + 28 + int(sys.argv[6])
			break
			
	file.close()
#####===================================================
#####   Creat Sign.mak Data/File for any sign process
#####   use make -f sign.mak to start sign procees
#####===================================================

file = open(sys.argv[1], "a")

WriteLinesign =\
[
"FixRom:\n",\
"	$(CP) AMIROM.fd $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)\n",\
"ifeq ($(BiosGuard_SUPPORT), 1)\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd -s " + str(HashBinBBaddress) + " -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd -s 0x1C -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd -s 0x20 -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp5.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp6.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(CAT) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd $(BIOS_GUARD_PUBLIC_KEY_HASH) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp6.fd> $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp5.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp6.fd\n",\
"ifeq ($(BUILD_TIME_BACKUP), 1)\n",\
"ifeq ($(FtRecovery_SUPPORT), 1)\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd -s " + str(HashBinBBBakcupddress) + " -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd -s 0x1C -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd -s 0x20 -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp5.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp6.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(CAT) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd $(BIOS_GUARD_PUBLIC_KEY_HASH) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp6.fd> $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp5.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp6.fd\n",\
"endif\n",\
"endif\n",\
"endif\n",\
"ifeq ($(SecureMod_SUPPORT), 1)\n",\
"ifeq ($(INTEL_FIT_SUPPORT), 1)\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd -s " + str(FWKeyaddress) + " -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd -s 0x20 -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(CAT) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd $(BUILD_DIR)$(PATH_SLASH)FWKey.bin $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd> $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"ifeq ($(BUILD_TIME_BACKUP), 1)\n",\
"ifeq ($(FtRecovery_SUPPORT), 1)\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd -s " + str(FWKeyBBBakcupddress) + " -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	Split -f $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd -s 0x20 -o $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd -t $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(CAT) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd $(BUILD_DIR)$(PATH_SLASH)FWKey.bin $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd> $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp1.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp2.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp3.fd\n",\
"	$(RM) $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROMtemp4.fd\n",\
"endif\n",\
"endif\n",\
"endif\n",\
"endif\n",\
"ifeq ($(AMI_CRB_INTEL_TOP_SWAP2_SUPPORT), 1)\n",\
"	$(CP) AMIROM2.fd $(subst /,$(PATH_SLASH),$(OUTPUT_DIRECTORY))$(PATH_SLASH)$(TARGET)_$(TOOL_CHAIN_TAG)$(PATH_SLASH)FV$(PATH_SLASH)AMIROM2.fd\n",\
"endif\n",\
"\n",\
"ifeq (\"$(EDKII_ACTIVE_MODULE_NAME)\",\"\")\n",\
"Coda:\n",\
"ifeq ($(BiosGuard_SUPPORT), 1)\n",\
"	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)BiosGuard\*.* SignedImage$(PATH_SLASH) /Y\n",\
"	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms\*.* SignedImage$(PATH_SLASH) /Y\n",\
"endif\n",\
"	$(ECHO) TARGET: $$(TARGET). TOOL CHAIN: $$(TOOL_CHAIN_TAG).\n",\
"	$(ECHO) Build Tools: $$(BUILD_TOOLS_VERSION). ROM IMAGE: $$(ROM_FILE_NAME).\n",\
"	$(ECHO) All output modules were successfully built.\n",\
"else\n",\
"Coda:\n",\
"ifeq ($(BiosGuard_SUPPORT), 1)\n",\
"	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms$(PATH_SLASH)BiosGuard\*.* SignedImage$(PATH_SLASH) /Y\n",\
"	$(CP) $(BUILD_DIR)$(PATH_SLASH)AmiCrbMeRoms\*.* SignedImage$(PATH_SLASH) /Y\n",\
"endif\n",\
"	$(ECHO) TARGET: $$(TARGET). TOOL CHAIN: $$(TOOL_CHAIN_TAG).\n",\
"	$(ECHO) Build Tools: $$(BUILD_TOOLS_VERSION). Single component build mode. ROM image generation is skipped.\n",\
"	$(ECHO) Active module(s): $(EDKII_ACTIVE_MODULE_NAME).\n",\
"endif\n"]
file.writelines(WriteLinesign)
file.close()

#####===================================================
#####   Creat SignList.mak to include .mak files of Sign process
#####===================================================

file = open(sys.argv[2], "w")

WriteLineSignList =\
["ifeq ($(INTEL_FIT_SUPPORT), 1)\n",\
"include $(FIT_DIR)$(PATH_SLASH)FitFirstEnd$(PATH_SLASH)FitFirstEnd.mak\n",\
"include $(FIT_DIR)$(PATH_SLASH)Fit.mak\n",
"endif\n",\
"ifeq ($(AMI_CRB_INTEL_TOP_SWAP2_SUPPORT), 1)\n",\
"include $(CRB_DIR)$(PATH_SLASH)AmiCrbIntelTopSwap2$(PATH_SLASH)AmiCrbIntelTopSwap2.mak\n",\
"endif\n",\
"ifeq ($(SecureMod_SUPPORT), 1)\n",\
"include $(FWKey_DIR)$(PATH_SLASH)FWKey.mak\n",\
"include $(SecureMod_DIR)$(PATH_SLASH)SecureFlash.mak\n",\
"endif\n",\
"ifeq ($(MEUD_SUPPORT), 1)\n",\
"ifeq ($(AUTO_MEUD_SUPPORT), 1)\n",\
"include $(AUTO_MEUD_DIR)$(PATH_SLASH)AutoMeud.mak\n",\
"endif\n",\
"endif\n",\
"ifeq ($(BiosGuard_SUPPORT), 1)\n",\
"include $(BIOS_GUARD_PREPARE_PATH)$(PATH_SLASH)BiosGuardPrePareBuild.mak\n",\
"include $(BUILD_BIOS_PATH)$(PATH_SLASH)BiosGuard.mak\n",\
"endif\n",\
"include $(CRB_DIR)$(PATH_SLASH)Crb.mak\n",\
"ifeq ($(ME_ROM_IMAGE_BUILD_SUPPORT), 1)\n",\
"include $(ROM_IMAGE_DIR)$(PATH_SLASH)RomImage.mak\n",\
"endif\n",\
"ifeq ($(LenovoSelfhealingEC_RoT_SUPPORT), 1)\n",\
"include $(SELFHEALING_ECROT_DIR)$(PATH_SLASH)SelfhealingEcRot.mak\n",\
"endif\n"]
file.writelines(WriteLineSignList)
file.close()