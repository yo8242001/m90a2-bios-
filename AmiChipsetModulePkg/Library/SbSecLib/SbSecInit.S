#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************
#<AMI_FHDR_START>
#----------------------------------------------------------------------------
#
# Name:  SBSECInit.S
#
# Description: Program any workaround or initialization needed before
#              enabling Cache as memory in the SEC stage
#
# Notes:       None of the chipset initialization is done at this point.
#              System is exactly as if came out of RESET.
#
#----------------------------------------------------------------------------
#<AMI_FHDR_END>

#include <Token.h>

# Externs
ASM_GLOBAL ASM_PFX(SECSB_EarlyInitEnd)

#PUBLIC SECSB_EarlyInit

# Define the equates here
.equ BIT00,           0x00000001
.equ BIT01,           0x00000002
.equ BIT02,           0x00000004
.equ BIT03,           0x00000008
.equ BIT04,           0x00000010
.equ BIT05,           0x00000020
.equ BIT06,           0x00000040
.equ BIT07,           0x00000080
.equ BIT08,           0x00000100
.equ BIT09,           0x00000200

.equ PCI_LPC_BASE,    0x8000F800
.equ LPC_SS,               0x2c
.equ LPC_REG_RCBA,  0xf0
.equ ICH_RCRB_CIR1,  0x88
.equ ICH_REG_NMI_SC,  0x61

.equ PCI_P2SB_BASE,    0x8000F900
.equ PCI_P2SB_SBREG_BAR,    0x10
.equ PCI_COMMAND_OFFSET,    0x04
.equ PCH_PCR_BASE,    0xFD000000
.equ PCR_PID_SMB,             0xC60000
.equ PCR_SMBUS_GC,   0x0C

.equ LPC_IO_DEC,         0x80
.equ LPC_GEN1_DEC,    0x84
.equ LPC_GEN2_DEC,    0x88
.equ LPC_GEN3_DEC,    0x8c
.equ LPC_GEN4_DEC,    0x90
.equ IO_DEC_DEFAULT,  0x370f0010

.equ RCRB_RTC_CONF,  0x3400   # RTC Configuration register 

.macro    RET_ESI
  movd    %mm7, %esi                     # restore ESP from MM7
  jmp     *%esi
.endm

#<AMI_PHDR_START>
#----------------------------------------------------------------------------
#
# Procedure: SECSB_EarlyInit
#
# Description: This routine initializes South bridge for PEI preparation
#
# Input: ESP BIST Info
#  EBP Reset ID (EDX at reset)
#  Stack not available
#
# Output: None
#
# Modified: All, except EBP and ESP
#
#----------------------------------------------------------------------------
#<AMI_PHDR_END>
ASM_GLOBAL ASM_PFX(SECSB_EarlyInit)
ASM_PFX(SECSB_EarlyInit):

        movb   $0x04, %al
        out       %al, $0x80 

 # Program 8259 Interrupt Controller to disable all interrupts
        movb   $0xff, %al
        out       %al, $0x21  # Mask off all interrupts in master 8259
        out       %al, $0xa1  # Mask off all interrupts in master 8259
                
        push %eax
        push %edx
# Enable PCR base address in PCH
#        mov $0x0CF8, %dx
#        movl $(PCI_P2SB_BASE + PCI_P2SB_SBREG_BAR), %eax
#        out %eax, %dx
#        add $0x4, %dx
#        movl $PCH_PCR_BASE, %eax
#        out %eax, %dx

# Enable P2SB MSE
#        mov $0x0CF8, %dx
#        movl $(PCI_P2SB_BASE + PCI_COMMAND_OFFSET), %eax
#        out %eax, %dx
#        add $0x4, %dx
#        movl $BIT01, %eax
#        out %eax, %dx
        
# Disable the Watchdog timer expiration from causing a system reset
        movl $(PCH_PCR_BASE + PCR_PID_SMB + PCR_SMBUS_GC), %eax
        movl (%eax), %edx
        orl   $BIT01, %edx
        movl %edx, (%eax)
        
         pop %edx
         pop %eax

TXT_WA_EarlyInitEnd:
                                        # <(P092010G)

#        jmp SEC_SIO_EarlyInit
SEC_SIO_EarlyInitEnd:

jmp ASM_PFX(SECSB_EarlyInitEnd)

#<AMI_PHDR_START>
#----------------------------------------------------------------------------
#
# Procedure: SEC_SIO_EarlyInit
#
# Description: This routine initializes IT8728F Port-80 for PEI preparation
#
# Input: None
#
# Output: None
#
# Modified: EAX and EBX
#
# Notes: Super I/O Chip is IT8728F
#
#----------------------------------------------------------------------------
#<AMI_PHDR_END>
ASM_GLOBAL ASM_PFX(SEC_SIO_EarlyInit)
ASM_PFX(SEC_SIO_EarlyInit):

        push %eax
        push %ebx

        # GCS - General Control and Status Register
        # [2]:Reserved Page Route
        #  0:Writes will be forwarded to LPC, shadowed within the PCH, and reads will be returned
        #    from the internal shadow
        #  1:Writes will be forwarded to PCI, shadowed within the PCH, and reads will be returned
        #    from the internal shadow.
#        mov ebx, (SB_RCBA + 3410h)
#        mov al, byte ptr [ebx]
#        and al, (BIT02)
#        jnz EXIT
        jmp EXIT

EXIT:
        pop %ebx
        pop %eax

RET_ESI

