#line 1 "c:\\m90a2_2fa\\LenovoPkg\\Library\\SHA1Lib\\Sha1transform_X64.nasm"
#line 1 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\LenovoPkg\\Library\\SHA1Lib\\SHA1Lib\\DEBUG\\AutoGen.h"















#line 1 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"





















#line 1 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"




















#pragma pack()
#line 23 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"













#line 37 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"


























#line 64 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"












#pragma warning ( disable : 4214 )




#pragma warning ( disable : 4100 )





#pragma warning ( disable : 4057 )




#pragma warning ( disable : 4127 )




#pragma warning ( disable : 4505 )




#pragma warning ( disable : 4206 )











#pragma warning ( disable : 4701 )





#pragma warning ( disable : 4703 )

#line 123 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"

#line 125 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"



  
  
  

  
  
  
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















































#line 226 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"





typedef UINT64  UINTN;




typedef INT64   INTN;

























































  
  
  
  
















#line 315 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"







#line 323 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"















#line 339 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"

#line 341 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"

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


#line 17 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\LenovoPkg\\Library\\SHA1Lib\\SHA1Lib\\DEBUG\\AutoGen.h"

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;



extern UINT64 _gPcd_SkuId_Array[];






#line 31 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\LenovoPkg\\Library\\SHA1Lib\\SHA1Lib\\DEBUG\\AutoGen.h"
#line 1 "c:\\m90a2_2fa\\LenovoPkg\\Library\\SHA1Lib\\Sha1transform_X64.nasm"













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

;






global SHA1_transform
SHA1_transform:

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
    
global SHA1_bs64shl3
SHA1_bs64shl3:    
    mov     rax, rcx
    shl     rax, 3
    bswap   rax
    ret















