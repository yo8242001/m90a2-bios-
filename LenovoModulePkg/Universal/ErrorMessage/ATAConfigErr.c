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
#include <Protocol\LEMErrorMessage.h>
#include <Protocol/LegacyBios.h>
#include <Protocol\DevicePath.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <Setup.h>
#include <LEMTseEsa.h>
#include <Protocol\NvmExpressPassthru.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <CollectBootInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID gCollectBootInfoProtocolGuid = COLLECT_BOOT_INFO_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   GetNVMeSNFVMNCheckSum
    Description:  Get NVMe Identify data checksum. 
        
    @param UINT16           *ChecksumBuffer
    @param UINTN            NVMeMaxCount
    
    @retval VOID
    
**/
VOID
GetNVMeSNFVMNCheckSum(
    UINT16           *NVMeChecksumBuffer,
    UINTN            NVMeMaxCount
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINT8                               DataAddress[68];
    UINT16                              Datachecksum = 0;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL    *sLEMSataPortOverride2Protocol = NULL;
    UINT8                               MaxPcieNvmeNum = 0, i = 0, j = 0, k = 0;
    LEM_DISK_RELATED2_PROTOCOL          *sLEMDiskRelated2Protocol = NULL;
    IDENTIFY_CONTROLLER_DATA            *IdentifyData;
    UINT8                               *PcieSlotBuff = NULL;
    UINT8                               PcieSlotSize = 0;
    
    
    //init
    MemSet(DataAddress, sizeof(DataAddress), 0x00);
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return;
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetNVMeSNFVMNCheckSum ReadPcieSlotPrintedBuffer %r PcieSlotSize %x \n",Status,PcieSlotSize));
    if(!EFI_ERROR(Status)){
        for(i=0; i<PcieSlotSize; i++){
            Status = sLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &MaxPcieNvmeNum);
            LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadMaxPcieNvmeNum %r MaxPcieNvmeNum %x \n",Status,MaxPcieNvmeNum));
            
            //no pcie nvme device present
            if(MaxPcieNvmeNum == 0) continue;
            
            //show pcie nvme ModelNumber
            for(j=0; j<MaxPcieNvmeNum; j++){
                
                Status = sLEMDiskRelated2Protocol->GetPcieNvmeIdentifyData(PcieSlotBuff[i], j, &IdentifyData);
                LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetPcieNvmeIdentifyData Slot %x NvmeIndex %x %r \n",PcieSlotBuff[i],j,Status));
                if(EFI_ERROR(Status)) continue;
                
                pBS->CopyMem(&(DataAddress[0]), IdentifyData->SerialNumber, 20);
                pBS->CopyMem(&(DataAddress[20]), IdentifyData->FirmwareRevision, 8);
                pBS->CopyMem(&(DataAddress[28]), IdentifyData->ModelNumber, 40);
                
                //Sum all date to get checksum.
                for(k = 0; k<68; k++){
                    Datachecksum += DataAddress[k];
                }
                
                pBS->CopyMem (&(NVMeChecksumBuffer[PcieSlotBuff[i]]), &Datachecksum, 2);
            }
        }
    }
    
    return;
}

/**
    Procedure:   GetIDEandAHCIModeSNFVMNChecksum
    Description: Get IDE and AHCI mode disk Identify data checksum.  
        
    @param UINT16           *ChecksumBuffer
    @param UINTN            HddMaxCount
    
    @retval VOID
    
**/
VOID
GetIDEandAHCIModeSNFVMNChecksum(
    UINT16           *ChecksumBuffer, 
    UINTN            HddMaxCount    
)
{
    UINT8                   PrintedPortNum = 0;
    UINT8                   ActualPortNum = 0;
    UINT8                   TotalPortNums = 0;
    UINT8                   PortIndex = 0;
    IDENTIFY_DATA           *IdentifyData = NULL;
    UINT8                   *DataAddress = NULL;
    UINT16                   i;
    EFI_STATUS              Status;
    UINT16                  Datachecksum = 0;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL   *LemHddPortOverrideProtocol = NULL;
    LEM_DISK_RELATED_PROTOCOL         *LemDiskRelatedPortocol = NULL;

    if(LemHddPortOverrideProtocol == NULL){
         Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
         if(EFI_ERROR(Status))  return ;        
    }

    if(LemDiskRelatedPortocol == NULL){
         Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
        if(EFI_ERROR(Status))  return ; 
    }

    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalPortNums);
    if(EFI_ERROR(Status))  return;         

    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyData);
    if(EFI_ERROR(Status)) return;

    for(PortIndex = 0;PortIndex < TotalPortNums;PortIndex++){

        pBS->SetMem(IdentifyData, sizeof (IDENTIFY_DATA), 0);

        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex(0,PortIndex,&PrintedPortNum,&ActualPortNum);
        if(EFI_ERROR(Status)) continue;
        Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(PrintedPortNum, IdentifyData);        
        if(EFI_ERROR(Status)) continue;
        DataAddress = (UINT8*)IdentifyData;
//LEM_D20141119_KG_EIP192035 +
        //        for(i = 0; i<sizeof(IDENTIFY_DATA);i++){
                        pBS->CopyMem (&(DataAddress[0]), IdentifyData->Serial_Number_10, 20);
                        pBS->CopyMem (&(DataAddress[20]), IdentifyData->Firmware_Revision_23, 8);
                        pBS->CopyMem (&(DataAddress[28]), IdentifyData->Model_Number_27, 40);
        for(i = 0; i<68;i++){
//LEM_D20141119_KG_EIP192035 -		
            Datachecksum += DataAddress[i];
        }
//LEM_D20141121_KG_EIP192206 +
        //pBS->CopyMem (&(ChecksumBuffer[PrintedPortNum]), &Datachecksum, 2);
		pBS->CopyMem (&(ChecksumBuffer[PortIndex]), &Datachecksum, 2);
//LEM_D20141121_KG_EIP192206 -
    }  
    return;        
}

