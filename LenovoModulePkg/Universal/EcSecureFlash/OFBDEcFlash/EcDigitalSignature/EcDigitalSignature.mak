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
# $Header: 
#
# $Revision: $
#
# $Date: $
#*************************************************************************
#<AMI_FHDR_START>
#
# Name:	
#
# Description:	
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : CLEAN_EXIST_EC_FILES $(OUTPUT_SIGNED_EC_BIN) $(ORG_EC_BIN)

CLEAN_EXIST_EC_FILES:
	@if exist $(OUTPUT_SIGNED_EC_BIN) @del $(OUTPUT_SIGNED_EC_BIN)
	
$(OUTPUT_SIGNED_EC_BIN): $(ORG_EC_BIN) $(PADDING_BIN)
	echo hello 
	$(CRYPTCON) -s -k $(ECpriv) -f $(ORG_EC_BIN) -o $(BUILD_DIR)\ECRsa2048Sig.bin
	$(CRYPTCON) -w -k $(ECpub) -o $(BUILD_DIR)\pub.raw
	copy /y /b $(BUILD_DIR)\ECRsa2048Sig.bin+$(BUILD_DIR)\pub.raw /b $(BUILD_DIR)\ECRsa2048Cert.bin
	copy /y /b $(BUILD_DIR)\ECRsa2048Cert.bin+$(PADDING_BIN) /b $(BUILD_DIR)\ECRsa2048CertPadding.bin
	copy /y /b $(ORG_EC_BIN)+$(BUILD_DIR)\ECRsa2048CertPadding.bin /b $@

clean:
	@if exist $(BUILD_DIR)\ECRsa2048Sig.bin @del $(BUILD_DIR)\ECRsa2048Sig.bin
	@if exist $(BUILD_DIR)\pub.raw @del $(BUILD_DIR)\pub.raw
	@if exist $(BUILD_DIR)\ECRsa2048Cert.bin @del $(BUILD_DIR)\ECRsa2048Cert.bin
	@if exist $(BUILD_DIR)\ECRsa2048CertPadding.bin @del $(BUILD_DIR)\ECRsa2048CertPadding.bin
	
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