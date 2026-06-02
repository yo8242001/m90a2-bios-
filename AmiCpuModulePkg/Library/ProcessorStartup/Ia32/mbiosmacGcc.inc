#Inclusion guard
.ifndef	_mbiosmac_mac_
.equ	_mbiosmac_mac_,	1

#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

#---------------------------------------#
#	CHECK_POINT_INI						#
#---------------------------------------#
.ifndef check_point_ini
.macro check_point_ini xx
	movb  \xx, %al
	out   %al, $0x080
.endm
.endif

#<AMI_PHDR_START>
#----------------------------------------------------------------------------
#
# Name:		mSTART_PROC_NEAR
#
# Description:	
#
# Input:
#
#----------------------------------------------------------------------------
#<AMI_PHDR_END>

.macro mSTART_PROC_NEAR LabelName
	ASM_GLOBAL	ASM_PFX(\LabelName)
	ASM_PFX(\LabelName):
.endm


#<AMI_PHDR_START>
#----------------------------------------------------------------------------
#
# Name:		mBODY_JMP_PROC_NEAR
#
# Description:	
#
# Input:
#
#----------------------------------------------------------------------------
#<AMI_PHDR_END>

.macro mBODY_JMP_PROC_NEAR LabelID, LabelName
	jmp	    \LabelName
\LabelName\()End:
.endm

#<AMI_PHDR_START>
#----------------------------------------------------------------------------
#
# Name:		mEND_PROC_WITH_JMP_NEAR
#
# Description:	
#
# Input:
#
#----------------------------------------------------------------------------
#<AMI_PHDR_END>

.macro mEND_PROC_WITH_JMP_NEAR LabelName
	jmp	\LabelName\()End
.endm

#End of Inclusion guard
.endif	#_mbiosmac_mac_

