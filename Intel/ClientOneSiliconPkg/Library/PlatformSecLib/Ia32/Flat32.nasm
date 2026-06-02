;; @file
;  This is the code that goes from real-mode to protected mode.
;  it consumes the reset vector.
;
; @copyright
;  INTEL CONFIDENTIAL
;  Copyright 1999 - 2020 Intel Corporation.
;
;  The source code contained or described herein and all documents related to the
;  source code ("Material") are owned by Intel Corporation or its suppliers or
;  licensors. Title to the Material remains with Intel Corporation or its suppliers
;  and licensors. The Material may contain trade secrets and proprietary and
;  confidential information of Intel Corporation and its suppliers and licensors,
;  and is protected by worldwide copyright and trade secret laws and treaty
;  provisions. No part of the Material may be used, copied, reproduced, modified,
;  published, uploaded, posted, transmitted, distributed, or disclosed in any way
;  without Intel's prior express written permission.
;
;  No license under any patent, copyright, trade secret or other intellectual
;  property right is granted to or conferred upon you by disclosure or delivery
;  of the Materials, either expressly, by implication, inducement, estoppel or
;  otherwise. Any license under such intellectual property rights must be
;  express and approved by Intel in writing.
;
;  Unless otherwise agreed by Intel in writing, you may not remove or alter
;  this notice or any other notice embedded in Materials by Intel or
;  Intel's suppliers or licensors in any way.
;
;  This file contains a 'Sample Driver' and is licensed as such under the terms
;  of your license agreement with Intel or your vendor. This file may be modified
;  by the user, subject to the additional terms of the license agreement.
;
;@par Specification Reference:
;
;;


;AMI_OVERRIDE_START >>>
#if FixedPcdGetBool(PcdFspBinaryEnable) == 0
#include "AmiSecSettings.h"
#endif
;AMI_OVERRIDE_END <<<
%include "PlatformNasm.inc"
%include "ChipsetNasm.inc"
%include "SecCoreNasm.inc"

#ifndef FSP_FLAG
extern   ASM_PFX(SecStartup)
;AMI_OVERRIDE_START >>>
extern   ASM_PFX(SecPlatformLibEntry)
extern   ASM_PFX(SECCoreAtPowerOn)
extern   ASM_PFX(BeforeSECEntry)
global   ASM_PFX(SecPlatformLibEntryEnd)
global   ASM_PFX(SECCoreAtPowerOnEnd)
global   ASM_PFX(BeforeSECEntryEnd)
;AMI_OVERRIDE_END <<<
#endif
extern   ASM_PFX(SecHostBridgeInit)

extern   ASM_PFX(PcdGet32 (PcdTemporaryRamBase))
extern   ASM_PFX(PcdGet32 (PcdTemporaryRamSize))
#ifndef FSP_FLAG
extern   ASM_PFX(PcdGet64 (PcdPciExpressBaseAddress))
#endif
extern   ASM_PFX(PcdGet64 (PcdMchBaseAddress))
extern   ASM_PFX(PcdGet32 (PcdFlashMicrocodeFvBase))
extern   ASM_PFX(PcdGet32 (PcdFlashMicrocodeFvSize))

;AMI_OVERRIDE_START >>>
#if 0
extern   ASM_PFX(SearchAndLoadMicrocode)
#endif
;AMI_OVERRIDE_END <<<
extern   ASM_PFX(SecCarInit)

SECTION .text

;_TEXT_REALMODE      SEGMENT PARA PUBLIC USE16 'CODE'
;                   ASSUME  CS:_TEXT_REALMODE, DS:_TEXT_REALMODE
global ASM_PFX(_TEXT_REALMODE)
ASM_PFX(_TEXT_REALMODE):
;------------------------------------------------------------------------------
;
;  SEC "Security" Code module.
;
;  Transition to non-paged flat-model protected mode from a
;  hard-coded GDT that provides exactly two descriptors.
;  This is a bare bones transition to protected mode only
;  used for while in PEI and possibly DXE.
;
;  IA32 specific cache as RAM modules
;
;  After enabling protected mode, a far jump is executed to
;  TransferToPEI using the newly loaded GDT.
;  This code also enables the Cache-as-RAM
;
;  RETURNS:    none
;
;  MMX Usage:
;              MM0 = BIST State
;              MM3 = Patch Revision
;              MM4 = Patch Pointer
;              MM5 = Save time-stamp counter value high32bit
;              MM6 = Save time-stamp counter value low32bit.
;              MM7 = Used in CALL_MMX & RET_ESI macro
;
;------------------------------------------------------------------------------

