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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <AssetIDLib.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\DevicePath.h>
#include <Protocol\SmBus.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <GenericVar.h>
#include <LEMCommonDef.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "..\ComputraceLib.h"
#include <Protocol\RomHoleReplacementProtocol.h>
#if LEMNvmeSecurity_SUPPORT
#include "LenovoModulePkg\Universal\LEMNvmeSecurity\NVMePasswordCheck\NVMePasswordCheck.h"
#endif

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
UINT8  pComputraceErrorFlag = 0xff;
UINT8  pComputraceStatus = 0xff;
UINT8  pMessageStatus = 0xff;
UINT16 pMemoryCrc = 0x00;
UINT16 pHDCrc = 0x00;
UINT16 pCDRomCrc = 0x00;
ASSETID_MAILBOX_BLOCK_STRUC pMailboxBuffer;
EFI_LENOVO_ASSETID_PROTOCOL *pLenovoAssetIDProtocol = NULL;
EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL  *pLenovoPasswordEncodeProtocol;
EFI_SMBUS_HC_PROTOCOL       *pSmbusHcProtocol;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure: UpdateComputraceVariable
    Description: 
    
    @param  IN UINT8 EnableFlag,
            IN UINT8 MessageFlag
            
    @retval EFI_STATUS
    
**/
EFI_STATUS 
UpdateComputraceVariable(
    IN UINT8 EnableFlag,
    IN UINT8 MessageFlag
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         ComputraceStatus;
   // UINT8         MessageStatus;
    
    //Set Variable of gComputraceStatus
    ComputraceStatus = EnableFlag;
    Status = pRS->SetVariable(L"CptEnableFlag",
                              &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              sizeof(UINT8),
                              &ComputraceStatus);

    //update computrace!!!
  // MessageStatus = MessageFlag;
  //   Status = pRS->SetVariable(L"CptMessageFlag",
  //                            &gLenovoGlobalVariableGuid,
  //                            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
  //                            sizeof(UINT8),
  //                            &MessageStatus);
    
    return Status;
}

EFI_STATUS UPdateCptState() 
{  
    UINT8                       ComputraceFlag = 0;
    COMPUTRACE_STATE            CptVar;
    UINTN                       VariableSize;
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] UPdateCptState entry \n"));
    
    VariableSize = sizeof(COMPUTRACE_STATE);
    Status = pRS->GetVariable(L"CptState",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VariableSize,
                              &CptVar);
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable CptState %r \n",Status));
    if(EFI_ERROR(Status)){
        CptVar.CurrentState = 0;
        CptVar.PageHidden = 0;
        Status = pRS->SetVariable(L"CptState",
                                  &gLenovoGlobalVariableGuid,
                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                  VariableSize,
                                  &CptVar);
    }
    
    VariableSize = sizeof(UINT8);
    ComputraceFlag = 0;
    Status = pRS->GetVariable(L"CptEnableFlag", &gLenovoGlobalVariableGuid, NULL, &VariableSize, &ComputraceFlag);
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable CptEnableFlag %r \n",Status));
    if(ComputraceFlag){
        CptVar.CurrentState = 1;
    }else{
        CptVar.CurrentState = 0;
    }
    VariableSize = sizeof(COMPUTRACE_STATE);
    Status = pRS->SetVariable(L"CptState",
                              &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                              VariableSize,
                              &CptVar);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] UPdateCptState exit %r \n",Status));
    return Status;
}
 
