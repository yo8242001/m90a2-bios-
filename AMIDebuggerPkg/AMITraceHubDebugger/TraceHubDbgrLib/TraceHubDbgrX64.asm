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
; Name: TraceHubDbgrX64.asm
;
; Description:
; Contains debugger specific interrupt handlers
;
;<AMI_FHDR_END>
;*************************************************************************

data SEGMENT

PUBLIC          Interrupt3Handle
PUBLIC          Interrupt1Handle

.code
externdef  UpdateDbgbreakbuffer:near
Interrupt3Handle:

    cli
    
    push rcx
    xor rcx,rcx
    mov rcx, [rsp+0x8]
    push rcx
    call UpdateDbgbreakbuffer
    pop rcx
    pop rcx
    iretq

Interrupt1Handle:
    cli
    iretq               ; To override the default exception handler in BIOS,
                        ; to avoid Target halting on writing F1 opcode.

;<AMI_PHDR_START>
;-----------------------------------------------------------------------------
; 
; Procedure:    SpecialBpX64 
; 
; Description: 
; Gets InBuffer and OutBuffer address from Caller function,
; Configures the regsiters with AMI debugger specific data
; and issues opcode 0xF1
; 
; Input: 
; RCX - InBuffer Address
; RDX - OutBuffer Address
; 
; Output: 
; None
; 
; Modified: 
; RAX, RBX, RCX & RDX
; 
;---------------------------------------------------------------------------
;<AMI_PHDR_END>

SpecialBpX64   PROC PUBLIC
;Inbuffer = rcx
;Outbuffer = rdx

    push rcx
    push rdx
    push rbx
    push rax
    
    mov rbx, rcx            ;Move InBuffer address to RBX
    mov rcx, rdx            ;Move OutBuffer address to RCX

    xor rax, rax
    xor rdx, rdx

    mov eax, 0x494D4124     ;Set signature $AMI
    mov edx, 0x44485424     ;Set signature $THD
    
    DB 0xf1
    
    pop rax
    pop rbx
    pop rdx
    pop rcx
    ret
SpecialBpX64   ENDP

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