; Reset Boot Flow Start
#ifndef FSP_FLAG
global ASM_PFX(_ModuleEntryPoint)
ASM_PFX(_ModuleEntryPoint):
BITS    16
  ;
  ; Save BIST state in MM0
  ;
  fninit                                ; clear any pending Floating point exceptions
  movd    mm0, eax

  ;
  ; Save time-stamp counter value
  ; rdtsc load 64bit time-stamp counter to EDX:EAX
  ;
  rdtsc
  movd    mm5, edx
  movd    mm6, eax

;AMI_OVERRIDE_START >>> This code is for detecting cpu only reset, if happened, change to chipset reset.
#if 0
;----------------------------------------------------------------------------------------
; "Merlin" support
;----------------------------------------------------------------------------------------
  xor     eax, eax
  mov     es, ax
  mov     ax, cs
  mov     ds, ax

;******************************************************************************
; BEGIN WARM-START CHANGE
;******************************************************************************
;
; PLATFORM-SPECIFIC EQUATES!
; These equates define an address which has the following requirements
; on the target platform:
; 1. After booting DOS, the memory is not used by other DOS applications
;    or drivers (thus very platform/configuration specific).
;    Minimum of roughly 8 bytes required.
; 2. The memory contents and address range are not affected by an INIT
; 3. By default, after booting DOS, the first 4 bytes at this address
;    contain either 0 (cleared memory) or 0xFFFFFFFF.
; 4. After booting DOS, the memory is writable
;
; It's expected that a manual inspection (using ITP) is performed to ensure
; that the requirements are met. If the manual inspection fails, then a
; different address must be identified, the below two equates must be
; changed accordingly, and the platform firmware must be rebuilt.
; Note that simply changing the platform hardware configuration could
; break this firmware because drivers may be loaded differently in
; memory, potentially using the address arbitrarily chosen here.
;
  ;
  ; Check if value in magic address contains non-zero/non-FF value.
  ; It should actually contain executable code, typically a jmp
  ; instruction.
  ;
  mov ax, MAGIC_SEG
  mov es, ax
  mov al, BYTE [es:MAGIC_ADDRESS_IN_SEG]

  ;
  ; 0EAh is the FAR JMP opcode that Merlin inserts
  ;
  cmp al, 0EAh
  jz LegacyBiosWarmStart
#endif
; AMI_OVERRIDE_END <<< This code is for detecting cpu only reset, if happened, change to chipset reset.

  ;
  ; Check INIT#
  ; Trigger warm reset if PCIEBAR register is not in reset/default value state
  ;
  mov eax, 80000060h ;PCIEX_BAR_REG B0:D0:F0:R60
  mov dx,  0CF8h
  out dx,  eax
  mov dx,  0CFCh
  in  eax, dx
  cmp eax, 0
  jz  NotWarmStart

  ;
  ; @note Issue warm reset, since if CPU only reset is issued not all MSRs are restored to their defaults
  ;
  mov dx, 0CF9h
  mov al, 06h
  out dx, al

;AMI_OVERRIDE_START >>> This code is for detecting cpu only reset, if happened, change to chipset reset.
#if 0
LegacyBiosWarmStart:
  ;
  ; Check 0ffff1h again to see is it warm reset
  ;
  mov eax, DWORD [es:MAGIC_ADDRESS_IN_SEG + 1]  
  cmp eax, 0f000e05bh
  jne NotWarmStart
  ;
  ; Check APIC_BASE_MSR.BIT8 to see if we're the BSP
  ;
  mov cx, MSR_APIC_BASE
  rdmsr
  test ah, 1
  jz TightLoop
  ;
  ; We're the BSP, so jump to the magic address.
  ;
  DB  0EAh
  DW  MAGIC_ADDRESS_IN_SEG
  DW  MAGIC_SEG

  ; Not reached
