#******************************************************************************
#******************************************************************************
#**                                                                          **
#**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
#**                                                                          **
#**                           All Rights Reserved.                           **
#**                                                                          **
#**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
#**                                                                          **
#**                         Phone (86)-512-57360204                          **
#**                                                                          **
#******************************************************************************
#******************************************************************************
#******************************************************************************
#**                                                                          **
#**                     (C)Copyright 1984-2009  Lenovo Group                 **
#**                                                                          **
#**                               All Rights Reserved                        **
#**                                                                          **
#**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
#**                                                                          **
#**                            Phone: 86-10-58868888                         **
#**                                                                          **
#******************************************************************************
#******************************************************************************

#**********************************************************************
# $Header: $
#
# $Revision: $
#
# $Date: $
#**********************************************************************
# Revision History
# ----------------
# $Log: $
# 
#**********************************************************************
#<AMI_FHDR_START>
#-----------------------------------------------------------------------
#
# Name: MiscFunctionPortingProtocol.mak
#
# Description:
#
#
#-----------------------------------------------------------------------
#<AMI_FHDR_END>
#**********************************************************************

Prepare : $(BUILD_DIR)/MiscFunctionPortingProtocolBuild.h

$(BUILD_DIR)/MiscFunctionPortingProtocolBuild.h :  $(BUILD_DIR)/token.mak
	$(ECHO) \
"#define BATTERY_LEVEL_LIST $(CheckBatteryLevelList)$(EOL)\
#define CPU_SPEED_LIST $(GetCpuSpeedList)$(EOL)\
#define CPU_FSB_LIST $(GetCpuFsbList)$(EOL)\
#define CPU_CORE_COUNT_LIST $(GetCpuCoreCountList)$(EOL)\
#define MEMORY_SPEED_LIST $(GetMemorySpeedList)$(EOL)\
#define ENHANCE_CHECK_CMOS_LIST $(EnhanceCheckCmosList)$(EOL)\
#define MAIN_SYSTEM_SUMMARY_ONBOARD_ETHERNET_LIST $(MainSystemSummaryOnboardEthernetList)$(EOL)\
#define MAIN_SYSTEM_SUMMARY_ONBOARD_AUDIO_LIST $(MainSystemSummaryOnboardAudioList)$(EOL)\
#define MEMORY_SIZE_LIST $(GetMemorySizeList)$(EOL)"\
> $(BUILD_DIR)/MiscFunctionPortingProtocolBuild.h

#******************************************************************************
#******************************************************************************
#**                                                                          **
#**                     (C)Copyright 1984-2009  Lenovo Group                 **
#**                                                                          **
#**                               All Rights Reserved                        **
#**                                                                          **
#**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
#**                                                                          **
#**                            Phone: 86-10-58868888                         **
#**                                                                          **
#******************************************************************************
#******************************************************************************
#******************************************************************************
#**                                                                          **
#**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
#**                                                                          **
#**                           All Rights Reserved.                           **
#**                                                                          **
#**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
#**                                                                          **
#**                         Phone (86)-512-57360204                          **
#**                                                                          **
#******************************************************************************
#******************************************************************************
