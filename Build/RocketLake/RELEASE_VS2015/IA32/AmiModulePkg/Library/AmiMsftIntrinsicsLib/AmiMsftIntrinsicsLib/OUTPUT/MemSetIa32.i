#line 1 "c:\\m90a2_2fa\\AmiModulePkg\\Library\\AmiMsftIntrinsicsLib\\MemSetIa32.asm"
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
#line 1 "c:\\m90a2_2fa\\AmiModulePkg\\Library\\AmiMsftIntrinsicsLib\\MemSetIa32.asm"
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
.686p
.xmm
.model  flat
.code


;*************************************************************************
;<AMI_PHDR_START>
;
; Name: MemSet
;
; Description:
;  void MemSet( void *pBuffer,  UINTN Count,  UINT8 Value) fills Count
; bytes of memory in pBuffer with Value.
;
; Input:
;   void *pBuffer
; The starting location in memory where to begin filling.
;
;   UINTN Count
; The number of bytes to fill with Value.
;
;   UINT8 Value
; The value to fill memory with starting at pBuffer.
;
; Output:
;  void.
;
; Modified:
;
; Referrals:
;
; Notes:
;
;<AMI_PHDR_END>
;*************************************************************************
_memset proc
        mov ecx, [esp+12] ; ecx = Count
        mov al, [esp+8] ; al = Value
        push edi
        mov edi, [esp+4+4] ; edi = pBuffer
        push [esp+4+4] ; save pBuffer
        push ebx
        ; fill EAX with the Value so that we can perform DWORD operatins
        mov ah, al
        mov bx,ax
        shl eax,16
        mov ax,bx
        ; if Counter is less then 4, jump to byte copy
        cmp ecx, 4
        jb  CopyByte
        ; check if the Buffer is 4-bytes aligned
        mov edx,edi
        and edx, 3
        ; if the Buffer is 4-bytes aligned, jump to DWORD copy
        jz CopyDword
        ; Buffer is not 4-bytes aligned
        ; Calculate 4-(Buffer%4), which is a number of bytes we have to copy before
        ; Buffer will reach 4-bytes boundary, and perform byte copy
        neg edx
        add edx, 4
        xchg ecx, edx
        sub edx, ecx
        rep stosb
        mov ecx, edx
CopyDword:
        ; perform DWORD copy
        mov edx, ecx
        shr ecx, 2
        rep stosd
        ; copy the remainder
        and edx,3
        mov ecx, edx
CopyByte:
        rep stosb
        
        pop ebx
        pop eax
        pop edi
        ret
_memset endp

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