/**
    Procedure: GetAtaAtapiSerialNumber
    Description: This function will get the serial number of ATA&ATAPI.
    
    @param  UINT8 devicetype, UINT8 * DataBuffer, UINT8 * devicestatus
            
    @retval  
    
**/
void GetAtaAtapiSerialNumber(UINT8 devicetype, UINT8 * DataBuffer, UINT8 * devicestatus)
{
	EFI_STATUS    Status;
    IDENTIFY_DATA *IdentifyDriveInfo = NULL;
    UINT8         *pBuffer = NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;
    LEM_DISK_RELATED_PROTOCOL   *LemDiskRelatedPortocol = NULL; 
    UINT8  Index, TotalPortNums, PrintedPortNum, ActualPortNum;
     		    		
    //setp 1 
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status))  
    {
        *devicestatus = FALSE; 
        return;
    }
    
    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalPortNums);
    if(EFI_ERROR(Status))  
    {
        *devicestatus = FALSE;
        return;
    }

    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] TotalPortNums = %x \n",TotalPortNums));
    
    // allocate IdentifyDriveInfo
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(IDENTIFY_DATA), &IdentifyDriveInfo);
    if(EFI_ERROR(Status))  
    {
        *devicestatus = FALSE;
        return;
    }
  
    pBS->SetMem(IdentifyDriveInfo, sizeof (IDENTIFY_DATA), 0);
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
    if(EFI_ERROR(Status)) 
    {
        *devicestatus = FALSE; 
        return;
    }
    
   for(Index=0; Index< TotalPortNums; Index++)
   {
        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex(0, Index, &PrintedPortNum, &ActualPortNum);
        if(EFI_ERROR(Status))  continue;
        Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(PrintedPortNum, IdentifyDriveInfo);
        if(EFI_ERROR(Status))  continue;  //no device present.

        //Get the 1st hdd serial number.
        if((devicetype == 0x00) && (!(IdentifyDriveInfo->General_Config_0 & ATAPI_DEVICE)))  //hd
        {
            //DataBuffer: Serial_Number_10(20) + Firmware_Revision_23(8) + Model_Number_27(40)
            pBuffer = DataBuffer;
            pBS->CopyMem(pBuffer, IdentifyDriveInfo->Serial_Number_10, 20);

            pBuffer += 20;
            pBS->CopyMem(pBuffer, IdentifyDriveInfo->Firmware_Revision_23, 8);

            pBuffer += 8;
            pBS->CopyMem(pBuffer, IdentifyDriveInfo->Model_Number_27, 40);

            *devicestatus = 0x01;
             break;
        }
            
        if((devicetype == 0x01) && (IdentifyDriveInfo->General_Config_0 & ATAPI_DEVICE))  //CDROM
        {
            pBuffer = DataBuffer;
            pBS->CopyMem(pBuffer, IdentifyDriveInfo->Serial_Number_10, 20);

            pBuffer += 20;
            pBS->CopyMem(pBuffer, IdentifyDriveInfo->Firmware_Revision_23, 8);

            pBuffer += 8;
            pBS->CopyMem(pBuffer, IdentifyDriveInfo->Model_Number_27, 40);
            
            *devicestatus = 0x01;
            
           	break;
        }
    }
   
    pBS->FreePool (IdentifyDriveInfo);  //free buffer.
}

#if LEMNvmeSecurity_SUPPORT
 
