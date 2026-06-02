;***********************************************************************
;*                                                                     *
;*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
;*                                                                     *
;*      All rights reserved. Subject to AMI licensing agreement.       *
;*                                                                     *
;***********************************************************************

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

    push    ebx

    ;
    ; Save cr4
    ;
    mov     edx, CR4

    ;
    ; Enable SMXE
    ;
    mov     eax, CR4
    or      eax, CR4_SMXE
    mov     CR4, eax

    ;
    ; Call GETSEC[CAPABILITIES]
    ;
    mov     eax, CAPABILITIES        ; eax = CAPABILITIES
    mov     ebx, 0
    _GETSEC

    ;
    ; Restore cr4
    ;
    mov     CR4, edx

    pop     ebx
    ret
