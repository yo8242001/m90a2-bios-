//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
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
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\IntelRSTWrapper\EfiNVMePassThru.c  $
//
// 1. 2017/07/24 11:11:11 $
//   Initial Version.
//      
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: EfiNVMePassThru.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol/NvmExpressPassthru.h>
#include <Protocol/AmiNvmeController.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:    NvmePassThruIdentifyCommand
    Description:   Send the Identify Command for the given ATA Pass Protocol and outputs the Identify Data
    
    @param EFI_ATA_PASS_THRU_PROTOCOL AtaPassThru   
                                    - The ATA Pass Thru Protocol on the handle
    @param UINT16 CurrentPort   - The port number of the current device
    @param UINT16 CurrentDevice - The current device number
    
    @retval   IDENTIFY_DATA *IdentifyData - The Identify Data of the device
**/
EFI_STATUS
NvmePassThruIdentifyCommand(
  IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *PassThru,
  IN UINT32                      NamespaceId,
  IN OUT IDENTIFY_CONTROLLER_DATA   *IdentifyData
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET CommandPacket;
    EFI_NVM_EXPRESS_COMMAND Command;
    EFI_NVM_EXPRESS_COMPLETION  Completion;
    
    
    MemSet(&CommandPacket, sizeof(CommandPacket), 0);
    MemSet(&Command, sizeof(Command), 0);
    MemSet(&Completion, sizeof(Completion), 0);
    Command.Cdw0.Opcode = 6; // NVME_ADMIN_IDENTIFY_CMD
    
    CommandPacket.NvmeCmd = &Command;
    CommandPacket.NvmeCompletion = &Completion;
    CommandPacket.TransferBuffer = IdentifyData;
    CommandPacket.TransferLength = sizeof (IDENTIFY_CONTROLLER_DATA);
    CommandPacket.CommandTimeout = 10000000; // 1 second
    CommandPacket.QueueType = NVME_ADMIN_QUEUE;
    Command.Cdw10 = 1; // Set bit 0 (Cns bit) to 1 to identify a controller
    Command.Flags = CDW10_VALID;
    
    Status = PassThru->PassThru (PassThru, NamespaceId, &CommandPacket, NULL);
    
    return Status;
}

EFI_HANDLE GetNvmePassthruHandle(
    EFI_HANDLE BlockIoHandle
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      ControllerHandle = NULL;
    EFI_DEVICE_PATH_PROTOCOL        *TmpDevicePath, *BlockIoDp, *PassThruDp;
    
    
    if(BlockIoHandle == NULL) return NULL;
    
    Status = pBS->HandleProtocol(BlockIoHandle, &gEfiDevicePathProtocolGuid, &BlockIoDp);
    if(EFI_ERROR(Status)) return NULL;
    
    PassThruDp = BlockIoDp;
    while(TRUE){
        Status = pBS->LocateDevicePath(&gEfiNvmExpressPassThruProtocolGuid, &PassThruDp, &ControllerHandle);
        if(!EFI_ERROR(Status)) break;
        
        TmpDevicePath = PassThruDp;
        PassThruDp = DPCut(TmpDevicePath);
        if (PassThruDp == NULL){
            ControllerHandle = NULL;
            break;
        }
    }
    
    return ControllerHandle;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
