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
# $Header: LenovoPkg\LenovoModulePkg.mak $
#
# $Revision: $
#
# $Date: $
#*************************************************************************
#<AMI_FHDR_START>
#
# Name:	LenovoModulePkg.mak
#
# Description:	Lenovo Module Pkg dependency
#
#<AMI_FHDR_END>
#*************************************************************************
Prepare : LENOVO_PKG_DEPEX_CHECK

LENOVO_PKG_DEPEX_CHECK:
# ifeq ($(RsdpPlus_SUPPORT),0)
# $(error   RsdpPlus_SUPPORT need Present and enable !!!)
# endif

#SS: AptioV;$/AptioV/Source/Modules/KeyboardLayouts
# ifeq ($(KeyboardLayouts_SUPPORT),0)
# $(error   KeyboardLayouts need Present and enable !!!)
# endif#ifeq ($(KeyboardLayouts_SUPPORT),0)

#if project do not support computrace ( computrace 1.0 or absolute ) function, can remove the error message
#AMI_TAG ifeq ($(LEM_FV_DATA_SUPPORT),0)
#AMI_TAG $(error   modify the project rom layout refer to FvData.txt ( Sample, PLEASE project case by case add LEM_FV_DATA FV ) then enable this token !!!)
#AMI_TAG endif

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