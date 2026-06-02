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
#include <Protocol\OemSmiDispatchProtocol.h>
#include <Protocol\AssetIDProtocol.h>
#include "LenovoServiceSwSmi.h"

extern EFI_LENOVO_ASSETID_PROTOCOL  *gAssetIdSmmProtocol;


/**
    Procedure:   LenovoServiceEepromWRHandler
    Description: use sha256 to encrypt
    
    @param BL: Value shall be Written/Read
                BH: function(0:Read / 1:Write)
                ECX: CH: Offset
                     CL: Slave address
                AX: 0570
    @retval  EAX: 0, Succeed; 1, Failed
    
**/
EFI_STATUS
LenovoServiceEepromWRHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    UINT8       CpuBL, CpuBH, CpuCL, CpuCH;
    UINT8       SlaveAddress, Offset, BlockNumber, BlockStatus;

    CpuBL = (UINT8)((pOemSwSmiCpuState->RegEBX)&0x000000FF); //data value
    CpuBH = (UINT8)(((pOemSwSmiCpuState->RegEBX)>>8)&0x000000FF); //function
    CpuCL = (UINT8)((pOemSwSmiCpuState->RegECX)&0x000000FF); //offset
    CpuCH = (UINT8)(((pOemSwSmiCpuState->RegECX)>>8)&0x000000FF); //slave address

    //get block number first
    SlaveAddress = CpuCH;
    Offset = CpuCL;
    if(SlaveAddress < ASSETID_BLOCK0_SLAVE_ADDRESS) return EFI_INVALID_PARAMETER;
    else BlockNumber = SlaveAddress - ASSETID_BLOCK0_SLAVE_ADDRESS;

    //update block number and offset
    if(Offset>0x7F) {
        BlockNumber++;
        Offset -= 0x80;
    }

    //Get block protection status.
    Status = gAssetIdSmmProtocol->GetBlockStatus(BlockNumber, &BlockStatus);
    if(EFI_ERROR(Status)) return Status;
    else if(BlockStatus == AssetIDLock) return EFI_UNSUPPORTED; //block locked

    //check read or write
    if(CpuBH == 0) { //read
        Status = gAssetIdSmmProtocol->ReadAssetIDByte(BlockNumber, Offset, &CpuBL);
        if(!EFI_ERROR(Status)) {
            //update BL of EBX
        	pOemSwSmiCpuState->RegEBX &= 0xFFFFFF00;
        	pOemSwSmiCpuState->RegEBX |= CpuBL;
        }
    } else if(CpuBH == 1) { //write
//LEM_D20150414_IH_ASSETIDReplacement>>>  	
        if(BlockStatus == 0x02){ 
            Status = gAssetIdSmmProtocol->ByteWriteAssetID(BlockNumber, Offset, &CpuBL);
     
            Status = gAssetIdSmmProtocol->MemSyncSpiData(BlockNumber);  //high light,must be called 
//LEM_D20150414_IH_ASSETIDReplacement<<<         
        }
        else Status = EFI_UNSUPPORTED; //block locked or read only
    } else Status = EFI_INVALID_PARAMETER;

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
