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
// Revision History
// ----------------
// 
//**********************************************************************
//lenovo flash2.exe will generate a smi to check if CRTM support

#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>

//extern FLASH_PROTOCOL *gFlashSmm;

/**
    Procedure:   ClearMFGDoneSwSmiHandler
    Description: This SMI is used to clear the MFG-Done flag.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *OemSwSmiCpuState
                    AH  =   07h
                    BL  =   01h
                    ESI =   32-bit physical address of the 64KB working buffer
                    EDI =   32-bit physical address of the hashed Administrator password buffer whose size is 12 bytes. If no password is set, this buffer should be filled with 0. If only Power-On password is set, the Power-On password is equal to the Administrator password.
                    
    
    @retval EFI_STATUS
            ECX = 1 if the MFG-Done flag has not been set before this calling.
            
**/
EFI_STATUS
ClearMFGDoneSwSmiHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*OemSwSmiCpuState
)
{   
    EFI_STATUS  Status = EFI_SUCCESS;
    
    //LE_SLP20_ROMHOLE_DATA   *RomHoleData_K0 = NULL, *Buffer_K0 = NULL;
    //UINTN       DataSize = 0;
    //UINT8       *Buffer = NULL, *StartOfBlock = NULL, *EndOfBlock = NULL;

    //romhole K0
    //Status = GetFFSDataAddress(gRomHoleK0Guid,LEM_OA2_ROMHOLE_FV_ADDR,&(UINTN)RomHoleData_K0,&DataSize);
    //if(EFI_ERROR(Status)) {
    //    OemSwSmiCpuState->RegEAX = 0x80000000;
    //    return EFI_UNSUPPORTED;
    //}

    //if(RomHoleData_K0->SysManuSettingWord.MFGDone == 0) {
    //    OemSwSmiCpuState->RegECX = 1;
    //    return EFI_SUCCESS;
    //}

    //StartOfBlock = (UINT8*)((UINTN)RomHoleData_K0 & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1));
    //EndOfBlock = (UINT8*)((UINTN)((UINT8*)RomHoleData_K0 + DataSize - 1) & (0xFFFFFFFF - FLASH_BLOCK_SIZE + 1));
    //allocte buffer.
    //Buffer = NULL;
    //Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, (EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE, (VOID**)&Buffer);
    //if(EFI_ERROR(Status)) {
    //    OemSwSmiCpuState->RegEAX = 0x80000000;
    //    return EFI_OUT_OF_RESOURCES;
    //}

    //init the buffer.
    //MemCpy(Buffer,StartOfBlock,(EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE);
    //Buffer_K0 = (LE_SLP20_ROMHOLE_DATA*)(Buffer + ((UINT8*)RomHoleData_K0 - StartOfBlock));

    //clear the mfgdone.
    //Buffer_K0->SysManuSettingWord.MFGDone = 0;

    //Write flash.
    //gFlashSmm->DeviceWriteEnable();
    //gFlashSmm->Erase(StartOfBlock, (EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE);
    //gFlashSmm->Write(StartOfBlock, (EndOfBlock - StartOfBlock) + FLASH_BLOCK_SIZE, Buffer);
    //gFlashSmm->DeviceWriteDisable();

    //if(Buffer != NULL) {
    //    pSmst->SmmFreePool(Buffer);
    //    Buffer = NULL;
    //}

    return  Status; 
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

