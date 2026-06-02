//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Include\Library\OEMEMLib.h  2012/10/23 16:26:47 Dereklun$
//
// $Revision:1 $
//
// $Date: 2012/10/23 16:26:52 $
//******************************************************************************
// Revision History
// ----------------
//
// 1. 2012/10/23 16:26:57	DerekLun
//  Create this header file for OEMEM Library
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  OEMEMLib.h
//
// Description:	
//		The Common definition for LenovoPkg
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _OEMEM_LIB_H_
#define _OEMEM_LIB_H_
#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <LenovoPkg\Include\Protocol\LEMPostFlagProtocol.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

//
// Print primitives
//
#define LEFT_JUSTIFY  0x01
#define PREFIX_SIGN   0x02
#define PREFIX_BLANK  0x04
#define COMMA_TYPE    0x08
#define LONG_TYPE     0x10
#define PREFIX_ZERO   0x20

//
// Length of temp string buffer to store value string.
//
#define CHARACTER_NUMBER_FOR_VALUE  30
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
BOOLEAN
CmpBufferData(
  IN  VOID* Buffer,
  IN  UINTN  Size,
  IN  UINT8  Data
);

UINT16
CalculateChecksumWord(
 IN VOID    *Buffer,
 IN UINTN   BufferLength
);

EFI_STATUS
GetFFSDataAddress(
   IN EFI_GUID    Guid,
   IN UINTN       FvAddress,
   OUT UINTN     *DateAddress,
   OUT UINTN      *DateSize
);

UINT32
OemFindFfsFileByGuid (
    IN UINT8                *pFV,
    IN UINT32               FvLength,
    IN EFI_GUID             *pGuid
);

EFI_STATUS
LenovoCRC16(
    IN  UINT8 *Buffer,
    IN  UINT32 Length,
    OUT UINT16 *Crc16Value
);

UINT8
RtcReadLib (
  IN      UINT8        Location
  );
  
VOID
RtcWriteLib (
  IN      UINT8        Location,
  IN      UINT8        Value
  );
  
EFI_STATUS 
ReadCmosBank2 (
    IN      UINT8               CmosRegister,  
    IN      UINT8               CmosOffset,
    IN OUT  UINT8               *Data8
);

EFI_STATUS 
WriteCmosBank2 (
    IN      UINT8               CmosRegister,  
    IN      UINT8               CmosOffset,
    IN OUT  UINT8               *Data8 
);

BOOLEAN
IsNeedInvaldBgrtStatus(
  IN	LEM_POST_FLAG_PROTOCOL * PostFlagProtocol
);

EFI_STATUS
SetInvaldBgrtStatusFlag(
  IN	LEM_POST_FLAG_PROTOCOL * PostFlagProtocol
);

EFI_STATUS
ClearInvaldBgrtStatusFlag(
  IN	LEM_POST_FLAG_PROTOCOL * PostFlagProtocol
);

EFI_STATUS
LEMHotKeyActive(
  IN LEM_POST_FLAG_PROTOCOL *PostFlagProtocol,
  IN UINT16 ActiveHotKey
);

EFI_STATUS
LEMHotKeyInactive(
  IN LEM_POST_FLAG_PROTOCOL *PostFlagProtocol
);

EFI_STATUS
LEMEfiLibNamedEventSignal (
  IN EFI_GUID            *Name
);

BOOLEAN LEMIsCsmOff();  

//VOID LemBeepOn(UINT8 note, UINT8 octave);
//VOID LemBeepOff();
//VOID LemBeep(VOID *PeiServices, UINT8 note, UINT8 octave, UINT32 duration);
VOID LemDelay(VOID **PeiServices, UINT32 Microseconds);

EFI_STATUS PeiGetFFSDataAddress (VOID **PeiServices,EFI_GUID Guid,UINTN *DateAddress);

BOOLEAN IsLEMManufacturingMode();

EFI_STATUS
GetRomholeLogoTpye (
  IN OUT UINT8            *LogoType
  );

EFI_STATUS
SetRomholeLogoTpye (
  IN UINT8            *LogoType
  );

//#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

BOOLEAN
IsAmiCapsuleOnDiskUpdate(
  IN VOID **PeiServices
);

BOOLEAN
AmiCapsuleUpdateOnEsp(
  IN VOID     **PeiServices
);

EFI_STATUS
DeleteAmiCapsuleUpdateOnEspVar(
);

//#endif    //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT


EFI_STATUS
StoreOsSleepingStates (
);

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
