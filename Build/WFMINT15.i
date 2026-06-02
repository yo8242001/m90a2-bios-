#line 1 "c:\\m90a2_2fa\\LenovoModulePkg\\Universal\\OEMINT15\\WFMINT15\\WFMINT15.csm16"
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
#line 1 "c:\\m90a2_2fa\\LenovoModulePkg\\Universal\\OEMINT15\\WFMINT15\\WFMINT15.csm16"
TITLE	WFMINT15.ASM -- OEM INTERRUPT IMPLEMENTATION EXAMPLE
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;

;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;
;

include token.equ

.586p

CSMOEM_CSEG SEGMENT PARA PUBLIC  'CODE'  USE16
	ASSUME cs:CSMOEM_CSEG, ds:CSMOEM_CSEG
.386p

OldIntHandler	LABEL DWORD
	IntOfsSav	dw	0
	IntSegSav	dw	0

;<AMI_FHDR_START>
;---------------------------------------------------------------------------
;
; Name:		WFMProc
;
; Description:	WFM INT15 function implememtation
;
;---------------------------------------------------------------------------
;<AMI_FHDR_END>

WFMINT15Proc PROC NEAR PUBLIC

	cmp ah, 25h
	je	wfm_remote_lockout_call
	jmp	DWORD PTR cs:[OldIntHandler]

WFMINT15Proc ENDP

;
;-----------------------------------------------------------------------;
;		WFM LOCKOUT CAPABILITIES BIT MAP DEFINITION		;
;-----------------------------------------------------------------------;
;				     1         0
;				5432109876543210
wfm_hard_onoff_bit	equ	0000000000000001b; bit-0, Reserved (No longer used)
wfm_soft_onoff_bit	equ	0000000000000010b; bit-1, Soft On/Off
wfm_reset_switch_bit	equ	0000000000000100b; bit-2, Reset Button
wfm_mouse_bit		equ	0000000000001000b; bit-3, Mouse
wfm_ctrl_alt_del_bit	equ	0000000000010000b; bit-4, Ctrl-Alt-Del
wfm_all_key_ecad_bit	equ	0000000000100000b; bit-5, All Keyboard Activity except Ctrl-Alt-Del

wfm_not_used_bits	equ	1111111111000000b; bit15-6..Not used
Lock_setting 		equ	100h	; terminal tag	
lockout_capability 		dw	0	; terminal tag	

wfm_remote_lockout_call::

;NEWINT15:
; FUNCTION 2500h;	 
    .if (ax == 2500h)
        mov ax, 0
        mov cx, 0038h	;wfm_mouse_bit+wfm_all_key_ecad_bit+wfm_ctrl_alt_del_bit+;00111000
; GET REMOTE LOCKOUT SETTINGS	FUNCTION 2501h	
    .elseif (ax == 2501h)
        push ds
        call check_get_ebda
        jz fun01 ; get ebda error
        mov cx, ds:[Lock_setting] ; ds pointer to mov ds, 40:0e
    fun01:
        mov ax,0
        mov bx,0110h
        pop ds
; SET REMOTE LOCKOUT SETTINGS; FUNCTION 2502h
    .elseif (ax == 2502h)
		push ds
        and cx,0038h ;wfm_mouse_bit+wfm_all_key_ecad_bit+wfm_ctrl_alt_del_bit
        ;save it to ebda
        call check_get_ebda
        jz fun02 ; get ebda error
        mov ds:[Lock_setting],cx ; ds pointer to mov ds, 40:0e

        ;use lockout_capability to save the cx
        mov word ptr lockout_capability, cx
        and cx, WFM_HARD_ONOFF_BIT	; = 00, Unlock Hard On/Off
        call oem_lockout_hard_onoff ; <>00, Lock Hard On/Off

        mov cx,word ptr lockout_capability
        and cx, WFM_SOFT_ONOFF_BIT	; = 00, Unlock Soft On/Off
        call lockout_soft_onoff	; <>00, Lock Soft On/Off

        mov cx,word ptr lockout_capability
        and cx, WFM_RESET_SWITCH_BIT	; = 00, Unlock Reset Switch
        call oem_lockout_reset_switch ; <>00, Lock Reset Switch


        mov cx,word ptr lockout_capability
        call lockout_mouse

        mov cx,word ptr lockout_capability
        call lockout_ctrl_alt_del	; lock/unlock Ctrl-Alt-Del

        mov cx,word ptr lockout_capability
        call lockout_all_key_ecad	; lock/unlock all key except Ctrl-Alt-Del

    fun02:
        pop ds
		mov ax,0
		clc				; NC, successful
    .else
   	    mov ax,8600h
        stc
        retf 2     
	.endif
	mov ax, 0h
    clc
    retf 2

oem_lockout_hard_onoff:
	stc				; CY, error
	ret

oem_lockout_reset_switch:
	stc				; CY, error
	ret

lockout_soft_onoff:
	stc				; CY, error
	ret

lockout_mouse:
	push	ds
	push	si
	mov	si, 10h
	push	0040h
	pop	ds
	pushf
	push	ax
	cli
	test	cx,WFM_MOUSE_BIT	; lock/unlock ?
	jnz	short lm_01		; lock
	jmp	lm_hk
