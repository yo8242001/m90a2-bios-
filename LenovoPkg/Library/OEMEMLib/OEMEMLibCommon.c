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
// $Header:\LenovoPkg\Library\OEMEMLib\OEMEMLib.c  2015/06/15 10:04:58  $
//
// $Revision: 1 $
//
// $Date:2015/06/15 10:04:58 $
//*************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Library\OEMEMLib\OEMEMLibCommon.c $
//
// 1. 2015/06/15 10:04:58
//   Common Library for Lenovo/Think pkg&module
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: OEMEMLibCommon.c
//
// Description: 
//   This file include some library which are common for Lenovo/Think Pkg&modules
//
//<AMI_FHDR_END>
//************************************************************************


//------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------
#include <Efi.h>
#include <token.h>
#include <Dxe.h>
#include <Hob.h>
#include <AmiDxeLib.h>
#include <FFS.h>
#include <AmiLib.h>
#include <Setup.h>
#include <Library/BaseLib.h>
#include <Library/TimerLib.h>
#include <GenericVar.h>
#include <Library\OEMEMLib.h>
#include <Protocol/LEMPostFlagProtocol.h>


#define RTC_BANK_SIZE             (0x80)
#define RTC_NMI_MASK              (0x80)
#define R_PCH_RTC_INDEX_ALT       (0x70)
#define R_PCH_RTC_TARGET_ALT      (0x71)
#define R_PCH_RTC_EXT_INDEX_ALT   (0x72)
#define R_PCH_RTC_EXT_TARGET_ALT  (0x73)
#define _CharIsAlphaNumericSpecial(c) ((c >= (CHAR16)0x20) && (c <= (CHAR16)0x7E))
//------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------

/**
    Procedure:   CmpBufferData
    Description: This function will cmp buffer with the specific data.
     
    @param[in]VOID* Buffer,
    @param[in]UINTN  Size,
    @param[in]UINT8  Data

    @retval BOOLEAN

**/
BOOLEAN
CmpBufferData(
  IN  VOID* Buffer,
  IN  UINTN  Size,
  IN  UINT8  Data
)
{
    UINT8  *  TempBuffer = NULL;
    
    TempBuffer = (UINT8*)Buffer;
    while(Size){
        if(*TempBuffer != Data) break;
        Size --;
        TempBuffer ++;
    }
    if(Size == 0)   return  TRUE;
    
    return  FALSE;    
}

/**
    Procedure:   CalculateChecksumWord
    Description: This function will caluculate the checksum of buffer
     
    @param[in]VOID*  Buffer,
    @param[in]UINTN  BufferLength,

    @retval UINT16

**/
UINT16
CalculateChecksumWord(
 IN VOID    *Buffer,
 IN UINTN   BufferLength
)
{
    UINT8       *pVarBuffer = NULL;
    UINTN       Index = 0;
    UINT16      Checksum = 0x0000;

    if(!Buffer) return 0;

    //Caculate the checksum
    pVarBuffer = (UINT8*)Buffer;
    for(Index = 0;Index < BufferLength;Index++, pVarBuffer++)
        Checksum = Checksum + (*pVarBuffer);

    return Checksum;
}