#endif
; AMI_OVERRIDE_END <<< This code is for detecting cpu only reset, if happened, change to chipset reset.

NotWarmStart:

  ;
  ; Enter Protected mode.
  ;
  STATUS_CODE (01h)                     ; BSP_PROTECTED_MODE_START
  mov     esi,   GdtDesc
  DB      66h
  lgdt   [cs:si]     ;fword
  mov     eax, cr0                      ; Get control register 0
  or      eax, 00000003h                ; Set PE bit (bit #0) & MP bit (bit #1)
  mov     cr0, eax                      ; Activate protected mode
  mov     eax, cr4                      ; Get control register 4
  or      eax, 00000600h                ; Set OSFXSR bit (bit #9) & OSXMMEXCPT bit (bit #10)
  mov     cr4, eax

  ;
  ; Now we're in Protected16
  ; Set up the selectors for protected mode entry
  ;
  mov     ax, SYS_DATA_SEL
  mov     ds, ax
  mov     es, ax
  mov     fs, ax
  mov     gs, ax
  mov     ss, ax

  ;
  ; Go to Protected32
  ;
  mov     esi, ASM_PFX(NemInitLinearAddress)
  jmp     far dword [cs:si]

TightLoop:
  cli
  hlt
  jmp     TightLoop
#endif

;_TEXT_PROTECTED_MODE      SEGMENT PARA PUBLIC USE32 'CODE'
;                          ASSUME  CS:_TEXT_PROTECTED_MODE, DS:_TEXT_PROTECTED_MODE
global ASM_PFX(_TEXT_PROTECTED_MODE)
ASM_PFX(_TEXT_PROTECTED_MODE):

;
;args 1:ReturnAddress 2: MmxRegister
;
#ifdef FSP_FLAG
%macro LOAD_MMX_EXT  2
  mov     esi, %1
  movd    %2, esi              ; save ReturnAddress into MM7
%endmacro


;
;args 1:RoutineLabel 2:MmxRegister
;
%macro CALL_MMX_EXT    2
  mov     esi,  %%ReturnAddress
  movd    %2, esi              ; save ReturnAddress into MM7
  jmp     %1
%%ReturnAddress:
%endmacro

;
;args 1:MmxRegister
;
%macro RET_ESI_EXT 1
  movd    esi, %1              ; restore ESP from MM7
  jmp     esi
%endmacro
#endif; FSP_FLAG


;
;args 1:RoutineLabel
;
%macro CALL_MMX 1

  mov     esi,  %%ReturnAddress
  movd    mm7, esi                      ; save ReturnAddress into MM7
  jmp     %1
%%ReturnAddress:

%endmacro


;
;args none
;
%macro RET_ESI 0

  movd    esi, mm7                      ; restore ESP from MM7
  jmp     esi

%endmacro


;
;args 1:RoutineLabel
;
%macro CALL_EBP  1

  mov     ebp,  %%ReturnAddress
  jmp     %1
%%ReturnAddress:

%endmacro


;
;args none
;
%macro RET_EBP  0

  jmp     ebp                           ; restore ESP from EBP

%endmacro

align 4

global ASM_PFX(ProtectedModeSecStart)
ASM_PFX(ProtectedModeSecStart):
BITS    32
#ifndef FSP_FLAG
;AMI_OVERRIDE_START >>>
; Invoke the SecCore Init hook for other components to hook functions
  jmp     ASM_PFX(SecPlatformLibEntry)
ASM_PFX(SecPlatformLibEntryEnd):
  jmp     ASM_PFX(SECCoreAtPowerOn)
ASM_PFX(SECCoreAtPowerOnEnd):
;AMI_OVERRIDE_END <<<
  STATUS_CODE (02h)
;AMI_OVERRIDE_START >>> 
  ;CALL_MMX  ASM_PFX(EarlyMicrocodeUpdate)
  CALL_MMX  ASM_PFX(VeryEarlyMicrocodeUpdate)
;AMI_OVERRIDE_END <<<

  STATUS_CODE (03h)
  CALL_MMX  ASM_PFX(SecPlatformInit)

  STATUS_CODE (04h)
  CALL_MMX  ASM_PFX(SecCarInit)

  STATUS_CODE (05h)
  CALL_MMX  ASM_PFX(EstablishStack)

  STATUS_CODE (06h)
  jmp  ASM_PFX(CallPeiCoreEntryPoint)
#endif ;FSP_FLAG

;
; Perform early platform initialization
;

global ASM_PFX(SecPlatformInit)
ASM_PFX(SecPlatformInit):

  CALL_EBP  ASM_PFX(SecHostBridgeInit)

  ;
  ; Enable HPET decode in PCH.
  ;
#ifdef FSP_FLAG
  ;
  ; Read PCI Express base address
  ;
  mov     eax,  PCIEX_BAR_REG
  mov     dx,   0CF8h
  out     dx,   eax
  mov     dx,   0CFCh
  in      eax,  dx
  and     eax,  0xFC000000
  mov     esi,  eax
#else
  mov     esi, DWORD  [ASM_PFX(PcdGet64(PcdPciExpressBaseAddress))]
#endif
  add     esi, PCH_HPET_REG
  mov     al,  PCH_HPET_AE
  mov     Byte  [esi], al
  mov     al,  Byte [esi]                     ; read back
  xor     eax, eax
  mov     esi, HPET_COMP_1
  mov     Dword [esi], eax
  mov     esi, HPET_COMP_2
  mov     Dword  [esi], eax
  RET_ESI

;AMI_OVERRIDE_START >>>
#if FixedPcdGetBool(PcdFspBinaryEnable) == 0
;
; Load MCU path, if not already loaded from FIT table
;
global ASM_PFX(VeryEarlyMicrocodeUpdate)
ASM_PFX(VeryEarlyMicrocodeUpdate):
%if EARLY_MICROCODE_SUPPORT
    xor     eax, eax
    xor     edx, edx
    mov     ecx, MSR_IA32_BIOS_SIGN_ID
    wrmsr
    mov     eax, 01h
    cpuid
    mov     ecx, MSR_IA32_BIOS_SIGN_ID
    rdmsr                               ; CPU PatchID -> EDX
    cmp     edx, 0                      ; If microcode has been updated
    jnz     uc_exit                     ; Skip if patch already loaded
    
#if defined(AMI_MICROCODE_SPLIT_BB_UPDATE) && AMI_MICROCODE_SPLIT_BB_UPDATE
    mov     ebx, AMI_FV_MICROCODE_UPDATE_BASE
FindMicrocodeFv:
#else
    mov     ebx, AMI_FV_MICROCODE_BASE
#endif
    mov     edx, ebx
    cmp     dword [edx + FV_SIGNATURE], 'HVF_'
    jne     Microcode_Not_Found             ;Corrupt FV?
    mov     eax, [edx + FV_HDR_LENGTH]
    and     eax, 0ffffh                     ;Get 16 bit FV header length
    add     ebx,  eax                       ;ebx = start of FFS
    jc      Microcode_Not_Found             ;Corrupt FV?

    movzx   eax, word [edx + FV_EXT_HDR_OFFSET] ;Optional Header
    cmp ax, 0                               ;Optional exteneded header ?
    je  .0
    lea eax, [edx + eax]                    ;eax = extended header

    mov ecx, [eax + FV_EXT_HDR_SIZE]        ;ecx = extended header size
    mov ebx, eax
    add ebx, ecx
    jc  Microcode_Not_Found                 ;Corrupt FV?
.0:

    add     ebx, 7                          ;Align to 8-bytes for FFs
    and     ebx, ~7

    add     edx, [edx + FV_LENGTH]          ;edx = end of FV.
    jz      .1                              ;zf if Boot Block
    jc      Microcode_Not_Found             ;Corrupt FV?
.1:
    dec     edx                             ;edx = End of FFS

;---Find File ---
;ebx = Start of FFS
;edx = End of FFS
Get_Next_File:
    cmp     byte [ebx + FFS_TYPE], 0f0h ;iqnore guid for pad type
    je  .2
    cmp     dword [ebx], -1     ;Is in end of files, but not firmware volume.
    je      File_not_found
.2:
    mov     ecx, 4
    mov     esi, ebx
    mov     edi, ASM_PFX(MICOCODE_FFS_GUID)
    ;compare file guid
    repe    cmpsd
    je      Found_File
;---get next file--
    ;get file length and add to ebx
    mov     eax, [ebx + FFS_LENGTH]
    and     eax, 0ffffffh           ;eax = File length (24 bits)
    add     ebx, eax                ;next file
    ;align file
    add     ebx, 7
    jc      Microcode_Not_Found     ;Check for wrap-around if bad data.
    and     ebx, ~7

    mov     eax, ebx
    add     eax, FFS_HDR_LENGTH     ;eax is microcode data
    cmp     eax, edx                ;Is end of firmware volume?
    jb      Get_Next_File
File_not_found:
    jmp     Microcode_Not_Found
;---Found File---
Found_File:
;ebx = Start of Microcode FFS
;edx = End of FFS + 1

;---Search micocode for match.---
    mov     edi, ebx

    mov     eax, [ebx + FFS_LENGTH]
    and     eax, 0ffffffh           ;eax = File length (24 bits)
    add     edi, eax                ;edi = end of file
    jc      Microcode_Not_Found     ;Check for wrap-around if bad data.

#if defined(AMI_MPDTable_CREATED) && AMI_MPDTable_CREATED
    movzx   eax, word [edi-2]           ;eax = MPDT length
    sub     edi, eax                        ;edi = end of microcodes.
#endif

    add     ebx, FFS_HDR_LENGTH
    jc      Microcode_Not_Found     ;Check for wrap-around if bad data.

    mov     esi, ebx

    mov     eax, 1
    cpuid               ; EAX = CPU signature.

    mov     ebx, eax    ;ebx = CPU signature

    mov     ecx, 17h
    rdmsr               ;read CPUS flags

    shr     edx, 18
    and     dl, 7       ;dl = CPU FLAG
    mov     cl, dl
    mov     dl, 1
    shl     dl, cl      ;dl = bit set for CPU flag

    xchg    ebx, esi    ;ebx = ptr, esi = signature

Next_Microcode:
    cmp     ebx, edi                ;Check to see if microcode at end of FFS File.
    jae     Microcode_Not_Found

    cmp     dword [ebx], 1 ;Check if correct header revision
    jne     Microcode_Not_Found

    mov     ecx, 2048   ;total size if data size in field = 0.
    cmp     dword [ebx + uCODE_DATA_SIZE], 0
    jz      .3
    mov     ecx, [ebx + uCODE_TOTAL_SIZE]   ;Get total size.
.3:

    cmp     esi, [ebx + uCODE_CPU_SIGNATURE]
    jne     Check_Ext_Sig

    mov     eax, ebx                        ;Store uC addr in eax, so if jnz succeeds.
    test    dl, [ebx + uCODE_CPU_FLAGS]     ;uC flags match?
    jnz     Exit_Find_Microcode

Check_Ext_Sig:
    mov     ebp, [ebx + uCODE_TOTAL_SIZE]   ;Get total size.
    mov     eax, [ebx + uCODE_DATA_SIZE]    ;Get Data Size
    add     eax, 48
    cmp     ebp, eax
    jbe     Find_Next_Microcode             ;No extended signature.

    mov     ecx, [ebx + eax]                ;Get extended signature.
    cmp     ecx, 20
    jae     Microcode_Not_Found             ;Corrupt?
    lea     ebp, [ebx + eax + 20]           ;First Proc Signature.

Check_Ext_Sig_Loop:
    cmp     [ebp], esi                      ;Check Signature
    jne     Next_Ext_Sig

    mov     eax, ebx
    test    dl, [ebp + 4]                   ;Check processor flags
    jnz     Exit_Find_Microcode
Next_Ext_Sig:
    add     ebp, 12
    loop    Check_Ext_Sig_Loop
    mov     ecx, [ebx + uCODE_TOTAL_SIZE]   ;Get total size.
Find_Next_Microcode:
    ;align to next block size
#if defined(AMI_PACK_MICROCODE) && AMI_PACK_MICROCODE
    add     ecx, 15
    and     ecx, 0fffffff0h
#else
    add     ecx, MICROCODE_BLOCK_SIZE - 1
    and     ecx, ~(MICROCODE_BLOCK_SIZE - 1)
#endif
    add     ebx, ecx
    jc      Microcode_Not_Found             ;Overflow - bad data.
    jmp     Next_Microcode

Microcode_Not_Found:
#if defined(AMI_MICROCODE_SPLIT_BB_UPDATE) && AMI_MICROCODE_SPLIT_BB_UPDATE
    cmp     ebx, AMI_FV_MICROCODE_BASE
    jae     .5
    mov     ebx, AMI_FV_MICROCODE_BASE
    jmp     FindMicrocodeFv
.5:
#endif

    xor     eax, eax
Exit_Find_Microcode:
    or      eax, eax
    jz      uc_exit             ;No microcode found:
    
    ;Update microcode
    mov     ecx, 79h
    xor     edx, edx
    add     eax, 48     ;eax = Update data
    wrmsr               ;Update microcode
uc_exit:

%endif
    RET_ESI
#endif
;AMI_OVERRIDE_END <<<

;
; Establish Stack
;

global ASM_PFX(EstablishStack)
ASM_PFX(EstablishStack):
  ;
  ; Enable STACK
  ;
  RET_ESI


;
; This is the entry point to PEI phase
;

global ASM_PFX(CallPeiCoreEntryPoint)
ASM_PFX(CallPeiCoreEntryPoint):
  ;
  ; Set stack top pointer
  ;
  mov     esp, DWORD [ASM_PFX(PcdGet32 (PcdTemporaryRamBase))]
  add     esp, DWORD [ASM_PFX(PcdGet32 (PcdTemporaryRamSize))]

  ;
  ; Push CPU count to stack first, then AP's (if there is one)
  ; BIST status, and then BSP's
  ;
  mov     ch, 01 ; for client we have only one BSP
  movzx   ecx, ch

  ; Save number of BSPs
  push  ecx

GetSbspBist:
  ; Save SBSP BIST
  movd  eax, mm0
  push  eax

  ; Save SBSP APIC ID
  movd  eax, mm1
  shr   eax, BspApicIdSaveStart               ; Resume APIC ID
  push  eax

  ; Save Time-Stamp Counter
  movd eax, mm5
  push eax

  movd eax, mm6
  push eax

TransferToSecStartup:

  ; Switch to "C" code
  STATUS_CODE (0Ch)

  ;
  ; Pass entry point of the PEI core
  ;
  mov     edi, PEI_CORE_ENTRY_BASE      ; 0FFFFFFE0h
  push    DWORD  [ds:edi]

  ;
  ; Pass BFV into the PEI Core
  ;
  mov     edi, FV_MAIN_BASE             ; 0FFFFFFFCh
  push    DWORD  [ds:edi]

  ; @todo ECPoverride: SecStartup entry point needs 4 parameters
  push    DWORD [ASM_PFX(PcdGet32 (PcdTemporaryRamBase))]

  ;
  ; Pass stack size into the PEI Core
  ;
  push    DWORD [ASM_PFX(PcdGet32 (PcdTemporaryRamSize))]

  ;
  ; Pass Control into the PEI Core
  ;
#ifndef FSP_FLAG
;AMI_OVERRIDE_START >>>
  jmp     ASM_PFX(BeforeSECEntry)
ASM_PFX(BeforeSECEntryEnd):
;AMI_OVERRIDE_END <<<
  call ASM_PFX(SecStartup)
#endif

;AMI_OVERRIDE_START >>>
#if 0
;AMI_OVERRIDE_END <<<
;
; Load MCU path, if not already loaded from FIT table
;

global ASM_PFX(EarlyMicrocodeUpdate)
ASM_PFX(EarlyMicrocodeUpdate):
    mov     esi, DWORD [ASM_PFX(PcdGet32 (PcdFlashMicrocodeFvBase))]
    movzx   ebx, WORD  [esi + FVHEADER_LEN_OFF]
    add     esi, ebx
    add     esi,  FFSHEADER_LEN ; add FFS header

    mov     edi, DWORD [ASM_PFX(PcdGet32 (PcdFlashMicrocodeFvBase))]
    mov     ebx, DWORD [ASM_PFX(PcdGet32 (PcdFlashMicrocodeFvSize))]
    add     edi, ebx                    ; End addr of uCodes.

    CALL_EBP  ASM_PFX(SearchAndLoadMicrocode)

    RET_ESI
;AMI_OVERRIDE_START >>>
#endif
;AMI_OVERRIDE_END <<<

align 16

;
; GDT[0]: 0x00: Null entry, never used.
;
NULL_SEL        EQU $ - GDT_BASE        ; Selector [0]
GDT_BASE:
BootGdtTable        DD  0
                    DD  0
;
; Linear data segment descriptor
;
LINEAR_SEL      EQU $ - GDT_BASE        ; Selector [0x8]
    DW  0FFFFh                          ; limit 0xFFFFF
    DW  0                               ; base 0
    DB  0
    DB  092h                            ; present, ring 0, data, expand-up, writable
    DB  0CFh                            ; page-granular, 32-bit
    DB  0
;
; Linear code segment descriptor
;
LINEAR_CODE_SEL EQU $ - GDT_BASE        ; Selector [0x10]
    DW  0FFFFh                          ; limit 0xFFFFF
    DW  0                               ; base 0
    DB  0
    DB  09Bh                            ; present, ring 0, data, expand-up, not-writable
    DB  0CFh                            ; page-granular, 32-bit
    DB  0
;
; System data segment descriptor
;
SYS_DATA_SEL    EQU $ - GDT_BASE        ; Selector [0x18]
    DW  0FFFFh                          ; limit 0xFFFFF
    DW  0                               ; base 0
    DB  0
    DB  093h                            ; present, ring 0, data, expand-up, not-writable
    DB  0CFh                            ; page-granular, 32-bit
    DB  0

;
; System code segment descriptor
;
SYS_CODE_SEL    EQU $ - GDT_BASE        ; Selector [0x20]
    DW  0FFFFh                          ; limit 0xFFFFF
    DW  0                               ; base 0
    DB  0
    DB  09Ah                            ; present, ring 0, data, expand-up, writable
    DB  0CFh                            ; page-granular, 32-bit
    DB  0
;
; Spare segment descriptor
;
SYS16_CODE_SEL  EQU $ - GDT_BASE        ; Selector [0x28]
    DW  0FFFFh                          ; limit 0xFFFFF
    DW  0                               ; base 0
    DB  0Eh                             ; Changed from F000 to E000.
    DB  09Bh                            ; present, ring 0, code, expand-up, writable
    DB  00h                             ; byte-granular, 16-bit
    DB  0
;
; Spare segment descriptor
;
SYS16_DATA_SEL  EQU $ - GDT_BASE        ; Selector [0x30]
    DW  0FFFFh                          ; limit 0xFFFF
    DW  0                               ; base 0
    DB  0
    DB  093h                            ; present, ring 0, data, expand-up, not-writable
    DB  00h                             ; byte-granular, 16-bit
    DB  0

;
; Spare segment descriptor
;
SPARE5_SEL      EQU $ - GDT_BASE        ; Selector [0x38]
    DW  0                               ; limit 0
    DW  0                               ; base 0
    DB  0
    DB  0                               ; present, ring 0, data, expand-up, writable
    DB  0                               ; page-granular, 32-bit
    DB  0
GDT_SIZE        EQU $ - BootGdtTable    ; Size, in bytes

GdtDesc:                                ; GDT descriptor
    DW  GDT_SIZE - 1                    ; GDT limit
    DD   BootGdtTable             ; GDT base address

;AMI_OVERRIDE_START >>>
#if FixedPcdGetBool(PcdFspBinaryEnable) == 0
ASM_PFX(MICOCODE_FFS_GUID):
    dd  17088572h
    dw  377Fh
    dw  44efh
    db  8Fh,4Eh,0B0h,9Fh,0FFh,46h,0A0h,70h
#endif
;AMI_OVERRIDE_END <<<

ASM_PFX(NemInitLinearAddress):
NemInitLinearOffset:
    DD  ASM_PFX(ProtectedModeSecStart)  ; Offset of our 32 bit code
    DW  LINEAR_CODE_SEL
