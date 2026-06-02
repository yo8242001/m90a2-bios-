;***********************************************************************
;*                                                                     *
;*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
;*                                                                     *
;*      All rights reserved. Subject to AMI licensing agreement.       *
;*                                                                     *
;***********************************************************************

.686p
.xmm
.model small, c
.code

; Externs
EXTERN  SECCRB_EarlyInitEnd:NEAR32

; Define the equates here

;<AMI_PHDR_START>
;----------------------------------------------------------------------------
;
; Procedure:    SECCRB_EarlyInit
;
; Description:  This routine initializes CRB for SEC preparation
;
; Input:        ESP BIST Info
;               EBP Reset ID (EDX at reset)
;               Stack not available
;
; Output:       None
;
; Modified:     All, except EBP and ESP
;
; Notes:        NBSEC & SBSEC initialization is done at this point.
;----------------------------------------------------------------------------
;<AMI_PHDR_END>

SECCRB_EarlyInit     PROC PUBLIC
        jmp SECCRB_EarlyInitEnd
SECCRB_EarlyInit  ENDP

END