/**
    Procedure:   CheckATAConfigChangeWhenNoDevCon
    Description: Check if ATA config changed When No AhciBus or IdeBus DriverBinding Start
        
    @param void                          
    
    @retval BOOLEAN
    
**/
BOOLEAN
CheckATAConfigChangeWhenNoDevCon()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VarSize;
    UINTN                           ii;
    
    UINT16                          CurrentATASNFVMNChecksum[SETUP_MAX_HDD_NUMBER];
    UINT16                          LastATASNFVMNChecksum[SETUP_MAX_HDD_NUMBER];
    
    pBS->SetMem(CurrentATASNFVMNChecksum, (SETUP_MAX_HDD_NUMBER * 2), 0);
    pBS->SetMem(LastATASNFVMNChecksum, (SETUP_MAX_HDD_NUMBER * 2), 0);
    
    //Get last ATA configuration info
    VarSize = sizeof(LastATASNFVMNChecksum);
    Status = pRS->GetVariable(L"LastATASNFVMNChecksum",
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        &VarSize,
                        LastATASNFVMNChecksum
        );
    if(EFI_ERROR(Status)) {
        pBS->CopyMem (LastATASNFVMNChecksum, CurrentATASNFVMNChecksum, sizeof(CurrentATASNFVMNChecksum));
        VarSize = sizeof(LastATASNFVMNChecksum);  
        Status = pRS->SetVariable(L"LastATASNFVMNChecksum",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    CurrentATASNFVMNChecksum
                );   
    }
    
    for (ii=0; ii<SETUP_MAX_HDD_NUMBER; ii++) {
        if (CurrentATASNFVMNChecksum[ii] != LastATASNFVMNChecksum[ii]) {
            VarSize = sizeof(LastATASNFVMNChecksum); 
            Status = pRS->SetVariable(
                    L"LastATASNFVMNChecksum",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    CurrentATASNFVMNChecksum
                                );
            return TRUE;
        }
    }
    return FALSE;
}

/**
    Procedure:   CheckNVMeConfigChangeWhenNoDevCon
    Description: Check if NVMe config changed 
                 When No AhciBus or IdeBus DriverBinding Start
        
    @param void                          
    
    @retval BOOLEAN
    
**/
BOOLEAN
CheckNVMeConfigChangeWhenNoDevCon()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VarSize = 0;
    UINTN                           ii = 0;
    UINT16                          CurrentNVMeSNFVMNChecksum[MAX_SUPPORTED_NVME_NUMBER];
    UINT16                          LastNVMeSNFVMNChecksum[MAX_SUPPORTED_NVME_NUMBER];
    
    pBS->SetMem(CurrentNVMeSNFVMNChecksum, (MAX_SUPPORTED_NVME_NUMBER * 2), 0);
    pBS->SetMem(LastNVMeSNFVMNChecksum, (MAX_SUPPORTED_NVME_NUMBER * 2), 0);

    //Get last NVMe configuration information.
    VarSize = sizeof(LastNVMeSNFVMNChecksum);
    Status = pRS->GetVariable(L"LastNVMeSNFVMNChecksum",
            &gLenovoGlobalVariableGuid,
            NULL,
            &VarSize,
            LastNVMeSNFVMNChecksum
            );
    
    if(EFI_ERROR(Status)) {
        pBS->CopyMem (LastNVMeSNFVMNChecksum, CurrentNVMeSNFVMNChecksum, sizeof(CurrentNVMeSNFVMNChecksum));
        
        VarSize = sizeof(LastNVMeSNFVMNChecksum);
        Status = pRS->SetVariable(
                L"LastNVMeSNFVMNChecksum",
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                VarSize,
                CurrentNVMeSNFVMNChecksum
                );
    }
    
    for (ii=0; ii<MAX_SUPPORTED_NVME_NUMBER; ii++) {
        if (CurrentNVMeSNFVMNChecksum[ii] != LastNVMeSNFVMNChecksum[ii]) {
            VarSize = sizeof(LastNVMeSNFVMNChecksum); 
            Status = pRS->SetVariable(
                    L"LastNVMeSNFVMNChecksum",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    CurrentNVMeSNFVMNChecksum
                    );
            return TRUE;
        }
    }
    return FALSE;
}

