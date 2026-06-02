#line 1 "c:\\m90a2_2fa\\AmiModulePkg\\Library\\AmiMsftIntrinsicsLib\\Aulldvrm.asm"
#line 1 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\IA32\\AmiModulePkg\\Library\\AmiMsftIntrinsicsLib\\AmiMsftIntrinsicsLib\\DEBUG\\AutoGen.h"















#line 1 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"





















#line 1 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"




















#pragma pack()
#line 23 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"


























#line 50 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"












#pragma warning ( disable : 4214 )




#pragma warning ( disable : 4100 )





#pragma warning ( disable : 4057 )




#pragma warning ( disable : 4127 )




#pragma warning ( disable : 4505 )




#pragma warning ( disable : 4206 )











#pragma warning ( disable : 4701 )





#pragma warning ( disable : 4703 )

#line 109 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"

#line 111 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"




  
  
  

  
  
  
  typedef unsigned __int64    UINT64;
  
  
  
  typedef __int64             INT64;
  
  
  
  typedef unsigned __int32    UINT32;
  
  
  
  typedef __int32             INT32;
  
  
  
  typedef unsigned short      UINT16;
  
  
  
  
  typedef unsigned short      CHAR16;
  
  
  
  typedef short               INT16;
  
  
  
  
  typedef unsigned char       BOOLEAN;
  
  
  
  typedef unsigned char       UINT8;
  
  
  
  typedef char                CHAR8;
  
  
  
  typedef signed char         INT8;















































#line 213 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"





typedef UINT32  UINTN;




typedef INT32   INTN;
























































  
  
  
  











#line 296 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"







#line 304 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"















#line 320 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"

#line 322 "c:\\m90a2_2fa\\MdePkg\\Include\\Ia32\\ProcessorBind.h"

#line 23 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"





#pragma warning ( disable : 4200 )
#line 30 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"













#line 44 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
  
  
  
  
  
  
#line 51 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






  













#line 72 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"

  
    
    
    
    
    
  #line 80 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 81 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"







  






#line 96 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
    
    
    
    
    
    
  






#line 110 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 111 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






  









  
    
    
    
    
    
  #line 134 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 135 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"








  









  
    
    
    
    
    
  #line 160 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 161 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






  





#line 174 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
    
    
    
    
    
  #line 180 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 181 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
























  
#line 207 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"








  
#line 217 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"





typedef struct {
  UINT32  Data1;
  UINT16  Data2;
  UINT16  Data3;
  UINT8   Data4[8];
} GUID;




typedef struct {
  UINT8 Addr[4];
} IPv4_ADDRESS;




typedef struct {
  UINT8 Addr[16];
} IPv6_ADDRESS;




typedef UINT64 PHYSICAL_ADDRESS;




typedef struct _LIST_ENTRY LIST_ENTRY;




struct _LIST_ENTRY {
  LIST_ENTRY  *ForwardLink;
  LIST_ENTRY  *BackLink;
};
































































































































































































































































































































































#line 613 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"











#line 625 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"












































#line 670 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"




typedef CHAR8 *VA_LIST;






























































#line 738 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"




typedef UINTN  *BASE_LIST;











































#line 787 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"



#line 791 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"












  


#line 807 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






static_assert (sizeof (BOOLEAN) == 1, "sizeof (BOOLEAN) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT8)    == 1, "sizeof (INT8) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT8)   == 1, "sizeof (UINT8) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT16)   == 2, "sizeof (INT16) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT16)  == 2, "sizeof (UINT16) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT32)   == 4, "sizeof (INT32) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT32)  == 4, "sizeof (UINT32) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT64)   == 8, "sizeof (INT64) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT64)  == 8, "sizeof (UINT64) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (CHAR8)   == 1, "sizeof (CHAR8) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (CHAR16)  == 2, "sizeof (CHAR16) does not meet UEFI Specification Data Type requirements");








typedef enum {
  __VerifyUint8EnumValue = 0xff
} __VERIFY_UINT8_ENUM_SIZE;

typedef enum {
  __VerifyUint16EnumValue = 0xffff
} __VERIFY_UINT16_ENUM_SIZE;

typedef enum {
  __VerifyUint32EnumValue = 0xffffffff
} __VERIFY_UINT32_ENUM_SIZE;

static_assert (sizeof (__VERIFY_UINT8_ENUM_SIZE) == 4, "Size of enum does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (__VERIFY_UINT16_ENUM_SIZE) == 4, "Size of enum does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (__VERIFY_UINT32_ENUM_SIZE) == 4, "Size of enum does not meet UEFI Specification Data Type requirements");

















































































































typedef UINTN RETURN_STATUS;















































































































































































































































































































  void * _ReturnAddress(void);
  #pragma intrinsic(_ReturnAddress)
  











  
























#line 1304 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"














#line 1319 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"


#line 17 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\IA32\\AmiModulePkg\\Library\\AmiMsftIntrinsicsLib\\AmiMsftIntrinsicsLib\\DEBUG\\AutoGen.h"

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;



extern UINT64 _gPcd_SkuId_Array[];






