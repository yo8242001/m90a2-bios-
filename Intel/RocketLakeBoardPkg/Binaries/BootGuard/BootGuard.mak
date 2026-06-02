#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

ifeq ($(INTEL_BOOT_GUARD_SUPPORT), 1)
.PHONY : CopyAcmBin

IS_FV_BB_SIZE_VALID : CopyAcmBin

CopyAcmBin:
	@$(ECHO) "----- Copy BootGuard ACM to $(BOOT_GUARD_ACM_DIR)."
	$(CP) $(BINARIES_BOOTGUARD_FILE_PATH)$(PATH_SLASH)ACM$(PATH_SLASH)$(MODIFY_ACMSIZE_FILENAME) $(BOOT_GUARD_ACM_DIR)
endif