/**
    Procedure:   CheckATAConfigChange
    Description: Check if ATA config changed. 
        
    @param void                          
    
    @retval BOOLEAN
    
**/
BOOLEAN
CheckATAConfigChange() 
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN	                        VarSize;
    UINT16                          CurrentATASNFVMNChecksum[SETUP_MAX_HDD_NUMBER];
    UINT16                          LastATASNFVMNChecksum[SETUP_MAX_HDD_NUMBER];
    UINTN                           ii;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL   *LemHddPortOverrideProtocol = NULL;
    UINT8                           TotalPortNums = 0;
                    
    if(LemHddPortOverrideProtocol == NULL){
         Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
         if(EFI_ERROR(Status))  return FALSE;        
    }
         
    Status = LemHddPortOverrideProtocol->ReadSataPortNums(&TotalPortNums);
    if(EFI_ERROR(Status))  return FALSE;   
    
    //Init Current Serial Number Buffer.
    pBS->SetMem(CurrentATASNFVMNChecksum, (SETUP_MAX_HDD_NUMBER * 2), 0);
    pBS->SetMem(LastATASNFVMNChecksum, (SETUP_MAX_HDD_NUMBER * 2), 0);
    
    //Get Current Serial Number Buffer.
    GetIDEandAHCIModeSNFVMNChecksum(CurrentATASNFVMNChecksum,SETUP_MAX_HDD_NUMBER);

    //Get last ATA configuration info
	VarSize = sizeof(LastATASNFVMNChecksum);
	Status = pRS->GetVariable(L"LastATASNFVMNChecksum",
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        &VarSize,
                        LastATASNFVMNChecksum
        );
    if(EFI_ERROR(Status)) {
        pBS->CopyMem (LastATASNFVMNChecksum, CurrentATASNFVMNChecksum, sizeof(CurrentATASNFVMNChecksum));
        VarSize = sizeof(LastATASNFVMNChecksum);  
        Status = pRS->SetVariable(L"LastATASNFVMNChecksum",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    CurrentATASNFVMNChecksum
                    );   
    }
                                    
    //compare two ATA configuration info
//LEM_D20141121_KG_EIP192206 +
    //for (ii=0; ii<TotalPortNums; ii++) {
	for (ii=0; ii<SETUP_MAX_HDD_NUMBER; ii++) {  
//LEM_D20141121_KG_EIP192206 -
        if (CurrentATASNFVMNChecksum[ii]!=LastATASNFVMNChecksum[ii]) {
            VarSize = sizeof(LastATASNFVMNChecksum); 
            Status = pRS->SetVariable(
                    L"LastATASNFVMNChecksum",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    CurrentATASNFVMNChecksum
                            );
            return TRUE;
        }
    }
    return FALSE;
}