#line 31 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\IA32\\AmiModulePkg\\Library\\AmiMsftIntrinsicsLib\\AmiMsftIntrinsicsLib\\DEBUG\\AutoGen.h"
#line 1 "c:\\m90a2_2fa\\AmiModulePkg\\Library\\AmiMsftIntrinsicsLib\\Aulldvrm.asm"
;*************************************************************************
;*************************************************************************
;**                                                                     **
;**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
;**                                                                     **
;**                       All Rights Reserved.                          **
;**                                                                     **
;**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
;**                                                                     **
;**                       Phone: (770)-246-8600                         **
;**                                                                     **
;*************************************************************************
;*************************************************************************
;------------------------------------------------------------------------------
;
; Copyright (c) 2006, Intel Corporation. All rights reserved.<BR>
; This program and the accompanying materials
; are licensed and made available under the terms and conditions of the BSD License
; which accompanies this distribution.  The full text of the license may be found at
; http:
;
; THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
; WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.
;------------------------------------------------------------------------------
.386
.model  flat,C
.code

;------------------------------------------------------------------------------
; Divides a 64-bit unsigned value by another 64-bit unsigned value and returns
; the 64-bit result and the 64-bit remainder.
;
;  On entry:
;      [ESP]    : Return Address
;      [ESP+4]  : QWORD. Dividend
;      [ESP+12] : QWORD. Divisor
;  On exit:
;      EDX:EAX contains the quotient (dividend/divisor)
;      EBX:ECX contains the remainder (divided % divisor)
;
;  NOTE: this routine removes parameters from the stack.
;------------------------------------------------------------------------------
_aulldvrm    PROC
    mov     ecx, [esp + 16]             ; ecx <- divisor[32..63]
    test    ecx, ecx
    jnz     _@DivRemU64x64              ; call _@DivRemU64x64 if Divisor > 2^32
    jmp     _@DivRemU64x32              ; call _@DivRemU64x32 if Divisor < 2^32
_aulldvrm    ENDP

_@DivRemU64x64  PROC PRIVATE
    push    esi
    push    edi
;   [ESP+12] : QWORD. Dividend
;   [ESP+20] : QWORD. Divisor

    mov     edx, dword ptr [esp + 16]
    mov     eax, dword ptr [esp + 12]   ; edx:eax <- dividend
    mov     edi, edx
    mov     esi, eax                    ; edi:esi <- dividend
    mov     ebx, dword ptr [esp + 20]   ; ecx:ebx <- divisor (ecx has been initialized before jumping to _@DivRemU64x64)
@@:
    shr     edx, 1
    rcr     eax, 1
    shrd    ebx, ecx, 1
    shr     ecx, 1
    jnz     @B
    div     ebx
    mov     ebx, eax                    ; ebx <- quotient
    mov     ecx, [esp + 24]             ; ecx <- high dword of divisor
    mul     dword ptr [esp + 20]        ; edx:eax <- quotient * divisor[0..31]
    imul    ecx, ebx                    ; ecx <- quotient * divisor[32..63]
    add     edx, ecx                    ; edx <- (quotient * divisor)[32..63]
    jc      @TooLarge                   ; product > 2^64
    cmp     edi, edx                    ; compare high 32 bits
    ja      @Correct
    jb      @TooLarge                   ; product > dividend
    cmp     esi, eax
    jae     @Correct                    ; product <= dividend
@TooLarge:
    dec     ebx                         ; adjust quotient by -1
    sub     eax, dword ptr [esp + 20]
    sbb     edx, dword ptr [esp + 24]   ; edx:eax <- (quotient - 1) * divisor
@Correct:
    sub     esi, eax
    sbb     edi, edx                    ; edi:esi <- remainder
    mov     eax, ebx                    ; eax <- quotient
    xor     edx, edx                    ; quotient is 32 bits long
    mov     ebx, edi                    ; ebx <- Remainder[32..63]
    mov     ecx, esi                    ; ecx <- Remainder[0..31]

    pop     edi
    pop     esi
    ret     16                          ; remove parameters from the stack
_@DivRemU64x64  ENDP

_@DivRemU64x32    PROC PRIVATE
    mov     ecx, [esp + 12]         ; ecx <- divisor
    mov     eax, [esp + 8]          ; eax <- dividend[32..63]
    xor     edx, edx
    div     ecx                     ; eax <- quotient[32..63], edx <- remainder
    push    eax
    mov     eax, [esp + 8]          ; eax <- dividend[0..31]
    div     ecx                     ; eax <- quotient[0..31]
    xor     ebx, ebx                ; ebx <- Remainder[32..63] (always zero)
    mov     ecx, edx                ; ecx <- Remainder[0..31]
    pop     edx                     ; edx <- quotient[32..63]
    ret     16                      ; remove parameters from the stack
_@DivRemU64x32    ENDP

END
;*************************************************************************
;*************************************************************************
;**                                                                     **
;**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
;**                                                                     **
;**                       All Rights Reserved.                          **
;**                                                                     **
;**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
;**                                                                     **
;**                       Phone: (770)-246-8600                         **
;**                                                                     **
;*************************************************************************
;*************************************************************************