/**
    Procedure: GetFirstScanNVMeIdentifyData
    Description: This function will get the serial number of ATA&ATAPI.
    
    @param   UINT8 *DataBuffer
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS
GetFirstScanNVMeIdentifyData(
    IDENTIFY_CONTROLLER_DATA *pNVMeIdentifyData
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *sLEMSataPortOverride2Protocol = NULL;
    UINT8                               MaxPcieNvmeNum = 0, i = 0, j = 0;
    LEM_DISK_RELATED2_PROTOCOL          *sLEMDiskRelated2Protocol = NULL;
    IDENTIFY_CONTROLLER_DATA            *NVMeIdentifyData = NULL;
    UINT8                               *PcieSlotBuff = NULL;
    UINT8                               PcieSlotSize = 0;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return Status;
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetNVMeSNFVMNCheckSum ReadPcieSlotPrintedBuffer %r PcieSlotSize %x \n",Status,PcieSlotSize));
    if(!EFI_ERROR(Status)){
        for(i=0; i<PcieSlotSize; i++){
            Status = sLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &MaxPcieNvmeNum);
            LEM_DEBUG (( DEBUG_INFO, "  ReadMaxPcieNvmeNum %r MaxPcieNvmeNum %x \n",Status,MaxPcieNvmeNum));
            
            //no pcie nvme device present
            if(MaxPcieNvmeNum == 0) continue;
            
            //show pcie nvme ModelNumber
            for(j=0; j<MaxPcieNvmeNum; j++){
                
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeIdentifyData(PcieSlotBuff[i], j, &NVMeIdentifyData);
                //Get 1st NVME
                pBS->CopyMem(pNVMeIdentifyData, NVMeIdentifyData, sizeof(IDENTIFY_CONTROLLER_DATA));
                
                return EFI_SUCCESS;
            }
        }
    }
    
    return EFI_NOT_FOUND;
}
 
/**
    Procedure: ComputeNVMeCrc
    Description: 
    
    @param   UINT8 *DataBuffer
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS
ComputeNVMeCrc(
    UINT8 *DataBuffer
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    IDENTIFY_CONTROLLER_DATA        *pNVMeIdentifyData = NULL;
    UINT8                           *pBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] ComputeNVMeCrc entry \n"));
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_CONTROLLER_DATA), &pNVMeIdentifyData);
    if(EFI_ERROR(Status)) return Status;
    
    Status = GetFirstScanNVMeIdentifyData(pNVMeIdentifyData);
    if(EFI_ERROR(Status)) return Status;
    
    pBuffer = DataBuffer;
    pBS->CopyMem(pBuffer, pNVMeIdentifyData->SerialNumber, 20);

    pBuffer += 20;
    pBS->CopyMem(pBuffer, pNVMeIdentifyData->FirmwareRevision, 8);

    pBuffer += 8;
    pBS->CopyMem(pBuffer, pNVMeIdentifyData->ModelNumber, 40);
    
    pBS->FreePool(pNVMeIdentifyData);
    
    return EFI_SUCCESS;
}
#endif
 
/**
    Procedure: GetDIMM0SpdData
    Description: 
    
    @param   UINT8 *DataBuffer
    @param   UINTN * spdlength
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS GetDIMM0SpdData(UINT8 * DataBuffer, UINTN * spdlength)
{
    EFI_SMBUS_DEVICE_ADDRESS    SlaveAddress;
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       Length = 0x01;
    UINT8                       i;

    UINT8 SpdAddrTable[4] = {0xa0,0xa2,0xa4,0xa6};

    Status = pBS->LocateProtocol (&gEfiSmbusHcProtocolGuid, NULL, &pSmbusHcProtocol);
    if (EFI_ERROR(Status)) return Status; 
    
    for(i = 0; i < 4; i++)
    {
        SlaveAddress.SmbusDeviceAddress = SpdAddrTable[i] >> 1;
        Status = pSmbusHcProtocol->Execute(pSmbusHcProtocol,
                                           SlaveAddress,
                                           0,
                                           EfiSmbusReadByte,
                                           FALSE,
                                           &Length,
                                           (VOID *)DataBuffer);
        if(!EFI_ERROR(Status)) break;
    }
    if (EFI_ERROR(Status)) return Status;
//LEM_D20160127_CZ_SpdDataLengthForDDR4 Start
//    *spdlength = (UINTN)*DataBuffer;
      *spdlength = 126;
//LEM_D20160127_CZ_SpdDataLengthForDDR4 End   
    for(i = 0; i < (*spdlength); i++)
    {
        Status = pSmbusHcProtocol->Execute(pSmbusHcProtocol,
                                           SlaveAddress,
                                           i,
                                           EfiSmbusReadByte,
                                           FALSE,
                                           &Length,
                                           (VOID *)DataBuffer);
        if (EFI_ERROR(Status)) return Status;
        (UINT8 *)DataBuffer += 1; 
    }
    return Status;
}
 
/**
    Procedure: CalculateDeviceComputraceCrc
    Description: 
    
    @param  
            
    @retval  
    
**/
VOID 
CalculateDeviceComputraceCrc()
{
    UINT8   Buffer0[68] = {0x00};
    UINT8   DeviceStatus = 0x00;
    UINT8   Buffer1[0x100] = {0x00};
    UINTN   SpdDataLength = 0;
    EFI_STATUS  Status;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] CalculateDeviceComputraceCrc entry \n"));
    
    //Get HD CRC
    GetAtaAtapiSerialNumber(0x00, Buffer0, &DeviceStatus);
    if(DeviceStatus)
    {
    	Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Buffer0, 68, &pHDCrc);
    }
    else
    {
        pHDCrc = 0xff;
		Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Buffer0, 68, &pHDCrc);
#if LEMNvmeSecurity_SUPPORT
        Status = ComputeNVMeCrc(Buffer0);
        LEM_DEBUG (( DEBUG_VERBOSE, "  ComputeNVMeCrc %r \n",Status));
        
        if(!EFI_ERROR(Status)){
            Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Buffer0, 68, &pHDCrc);
            LEM_DEBUG (( DEBUG_VERBOSE, "  ComputeBufferCRC %r pHDCrc %x \n",Status,pHDCrc));
        }