/**
    Procedure:   OEMEfiValueToString
    Description: This function will convert the hex value to string.
     
    @param[in][out]CHAR16  *Buffer,,
    @param[in]INT64       Value
    @param[in]UINTN       Flags,
    @param[in]UINTN       Width

    @retval UINTN

**/
UINTN
OEMEfiValueToString (
  IN  OUT CHAR16  *Buffer,
  IN  INT64       Value,
  IN  UINTN       Flags,
  IN  UINTN       Width
)
{
  CHAR16  TempBuffer[CHARACTER_NUMBER_FOR_VALUE];
  CHAR16  *TempStr;
  CHAR16  *BufferPtr;
  UINTN   Count;
  UINTN   ValueCharNum;
  UINT32  Remainder;
  CHAR16  Prefix;
  UINTN   Index;
  BOOLEAN   ValueIsNegative;

  TempStr = TempBuffer;
  BufferPtr = Buffer;
  Count = 0;
  ValueCharNum = 0;
  ValueIsNegative = FALSE;

  if (Width > CHARACTER_NUMBER_FOR_VALUE - 1) {
    Width = CHARACTER_NUMBER_FOR_VALUE - 1;
  }

  if (Value < 0) {
    *(TempStr++) = '-';
    Value = -Value;
    ValueCharNum++;
    Count++;
    ValueIsNegative = TRUE;
  }

  do {
    //
    // If Width == 0, it means no limit.
    //
    if ((Width != 0) && (Count >= Width)) {
      break;
    }

    Value = (INT64)DivU64x32Remainder ((UINT64)Value, 10, &Remainder);
    *(TempStr++) = (CHAR16)(Remainder + '0');
    ValueCharNum++;
    Count++;
    if ((Flags & COMMA_TYPE) == COMMA_TYPE) {
      if (Value != 0) {
        if ((ValueIsNegative && (ValueCharNum % 3 == 1)) || ((!ValueIsNegative) && (ValueCharNum % 3 == 0))) {
          *(TempStr++) = ',';
          Count++;
        }
      }
    }
  } while (Value != 0);

 if (Flags & PREFIX_ZERO) {
    Prefix = '0';
  } else {
    Prefix = ' ';
  }

  Index = Count;
  if (!(Flags & LEFT_JUSTIFY)) {
    for (; Index < Width; Index++) {
      *(TempStr++) = Prefix;
  }
  }

  //
  // Reverse temp string into Buffer.
  //
  if (Width == 0) {
    while (TempStr != TempBuffer) {
      *(BufferPtr++) = *(--TempStr);
    }
  } else {
    Index = 0;
    while ((TempStr != TempBuffer) && (Index++ < Width)) {
      *(BufferPtr++) = *(--TempStr);
    }
  }
  *BufferPtr = 0;
  return Index;
}


/**
    Procedure:   GetFFSDataAddress
     
    @param[in]EFI_GUID     Guid,
    @param[in]UINTN        FvAddress,
    @param[out]UINTN       *DateAddress,
    @param[out]UINTN       *DateSize

    @retval EFI_STATUS

**/
EFI_STATUS
GetFFSDataAddress(
 IN EFI_GUID    Guid,
 IN UINTN       FvAddress,
 OUT UINTN     *DateAddress,
 OUT UINTN      *DateSize
)
{
    EFI_FIRMWARE_VOLUME_HEADER *FvHdr = (EFI_FIRMWARE_VOLUME_HEADER*)FvAddress;
    UINT8 *FvPtr = (UINT8*)FvHdr + FvHdr->HeaderLength;
    UINT8 *EndOfFv = (UINT8*)FvHdr + FvHdr->FvLength - 1;

    if(FvHdr->Signature != FV_SIGNATURE) return EFI_NOT_FOUND;      //LEM_D20150605_IH_CapsuleCan'tKeepPAP&POP
    
    //Search the FV_MAIN firmware volume for the file.
    while (FvPtr < EndOfFv && *FvPtr != -1) {
        if (guidcmp(&Guid, &((EFI_FFS_FILE_HEADER*)FvPtr)->Name)==0)
            goto exit;

        FvPtr += *(UINT32*)&((EFI_FFS_FILE_HEADER*)FvPtr)->Size & 0xffffff;
        //FvPtr = (UINT8*)(((UINTN)FvPtr + 7) & ~7);   //8 byte alignment
        FvPtr = (UINT8*)((((UINTN)FvPtr - FvAddress + 7) & ~7) + FvAddress);   //8 byte alignment
    }
    return EFI_NOT_FOUND;

exit:
    {
        UINT32 FFSDateSize;

        *DateAddress = 0;
        (UINT8*)(*DateAddress) = FvPtr + sizeof(EFI_FFS_FILE_HEADER);
        FFSDateSize = ((*(UINT32*)((EFI_FFS_FILE_HEADER*)FvPtr)->Size) & 0xffffff);

        *DateSize = 0;
        *(UINTN*)DateSize = (UINTN)(FFSDateSize - sizeof(EFI_FFS_FILE_HEADER));
    }

    return  EFI_SUCCESS;
}



