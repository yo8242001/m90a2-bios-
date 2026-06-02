;***********************************************************************
;*                                                                     *
;*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
;*                                                                     *
;*      All rights reserved. Subject to AMI licensing agreement.       *
;*                                                                     *
;***********************************************************************

 DEFAULT REL
 SECTION .text

%macro _GETSEC 0
  DB      0Fh
  DB      037h
%endmacro

CAPABILITIES                  equ   0
CR4_SMXE                      equ   (1 << 14)


;-----------------------------------------------------------------------------
;-----------------------------------------------------------------------------
;  Procedure:   CheckSmxCapabilitiesOnChipset
;
;  Input:       None
;
;  Output:      None
;
;  Registers:   None are preserved
;
;  Description: Execute GETSEC[CAPABILITIES] to report the SMX capabilities
;               on chipset.
;
;-----------------------------------------------------------------------------
;-----------------------------------------------------------------------------
global ASM_PFX(CheckSmxCapabilitiesOnChipset)
ASM_PFX(CheckSmxCapabilitiesOnChipset):

    push    rbx

    ;
    ; Save cr4
    ;
    mov     rdx, CR4

    ;
    ; Enable SMXE
    ;
    mov     rax, CR4
    or      rax, CR4_SMXE
    mov     CR4, rax

    ;
    ; Call GETSEC[CAPABILITIES]
    ;
    mov     eax, CAPABILITIES        ; eax = CAPABILITIES
    mov     ebx, 0
    _GETSEC

    ;
    ; Restore cr4
    ;
    mov     CR4, rdx

    pop     rbx
    ret