/**
    Procedure:   CheckNVMeConfigChange
    Description: Check if NVMe config changed. 
        
    @param void                          
    
    @retval BOOLEAN
    
**/
BOOLEAN
CheckNVMeConfigChange(){
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           VarSize;
    UINT16                          CurrentNVMeSNFVMNChecksum[MAX_SUPPORTED_NVME_NUMBER];
    UINT16                          LastNVMeSNFVMNChecksum[MAX_SUPPORTED_NVME_NUMBER];
    UINTN                           ii = 0;
    
    //Init Current Serial Number Buffer.
    pBS->SetMem(CurrentNVMeSNFVMNChecksum, (MAX_SUPPORTED_NVME_NUMBER * 2), 0);
    pBS->SetMem(LastNVMeSNFVMNChecksum, (MAX_SUPPORTED_NVME_NUMBER * 2), 0);
    
    //Get Current NVMe device checksum buffer.
    GetNVMeSNFVMNCheckSum(CurrentNVMeSNFVMNChecksum,MAX_SUPPORTED_NVME_NUMBER);
    
    //Get last NVMe configuration info.
    VarSize = sizeof(LastNVMeSNFVMNChecksum);
    Status = pRS->GetVariable(L"LastNVMeSNFVMNChecksum",
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        &VarSize,
                        LastNVMeSNFVMNChecksum
        );
    if(EFI_ERROR(Status)) {
        //if no last configuration, copy checksum from current to last.
        pBS->CopyMem (LastNVMeSNFVMNChecksum, CurrentNVMeSNFVMNChecksum, sizeof(CurrentNVMeSNFVMNChecksum));
        VarSize = sizeof(LastNVMeSNFVMNChecksum);  
        Status = pRS->SetVariable(L"LastNVMeSNFVMNChecksum",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    CurrentNVMeSNFVMNChecksum
                    );   
    }
                                    
    //Compare two NVMe configuration info if it exits last configuration.
    for (ii=0; ii<MAX_SUPPORTED_NVME_NUMBER; ii++) {
        if (CurrentNVMeSNFVMNChecksum[ii] != LastNVMeSNFVMNChecksum[ii]) {
            VarSize = sizeof(CurrentNVMeSNFVMNChecksum); 
            Status = pRS->SetVariable(
                    L"LastNVMeSNFVMNChecksum",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    VarSize,
                    CurrentNVMeSNFVMNChecksum
                    );
            return TRUE;
        }
    }
    return FALSE;
}

/**
    Procedure:   ATAConfigCallback
    Description: Clear ATA config changed flag when save & exit.  
        
    @param [in]  EFI_EVENT Event,                     
    @param [in]   VOID *Context                    
    
    @retval VOID
    
**/
VOID ATAConfigCallback(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS	            Status;
    UINTN                   VarSize;
    UINT8                   ATAConfigErrorFlag = 0;

    //check error status.
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"ATAConfigErrorFlag",
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        &VarSize,
                        &ATAConfigErrorFlag
                        );
    
    if( EFI_ERROR(Status) || (ATAConfigErrorFlag == 1)) {
        //Clear error status
        ATAConfigErrorFlag = 0;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"ATAConfigErrorFlag",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VarSize,
                    &ATAConfigErrorFlag
                    );
    }
    return;
}

/**
    Procedure:   ClearAllFlagsandData
    Description: ClearAllFlagsandData Main
        
    @param void                          
    
    @retval void
    
**/
VOID ClearAllFlagsandData()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       ATAConfigErrorFlag = 0;
    UINTN       VarSize = 0;
    
    //Clear ATA config Error Flag!
    ATAConfigErrorFlag = 0;
    VarSize = sizeof(UINT8);
    Status = pRS->SetVariable( L"ATAConfigErrorFlag",
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
            VarSize,
            &ATAConfigErrorFlag
            );

    //Clear LastATASNFVMNChecksum!!
    Status = pRS->SetVariable(L"LastATASNFVMNChecksum",
            &gLenovoGlobalVariableGuid,
            0,
            0,
            NULL
            );

    //Clear LastNVMeSNFVMNChecksum!!
    Status = pRS->SetVariable(L"LastNVMeSNFVMNChecksum",
            &gLenovoGlobalVariableGuid,
            0,
            0,
            NULL
            );
    return;
}

/**
    Procedure:   CheckATAConfigChangeError
    Description: Check if ATA config changed error occured.
        
    @param [in] UINT16   ErrorNumber                         
    
    @retval void
    
**/
VOID CheckATAConfigChangeError(
    IN UINT16   ErrorNumber
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_GUID                        gSetupGuid = SETUP_GUID; 
    SETUP_DATA                      SetupData;
    UINTN	                        VarSize;
    BOOLEAN                         ATAConfigChangeOccurred = FALSE;
    BOOLEAN                         NVMeConfigChangeOccurred = FALSE;
    UINT8                           ATAConfigErrorFlag = 0;//, SataController=0;
    EFI_EVENT                       Event;
    VOID                            *pRegistration = NULL;
//    UINT8                           LastSATA0Mode, CurrentSATA0Mode=0;
    LEM_DISK_RELATED_PROTOCOL       *LemDiskRelatedProtocol = NULL;
    POST_ERROR_LEVEL                ErrorLevel;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *EfiNvmExpressPassThru = NULL;
    BOOLEAN                         NoAHCIController = FALSE;
    BOOLEAN                         NoNVMeController = FALSE;
    
    GetSetMatchedErrorLevelFromTable(ErrorNumber, TRUE, &ErrorLevel);
    
    //Check SETUP item "Configuration Change Detection" Enabled.
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup",&gSetupGuid,NULL,&VarSize,&SetupData);
    if (EFI_ERROR(Status) || SetupData.ConfigChangeDetectEnable == 0){
        //goto NO_REPORT_ERROR;
        //if SETUP disabled,clear all flags and data and return.
        ClearAllFlagsandData();
        return;
    }
  
    //Firstly, register call back to clear error status when press F10 in SETUP.
    RegisterProtocolCallback(
            &gLemTseSetupSaveAndResetEventGuid, ATAConfigCallback,
            NULL,&Event, &pRegistration
            );

    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedProtocol);
