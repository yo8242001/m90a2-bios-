#line 1 "c:\\m90a2_2fa\\LenovoModulePkg\\Universal\\WarmResetFlag\\DOS\\WarmResetFlagDOS.csm16"
#line 1 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\Build\\OemCsm16\\DEBUG\\AutoGen.h"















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


#line 17 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\Build\\OemCsm16\\DEBUG\\AutoGen.h"

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;





extern UINT64 _gPcd_SkuId_Array[];






#line 33 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\Build\\OemCsm16\\DEBUG\\AutoGen.h"
#line 1 "c:\\m90a2_2fa\\LenovoModulePkg\\Universal\\WarmResetFlag\\DOS\\WarmResetFlagDOS.csm16"
;******************************************************************************
;******************************************************************************
;**                                                                          **
;**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
;**                                                                          **
;**                           All Rights Reserved.                           **
;**                                                                          **
;**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
;**                                                                          **
;**                         Phone (86)-512-57360204                          **
;**                                                                          **
;******************************************************************************
;******************************************************************************
;******************************************************************************
;**                                                                          **
;**                     (C)Copyright 1984-2009  Lenovo Group                 **
;**                                                                          **
;**                               All Rights Reserved                        **
;**                                                                          **
;**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
;**                                                                          **
;**                            Phone: 86-10-58868888                         **
;**                                                                          **
;******************************************************************************
;******************************************************************************
;
;******************************************************************************
; $Header:\LenovoPkg\Universal\WarmResetFlag\DOS\WarmResetFlagDOS.asm   2012/12/4 11:28:41  DerekLun$
;
; $Revision: 1 $
;
; $Date: 2012/12/4 11:28:53 $
;******************************************************************************
; Revision History
; ----------------
; $Log:\LenovoPkg\Universal\WarmResetFlag\DOS\WarmResetFlagDOS.asm $
;
; 1. 2012/12/4 11:00:11 lucifer $
;   Initial Version.
; 
;******************************************************************************
;<AMI_FHDR_START>
;
; Name:  WarmResetFlagDOS.asm
;
; Description:    
;        
;<AMI_FHDR_END>
;******************************************************************************

    INCLUDE token.equ
.386p

CSMOEM_CSEG SEGMENT PARA PUBLIC 'CODE' USE16
    ASSUME cs:CSMOEM_CSEG, ds:CSMOEM_CSEG

OldIntHandler    LABEL DWORD
    IntSegSav    dw    0
    IntOfsSav    dw    0

WarmResetINT09 PROC NEAR PUBLIC
    pushf
    pushad
    push    es
    push    di

    push    40h
    pop     es
    
    push    17h
    pop     di
;;Check press CTRL && ALT Key.   
    mov     al, byte ptr es:[di]
    and     al, 0ch
    cmp     al, 0ch

    pop     di
    pop     es
    popad         

    jne     DoneExit

;;Check press DEL key.    
    pushad    
    mov     dx, 60h
    in      al, dx
    cmp     al, 53h
    popad

    je      HddRstDosPartInt09

DoneExit:
    popf

    jmp    DWORD PTR cs:[OldIntHandler]

;;CTRL and ALT press.
HddRstDosPartInt09::
    pushad    

;;Trap SMI to set Reset flag from Dos.
    mov     dx, MKF_SW_SMI_IO_ADDRESS
    mov     al, MKF_WARM_RESET_FLAG_SMI_VALUE
    out     dx, al

;;Reset System.
;;IF MKF_LEM_HDDSECURITY_SUPPORT
    mov     al, MKF_CMOS_REST_TYPE_FLAG
    mov     dx, 72h
    out     dx, al  
    mov     dx, 73h
    in      al, dx
    cmp     al, MKF_CMOS_REST_TYPE_FLAG
    je      ColdRest
WarmRest:
    mov     dx, 0cf9h
    in      al, dx
    and     al, 0f9h
    or      al, 06h
    out     dx, al
    hlt
ColdRest: 
    mov     dx, 0cf9h
    in      al, dx
    and     al, 0f9h
    or      al, 0eh    
    out     dx, al
    hlt
;;ENDIF    
    popad    
    
    popf
    jmp    DWORD PTR cs:[OldIntHandler]

WarmResetINT09 endp

CSMOEM_CSEG ENDS

END

;******************************************************************************
;******************************************************************************
;**                                                                          **
;**                     (C)Copyright 1984-2009  Lenovo Group                 **
;**                                                                          **
;**                               All Rights Reserved                        **
;**                                                                          **
;**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
;**                                                                          **
;**                            Phone: 86-10-58868888                         **
;**                                                                          **
;******************************************************************************
;******************************************************************************
;******************************************************************************
;**                                                                          **
;**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
;**                                                                          **
;**                           All Rights Reserved.                           **
;**                                                                          **
;**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
;**                                                                          **
;**                         Phone (86)-512-57360204                          **
;**                                                                          **
;******************************************************************************
;******************************************************************************
