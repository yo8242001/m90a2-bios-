# ***********************************************************************
# *                                                                     *
# *   Copyright (c) 1985-2019, American Megatrends International LLC.   *
# *                                                                     *
# *      All rights reserved. Subject to AMI licensing agreement.       *
# *                                                                     *
# ***********************************************************************

.PHONY : RebaseFspBinBaseAddress

Prepare : RebaseFspBinBaseAddress

ifeq ($(BUILD_OS), $(BUILD_OS_WINDOWS))
RebaseFspBinBaseAddress:
	$(RM) $(BUILD_DIR)\Fsp_Rebased*.fd
	$(FSP_BIN_PKG_TOOLS_DIR)\RebaseFspBinBaseAddress.exe Build\Platform.fdf $(FSP_BIN_PKG_DIR) $(FSP_BINARY_NAME) 0x70"
#	@REM FSP-M will be below FSP-T, to get the benefit of cache for low LLC SKU
#	$(CP) /y /b $(BUILD_DIR)\Fsp_Rebased_T.fd+$(BUILD_DIR)\Fsp_Rebased_M.fd $(BUILD_DIR)\Fsp_Rebased_M_T.fd
	@REM prefix pad.bin file which adds 0xC bytes of data (Note: Section will add 4 bytes of SECTION Header). This is done to align the FSP Header to 16 bytes
	$(CP) /y /b $(FSP_BIN_PKG_TOOLS_DIR)\pad.bin+$(BUILD_DIR)\Fsp_Rebased_S.fd $(BUILD_DIR)\Fsp_Rebased_S_padded.fd
else
RebaseFspBinBaseAddress:
	$(RM) $(BUILD_DIR)/Fsp_Rebased*.fd
	wineconsole $(FSP_BIN_PKG_TOOLS_DIR)/RebaseFspBinBaseAddress.exe Build/Platform.fdf $(FSP_BIN_PKG_DIR) $(FSP_BINARY_NAME) 0x70
#	@REM FSP-M will be below FSP-T, to get the benefit of cache for low LLC SKU
#	cat $(BUILD_DIR)/Fsp_Rebased_T.fd $(BUILD_DIR)/Fsp_Rebased_M.fd > $(BUILD_DIR)/Fsp_Rebased_M_T.fd
#	@REM prefix pad.bin file which adds 0xC bytes of data (Note: Section will add 4 bytes of SECTION Header). This is done to align the FSP Header to 16 bytes
	cat $(FSP_BIN_PKG_TOOLS_DIR)/pad.bin $(BUILD_DIR)/Fsp_Rebased_S.fd > $(BUILD_DIR)/Fsp_Rebased_S_padded.fd
endif
