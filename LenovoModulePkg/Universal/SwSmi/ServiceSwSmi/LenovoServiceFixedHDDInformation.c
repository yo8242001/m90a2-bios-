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
// 1. Create component, Chali Gu
//
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <Protocol/OemSmiDispatchProtocol.h>
#include "LenovoServiceSwSmi.h"


/**
    Procedure:   LenovoServiceFixedHDDInformationHandler
    Description: use sha256 to encrypt
    
    @param  ES:ESI Point to a structure buffer which can be used to place HDD
                       information. The structure as follow:
                       HDD_FIX_INFO STRUCT
                            hddStatus DW 0000h ; HDD Status
                            0: Not attach, 1: attach
                            masterPasswordRevision DW 0000h ;Master Password Revision Code (Word 92)
                            securityStatus DW 0000h ;Security Status (Word 128)
                            Padding DB 12 - 6h dup (0) ; Padding
                            serialNumber DB 14h dup(0) ;Serial number (Word 10)
                            modelNumber DB 28h dup(0) ;Model number (Word 27)
                       HDD_FIX_INFO ENDS
                EBX HDD Number (0~9 or more-depend on chipset)
                EAX 0470
    @retval  EAX: 0 succeed, 1 failed
             ES:ESI: Point to the structure buffer
**/
EFI_STATUS
LenovoServiceFixedHDDInformationHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS      Status = EFI_UNSUPPORTED;
    UINT32          CpuEs, CpuEsi,CpuEbx;
    UINT8           *InputBuffer = NULL;

    EFI_GUID            gEfiSetupGuid			= SETUP_GUID;
    UINTN               VariableSize;
    UINTN               HddFixInfoAddr;
    HDD_FIX_INFO        HddFixInfoStruct;
    UINTN               i;

    CpuEsi = pOemSwSmiCpuState->RegESI;
    CpuEs = pOemSwSmiCpuState->RegES;
    CpuEbx = pOemSwSmiCpuState->RegEBX;

    IoWrite8(0x80,0x88);
    
//LEM_20101102_RegisterSmi_23 >>
    //Get Hdd Fix Info buffer address
    VariableSize = sizeof(UINTN);
	Status = pRS->GetVariable(L"HddFixInfoAddr",
        &gEfiSetupGuid,
        NULL,
        &VariableSize,
        &HddFixInfoAddr
    );
    if(EFI_ERROR(Status)) return Status;

    MemCpy(&HddFixInfoStruct,((HDD_FIX_INFO*)HddFixInfoAddr)+ CpuEbx,sizeof(HDD_FIX_INFO));
//LEM_20101102_RegisterSmi_23 <<

    //copy fix info input buffer
    InputBuffer = (UINT8*)((CpuEs<<4) + CpuEsi);

    if(pOemSwSmiCpuState->RegEBX >= 9)
        return EFI_UNSUPPORTED;

    if(pOemSwSmiCpuState->RegEBX > SETUP_MAX_HDD_NUMBER)
        return EFI_UNSUPPORTED;

    for(i=0;i<sizeof(HDD_FIX_INFO);i++) {
        if(((UINT8*)&HddFixInfoStruct)[i] != 0) break;
    }
    if(i == sizeof(HDD_FIX_INFO)) return EFI_UNSUPPORTED;

    MemCpy(InputBuffer, &HddFixInfoStruct,sizeof(HDD_FIX_INFO));

    Status = EFI_SUCCESS;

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
