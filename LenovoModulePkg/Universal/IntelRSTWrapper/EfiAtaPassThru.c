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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <IndustryStandard/AmiAtaAtapi.h>
#include <Protocol/LegacyBiosExt.h>
#include <Protocol/AtaPassThru.h>
#include <GenericVar.h>
#include <Setup.h>
#include "IntelRSTWrapper.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern DLIST *RstBootDeviceList;
extern LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol;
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
    SwapEntries

    @param CHAR16    *Data
    @param UINT16   Size
    
    @retval 
    
**/
VOID SwapEntries (
    IN CHAR16    *Data,
    IN UINT16   Size
)
{
    UINT16  Index;
    CHAR16  Temp8;

    for (Index = 0; (Index+1) < Size; Index+=2) {
        Temp8           = Data[Index];
        Data[Index]     = Data[Index + 1];
        Data[Index + 1] = Temp8;
    }
}

/**
    AtaPassThruIdentifyCommand
        Send the Identify Command for the given ATA Pass Protocol and outputs the Identify Data

    @param EFI_ATA_PASS_THRU_PROTOCOL *PassThru
    @param UINT16                     CurrentPort
    @param UINT16                     CurrentDevice
    @param IDENTIFY_DATA              *IdentifyData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS AtaPassThruIdentifyCommand(
  IN  EFI_ATA_PASS_THRU_PROTOCOL *PassThru,
  IN  UINT16                     CurrentPort,
  IN  UINT16                     CurrentDevice,
  OUT IDENTIFY_DATA              *IdentifyData
)
{
    EFI_STATUS                       Status          = EFI_SUCCESS;
    EFI_ATA_PASS_THRU_COMMAND_PACKET CommandPacket;
    EFI_ATA_STATUS_BLOCK             AtaStatusBlock;
    EFI_ATA_COMMAND_BLOCK            AtaCommandBlock;
    
    
    pBS->SetMem(&AtaStatusBlock, sizeof(EFI_ATA_STATUS_BLOCK), 0);
    pBS->SetMem(&AtaCommandBlock, sizeof(EFI_ATA_COMMAND_BLOCK), 0);
    pBS->SetMem(&CommandPacket, sizeof(EFI_ATA_PASS_THRU_COMMAND_PACKET), 0);
    
    // Setup the Command Block for the Command Packet for 
    AtaCommandBlock.AtaCommand = IDENTIFY_COMMAND; // Identify Packet for ODDs
    
    // Setup the Command Packet for Identify Command
    CommandPacket.Asb               = &AtaStatusBlock;
    CommandPacket.Acb               = &AtaCommandBlock;
    CommandPacket.Timeout           = 30000000; // 30000000*100ns = 3 seconds
    CommandPacket.InDataBuffer      = (VOID *) IdentifyData;
    CommandPacket.OutDataBuffer     = NULL;
    CommandPacket.InTransferLength  = sizeof(IDENTIFY_DATA);
    CommandPacket.OutTransferLength = 0;
    CommandPacket.Protocol          = EFI_ATA_PASS_THRU_PROTOCOL_PIO_DATA_IN; 
    CommandPacket.Length            = EFI_ATA_PASS_THRU_LENGTH_BYTES | EFI_ATA_PASS_THRU_LENGTH_SECTOR_COUNT;
    
    // Send the Identify Command
    Status = PassThru->PassThru(PassThru, CurrentPort, CurrentDevice, &CommandPacket, NULL);
    
    return Status;
}

/**
    FilterEfiAtaPassThruProtocol

    @param EFI_HANDLE BlockIoHandle
    
    @retval 
    
**/
VOID
FilterEfiAtaPassThruProtocol(
    IN EFI_HANDLE BlockIoHandle
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HANDLE                      ControllerHandle;
    UINT16                          Port = 0xFFFF;
    UINT16                          Device = 0xFFFF;
    IDENTIFY_DATA                   *IdentifyData;
    EFI_ATA_PASS_THRU_PROTOCOL      *PassThru;
    CHAR16                          *NameString = NULL;
    UINT8                           i;
    EFI_DEVICE_PATH_PROTOCOL        *TmpDevicePath, *BlockIoDp, *PassThruDp;
    UINT16                          HBAPortNumber = 0xFFFF;
    SATA_DEVICE_PATH                *SataDevicePath = NULL;
    LEM_BOOT_OPTION_IRST_DLINK      *LEMBootOptionIrstDlink = NULL;
    UINT32                          DidVid = 0;
    LEM_BOOT_OPTION_ATTRIBUTE       Attribute = {0};
    UINT8                           PrintedPortNum = 0;
    BOOLEAN                         IsRaidMode = FALSE;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IRST] FilterEfiAtaPassThruProtocol \n "));
    
    Status = pBS->HandleProtocol(BlockIoHandle, &gEfiDevicePathProtocolGuid, &BlockIoDp);
    if(EFI_ERROR(Status)) return;
    
    PassThruDp = BlockIoDp;
    while(TRUE){
        Status = pBS->LocateDevicePath(&gEfiAtaPassThruProtocolGuid, &PassThruDp, &ControllerHandle);
        if(!EFI_ERROR(Status)) break;
        
        TmpDevicePath = PassThruDp;
        PassThruDp = DPCut(TmpDevicePath);
        if (PassThruDp == NULL){
            ControllerHandle = NULL;
            break;
        }
    }
    if(ControllerHandle == NULL) return;
    
    Status = pBS->HandleProtocol(ControllerHandle, &gEfiAtaPassThruProtocolGuid, (VOID**)&PassThru);
    if(EFI_ERROR(Status)) return;
    
    IsRaidMode = RaidMode(ControllerHandle);
    GetControllerDidVid(ControllerHandle, &DidVid);
    
    pBS->SetMem(&Attribute, sizeof(LEM_BOOT_OPTION_ATTRIBUTE), 0);
    Attribute.LEM_SATA = 1;
