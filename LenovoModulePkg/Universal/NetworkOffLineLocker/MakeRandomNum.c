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
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\NetworkOffLineLocker\MakeRandomNum.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\NetworkOffLineLocker\MakeRandomNum.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: MakeRandomNum.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>

//---------------------------------------------------------------------------
// Define Real Time Clock INDEX and DATA registers
//---------------------------------------------------------------------------
#define RTC_INDEX_REG       0x70
#define RTC_DATA_REG        0x71

#define RTC_NMI_MASK        0x80

//----------------------------------------------------------------------
// External Function/Variable Declaration
//---------------------------------------------------------------------
EFI_STATUS Sha256Hash(
  IN        UINT8    *String,
  IN        UINTN    Size,
  IN OUT    UINT8    *Result,
  IN        UINTN    ResultSize
);

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:   OTP_Rand
    Description:  
    
    @param[in] UINT8* Buffer
    @param[in] UINTN Length
    
    @retval     

**/
VOID OTP_Rand( UINT8* Buffer, UINTN Length)
{
    UINT64  TimeCount;
    UINT8   RtcTimer[8];
    UINT8   Index;
    UINT64  HashBuffer[2];
    UINTN   HashBufferSize = sizeof(HashBuffer);
    UINT8   HashResult[32];
    UINTN   ResultSize = sizeof(HashResult);

    TimeCount = GetCpuTimer();

    for(Index=0;Index<sizeof(UINT64);Index++) {
        IoWrite8(RTC_INDEX_REG, Index|RTC_NMI_MASK);
        RtcTimer[Index] = IoRead8(RTC_DATA_REG);
    }

    HashBuffer[0] = TimeCount;
    HashBuffer[1] = *((UINT64*)&RtcTimer);
    
    Sha256Hash( (UINT8*)&HashBuffer , HashBufferSize , (UINT8*)&HashResult, ResultSize);
    
    for(Index=0;Index<Length;Index++) {
        Buffer[Index] = HashResult[Index];
    }
    
    return;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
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
