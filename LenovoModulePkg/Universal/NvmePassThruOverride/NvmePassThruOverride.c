//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file NvmePassThruOverride.c
    A sample of overriding NvmePassThru

**/

#include <Uefi.h>
//#include <Library/UefiBootServicesTableLib.h>
#include <AmiDxeLib.h>
#include <Protocol/LEMDiskRelatedProtocol.h>
//#include <Protocol/NvmExpressPassthru.h>
#include <Library/PerformanceLib.h>

#include <Library/DebugLib.h>


#define PASS_THRU_OVERRIDE_BUFFER_UNIT    8 // 8*sizeof(PASS_THRU_OVERRIDE)

#pragma pack(push)
#pragma pack(1)
typedef struct {
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *PassThruProtocol;
    EFI_NVM_EXPRESS_PASS_THRU_PASSTHRU  OldPassThru;
} PASS_THRU_OVERRIDE;
#pragma pack(pop)

PASS_THRU_OVERRIDE  *gPassThruOverrideList = NULL;
UINTN               gPassThruOverrideCount = 0;
EFI_HANDLE          gNotifyRegistration = NULL;

EFI_STATUS 
PassThruOverride ( 
    IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL            *This,
    IN UINT32                                        NamespaceId,
    IN OUT EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET  *Packet,
    IN EFI_EVENT                                     Event
){
    EFI_STATUS  Status;
    UINTN       Indx;

    if(gPassThruOverrideCount == 0){
        return  EFI_UNSUPPORTED;
    }
    
    for(Indx=0;Indx<gPassThruOverrideCount;Indx++){
        if(gPassThruOverrideList[Indx].PassThruProtocol == This){
            // check if Security Protocol(Cdw10, BIT[31:24]) is 00h(SecurityProtocolList) and 
            // Opcode is 0x82(Security Receive). If yes, execute override process. If no, execute
            // the original PassThru().
            switch(Packet->NvmeCmd->Cdw0.Opcode){
                case 0x82:
                    DEBUG ((DEBUG_INFO, "[NvmePassThruOverride]SecurityReceive(Cdw10 - 0x%x)\n", Packet->NvmeCmd->Cdw10));
                    if(((Packet->NvmeCmd->Cdw10)>>24) == 0x00){
                        BOOLEAN IsTcgStorageSecuritySupported = FALSE;
                        BOOLEAN IsAtaSecuritySupported = FALSE;
                        BOOLEAN	IsGetSpListFailed = FALSE;
                        // execute standard protocol
                        Status = gPassThruOverrideList[Indx].OldPassThru(This, NamespaceId, Packet, Event);
                        DEBUG ((DEBUG_INFO, "[NvmePassThruOverride]get SecurityProtocolList - %r\n", Status));
                        if(!EFI_ERROR(Status)){
                            // check Security Protocol list
                            UINT8   *InfoBuffer = Packet->TransferBuffer;
                            UINT8   *SpListStart = &InfoBuffer[8];
                            UINT16  SpListLength = InfoBuffer[6] << 8 | InfoBuffer[7];
                            UINT16  SpListIndx;
                            for(SpListIndx = 0;SpListIndx<SpListLength;SpListIndx++){
                                DEBUG ((DEBUG_INFO, "SpList - 0x%x\n", SpListStart[SpListIndx]));
                                if(SpListStart[SpListIndx] == 0xEF){
                                    // ATA security supported
                                    IsAtaSecuritySupported = TRUE;
                                }
                                if(SpListStart[SpListIndx] >= 0x1 && SpListStart[SpListIndx] <= 0x6){
                                    // TCG Opal, Opalite or Pyrite supported
                                    IsTcgStorageSecuritySupported = TRUE;
                                }
                            }
                        }else{
                            // update the IsGetSpListFailed flag if get SpList failed at first time
                            IsGetSpListFailed = TRUE;
                        }
                        
                        if(IsGetSpListFailed == TRUE || IsAtaSecuritySupported == FALSE || IsTcgStorageSecuritySupported == FALSE){
                            // execute OEM protocol
                            // send NVMe IDENTIFY command and check Identity data byte [3279].
                            UINT8       *CtlIdentifyData = NULL;
                            EFI_STATUS  Status2;
                            Status2 = pBS->AllocatePool( EfiBootServicesData, 
                                                        4096, 
                                                        &CtlIdentifyData  );
                            // If allocate failed, keeps original result by OldPassThru()
                            if(!EFI_ERROR(Status2)){
                                EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET    CmdPacket;
                                EFI_NVM_EXPRESS_COMMAND                     NvmeCmd;
                                EFI_NVM_EXPRESS_COMPLETION                  NvmeCmn;
                                
                                pBS->SetMem(&CmdPacket, sizeof(CmdPacket), 0);
                                pBS->SetMem(&NvmeCmd, sizeof(NvmeCmd), 0);
                                pBS->SetMem(&NvmeCmn, sizeof(NvmeCmn), 0);
                                NvmeCmd.Cdw0.Opcode = 0x6;  // IDENTIFY command
                                NvmeCmd.Cdw10 = 0x1;        // Controller
                                NvmeCmd.Flags = CDW10_VALID;
                                CmdPacket.TransferBuffer = CtlIdentifyData;
                                CmdPacket.TransferLength = 4096;
                                CmdPacket.QueueType = 0;    // Admin queue
                                CmdPacket.CommandTimeout = 1000;    // 100ms
                                CmdPacket.NvmeCmd = &NvmeCmd;
                                CmdPacket.NvmeCompletion = &NvmeCmn;
                                Status2 = gPassThruOverrideList[Indx].OldPassThru(This, NamespaceId, &CmdPacket, Event);
                                DEBUG ((DEBUG_INFO, "[NvmePassThruOverride]get ControllerIdentifyData - %r\n", Status2));
                                if(!EFI_ERROR(Status2)){
                                    // Identity data byte [3279]
                                    // TCG SED ATA_SEC Definition
                                    // bit 2 bit 1 bit 0 
                                    // 0     0     0    Reserved
                                    // 0     0     1    Non SED & ATA Pass-through Security supported
                                    // 0     1     0    Reserved
                                    // 0     1     1    Self-Encrypting using ATA Pass-through Security commands
                                    // 1     0     0    TCG Pyrite supported and active
                                    // 1     0     1    TCG Pyrite and ATA Security Pass-through supported
                                    // 1     1     0    TCG Opal or Opalite supported and active
                                    // 1     1     1    TCG Opal and ATA Security Pass-through supported
                                    UINT8   TcgSedAtaSec = CtlIdentifyData[3279];
                                    DEBUG ((DEBUG_INFO, "[NvmePassThruOverride]TcgSedAtaSec [3279] - %x\n", TcgSedAtaSec));
                                    if(TcgSedAtaSec == 0x1 || TcgSedAtaSec == 0x3 || TcgSedAtaSec == 0x5 || TcgSedAtaSec == 0x7){
                                        IsAtaSecuritySupported = TRUE;
                                    }
                                    if(TcgSedAtaSec == 0x4 || TcgSedAtaSec == 0x5 || TcgSedAtaSec == 0x6 || TcgSedAtaSec == 0x7 ){
                                        IsTcgStorageSecuritySupported = TRUE;
                                    }

                                    if(IsAtaSecuritySupported || IsTcgStorageSecuritySupported){
                                        // modify Packet->TransferBuffer
                                        UINT8   *InfoBuffer = Packet->TransferBuffer;
                                        UINT8   *SpListStart = &InfoBuffer[8];
                                        UINT16  SpListLength = (IsGetSpListFailed)? 0 : (InfoBuffer[6] << 8 | InfoBuffer[7]);
                                        if(IsGetSpListFailed == TRUE){
                                            // Need to build the valid SecurityProtocolList data if get SpList failed.
                                            // add 00h(SecurityProtocol information)
                                            SpListStart[SpListLength] = 0x0;
                                            SpListLength += 1;
                                            InfoBuffer[6] = (UINT8)(SpListLength >> 8);
                                            InfoBuffer[7] = (UINT8)(SpListLength & 0xFF);
                                        }
                                        if(IsTcgStorageSecuritySupported){
                                            // add 00h, 01h(Tcg Security) into Secrutiy protocol list
                                            SpListStart[SpListLength] = 0x1;
                                            SpListLength += 1;
                                            SpListStart[SpListLength] = 0x2;
                                            SpListLength += 1;
                                            InfoBuffer[6] = (UINT8)(SpListLength >> 8);
                                            InfoBuffer[7] = (UINT8)(SpListLength & 0xFF);
                                            Status = EFI_SUCCESS;   // update return Status
                                        }
                                        if(IsAtaSecuritySupported){
                                            // add 0EFh(ATA server Security) into Secrutiy protocol list
                                            SpListStart[SpListLength] = 0xEF;
                                            SpListLength += 1;
                                            InfoBuffer[6] = (UINT8)(SpListLength >> 8);
                                            InfoBuffer[7] = (UINT8)(SpListLength & 0xFF);
                                            Status = EFI_SUCCESS;   // update return Status
                                        }
                                    }
                                }
                                if(CtlIdentifyData){
                                    pBS->FreePool(CtlIdentifyData);
                                }
                            }
                        }
                        
                        // modify Packet->TransferBuffer and Status end
                        
                    }else{
                        // execute the original PassThru().
                        Status = gPassThruOverrideList[Indx].OldPassThru(This, NamespaceId, Packet, Event);
                    }
                    break;
                default:
                    // execute the original PassThru().
                    Status = gPassThruOverrideList[Indx].OldPassThru(This, NamespaceId, Packet, Event);
                    break;
            }
        }
    }

    return  Status;
}