//LEM_D20141126_FL_EIP192206 -Start
    if(Status == EFI_NOT_FOUND){
        //No AhciBus or IdeBus DriverBinding EFI_DRIVER_BINDING_START
        NoAHCIController = TRUE;
        
        ATAConfigChangeOccurred = CheckATAConfigChangeWhenNoDevCon();
        if(ATAConfigChangeOccurred == TRUE) goto NoAhciOrIdeBindingStart;
    }
//LEM_D20141126_FL_EIP192206 -End
    
    Status = pBS->LocateProtocol(&gEfiNvmExpressPassThruProtocolGuid,NULL, &EfiNvmExpressPassThru);
    if(Status == EFI_NOT_FOUND){
        //No NVMe DriverBinding EFI_DRIVER_BINDING_START
        NoNVMeController = TRUE;
        
        NVMeConfigChangeOccurred = CheckNVMeConfigChangeWhenNoDevCon();
        if(NVMeConfigChangeOccurred == TRUE) goto NoAhciOrIdeBindingStart;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  NoNVMeController = %x, NoAHCIController = %x \n",NoNVMeController,NoAHCIController));
    LEM_DEBUG (( DEBUG_VERBOSE , "  ATAConfigChangeOccurred = %x, NVMeConfigChangeOccurred = %x \n",ATAConfigChangeOccurred,NVMeConfigChangeOccurred));
    
    if(NoNVMeController == TRUE && NoAHCIController == TRUE){
        goto NoAhciOrIdeBindingStart;
    }
    
    //if(EFI_ERROR(Status))   return;

    //Check is Config Change Occured??
//LEM_D20141121_KG_EIP192206 +
//    if(LastSATA0Mode != SataController) { 
//        goto NO_REPORT_ERROR;
//    } else {
    ATAConfigChangeOccurred = CheckATAConfigChange();
    
    if(ATAConfigChangeOccurred == FALSE){
        NVMeConfigChangeOccurred = CheckNVMeConfigChange();
    }
//    }
//LEM_D20141121_KG_EIP192206 - 
    //Get error Flag. 

//LEM_D20141126_FL_EIP192206 -Start
NoAhciOrIdeBindingStart:
//LEM_D20141126_FL_EIP192206 -End
    
    VarSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"ATAConfigErrorFlag",
            &gLenovoGlobalVariableGuid,
            NULL,
            &VarSize,
            &ATAConfigErrorFlag
            );
    
    if (EFI_ERROR(Status)) {
        ATAConfigErrorFlag = 0;   
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"ATAConfigErrorFlag",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VarSize,
                    &ATAConfigErrorFlag
                   );         
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "  NVMeConfigChangeOccurred = %x \n, ATAConfigChangeOccurred = %x \n, ATAConfigErrorFlag = %x \n",NVMeConfigChangeOccurred,ATAConfigChangeOccurred,ATAConfigErrorFlag));
    
    if(NVMeConfigChangeOccurred == TRUE || ATAConfigChangeOccurred == TRUE || ATAConfigErrorFlag == 1) {
        //Set config Error Flag!
        ATAConfigErrorFlag = 1;
        VarSize = sizeof(UINT8);
        Status = pRS->SetVariable(L"ATAConfigErrorFlag",
                    &gLenovoGlobalVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VarSize,
                    &ATAConfigErrorFlag
                    );

        AddErrorMessageToList(ErrorNumber, ErrorLevel, NULL);   //LEM_D20140916_ErrorLevel
        
#if ERROR_LOG_SUB_FUNCTION
//Add Event Log Function >>>>
        LenovoELogStatusCodeReportWorker(35);
        LenovoELogStatusCodeReportWorker(29);
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 35, 0, NULL, NULL); //bit 17 for smbios error define
        LibReportStatusCode(EFI_ERROR_CODE, 0xFFFFFF00 + 29, 0, NULL, NULL); //LEM_D20110330_EventLog01
//<<<< Add Event Log Function
#endif
    }
    
    return ;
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
