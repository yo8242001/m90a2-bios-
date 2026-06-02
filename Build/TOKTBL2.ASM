;***************************************************************************
;***************************************************************************
;**                                                                       **
;**           (C)Copyright 1985-2008, American Megatrends, Inc.           **
;**                                                                       **
;**                          All Rights Reserved.                         **
;**                                                                       **
;**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093          **
;**                                                                       **
;**                          Phone: (770)-246-8600                        **
;**                                                                       **
;***************************************************************************
;***************************************************************************
;--------------------------------------------------------------------------;
ifdef MKF_SDSMGR_IN_RUNTIME
  if MKF_SDSMGR_IN_RUNTIME
     RUN_CSEG segment para public 'CODE'
     assume cs:RUN_CSEG
  else
     POST_CSEG segment para public 'CODE'
	    assume cs:POST_CSEG
  endif
else
  POST_CSEG segment para public 'CODE'
	 assume cs:POST_CSEG
endif
;--------------------------------------------------------------------------;
SigSetupDataPost	db	'$SDSPOST'   ; signature of setup data structures (maybe in POST)
public NvramStorageSize
NvramStorageSize	label word
dw	00100h                             ; Total size of NVRam (CMOS)
;--------------------------------------------------------------------------;
public NvramLayoutChecksum
NvramLayoutChecksum	db	01Bh
;--------------------------------------------------------------------------;
public NvramOptimalData
NvramOptimalData label word
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
;--------------------------------------------------------------------------;
ifdef MKF_SDSMGR_IN_RUNTIME
   if MKF_SDSMGR_IN_RUNTIME
      RUN_CSEG ends
   else
      POST_CSEG ends
   endif
else
  POST_CSEG ends
endif
;--------------------------------------------------------------------------;
RUN_CSEG	segment	para public	'CODE'
assume	cs:RUN_CSEG
SigSetupData	db	'$SDS'     ; signature of setup data structures
dw	0                          ; start of setup token structures (Not present in style 2 format)
dw	0                          ; end of setup token structures (Not present in style 2 format)
dw	offset LastStorageRegister ; ptr to last cmos location
public LastStorageRegister
LastStorageRegister	dw	00085h ; Last storage register that is actually used (in CMOS, ROM, etc.)
;--------------------------------------------------------------------------;
; CMOS locations excluded from checksum
public NonChecksumTable
NonChecksumTable label word
dw 00040h,00041h,00047h,00048h,00049h,0004Ah,0004Bh,0004Ch,0004Dh,0004Eh
dw 0004Fh,00050h,00051h,00052h,00053h,00054h,00055h,00056h,00057h,00058h
dw 00059h,0005Ah,0005Bh,0005Ch,0005Dh,0005Eh,0005Fh,00060h,00061h,00062h
dw 00063h,00064h,00065h,00066h,00067h,00068h,00069h,0006Ah,0006Bh,0006Ch
dw 0006Dh,0006Eh,0006Fh,00070h,00071h,00072h,00073h,00074h,00075h,00076h
dw 00077h,00078h,00079h,0007Ah,0007Bh,0007Ch,0007Dh,0007Eh,0007Fh,00080h
dw 00081h,00082h,00083h,00084h,00085h,00000h
;--------------------------------------------------------------------------;
; List of string and password type tokens
public StringTokenList
StringTokenList label word
  dw 00000h ; End of table
;--------------------------------------------------------------------------;
public NvramFailsafeData
NvramFailsafeData label word
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
db 000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
;--------------------------------------------------------------------------;
RUN_CSEG ends
;--------------------------------------------------------------------------;
RUN_CSEG	segment	para public	'CODE'
assume	cs:RUN_CSEG
public FirstNvramRegister
public LastNvramRegister
public LastCmosStorage
public LastRomStorage
FirstNvramRegister dw 00040h ;First Nvram Register
LastNvramRegister dw 00085h ;Last Nvram Register
LastCmosStorage   dw 00085h ;Portion of storage residing in CMOS
LastRomStorage    dw 00085h ;Portion of storage residing in ROM
RUN_CSEG ends
;--------------------------------------------------------------------------;
end
;--------------------------------------------------------------------------;
;***************************************************************************
;*This source file was generated automatically using the AMI Setup Script  *
;*Processor (SSP).  Do not edit this file.  If changes are needed, edit    *
;*the script file(s) used by SSP to generate this file.                    *
;***************************************************************************
;--------------------------------------------------------------------------;
; This file is in "Style 2" format.  Style 2 format is
; a new format of TOKTBL2.ASM that is much more space
; efficient.  Style 2 format is enabled because AMISSP.EXE
; was invoked with the -S2 command line switch.
;***************************************************************************
;***************************************************************************
;**                                                                       **
;**           (C)Copyright 1985-2008, American Megatrends, Inc.           **
;**                                                                       **
;**                          All Rights Reserved.                         **
;**                                                                       **
;**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093          **
;**                                                                       **
;**                          Phone: (770)-246-8600                        **
;**                                                                       **
;***************************************************************************
;***************************************************************************