VOID
EFIAPI
EfiNVMePassThruOverrideMain(
    EFI_HANDLE *HandleBuffer,
    UINTN NumHandles
)
{
    EFI_STATUS  Status;
    UINTN       Indx = 0;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *NvmePassThru = NULL;
    
    
    DEBUG ((DEBUG_INFO, "[NvmePassThruOverride]gPassThruOverrideCount - 0x%x \n",gPassThruOverrideCount ));
    
    if(NumHandles){
        // Allocates the new buffer for first boot
        // ,and reallocate the new memory buffer once 
        // the available space isn't enough
        PASS_THRU_OVERRIDE  *OldList = gPassThruOverrideList;
        UINTN               NewListSize = gPassThruOverrideCount + NumHandles;
        
        Status = pBS->AllocatePool( EfiBootServicesData, 
                                    NewListSize * sizeof(PASS_THRU_OVERRIDE), 
                                    &gPassThruOverrideList  );
        if(EFI_ERROR(Status)){
            return;
        }
        // clear the new buffer
        pBS->SetMem(    gPassThruOverrideList, 
                        NewListSize * sizeof(PASS_THRU_OVERRIDE), 
                        0   );
        if(OldList != NULL){
            // copy the old data to the new buffer
            pBS->CopyMem(   gPassThruOverrideList, 
                            OldList, 
                            gPassThruOverrideCount * sizeof(PASS_THRU_OVERRIDE)  );
            
            // free the old buffer
            pBS->FreePool(OldList);
        }
    }
    
    for(Indx=0;Indx<NumHandles;Indx++){
        Status = pBS->HandleProtocol(   HandleBuffer[Indx], 
                                        &gEfiNvmExpressPassThruProtocolGuid, 
                                        &NvmePassThru   );
        if(EFI_ERROR(Status)){
            continue;
        }
        
        gPassThruOverrideList[gPassThruOverrideCount].PassThruProtocol = NvmePassThru;
        gPassThruOverrideList[gPassThruOverrideCount].OldPassThru = NvmePassThru->PassThru;
        NvmePassThru->PassThru = PassThruOverride;
        //gPassThruOverrideList[PassThruOverrideCount].OldGetNextNamespace = NvmePassThru->GetNextNamespace;
        //NvmePassThru->GetNextNamespace = GetNextNamespaceOverride;
        //gPassThruOverrideList[PassThruOverrideCount].OldBuildDevicePath = NvmePassThru->BuildDevicePath;
        //NvmePassThru->BuildDevicePath = BuildDevicePathOverride;
        //gPassThruOverrideList[PassThruOverrideCount].OldGetNamespace = NvmePassThru->GetNamespace;
        //NvmePassThru->GetNamespace = GetNamespaceOverride;
        gPassThruOverrideCount++;
    }
    
    return;
}

VOID
EFIAPI
NvmePassThruOverrideNotificationFunction(
    EFI_HANDLE *HandleBuffer,
    UINTN NumHandles
)
{
    PERF_START (NULL,"NvmePassThruOverrideNotificationFunction", NULL, 0);
    EfiNVMePassThruOverrideMain(HandleBuffer, NumHandles);
    PERF_END (NULL,"NvmePassThruOverrideNotificationFunction", NULL, 0);
    
    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
