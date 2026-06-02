;*************************************************************************
;*************************************************************************
;**                                                                     **
;**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
;**                                                                     **
;**                       All Rights Reserved.                          **
;**                                                                     **
;**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
;**                                                                     **
;**                       Phone: (770)-246-8600                         **
;**                                                                     **
;*************************************************************************
;*************************************************************************

;*************************************************************************
;<AMI_FHDR_START>
;
; Name: TraceHubDbgrIA32.asm
;
; Description:
; Contains debugger specific interrupt handlers
;
;<AMI_FHDR_END>
;*************************************************************************


.686p
.xmm
.model  flat,c

PUBLIC    Interrupt3Handle
PUBLIC    Interrupt1Handle

.data

.code
externdef  UpdateDbgbreakbuffer:near
Interrupt3Handle:

    cli
    push ecx
    xor ecx,ecx   
    mov ecx, [esp+4]  
    push ecx
    call UpdateDbgbreakbuffer
    pop ecx
    pop ecx   
    iretd

Interrupt1Handle:
    cli
    iretd    ; To override the default exception handler in BIOS, to avoid Target halting on writing F1 opcode.
    
END

;*************************************************************************
;*************************************************************************
;**                                                                     **
;**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
;**                                                                     **
;**                       All Rights Reserved.                          **
;**                                                                     **
;**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
;**                                                                     **
;**                       Phone: (770)-246-8600                         **
;**                                                                     **
;*************************************************************************
;*************************************************************************
