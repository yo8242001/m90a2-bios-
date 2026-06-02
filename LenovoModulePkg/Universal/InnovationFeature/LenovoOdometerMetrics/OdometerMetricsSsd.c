//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file OdometerMetricsSsd.c

**/
#include <OdometerMetrics.h>

/**
  @internal
  
    Gets Identify Data of SATA SSD
    
    @param AtaPassThru
    @param Port
    @param PmPort
    @param Buffer

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
GetAtaIdentifyData(
    EFI_ATA_PASS_THRU_PROTOCOL      *AtaPassThru,
    UINT16                          Port,
    UINT16                          PmPort,
    VOID                            *Buffer
)
{
    EFI_STATUS                          Status;
    EFI_ATA_COMMAND_BLOCK               Acb;
    EFI_ATA_STATUS_BLOCK                *Asb;
    EFI_ATA_PASS_THRU_COMMAND_PACKET    Packet;
    UINT32                              BufferLength = sizeof(ATA_IDENTIFY_DATA);
    
    Asb = AllocateAlignedPages(EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK)), 
                               AtaPassThru->Mode->IoAlign);
    if(Asb == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    ZeroMem(&Acb, sizeof(EFI_ATA_COMMAND_BLOCK));
    ZeroMem(Asb, sizeof(EFI_ATA_STATUS_BLOCK));
    ZeroMem(&Packet, sizeof(EFI_ATA_PASS_THRU_COMMAND_PACKET));
    
    Acb.AtaCommand           = ATA_CMD_IDENTIFY_DRIVE;

    Packet.Acb               = &Acb;
    Packet.Asb               = Asb;
    Packet.Protocol          = EFI_ATA_PASS_THRU_PROTOCOL_PIO_DATA_IN;
    Packet.InDataBuffer      = Buffer;
    Packet.InTransferLength  = BufferLength;
    Packet.Length            = EFI_ATA_PASS_THRU_LENGTH_BYTES;
    
    Status = AtaPassThru->PassThru( AtaPassThru,
                                    Port,
                                    PmPort,
                                    &Packet,
                                    0 );
    FreePages(Asb, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK)));
    return Status;
    
}

/**
  @internal
  
    Gets General Statistics Log Page data of SATA SSD
    
    @param AtaPassThru
    @param Port
    @param PmPort
    @param ReadWriteCount

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
GetSataSmartData(
    EFI_ATA_PASS_THRU_PROTOCOL      *AtaPassThru,
    UINT16                          Port,
    UINT16                          PmPort,
    SSD_READ_WRITE_COUNT            *ReadWriteCount
)
{
    EFI_STATUS                          Status;
    EFI_ATA_COMMAND_BLOCK               Acb;
    EFI_ATA_STATUS_BLOCK                *Asb;
    EFI_ATA_PASS_THRU_COMMAND_PACKET    Packet;
    ATA_SMART_GENERAL_STATISTICS_LOG    *LogPageData;
    
    Asb = AllocateAlignedPages( EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK)), 
                                AtaPassThru->Mode->IoAlign );
    if(Asb == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    // Allocate memory for 2 Log Pages
    // 1. List of Supported Log Pages
    // 2. General Statistics Log Page
    LogPageData = AllocateAlignedPages( EFI_SIZE_TO_PAGES(sizeof(ATA_SMART_GENERAL_STATISTICS_LOG) * 2), 
                                        AtaPassThru->Mode->IoAlign );
    if(LogPageData == NULL) {
        FreePages(Asb, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK)));
        return EFI_OUT_OF_RESOURCES;
    }
    
    ZeroMem(&Acb, sizeof(EFI_ATA_COMMAND_BLOCK));
    ZeroMem(Asb, sizeof(EFI_ATA_STATUS_BLOCK));
    ZeroMem(&Packet, sizeof(EFI_ATA_PASS_THRU_COMMAND_PACKET));
    ZeroMem(LogPageData, sizeof(ATA_SMART_GENERAL_STATISTICS_LOG) * 2);
    
    Acb.AtaCommand      = ATA_CMD_SMART;
    Acb.AtaFeatures     = ATA_SMART_READLOG;
    Acb.AtaCylinderHigh = ATA_CONSTANT_C2;
    Acb.AtaCylinderLow  = ATA_CONSTANT_4F;
    Acb.AtaSectorNumber = ATA_SMART_DEVICE_STATISTICS_LOG_ADDRESS;
    Acb.AtaSectorCount  = 2; // Number of log pages to be read from the specified log

    Packet.Acb = &Acb;
    Packet.Asb = Asb;
    Packet.Protocol = EFI_ATA_PASS_THRU_PROTOCOL_PIO_DATA_IN;
    Packet.InDataBuffer = LogPageData;
    Packet.InTransferLength = sizeof(ATA_SMART_GENERAL_STATISTICS_LOG) * 2;
    Packet.Length = EFI_ATA_PASS_THRU_LENGTH_BYTES;
    Packet.Timeout = 0;
    
    Status = AtaPassThru->PassThru( AtaPassThru,
                                    Port,
                                    PmPort,
                                    &Packet,
                                    0 );
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] SMART_READ_LOG Status - %r\n", Status));
    if(EFI_ERROR(Status)) {
        FreePages(Asb, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK)));
        FreePages(LogPageData, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK) * 2));
        return Status;
    }
    
    // Check whether General Statistics Log Page is supported or not
    if(*((UINT8*)LogPageData + 10) != ATA_SMART_GENERAL_STATISTICS_LOG_PAGE_ID) {
        DEBUG((DEBUG_INFO, "[LVIF-Odometer] General Statistics not supported\n"));
        FreePages(Asb, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK)));
        FreePages(LogPageData, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK) * 2));
        return EFI_UNSUPPORTED;
    }
    
    // Move to next(2nd) log page (i.e) General Statistics Log page
    LogPageData++;
    
    // Only lower 48 bits valid. So, mask it.
    ReadWriteCount->ReadCount = LogPageData->NumberOfReadCommands & MASK_LOWER_48_BITS;
    ReadWriteCount->WriteCount = LogPageData->NumberOfWriteCommands & MASK_LOWER_48_BITS;
    
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] ReadCount: 0x%lx\n", ReadWriteCount->ReadCount));
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] WriteCount: 0x%lx\n", ReadWriteCount->WriteCount));
    
    FreePages(Asb, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK)));
    FreePages(LogPageData, EFI_SIZE_TO_PAGES(sizeof(EFI_ATA_STATUS_BLOCK) * 2));
    
    return Status;
}

/**
  @internal
  
    Gets Read and Write count from SATA SSD
    
    @param Buffer
    @param BufferSize

    @return None
    
  @endinternal
**/
VOID
GetSataSsdReadWriteCount(
    SSD_READ_WRITE_COUNT    **Buffer,
    UINT8                   *BufferSize
)
{
    EFI_STATUS                          Status;
    EFI_HANDLE                          *HandleBuffer;
    UINTN                               HandleCount;
    UINTN                               Index;
    UINT16                              Port;
    UINT16                              PmPort;
    EFI_ATA_PASS_THRU_PROTOCOL          *AtaPassThru;
    SSD_READ_WRITE_COUNT                ReadWriteCount;
    ATA_IDENTIFY_DATA                   *AtaIdentifyData;
    
    Status = gBS->LocateHandleBuffer( ByProtocol,
                                      &gEfiAtaPassThruProtocolGuid,
                                      NULL,
                                      &HandleCount,
                                      &HandleBuffer );
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] AtaPassThru count: 0x%x\n", HandleCount));
    if(EFI_ERROR(Status)) {
        return;
    }
    
    for(Index = 0;Index < HandleCount; Index++) {
        Status = gBS->HandleProtocol( HandleBuffer[Index], 
                                      &gEfiAtaPassThruProtocolGuid, 
                                      &AtaPassThru );
        Port = MAX_UINT16;
        while(TRUE) {
            
            Status = AtaPassThru->GetNextPort(AtaPassThru, &Port);
            if (EFI_ERROR(Status)) {
                break;
            }
            
            PmPort = MAX_UINT16;
            while(TRUE) {
                Status = AtaPassThru->GetNextDevice(AtaPassThru, Port, &PmPort);
                if (EFI_ERROR(Status)) {
                    break;
                }
                
                AtaIdentifyData = AllocateAlignedPages( EFI_SIZE_TO_PAGES(sizeof(ATA_IDENTIFY_DATA)), 
                                                        AtaPassThru->Mode->IoAlign );
                if(AtaIdentifyData == NULL) {
                    return;
                }
                
                Status = GetAtaIdentifyData( AtaPassThru, 
                                             Port, 
                                             PmPort, 
                                             AtaIdentifyData );
                DEBUG((DEBUG_INFO, "[LVIF-Odometer] GetAtaIdentifyData: %r\n", Status));
                if (EFI_ERROR(Status)) {
                    FreePages(AtaIdentifyData, EFI_SIZE_TO_PAGES(sizeof(ATA_IDENTIFY_DATA)));
                    continue;
                }
                
                DEBUG((DEBUG_INFO, "[LVIF-Odometer] command_set_feature_enb_85: %x\n", AtaIdentifyData->command_set_feature_enb_85));
                DEBUG((DEBUG_INFO, "[LVIF-Odometer] nominal_media_rotation_rate: %x\n", AtaIdentifyData->nominal_media_rotation_rate));
                
                // Check SMART feature is enabled or not
                // Check whether device is SSD or not
                if(!(AtaIdentifyData->command_set_feature_enb_85 & BIT0) ||
                    (AtaIdentifyData->nominal_media_rotation_rate != 1)) {
                    FreePages(AtaIdentifyData, EFI_SIZE_TO_PAGES(sizeof(ATA_IDENTIFY_DATA)));
                    continue;
                }
                
                FreePages(AtaIdentifyData, EFI_SIZE_TO_PAGES(sizeof(ATA_IDENTIFY_DATA)));
                
                // Get Read and Write count for this HDD
                Status = GetSataSmartData( AtaPassThru, 
                                           Port, 
                                           PmPort, 
                                           &ReadWriteCount );
                DEBUG((DEBUG_INFO, "[LVIF-Odometer] GetSataSmartData: %r\n", Status));
                if(EFI_ERROR(Status)) {
                    continue;
                }
                
                if(*Buffer == NULL) {
                    *Buffer = AllocatePool(sizeof(SSD_READ_WRITE_COUNT));
                } else {
                    *Buffer = ReallocatePool( *BufferSize,
                                              *BufferSize + sizeof(SSD_READ_WRITE_COUNT),
                                              *Buffer );
                }
                
                if(*Buffer == NULL) {
                    return;
                }
                
                // Append data
                CopyMem((UINT8*)*Buffer + *BufferSize, &ReadWriteCount, sizeof(SSD_READ_WRITE_COUNT));
                *BufferSize += sizeof(SSD_READ_WRITE_COUNT);
            }
        }
    }
    
    FreePool(HandleBuffer);
    
    return;
}