/**
    Procedure:   OemFindFfsFileByGuid
    Description: Search ffs by GUID from a FV and return the Ffs address,
                return 0 if not found.
     
    @param[in]UINT8                *pFV,
    @param[in]UINT32               FvLength,
    @param[in]EFI_GUID             *pGuid

    @retval UINT32

**/
UINT32
OemFindFfsFileByGuid (
    IN UINT8                *pFV,
    IN UINT32               FvLength,
    IN EFI_GUID             *pGuid
)
{
    EFI_FFS_FILE_HEADER     *pFfsFile;
    UINT32                  Length, FileSize;

    if ((((EFI_FIRMWARE_VOLUME_HEADER*)pFV)->Signature != FV_SIGNATURE) || \
        (((EFI_FIRMWARE_VOLUME_HEADER*)pFV)->FvLength != (UINT64)FvLength))
        return 0;
    Length = ((EFI_FIRMWARE_VOLUME_HEADER*)pFV)->HeaderLength;
    pFfsFile = (EFI_FFS_FILE_HEADER*)((UINT32)pFV + Length);
    FileSize = *(UINT32 *)pFfsFile->Size & 0x00FFFFFF;
    do {
        if (!MemCmp ((UINT8*)pFfsFile, pGuid ,sizeof(EFI_GUID))) 
            return (UINT32)pFfsFile;
        FileSize = *(UINT32 *)pFfsFile->Size & 0x00FFFFFF;
        pFfsFile = (EFI_FFS_FILE_HEADER*)((UINT32)pFfsFile + FileSize);
        pFfsFile = (EFI_FFS_FILE_HEADER*)(((UINT32)pFfsFile + 7) & 0xfffffff8);
        if ((UINT32)((UINT8*)pFfsFile - pFV) >= FvLength) break;
    } while(((*(UINT32 *)pFfsFile->Size & 0x00FFFFFF) != 0xFFFFFF) && \
            ((*(UINT32 *)pFfsFile->Size & 0x00FFFFFF) != 0));
    return 0;
}



/**
    Procedure:   LenovoCRC16
     
    @param UINT8 *Buffer
    @param UINT32 Length
    @param UINT16 *Crc16Value
    @retval EFI_STATUS

**/
EFI_STATUS
LenovoCRC16(UINT8 *Buffer, UINT32 Length, UINT16 *Crc16Value)
{
    UINT8 i;
    UINT16 crc = 0x00;
    
    if (!Buffer || !Length || !Crc16Value) return EFI_INVALID_PARAMETER;
        
    while(Length--)
      {
        for(i=0x80; i!=0; i>>=1)
            {
            if((crc&0x8000)!=0) {
                crc<<=1; crc^=0x1021;
            }
            else crc<<=1;
            if((*Buffer&i)!=0) crc^=0x1021;
            }
        Buffer++;
       }
     *Crc16Value = crc;
     return EFI_SUCCESS;
}


/**
    Procedure:   RtcReadLib
     
    @param[in]UINT8        Location
 
    @retval UINT8

**/
UINT8
RtcReadLib (
  IN      UINT8        Location
  )
{
  UINT8 RtcIndexPort;
  UINT8 RtcDataPort;

  ///
  /// CMOS access registers (using alternative access not to handle NMI bit)
  ///
  if (Location < RTC_BANK_SIZE) {
    ///
    /// First bank
    ///
    RtcIndexPort  = R_PCH_RTC_INDEX_ALT;
    RtcDataPort   = R_PCH_RTC_TARGET_ALT;
  } else {
    ///
    /// Second bank
    ///
    RtcIndexPort  = R_PCH_RTC_EXT_INDEX_ALT;
    RtcDataPort   = R_PCH_RTC_EXT_TARGET_ALT;
  }
  
  Location &= ~RTC_NMI_MASK;

  IoWrite8 (RtcIndexPort, Location);
  return IoRead8 (RtcDataPort);
}