//    if(DeviceHandleAlreadyInDList(ControllerHandle, DidVid, &Attribute)) return;
    
    Port = 0xFFFF;
    while (PassThru->GetNextPort(PassThru, &Port) == EFI_SUCCESS){
        Device = 0xFFFF;
        while (PassThru->GetNextDevice(PassThru, Port, &Device) == EFI_SUCCESS) {
            // Clear and get identify data
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(IDENTIFY_DATA), &IdentifyData);
            if(EFI_ERROR(Status)) continue;
            pBS->SetMem(IdentifyData, sizeof(IDENTIFY_DATA), 0);
            Status = AtaPassThruIdentifyCommand(PassThru, Port/*HBAPortNumber*/, Device/*PortMultiplierPortNumber*/, IdentifyData);
            LEM_DEBUG (( DEBUG_INFO, "[IRST] AtaPassThruIdentifyCommand = %r \n ",Status));
            if(EFI_ERROR(Status)) continue;
            
            Status = pBS->AllocatePool(EfiBootServicesData, 0x80, &NameString);
            if(EFI_ERROR(Status)) continue;
            pBS->SetMem(NameString, 0x80, 0);
            
            for (i = 0; i < 40; i++) {
                NameString[i] = (CHAR16)(IdentifyData->Model_Number_27)[i];
            }
            SwapEntries (NameString, 40);
            
            LEMBootOptionIrstDlink = NewBootOptionFilterDlink();
            if(LEMBootOptionIrstDlink == NULL) continue;
            
            LEMBootOptionIrstDlink->DidVid = DidVid;
            LEMBootOptionIrstDlink->ControllerHandle = ControllerHandle;
            LEMBootOptionIrstDlink->PhysicalHandle = GetPhysicalBlockIoHandle(BlockIoHandle);
            LEMBootOptionIrstDlink->HBAPortNumber = ((UINT16)1)<<(Port)/*HBAPortNumber*/;
            LEMBootOptionIrstDlink->ModelNumber = NameString;
            LEMBootOptionIrstDlink->IdentifyData = IdentifyData;
            LEMBootOptionIrstDlink->Attribute.LEM_SATA = 1;
            LEMBootOptionIrstDlink->Attribute.LEM_RAID = 1;
            LEMBootOptionIrstDlink->Type = LEM_Unknown;
            
            if(LemHddPortOverrideProtocol){
                Status = LemHddPortOverrideProtocol->ReadPrintedPortNum(LEM_SATA_MODE_RAID, DidVid, (UINT8)Port, &PrintedPortNum);
                LEM_DEBUG (( DEBUG_INFO, "[IRST] ReadPrintedPortNum = %r,PrintedPortNum = %x\n ",Status,PrintedPortNum));
                if(!EFI_ERROR(Status)){
                    LEMBootOptionIrstDlink->Type = LEM_Sata;
                    LEMBootOptionIrstDlink->Index = PrintedPortNum;
                    LEM_DEBUG (( DEBUG_INFO, "[IRST] LEM_Sata, Index = %x \n ",LEMBootOptionIrstDlink->Index));
                }
            }
            if(IsRaidMode && (!DeviceHandleAlreadyInDList(ControllerHandle, DidVid, &Attribute)))
                DListAdd(RstBootDeviceList, &LEMBootOptionIrstDlink->Link);
            
            LEM_DEBUG (( DEBUG_INFO, "[IRST][LNOP] BlockIoHandle = %x, Device %x, HBAPortNumber %x, Model_Number_27 = %S \n ",(UINT64)BlockIoHandle,Device,Port,NameString));
        }
    }
    
    return;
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