lm_01:
	mov	al, 0fbh
	and	ds:[si], al
	jmp	lm_hk1
lm_hk:
	mov	al, 04h
	or	ds:[si], al

lm_hk1:
	pop	ax
	popf
	pop	si
	pop	ds
lm_00:
	call oem_lockout_mouse	; lock/unlock serial mouse
	ret

oem_lockout_mouse:
	stc				; CY, error
	ret

lockout_ctrl_alt_del:
    pushf
    push ds
    cli
    test cx, WFM_CTRL_ALT_DEL_BIT	; lock/unlock ?
    jz	short lcad_00		; unlock
    call check_get_ebda
    jz short lcad_00
    xor ax, ax
    mov ax, WFM_CTRL_ALT_DEL_BIT
    or	ds:[Lock_setting], ax ; lock
lcad_00:
    pop ds
	popf
	ret

;-----------------------------------------------------------------------;
;		LOCK ALL KEY EXCEPT Ctrl-Alt-Del INT9			;
;-----------------------------------------------------------------------;
ctrl_bit		equ	00000100b; Ctrl bit in status flag
alt_bit			equ	00001000b; Alt bit in status flag
kb_break_bit		equ	80h	; BREAK bit of key scan code
del_key			equ	53h	; Del key scan code
alt_key			equ	38h	; Alt key scan code
ctrl_key		equ	1dh	; Ctrl key scan code
;------------------------------------------------------------------------;
;		BDA 
;------------------------------------------------------------------------;
sys_info		EQU	15h
kb_stat_flag		EQU	17h
dummy_word		EQU	72h
ext_bios_data_seg	EQU	0eh


;----------------------------------------------------------------------------
; Procedure:	fixed_delay_far
;
; Description:  delay
;
; Input:	None.
;
; Output: 	None	- Data read from KBC data port.
fixed_delay_far:
	jmp $+2
	jmp $+2
	ret

;----------------------------------------------------------------------------
; Procedure:	ib_free
;
; Description:  This routine waits until the KBC input buffer is free.
;
; Input:	None.
;
; Output: 	None.
;
; Modified: 	AL.
ib_free:
	in	al, 64h
	push	cx
	mov	cx, 10			; Delay 45ns
	call	fixed_delay_far
	pop	cx
	test	al, 00000010b	
	jnz	ib_free	
	ret
;----------------------------------------------------------------------------
; Procedure:	disable_keyboard
;
; Description:  Disables KBD interface and reads the data from KBC data port.
;
; Input:	None.
;
; Output: 	AL	- Data read from KBC data port.
;
; Modified: 	AL.
disable_keyboard:
	call	ib_free
	mov	al, 0ADh		; CMD to disable KBD interface.
	out	64h, al
	call	ib_free
	in	al, 60h			; Read the data.()
	ret
;----------------------------------------------------------------------------
; Procedure:	enable_keyboard
;
; Description:  Enables KBD interface. Also CPU interrupt will be enabled
;		here.
;
; Input:	None.
;
; Output: 	None.
;
; Modified: 	AL.
enable_keyboard:
	call	ib_free			; Wait for input buffer free.
					;(BUG2673+)>
	mov	al, 0AEh		; CMD to enable KBD interface.
	out	64h, al
	call	ib_free			; Wait for input buffer free.
	sti
	ret
;----------------------------------------------------------------------------
;
; Procedure:	Lem_get_EBDA
;
; Description:	Return EBDA segment.
;
; Input:	None.
;
; Output: 	DS	- EBDA segment.
;
; Modified: 	DS.
;
; Referrals:	ext_bios_data_seg.
Lem_get_EBDA PROC NEAR PUBLIC

	push	0040h
	pop	ds
	mov	ds, ds:ext_bios_data_seg ; DS - EBDA segment.
	ret

Lem_get_EBDA ENDP
;----------------------------------------------------------------------------
;
; Procedure:   check_get_ebda	
;
; Description: 
;	 
; Input:	AH	function#
;		<>0000, Lock Mouse
;
; Output: 	NZ	EBDA allocated					
;		DS = EBDA
;		ZR	EBDA not allocated
;
; Modified:
check_get_ebda:
	push	ds
	push	0040h
	pop	ds

	mov 	al,ds:sys_info
	test	al,80h		; EBDA already allocated ?
	pop	ds
	jz	short cge_00		; no
	pushf
	call	Lem_get_EBDA		; DS = EBDA
	popf
cge_00:
	ret

;----------------------------------------------------------------------------
;
; Procedure:   check_ctrl_alt_del_lock	
;
; Description: 
; this routine is called from INT9 when <Ctrl><Alt><Del> is pressed and	
; checks whether <Ctrl><Alt><Del> is locked.
;	 
; Input:	AH	function#
;		<>0000, Lock Mouse
;
; Output: 	ZR	not locked (i.e. allowed)					
;		NZ	locked (i.e. not allowed)
;
; Modified:

check_ctrl_alt_del_lock:
	push	ds
    call check_get_ebda
    jz ccadl_00
    xor ax, ax
    mov ax, ds:[Lock_setting]
	test ax, 10h ; WFM_CTRL_ALT_DEL_BIT; ZR/NZ = not/yes locked

ccadl_00:
; ZR/NZ = not/yes locked
	pop	ds
	ret

;----------------------------------------------------------------------------
;
; Procedure:  lockout_all_key_ecad
;
; Description: 
;	 
; Input:	DS	EBDA
;		CX	bit-map of requested events
;
; Output:
lockout_all_key_ecad:
	push	ds
	pusha
	push	0000h
	pop	ds
	mov	si,9*4			; DS:SI = ptr to INT9 vector
    mov ax,word ptr ds:[si]
    mov bx,word ptr ds:[si+2]
	test cx, WFM_ALL_KEY_ECAD_BIT	; lock/unlock ?
	jz	short lake_00		; unlock
	mov	ax,offset cs:lock_all_key_ecad_int9
	mov	bx,cs ; BX:AX = ISR segment:offset for lock
lake_00:
	pushf
	cli
	mov	ds:[si],ax		; set INT9 ISR
	mov	ds:[si+2],bx
	popf
	popa
	pop	ds
	ret
;-----------------------------------------------------------------------;
;		LOCK ALL KEY EXCEPT Ctrl-Alt-Del INT9			;
;-----------------------------------------------------------------------;
lock_all_key_ecad_int9:
	sti
	cld
	push	ds
	pusha
	push	0040h			; DS = 0040h
	pop	ds
	call	disable_keyboard	; disable_keyboard & read data
; AL = data read from keyboard controller
	stc
	mov	ah,4fh			; IBM compatibility
	int	15h
	jnc	short lakei9_00		; exit
	call check_alt_ctrl_key	; Alt/Ctrl key ?
	mov	ah,ds:kb_stat_flag
	and	ah,ALT_BIT+CTRL_BIT	; keep Alt,Ctrl status
	cmp	ah,ALT_BIT+CTRL_BIT	; both Alt,Ctrl key on ?
	jnz	short lakei9_00		; no

; both Alt and Ctrl keys are On
	cmp	al,DEL_KEY		; DEL ?
	jnz	short lakei9_00		; no
; <ctrl><Alt><Del> pressed
	call	check_ctrl_alt_del_lock	; <Ctrl><Alt><Del> locked ?
	jnz	short lakei9_00		; yes
	mov	ax,1234h
	mov	ds:dummy_word,ax	; soft reset
    mov ax,0eh
    mov dx,0cf9h
    out dx,ax
    ;8042 reset ; it normally can not go here
    mov dx, 64h
ibfree:
    in al, dx
    test al, 2 ; input buffer
    jnz ibfree
    mov ax, 0feh
    out dx, ax
    in al, dx
    jmp $
lakei9_00:
	cli
	mov	al,20h			; end of INT code
	out	20h,al			; acknowledge Interrupt
	call	enable_keyboard		; enable keyboard
	popa
	pop	ds
	iret


;----------------------------------------------------------------------------
;<AMI_PHDR_START>
;----------------------------------------------------------------------------
;
; Procedure:   check_alt_ctrl_key	
;
; Description: 
; this routine checks whether the pressed key is Alt or Ctrl and if yes,
; sets/reset proper bit in status flag depending on whether it is a make
; or break key.								
;	 
; Input:	AL	data read from keyboard controller
;		DS	0040h
;
; Output: 						
;		
;
; Modified:
;
; Referrals:
;----------------------------------------------------------------------------
;<AMI_PHDR_END>
;----------------------------------------------------------------------------
check_alt_ctrl_key:
	push	bx
	push	ax
	and	al,not (KB_BREAK_BIT)	; mask out BREAK bit
	mov	bl,ALT_BIT		; status bit for Alt key
	cmp	al,ALT_KEY		; Alt ?
	jz	short cack_00		; yes
	mov	bl,CTRL_BIT		; status bit for Ctrl key
	cmp	al,CTRL_KEY		; Ctrl ?
cack_00:
	pop	ax
	jnz	short cack_01		; not Alt/Ctrl
; Alt/Ctrl key pressed/released
	or	ds:kb_stat_flag,bl	; set proper bit in status flag
	test al,KB_BREAK_BIT		; Alt/Ctrl break key ?
	jz	short cack_01		; make key, proper bit already set in status flag
; Alt/Ctrl break key found
	not	bl			; AND mask
	and	ds:kb_stat_flag,bl	; reset proper bit in status flag
cack_01:
	pop	bx
	ret

CSMOEM_CSEG ENDS

END

;******************************************************************************
;******************************************************************************
;**                                                                          **
;**  (C)Copyright 2001-2007, American Megatrends Software(KunShan) Co.,Ltd.  **
;**                                                                          **
;**                           All Rights Reserved.                           **
;**                                                                          **
;**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
;**                                                                          **
;**                         Phone (86)-512-57360204                          **
;**                                                                          **
;******************************************************************************
;******************************************************************************