/**
    Procedure:   RtcWriteLib
     
    @param[in]UINT8        Location
    @param[in]UINT8        Value
 
    @retval VOID

**/
VOID
RtcWriteLib (
  IN      UINT8        Location,
  IN      UINT8        Value
  )
{
  UINT8 RtcIndexPort;
  UINT8 RtcDataPort;

  ///
  /// CMOS access registers (using alternative access not to handle NMI bit)
  ///
  if (Location < RTC_BANK_SIZE) {
    ///
    /// First bank
    ///
    RtcIndexPort  = R_PCH_RTC_INDEX_ALT;
    RtcDataPort   = R_PCH_RTC_TARGET_ALT;
  } else {
    ///
    /// Second bank
    ///
    RtcIndexPort  = R_PCH_RTC_EXT_INDEX_ALT;
    RtcDataPort   = R_PCH_RTC_EXT_TARGET_ALT;
  }

  Location &= ~RTC_NMI_MASK;
  
  IoWrite8 (RtcIndexPort, Location);
  IoWrite8 (RtcDataPort, Value);
}

/**
    Procedure:   ReadCmosBank2
     
    @param[in]UINT8             CmosRegister
    @param[in]UINT8             CmosOffset
    @param[in][out]UINT8        *Data8
 
    @retval EFI_STATUS

**/
EFI_STATUS 
ReadCmosBank2 (
    IN      UINT8               CmosRegister,  
    IN      UINT8               CmosOffset,
    IN OUT  UINT8               *Data8
)
{
    UINT16  CmosAddr;

    //Cal coms address.
    CmosAddr = CmosRegister;
    CmosAddr += CmosOffset;

    //check CMOS address.
    if(CmosAddr > 0xff)  return EFI_INVALID_PARAMETER; 
    
    *Data8 = RtcReadLib( CmosRegister+CmosOffset);
    
    return EFI_SUCCESS;
}


/**
    Procedure:   WriteCmosBank2
     
    @param[in]UINT8             CmosRegister
    @param[in]UINT8             CmosOffset
    @param[in][out]UINT8        *Data8
 
    @retval EFI_STATUS

**/
EFI_STATUS 
WriteCmosBank2 (
    IN      UINT8               CmosRegister,  
    IN      UINT8               CmosOffset,
    IN OUT  UINT8               *Data8 
)
{
    UINT16  CmosAddr;

    //Cal coms address.
    CmosAddr = CmosRegister;
    CmosAddr += CmosOffset;

    //check CMOS address.
    if(CmosAddr > 0xff)  return EFI_INVALID_PARAMETER; 
    
    RtcWriteLib(CmosRegister+CmosOffset , *Data8);
    
    return EFI_SUCCESS;
}


/**
    Delay with the microseconds users' want to.
    
    @param PeiServices   Not used.
    @param Microseconds  The number of microseconds that used to delay.
    
    @retval VOID
**/
VOID LemDelay(VOID **PeiServices, UINT32 Microseconds)
{
    MicroSecondDelay (Microseconds);
    //UINT64 DelayCount;
    //for (DelayCount = 0; DelayCount <= 10*Microseconds; DelayCount++);
    return;
}

/*
 * Helper function to check whether the input password character is allowed 
 * or not.
 * 
 * @param   Char - Character to be verified
 * 
 * @retval  TRUE - If the character is allowed
 *          FALSE - If the character is not allowed
 */
BOOLEAN 
OemCheckIsAllowedPasswordChar(CHAR16 Char)
{
    return (BOOLEAN)_CharIsAlphaNumericSpecial(Char);
}
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