#endif
    }
    
    //Get CDROM CRC
    DeviceStatus = 0x00;
    GetAtaAtapiSerialNumber(0x01, Buffer0, &DeviceStatus);
    if (DeviceStatus)
    {
    	Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Buffer0, 68, &pCDRomCrc);
    }
    else
    {
        pCDRomCrc = 0xff;
		Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Buffer0, 68, &pCDRomCrc);
    }

    //Get Memory CRC
    Status=GetDIMM0SpdData(Buffer1, &SpdDataLength);
    if (!EFI_ERROR(Status))
    {
    	Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Buffer1, (UINT8)SpdDataLength, &pMemoryCrc);
    }
    else
    {
        pMemoryCrc = 0xff; 
		Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Buffer1, (UINT8)SpdDataLength, &pMemoryCrc);
    }
    
}
 
/**
    Procedure: CheckComputraceCrc
    Description: 
    
    @param  
            
    @retval  BOOLEAN
    
**/
BOOLEAN
CheckComputraceCrc(VOID)
{
    EFI_STATUS    Status = EFI_SUCCESS;   
    UINTN         VariableSize;
    UINT8         CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH];
    UINT8         TempBuffer[ASSETID_MAILBOX_BLOCK_SIZE];
//    UINT8         ComputraceErrorFlag = 0;
    UINT16        CRC16Value = 0;
    EFI_GUID      gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP   AMITSESetupVar;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] CheckComputraceCrc entry \n"));
    
    //check CRC first
    MemSet(CRCBuffer,ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH ,0x00);
    MemCpy(CRCBuffer,&pMailboxBuffer,ASSETID_MAILBOX_BLOCK_SIZE - 2);        

    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable(L"AMITSESetup",
                              &gAMITSESetupGuid,
                              NULL,
                              &VariableSize,
                              &AMITSESetupVar);
    
    if(!EFI_ERROR(Status) && AMITSESetupVar.AdminPassword[0] != 0) 
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.AdminPassword, ASSETID_PW_LENGTH);
    } 
    else if((!EFI_ERROR(Status) && AMITSESetupVar.UserPassword[0] != 0)) 
    {
        MemCpy(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], AMITSESetupVar.UserPassword, ASSETID_PW_LENGTH);
    } 
    else 
    {
        MemSet(&CRCBuffer[ASSETID_MAILBOX_BLOCK_SIZE-2], ASSETID_PW_LENGTH, 0x00);
    }

    Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(CRCBuffer, ASSETID_MAILBOX_BLOCK_SIZE-2 + ASSETID_PW_LENGTH, &CRC16Value);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  CRC16Value = %x \n",CRC16Value));
    LEM_DEBUG (( DEBUG_VERBOSE, "  pMailboxBuffer.MailboxComputrace.CRC16 = %x \n",pMailboxBuffer.MailboxComputrace.CRC16));
    //check mailbox CRC value,and the request statue is not status now!!!
    if(pMailboxBuffer.MailboxComputrace.CRC16 != CRC16Value) 
    {
//        ComputraceErrorFlag = 1; 
//        VariableSize = sizeof(UINT8);
//        Status = pRS->SetVariable(L"CptErrFlag",
//                                  &gLenovoGlobalVariableGuid,
//                                  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
//                                  VariableSize,
//                                  &ComputraceErrorFlag);

        //clear mailbox
        MemSet(TempBuffer,ASSETID_MAILBOX_BLOCK_SIZE,0xff);
        LEM_DEBUG (( DEBUG_VERBOSE, "  clear mailbox in computrace \n"));
        Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, TempBuffer);
        return  FALSE;
    }
    
    return TRUE;
}
 
