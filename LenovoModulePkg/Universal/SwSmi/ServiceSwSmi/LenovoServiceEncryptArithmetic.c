//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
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
// Revision History
// ----------------
//
// 1. Create component, Duly Du
//
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <OEMLibrary.h>
#include <Protocol/OemSmiDispatchProtocol.h>
#include "LenovoServiceSwSmi.h"


/**
    Procedure:   LenovoServiceEncryptArithmeticHandler
    Description: use sha256 to encrypt
    
    @param  ES:ESI Original data buffer (Length:128 bytes)
                EBX
                    BL: The HASH length of original input data
                    BH&High 16bits: Reserved
                AX 0370
    @retval ES:ESI Hashed data (32bytes, fill with 0 to 128bytes)
                  EAX 0 Succeed; 1 Failed

**/
EFI_STATUS
LenovoServiceEncryptArithmeticHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      CpuEsi;
    UINT8       CpuBL;
    UINT8       *DataBuffer = NULL;
    UINT8       pHashedBuffer[VALID_HASH_RESULT_LENGTH];

    CpuEsi = pOemSwSmiCpuState->RegESI;
    CpuBL = (UINT8)((pOemSwSmiCpuState->RegEBX)&0x000000FF);

    //copy data from DataBuffer
    DataBuffer = (UINT8*)(CpuEsi);

    MemSet(pHashedBuffer, VALID_HASH_RESULT_LENGTH, 0x00);
    //use sha256 encrypt
    Sha256Hash(DataBuffer, (UINTN)CpuBL, pHashedBuffer, VALID_HASH_RESULT_LENGTH);

    //restore encryption data to DataBuffer
    MemCpy((VOID*)DataBuffer, (VOID*)&pHashedBuffer[0], VALID_HASH_RESULT_LENGTH);

    return Status;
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
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
