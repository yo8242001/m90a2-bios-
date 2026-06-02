# ***********************************************************************
# *                                                                     *
# *   Copyright (c) 1985-2019, American Megatrends International LLC.   *
# *                                                                     *
# *      All rights reserved. Subject to AMI licensing agreement.       *
# *                                                                     *
# ***********************************************************************
.PHONY : SetBuildOptionArguments

Prepare : SetBuildOptionArguments

SetBuildOptionArguments:
ifneq ($(DSC_SIPKG_FEATURE_BUILD_OPTIONS),"")
### Set SiPkg Build Option Arguments ###
export DSC_SIPKG_FEATURE_BUILD_OPTIONS
endif