/**
  @internal
  
    Gets Identify Data of NVMe
    
    @param NvmePassThru
    @param TransferBuffer
    @param TransferLength
    @param ControllerNameSpaceStructure
    @param NamespaceId
    @param RaidMode

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
GetNvmeIdentifyData(
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *NvmePassThru,
    VOID                                *TransferBuffer,
    UINT32                              TransferLength,
    NVME_ADMIN_IDENTIFY_CNS             ControllerNameSpaceStructure, 
    UINT32                              NamespaceId,
    BOOLEAN                             RaidMode
)
{
    EFI_STATUS                                  Status;
    EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET    NvmeCmdPacket;
    EFI_NVM_EXPRESS_COMPLETION                  NvmeCompletion;
    EFI_NVM_EXPRESS_COMMAND                     NvmeCmd;
    UINT32                                      Nsid = NamespaceId;
    
    if((NvmePassThru == NULL) || (TransferBuffer == NULL)) {
        return EFI_INVALID_PARAMETER;
    }
    
    ZeroMem(&NvmeCmdPacket, sizeof(EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET));
    ZeroMem(&NvmeCompletion, sizeof(EFI_NVM_EXPRESS_COMPLETION));
    ZeroMem(&NvmeCmd, sizeof(EFI_NVM_EXPRESS_COMMAND));
    
    if(ControllerNameSpaceStructure == IdentifyNamespaceCns) {
        Nsid = RaidMode ? 1 : NamespaceId;
    }
    
    // Fill NvmeCmdPacket to get Identify data
    NvmeCmd.Nsid = (ControllerNameSpaceStructure == IdentifyControllerCns)? 0 : Nsid;
    NvmeCmd.Cdw0.Opcode = NVME_ADMIN_IDENTIFY_CMD;
    NvmeCmd.Cdw0.FusedOperation = 0;
    NvmeCmd.Cdw10 = ControllerNameSpaceStructure;  // ControllerNamespace
    NvmeCmd.Flags = CDW10_VALID;
    
    NvmeCmdPacket.CommandTimeout = 10000000;   // Timeout in 100ns Unit
    NvmeCmdPacket.NvmeCmd = &NvmeCmd;
    NvmeCmdPacket.QueueType = NVME_ADMIN_QUEUE;
    NvmeCmdPacket.NvmeCompletion = &NvmeCompletion;
    NvmeCmdPacket.TransferBuffer = TransferBuffer;
    NvmeCmdPacket.TransferLength = TransferLength;
    
    // Send Command through Passthru API
    Status = NvmePassThru->PassThru( NvmePassThru,
                                     NamespaceId,
                                     &NvmeCmdPacket,
                                     NULL
                                     );
    return Status;
}

/**
  @internal
  
    Gets Smart Log data of NVMe
    
    @param NvmePassThru
    @param NameSpaceId
    @param ReadWriteCount
    @param IsRaidMode

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
GetNvmeSmartData(
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *NvmePassThru,
    UINT32                              NameSpaceId,
    SSD_READ_WRITE_COUNT                *ReadWriteCount,
    BOOLEAN                             IsRaidMode
)
{
    EFI_STATUS                                  Status;
    EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET    NvmeCmdPacket;
    EFI_NVM_EXPRESS_COMPLETION                  NvmeCompletion;
    EFI_NVM_EXPRESS_COMMAND                     NvmeCmd;
    NVME_SMART_HEALTH_INFO_LOG                  *SmartData;
    UINT32                                      BufferSize = sizeof(NVME_SMART_HEALTH_INFO_LOG);
    
    ZeroMem(&NvmeCmdPacket, sizeof(EFI_NVM_EXPRESS_PASS_THRU_COMMAND_PACKET));
    ZeroMem(&NvmeCompletion, sizeof(EFI_NVM_EXPRESS_COMPLETION));
    ZeroMem(&NvmeCmd, sizeof(EFI_NVM_EXPRESS_COMMAND));
    
    SmartData = AllocateAlignedPages( EFI_SIZE_TO_PAGES(sizeof(NVME_SMART_HEALTH_INFO_LOG)), 
                                      NvmePassThru->Mode->IoAlign );
    if(SmartData == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }
    
    // In RAID mode, argument NameSpaceId will be used to identify particular NVMe amoung
    // other remapped NVMes. So, this NameSpaceId shouldn't be used in NvmeCmd.Nsid field
    // Get controller's Smart Log data in RAID mode
    NvmeCmd.Nsid = IsRaidMode ? MAX_UINT32 : NameSpaceId;
    
    NvmeCmd.Cdw0.Opcode = NVME_ADMIN_GET_LOG_PAGE_CMD;
    
    // Number of DWORD to get from Controller is stored at BIT16 to BIT27
    NvmeCmd.Cdw10 = (BufferSize >> 2) - 1;
    NvmeCmd.Cdw10 = (NvmeCmd.Cdw10 << 16) | LID_SMART_INFO;
    
    NvmeCmd.Flags = CDW10_VALID;
    
    NvmeCmdPacket.NvmeCmd = &NvmeCmd;
    NvmeCmdPacket.NvmeCompletion = &NvmeCompletion;
    NvmeCmdPacket.QueueType = NVME_ADMIN_QUEUE;
    NvmeCmdPacket.TransferBuffer = SmartData;
    NvmeCmdPacket.TransferLength = BufferSize;
    NvmeCmdPacket.CommandTimeout = 10000000;
    
    Status = NvmePassThru->PassThru( NvmePassThru,
                                     NameSpaceId,
                                     &NvmeCmdPacket,
                                     NULL );
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] GET_LOG Status - %r\n", Status));
    if(EFI_ERROR(Status)) {
        FreePages(SmartData, EFI_SIZE_TO_PAGES(sizeof(NVME_SMART_HEALTH_INFO_LOG)));
        return Status;
    }
    
    ReadWriteCount->ReadCount  = ReadUnaligned64((UINT64*)SmartData->HostReadCommands);
    ReadWriteCount->WriteCount = ReadUnaligned64((UINT64*)SmartData->HostWriteCommands);
    
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] ReadCount: 0x%lx\n", ReadWriteCount->ReadCount));
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] WriteCount: 0x%lx\n", ReadWriteCount->WriteCount));
    
    FreePages(SmartData, EFI_SIZE_TO_PAGES(sizeof(NVME_SMART_HEALTH_INFO_LOG)));
    
    return Status;
}

/**
  @internal
  
    Gets Read and Write count from NVMe
    
    @param Buffer
    @param BufferSize

    @return None
    
  @endinternal
**/
VOID
GetNvmeSsdReadWriteCount(
    SSD_READ_WRITE_COUNT    **Buffer,
    UINT8                   *BufferSize
)
{
    EFI_STATUS                          Status;
    EFI_HANDLE                          *HandleBuffer;
    UINTN                               HandleCount;
    UINTN                               Index;
    SSD_READ_WRITE_COUNT                ReadWriteCount;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL  *NvmePassThru;
    UINT32                              NameSpaceId;
    VOID                                *AtaPassThru;
    BOOLEAN                             IsRaidMode;
    NVME_ADMIN_CONTROLLER_DATA          *IdentifyControllerData;
    BOOLEAN                             NameSpaceSmartLogSupport;
    
    Status = gBS->LocateHandleBuffer( ByProtocol,
                                      &gEfiNvmExpressPassThruProtocolGuid,
                                      NULL,
                                      &HandleCount,
                                      &HandleBuffer );
    DEBUG((DEBUG_INFO, "[LVIF-Odometer] NvmePassThru count: 0x%x\n", HandleCount));
    if(EFI_ERROR(Status)) {
        return;
    }
    
    for(Index = 0; Index < HandleCount; Index++) {
        
        IsRaidMode = FALSE;
        NameSpaceSmartLogSupport = TRUE;

        Status = gBS->HandleProtocol( HandleBuffer[Index], 
                                      &gEfiNvmExpressPassThruProtocolGuid, 
                                      &NvmePassThru );
        if (EFI_ERROR(Status)) {
            continue;
        }
        
        // If SATA controller is in RAID mode, then Intel RST driver will install
        // AtaPassThru and NvmePassThru protocols on same handle (i.e controller handle)
        Status = gBS->HandleProtocol( HandleBuffer[Index], 
                                      &gEfiAtaPassThruProtocolGuid, 
                                      &AtaPassThru );
        if (!EFI_ERROR(Status)) {
            IsRaidMode = TRUE;
        }
        
        IdentifyControllerData = AllocateAlignedPages( EFI_SIZE_TO_PAGES(sizeof(NVME_ADMIN_CONTROLLER_DATA)), 
                                                       NvmePassThru->Mode->IoAlign );
        if(IdentifyControllerData == NULL) {
            return;
        }
        
        if(!IsRaidMode) {
            // Check whether NameSpace wise Smart Log support present or not
            Status = GetNvmeIdentifyData( NvmePassThru,
                                          IdentifyControllerData, 
                                          sizeof(NVME_ADMIN_CONTROLLER_DATA),
                                          IdentifyControllerCns,
                                          0,
                                          IsRaidMode );
            DEBUG((DEBUG_INFO, "[LVIF-Odometer] GetNvmeIdentifyData - %r\n", Status));
            if (EFI_ERROR(Status)) {
                NameSpaceSmartLogSupport = FALSE;
            } else {
                if(!(IdentifyControllerData->Lpa & BIT0)) {
                    DEBUG((DEBUG_INFO, "[LVIF-Odometer] NameSpace wise SmartLog not Supported \n"));
                    NameSpaceSmartLogSupport = FALSE;
                }
            }
        }
        
        NameSpaceId = MAX_UINT32;
        
        while(TRUE) {
            
            // In Non-Raid mode, if NameSpace wise Smart Log support not present, 
            // then no need to get NameSpace wise data.
            // GetNextNamespace() has to be called in RaidMode as it'll return next
            // remapped NVMe
            if(NameSpaceSmartLogSupport) {
                Status = NvmePassThru->GetNextNamespace(NvmePassThru, &NameSpaceId);
                if (EFI_ERROR(Status)) {
                    break;
                }
            }
        
            // Get Read and Write count for this NVMe
            Status = GetNvmeSmartData( NvmePassThru, 
                                       NameSpaceId, 
                                       &ReadWriteCount, 
                                       IsRaidMode );
            DEBUG((DEBUG_INFO, "[LVIF-Odometer] GetNvmeSmartData - %r\n", Status));
            if(EFI_ERROR(Status)) {
                continue;
            }
            
            if(*Buffer == NULL) {
                *Buffer = AllocatePool(sizeof(SSD_READ_WRITE_COUNT));
            } else {
                *Buffer = ReallocatePool( *BufferSize,
                                          *BufferSize + sizeof(SSD_READ_WRITE_COUNT),
                                          *Buffer );
            }
            
            if(*Buffer == NULL) {
                return;
            }
            
            // Append data
            CopyMem((UINT8*)*Buffer + *BufferSize, &ReadWriteCount, sizeof(SSD_READ_WRITE_COUNT));
            *BufferSize += sizeof(SSD_READ_WRITE_COUNT);
            
            if(!NameSpaceSmartLogSupport) {
                break;
            }
        }
        
        FreePages(IdentifyControllerData, EFI_SIZE_TO_PAGES(sizeof(NVME_ADMIN_CONTROLLER_DATA)));
    }
    
    FreePool(HandleBuffer);
    
    return;
}

/**
  @internal
  
    Gets Read and Write count from SSDs and publish SMBIOS Table Type 141
    
    @param None

    @return EFI_STATUS
    
  @endinternal
**/
EFI_STATUS
PublishSsdReadWriteCountMetric()
{
    EFI_STATUS              Status;
    SSD_READ_WRITE_COUNT    *Buffer = NULL;
    UINT8                   BufferSize = 0;
    
    // ToDo: Have to make changes to update Primary SSD's count as first entry in SMBIOS table
    
    GetSataSsdReadWriteCount(&Buffer, &BufferSize);
    
    GetNvmeSsdReadWriteCount(&Buffer, &BufferSize);
    
    if(!BufferSize) {
        DEBUG((DEBUG_INFO, "[LVIF-Odometer] SSD not found\n"));
        return EFI_NOT_FOUND;
    }
    
    Status = PublishOdometerSmbiosTable( SSD_READ_WRITE_COUNT_METRIC_NUMBER, 
                                         Buffer, 
                                         BufferSize );
    FreePool(Buffer);
    return Status;
}