/**
    Procedure: UpdateCRCValueToSecurityBlock
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
UpdateCRCValueToSecurityBlock()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT16      Buffer[3] = {0};
    
    Buffer[0] = pMemoryCrc;
    Buffer[1] = pHDCrc;
    Buffer[2] = pCDRomCrc;
    
     //update hdcrc
    Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfMemoryCRC, ASSETID_WORD_SIZE*3, (UINT8 *)&Buffer[0]);
    if (EFI_ERROR(Status)) return Status;
    
    return Status;
}
 
/**
    Procedure: ClearCRCValueToSecurityBlock
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
ClearCRCValueToSecurityBlock()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ASSETID_SECURITY_BLOCK_STRUC    TempBuffer;
    
    //Clear Security data related computrace
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, sizeof(ASSETID_SECURITY_BLOCK_STRUC), (UINT8 *)&TempBuffer);
    TempBuffer.ComputraceFlag = 0x0;
    TempBuffer.ComputraceCDROMCRC = 0x0;
    TempBuffer.ComputraceHDDCRC = 0x0;
    TempBuffer.ComputraceMemoryCRC = 0x0;
    TempBuffer.ComputraceDisableKey = 0x0;
    Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, 0, sizeof(ASSETID_SECURITY_BLOCK_STRUC), (UINT8 *)&TempBuffer);
    
    return Status;
}
  
/**
    Procedure: ChangeComputraceByMailbox
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
ChangeComputraceByMailbox()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         SubFunctionValue = 0xff ,TempByteValue = 0x0;
    UINT8         ClearBuffer[ASSETID_MAILBOX_BLOCK_SIZE] = {0xff};	
    UINT32	  DisableKey;
    UINTN         VariableSize;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] ChangeComputraceByMailbox entry \n"));
    
    if(pMailboxBuffer.MailboxComputrace.ComputraceFeature != COMPUTRACE_IDENTIFY)
        return  EFI_INVALID_PARAMETER;
    
    SubFunctionValue = pMailboxBuffer.MailboxComputrace.ComputraceSubID;
    LEM_DEBUG (( DEBUG_VERBOSE, "  SubFunctionValue %x \n",SubFunctionValue));
    
    //Handle subfunction
    switch(SubFunctionValue)
    {
        case COMPUTRACE_ROM_ENABLE:
        {
            DisableKey = pMailboxBuffer.MailboxComputrace.ComputraceDisableKey;
         
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfCompDisableKey, ASSETID_DWORD_SIZE, (UINT8 *)&DisableKey);
            if(EFI_ERROR(Status))
            {
                pComputraceStatus = 0x00;
                break;   
	        }

            TempByteValue = COMPUTRACE_ENABLE_FLAG;
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_WORD_SIZE, &TempByteValue);
            if(EFI_ERROR(Status))
            {
                pComputraceStatus = 0x00;
                break;   
	        }
 
            Status = UpdateCRCValueToSecurityBlock();
            if(EFI_ERROR(Status))
            {
                pComputraceStatus = 0x00;
                break;  
	        }

            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, ClearBuffer);
            VariableSize = sizeof(UINT8);
            Status = pRS->GetVariable(L"CptMessageFlag",
                                      &gLenovoGlobalVariableGuid,
                                      NULL,
                                      &VariableSize,
                                      &pMessageStatus);
            if(EFI_ERROR(Status)){
                pMessageStatus = 0x01;
                Status = pRS->SetVariable(L"CptMessageFlag",
                                          &gLenovoGlobalVariableGuid,
                                          EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                          sizeof(UINT8),
                                          &pMessageStatus);
            }    
            break;
    	}
    	
        case COMPUTRACE_ROM_DISABLE:
        {
            //Clear Mailbox data
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, ClearBuffer);
            
            Status = ClearCRCValueToSecurityBlock();
            
            break;
        }
        case COMPUTRACE_ROM_GET_STS:
        {
            /*
            //Mark for the time bing,command is get status of computrace,but the rotinue is enable computrace,
            //update rfidFlagsForComputrace
            TempByteValue = COMPUTRACE_ENABLE_FLAG;
            RwStatus = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_BYTE_SIZE, &TempByteValue);
            if (EFI_ERROR(RwStatus))
            {
                pComputraceStatus = 0x00;
                break;  
	        }

            RwStatus = UpdateCRCValueToSecurityBlock();
            if (EFI_ERROR(RwStatus))
            {
                pComputraceStatus = 0x00;
                break; 
	        }
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, ClearBuffer);
            break;
            */
            break;
        }
        case COMPUTRACE_ROM_SHOW_MSG:
        {/*
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, ClearBuffer);
            
            pMessageStatus = 0x01;
            Status = pRS->SetVariable(L"CptMessageFlag",
                                      &gLenovoGlobalVariableGuid,
                                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                      sizeof(UINT8),
                                      &pMessageStatus);
            Status = EFI_SUCCESS;
             break;
        */
             break;
        }
        case COMPUTRACE_ROM_NO_SHOW_MSG:
        {/*
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, ClearBuffer);
            
            pMessageStatus = 0x0;
            Status = pRS->SetVariable(L"CptMessageFlag",
                                      &gLenovoGlobalVariableGuid,
                                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                      sizeof(UINT8),
                                      &pMessageStatus);
            Status = EFI_SUCCESS;
            break;
        */
            break;
        }
        default: 
            break;
    }
    
   return  Status;
}
 
