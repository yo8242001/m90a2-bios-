//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************
;; $Header:\LenovoPkg\Library\SHA1Lib\Sha1transform_X64.asm   2012/12/4 11:00:11 
;;
;; $Revision: 1
;; $Date:2012/12/4 11:00:17

;; $Revision: 2
;; $Date:2020/6/5 11:00:17
;;******************************************************************************
;; Revision History
;; ----------------
;; $Log:\LenovoPkg\Library\SHA1Lib\Sha1transform_X64.nasm
;;
;; 1. 2012/12/4 11:00:11 
;;   Initial Version.
;; 2. 2020/6/5 11:00:11
;;   the version for nasm. 
;;******************************************************************************
;;<AMI_FHDR_START>
;;
;; Name: Sha1transform_X64.nasm
;;
;; Description: 
;;
;;<AMI_FHDR_END>
;;******************************************************************************

SECTION .text     
 
%macro  CALCWr  2
    xor     %1, [%2 - 14*4]
    xor     %1, [%2 - 8*4]
    xor     %1, [%2 - 3*4]
    rol     %1, 1
    mov     [%2], %1
%endmacro
 
%macro CALCW  2
    mov     %1, [%2 - 16*4]
    CALCWr  %1, %2
%endmacro
       
;;
%macro S_ABC 5

    ror     %2, 2                        ; B >>>= 2
    mov     %3, %2                       ; C <- B >>> 2
    mov     %2, %1                       ; B <- A
    rol     %1, 5                        ; A <<<= 5
    add     %1, eax                      ; A += F(B, C, D) + E
    mov     eax, [%5]                    ; eax <- Wi
    lea     %5, [%5 + 4]
    add     %1, %4                       ; A += K
    add     %1, eax                      ; A += Wi
%endmacro
;
;
; Round1: F(B, C, D) = BC + ~BD
;
%macro SHA1_R1  7
    mov     eax, %2                      ; eax <- B
    mov     r11d, %3
    not     eax                         ; eax <- ~B
    and     %3, %2                        ; C <- BC
    and     eax, %4                      ; eax <- ~BD
    or      eax, %3                     ; eax <- F(B, C, D)
    add     eax, %5                      ; eax <- F(B, C, D) + E
    mov     %5, %4                        ; E <- D
    mov     %4, r11d                     ; D <- C
    S_ABC   %1, %2, %3, %6,%7
    CALCWr  eax, %7 + 15*4

%endmacro
 
;
; Round2: F(B, C, D) = B^C^D
;
%macro SHA1_R2  7
    SHA1_R4 %1, %2, %3, %4, %5, %6, %7
    CALCWr  eax, %7 + 15*4
%endmacro

      
;
; Round3: F(B, C, D) = BC + BD + CD = B(C + D) + CD
;

%macro SHA1_R3  7
    mov     eax, %3                      ; eax <- C
    mov     r11d,%3
    or      eax, %4                      ; eax <- C + D
    and     %3, %4                        ; C <- CD
    and     eax, %2                      ; eax <- B(C + D)
    or      eax, %3                      ; eax <- F(B, C, D)
    add     eax, %5                      ; eax <- F(B, C, D) + E
    mov     %5, %4                        ; E <- D
    mov     %4, r11d                     ; D <- C
    S_ABC   %1, %2, %3, %6, %7
    CALCWr  eax, %7 + 15*4      
%endmacro          

;
; Round4: F(B, C, D) = B^C^D
;

%macro SHA1_R4  7  
    mov     eax, %2
    xor     eax, %3
    xor     eax, %4                      ; eax <- F(B, C, D)
    add     eax, %5                      ; eax += E
    mov     %5, %4                        ; E <- D
    mov     %4, %3                        ; D <- C
    S_ABC   %1, %2, %3, %6, %7
%endmacro 
            
;
; SHA1RND1
;                
            
%macro SHA1RND1 1
    or  rcx, 20
xx1:
SHA1_R1  ebx, edx, esi, edi, r10d, %1, rbp
    loop  xx1                 
%endmacro 

;
; SHA1RND2
;
 
%macro SHA1RND2 1
    or  rcx, 20
xx2:
SHA1_R2  ebx, edx, esi, edi, r10d, %1, rbp
    loop  xx2                 
%endmacro

;
; SHA1RND3
; 
%macro SHA1RND3 1
    or  rcx, 20
xx3:
SHA1_R3  ebx, edx, esi, edi, r10d, %1, rbp
    loop  xx3                 
%endmacro

;
; SHA1RND4
; 
%macro SHA1RND4 1
    or  rcx, 20
xx4:
SHA1_R4  ebx, edx, esi, edi, r10d, %1, rbp
    loop  xx4                 
%endmacro


;;------------------------------------------------------------------------------
;; Function Definitions
;;------------------------------------------------------------------------------

;/**
;    Procedure:   SHA1_transform
    
;    Description: 

;**/

global ASM_PFX(SHA1_transform)
ASM_PFX(SHA1_transform):

    push    rbp                         ; save rbp
    add     rsp, -80*4
    mov     rbp, rsp
    push    rcx                         ; stack is 10h aligned
    mov     rbx, rcx                    ; rbx <- addr of S
    push    10h
    pop     rcx                         ; rcx <- 10h
xx0:
    mov     eax, [rdx + rcx*4 - 4]      ; rdx = addr of M
    bswap   eax
    mov     [rbp + rcx*4 - 4], eax
    loop    xx0
    mov     edx, [rbx + 4]              ; edx <- S[1]
    mov     esi, [rbx + 8]              ; esi <- S[2]
    mov     edi, [rbx + 12]             ; edi <- S[3]
    mov     r10d, [rbx + 16]            ; r10d <- S[4]
    mov     ebx, [rbx]                  ; ebx <- S
    SHA1RND1 0x5a827999
    SHA1RND2 0x6ed9eba1
    SHA1RND3 0x8f1bbcdc
    CALCW   eax, rbp + 16*4
    or      rcx, 3
xx5:
    CALCW   eax, rbp + 16*4 + rcx*4
    loop    xx5
    SHA1RND4 0x0ca62c1d6
    pop     rax                         ; rax <- addr of States
    add     [rax], ebx
    add     [rax + 4], edx
    add     [rax + 8], esi
    add     [rax + 12], edi
    add     [rax + 16], r10d
    leave
    ret
    
global ASM_PFX(SHA1_bs64shl3)
ASM_PFX(SHA1_bs64shl3):    
    mov     rax, rcx
    shl     rax, 3
    bswap   rax
    ret


//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************