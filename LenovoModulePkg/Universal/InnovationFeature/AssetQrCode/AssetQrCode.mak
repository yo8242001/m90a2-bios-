#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************
Prepare: ConvertToByteArray

ConvertToByteArray:
	python $(ASSET_QR_CODE_DIR)$(PATH_SLASH)ConvertToByteArray.py $(BUILD_DIR) $(BMP_FILE_LIST)