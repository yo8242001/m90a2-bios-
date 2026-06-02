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
//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	SetupChecksum.C
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>

extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *gEfiLenovoPasswordEncodeSmmProtocol;
/*
extern EFI_SMM_SYSTEM_TABLE	*pSmst;

extern EFI_GUID gSetupGuid;

extern EFI_GUID gEfiGlobalVariableGuid;
*/
EFI_STATUS
ComputeCRC16(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
	)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    /*
    UINT32          CpuEsi = pCpuSaveState[pCpu].Ia32SaveState.ESI;
    UINT32          CpuEcx = pCpuSaveState[pCpu].Ia32SaveState.ECX;
    UINT8           *pBufferInput = NULL;
    UINT16          CRC16Value = 0;
    UINT32          BufferLength;

    pBufferInput = (UINT8*)CpuEsi;
    BufferLength = CpuEcx;

    gEfiLenovoPasswordEncodeSmmProtocol->ComputeBufferCRC(pBufferInput, BufferLength, &CRC16Value);

    pCpuSaveState[pCpu].Ia32SaveState.ECX = CRC16Value;
    */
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