/**
    Procedure: IsComputraceEnabled
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
IsComputraceEnabled(
    OUT BOOLEAN *Enabled
)
{
    EFI_STATUS	Status = EFI_SUCCESS;
    UINT8       DisableKeyOffset = (UINT8)((UINTN)&(((ASSETID_SECURITY_BLOCK_STRUC *)0)->ComputraceDisableKey));
    UINT32      DisabkeKey;

    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] IsComputraceEnabled entry \n"));
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, DisableKeyOffset, ASSETID_DWORD_SIZE, (UINT8 *)&DisabkeKey);
    LEM_DEBUG (( DEBUG_VERBOSE, "  read assetid = %r \n",Status));
    if (EFI_ERROR(Status))    return  EFI_UNSUPPORTED;

    if(DisabkeKey == 0 && pMailboxBuffer.MailboxComputrace.ComputraceDisableKey == 0)
    {
        *Enabled = FALSE;
    } 
    else
    {
        *Enabled = TRUE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  *Enabled = %x \n",*Enabled));
    LEM_DEBUG (( DEBUG_VERBOSE, "  DisabkeKey = %x \n",DisabkeKey));
    return Status;
}
 
/**
    Procedure: GetMailboxData
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
GetMailboxData()
{
    EFI_STATUS  Status;
    //UINT8       TempByteValue;
    //UINT16      TempWordValue;
    //UINT32      TempDwordValue;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] GetMailboxData entry \n"));
    
    MemSet(&pMailboxBuffer,sizeof(ASSETID_MAILBOX_BLOCK_STRUC),0);
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&pMailboxBuffer);
    LEM_DEBUG (( DEBUG_VERBOSE, "  read assetid %r \n",Status));
    if (EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    //pMailboxBuffer.MailboxComputrace.ComputraceFeature = TempByteValue;

    //Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, (UINT8)((UINT8 *)&pMailboxBuffer.MailboxComputrace.ComputraceSubID - (UINT8 *)&pMailboxBuffer), ASSETID_BYTE_SIZE, (UINT8 *)&TempByteValue);
    //if (EFI_ERROR(Status))    return  EFI_UNSUPPORTED;
    //pMailboxBuffer.MailboxComputrace.ComputraceSubID = TempByteValue;

    //Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, (UINT8)((UINT8 *)&pMailboxBuffer.MailboxComputrace.ComputraceDisableKey - (UINT8 *)&pMailboxBuffer), ASSETID_DWORD_SIZE, (UINT8 *)&TempDwordValue);
    //if (EFI_ERROR(Status))    return  EFI_UNSUPPORTED;
    //pMailboxBuffer.MailboxComputrace.ComputraceDisableKey = TempDwordValue;

    //Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, (UINT8)((UINT8 *)&pMailboxBuffer.MailboxComputrace.CRC16 - (UINT8 *)&pMailboxBuffer), ASSETID_WORD_SIZE, (UINT8 *)&TempWordValue);
    //if (EFI_ERROR(Status))    return  EFI_UNSUPPORTED;
    //pMailboxBuffer.MailboxComputrace.CRC16 = TempWordValue;
    
    return  Status;
}

BOOLEAN CptPermanentlyDisable()
{
    UINTN                        VariableSize = sizeof(SETUP_DATA);
    EFI_STATUS                   Status = EFI_SUCCESS; 
    EFI_GUID                     gSetupGuid = SETUP_GUID;
    SETUP_DATA                   SetupData;
    UINT32                       Attributes = 0;
	    
    Status = pRS->GetVariable ( L"Setup",
	                        &gSetupGuid,
	                        &Attributes,
	                        &VariableSize,
	                        &SetupData);
    
    if (!EFI_ERROR(Status) && SetupData.ComputraceAction == 2 )  return TRUE;
    
    return FALSE;
}
  
/**
    Procedure: IsComputraceMailbox
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS
IsComputraceMailbox()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ASSETID_MAILBOX_BLOCK_STRUC     sMailboxBuffer;
    
    
    MemSet(&sMailboxBuffer, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), 0);
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_MAILBOX_BLOCK, 0, sizeof(ASSETID_MAILBOX_BLOCK_STRUC), (UINT8 *)&sMailboxBuffer);
    if(!EFI_ERROR(Status)){
        if(sMailboxBuffer.MailboxComputrace.ComputraceFeature == COMPUTRACE_IDENTIFY) return TRUE;
    }
    
    return FALSE;
}
 
/**
    Procedure: ComputraceBdsMain
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
EFI_STATUS
ComputraceBdsMain()
{
    EFI_STATUS    Status; 
    UINT8         ComputraceFlagValue,OldComputraceFlagValue;
    UINT8         Temp[ASSETID_SECURITY_BLOCK_SIZE] = {0};
    UINT16        CurrentHDCrc = 0x00, CurrentCDRomCrc = 0x00, CurrentMemoryCrc = 0x00;
    UINT16        LatestCRC = 0;
    BOOLEAN       IsEnabled = TRUE; 
    //BOOLEAN       IsValidData = TRUE; 
    BOOLEAN       IsComputraceFlagNeedUpdate = FALSE;
    BOOLEAN       IsAutoDisableUpdate = FALSE;
    BOOLEAN       IsUpdateByMailbox = FALSE;
    UINT8         ClearData = 0;	
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    UINT8                       CdromPrintedPortExist = 0xff;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] ComputraceBdsMain entry \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "  locate gEfiLEMPostFlagProtocolGuid %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol (&gAssetIDProtocolGuid, NULL, &pLenovoAssetIDProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "  locate gAssetIDProtocolGuid %r \n",Status));
    if(EFI_ERROR(Status)) return Status;

    Status = pBS->LocateProtocol (&gEfiLenovoPasswordEncodeProtocolGuid, NULL, &pLenovoPasswordEncodeProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "  locate gEfiLenovoPasswordEncodeProtocolGuid %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    if(CptPermanentlyDisable())
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  CptPermanentlyDisable \n"));
        
        if(IsComputraceMailbox()){
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_MAILBOX_BLOCK, 0, ASSETID_MAILBOX_BLOCK_SIZE, &ClearData); 
            LEM_DEBUG (( DEBUG_VERBOSE, "  CptPermanentlyDisable clear computrace mailbox \n"));
        }
        Status = ClearCRCValueToSecurityBlock();
        Status = UpdateComputraceVariable(0, 0);
    }
    
    Status = GetMailboxData();
    
    Status = IsComputraceEnabled(&IsEnabled);
    if(EFI_ERROR(Status) || IsEnabled == FALSE)
    {
        //Update variable
        Status = UpdateComputraceVariable(0, 0);
        return Status;
    }
    
    //Calculate device crc 
    CalculateDeviceComputraceCrc();
    
    //IsValidData = CheckComputraceCrc();
    //LEM_DEBUG (( DEBUG_VERBOSE,"  IsValidData %x \n",IsValidData));
    //if(IsValidData)
    //{
    Status = ChangeComputraceByMailbox();
    if(!EFI_ERROR(Status))
        IsUpdateByMailbox = TRUE;
    //}    
    //LEM_DEBUG (( DEBUG_VERBOSE,"  IsUpdateByMailbox %x \n",IsUpdateByMailbox));
    
    Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_BYTE_SIZE, &ComputraceFlagValue);
    LEM_DEBUG (( DEBUG_VERBOSE, "  ComputraceFlagValue %x \n",ComputraceFlagValue));
    if(EFI_ERROR(Status) || (ComputraceFlagValue & (~COMPUTRACE_FLAG_MASK) || (ComputraceFlagValue & COMPUTRACE_ENABLE_FLAG) == 0x00)) 
    {
        pComputraceStatus = 0x00; 
    }
    else
    {
        //if need auto disable computrace
        OldComputraceFlagValue = ComputraceFlagValue;
    
        pComputraceStatus = 0x01;
    
        Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfCDROMCRC, ASSETID_WORD_SIZE, (UINT8 *)&CurrentCDRomCrc);
        if(!EFI_ERROR(Status))
        {    
            LEM_DEBUG (( DEBUG_VERBOSE, "  CurrentCDRomCrc %x \n",CurrentCDRomCrc));
            LEM_DEBUG (( DEBUG_VERBOSE, "  pCDRomCrc %x \n",pCDRomCrc));
            if(CurrentCDRomCrc != pCDRomCrc) 
                ComputraceFlagValue |= CDROM_MISMATCH_FLAG;
            else 
                ComputraceFlagValue &= ~CDROM_MISMATCH_FLAG;
        }
        
        if(PostFlagProtocol && POST_FLAG_DEFAULT_VALUE){
            POST_FLAG_READ_MARCO(PostFlagProtocol, CdromPrintedPortExist, sizeof(UINT8), &CdromPrintedPortExist);
            if(!CdromPrintedPortExist){
                ComputraceFlagValue |= CDROM_MISMATCH_FLAG;
            }
        }
        
        if(!EFI_ERROR(Status))
        {
            Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfHDDCRC, ASSETID_WORD_SIZE, (UINT8 *)&CurrentHDCrc);
            LEM_DEBUG (( DEBUG_VERBOSE, "  CurrentHDCrc %x \n",CurrentHDCrc));
            LEM_DEBUG (( DEBUG_VERBOSE, "  pHDCrc %x \n",pHDCrc));
            if(!EFI_ERROR(Status))
            {
                if(CurrentHDCrc != pHDCrc) 
                    ComputraceFlagValue |= HDD_MISMATCH_FLAG;
                else 
                    ComputraceFlagValue &= ~HDD_MISMATCH_FLAG;
            }
            else
                pComputraceStatus = 0x00;            
        }
         
        if(!EFI_ERROR(Status))
        {
            Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfMemoryCRC, ASSETID_WORD_SIZE, (UINT8 *)&CurrentMemoryCrc);
            LEM_DEBUG (( DEBUG_VERBOSE, "  CurrentMemoryCrc %x \n",CurrentMemoryCrc));
            LEM_DEBUG (( DEBUG_VERBOSE, "  pMemoryCrc %x \n",pMemoryCrc));
            if(!EFI_ERROR(Status))
            {
                if(CurrentMemoryCrc != pMemoryCrc) 
                    ComputraceFlagValue |= MEMORY_MISMATCH_FLAG;
                else 
                    ComputraceFlagValue &= ~MEMORY_MISMATCH_FLAG;
            }
            else
                pComputraceStatus = 0x00;            
        }
        
        if(!EFI_ERROR(Status))
        {
            if(OldComputraceFlagValue != ComputraceFlagValue)
            {
                IsComputraceFlagNeedUpdate = TRUE;
                Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, OffsetOfComputraceFlag, ASSETID_BYTE_SIZE, (UINT8 *)&ComputraceFlagValue);
                if(EFI_ERROR(Status)) 
                {
                    pComputraceStatus = 0x00;
                }
            }
        }
        
        if((ComputraceFlagValue & COMPUTRACE_MISMATCH_FLAG_MASK) == COMPUTRACE_MISMATCH_FLAG_MASK)
        {
           IsAutoDisableUpdate = TRUE;
           Status = ClearCRCValueToSecurityBlock();

           pComputraceStatus = 0x00;
           pMessageStatus = 0x00;
        }
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "\n  IsUpdateByMailbox %x IsComputraceFlagNeedUpdate %x IsAutoDisableUpdate %x \n",
                                       IsUpdateByMailbox, IsComputraceFlagNeedUpdate, IsAutoDisableUpdate));
    if(IsUpdateByMailbox || IsComputraceFlagNeedUpdate || IsAutoDisableUpdate) 
    {     
        Status = pLenovoAssetIDProtocol->ReadAssetIDData(ASSETID_SECURITY_BLOCK, 0, ASSETID_SECURITY_BLOCK_SIZE, (UINT8 *)&Temp);
        if(!EFI_ERROR(Status)) 
        {
            Status = pLenovoPasswordEncodeProtocol->ComputeBufferCRC(Temp, (UINT32)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,Reserved), &LatestCRC);  
            Status = pLenovoAssetIDProtocol->WriteAssetIDData(ASSETID_SECURITY_BLOCK, (UINT8)LEM_STRUCT_OFFSET(ASSETID_SECURITY_BLOCK_STRUC,CRC16), ASSETID_WORD_SIZE, (UINT8 *)&LatestCRC);
        }
    }

    LEM_DEBUG (( DEBUG_VERBOSE, "  pComputraceStatus %x \n",pComputraceStatus));
    pMessageStatus = pComputraceStatus;
    Status = UpdateComputraceVariable(pComputraceStatus, pMessageStatus);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] ComputraceBdsMain exit success \n"));
    return EFI_SUCCESS;
}
   
/**
    Procedure: CptBdsEntry
    Description: 
    
    @param  
            
    @retval  EFI_STATUS
    
**/
//EFI_STATUS
//CptBdsEntry(
//    IN EFI_HANDLE        ImageHandle,
//    IN EFI_SYSTEM_TABLE  *SystemTable
//)
void
CptBdsEntry()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
//    InitAmiLib(ImageHandle, SystemTable);
    //InitAmiLib done in LEMAllDriversConnectedEventHook.c
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][computrace] CptBdsEntry start \n"));
    
    Status = ComputraceBdsMain();
    Status = UPdateCptState();
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][computrace] CptBdsEntry end \n"));
    
//    return Status;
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
