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

//******************************************************************************
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\SUBCollectPostInfo.c   2015/11/18 10:08:16   IvanHu $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16   
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMCollectBootFlowInfo\SUBCollectPostInfo.c  $
//
// 1. 2015/11/18 10:08:16   IvanHu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SUBCollectPostInfo.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiDxeLib.h>
#include <BootOptions.h>
#include <CollectBootInfo.h>
#include <Protocol/CollectBootInfoProtocol.h>
#include <Protocol/LEMDiskRelatedProtocol.h>
#include "GenericVar.h"
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include <Protocol\NvmExpressPassthru.h>
#include <Protocol/AmiNvmeController.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern COLLECT_BOOT_INFO_PROTOCOL       *gCollectBootInfoProtocol;
extern LEM_SATA_PORT_OVERRIDE2_PROTOCOL *sLEMSataPortOverride2Protocol;

EFI_STATUS NvmePassThruIdentifyCommand(
  IN EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL *PassThru,
  IN UINT32                      NamespaceId,
  IN OUT IDENTIFY_CONTROLLER_DATA   *IdentifyData
);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
EFI_STATUS HiiLibGetStringEx(
    IN EFI_HII_HANDLE HiiHandle, IN UINT16 StringId, IN CHAR8 *Language,
    IN OUT UINTN *StringSize, OUT EFI_STRING String
);
 
/**
    Procedure:    CollectSlotNameInfo
    Description:  For change PCIE slot name dynamic
    
    @param  
    
    @retval  EFI_STATUS
**/
EFI_STATUS
CollectSlotNameInfo()
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT16                      i,j=0;
	LEM_PCIE_NAME_STRUCT        *Temp = NULL;
    UINTN                       DriverTypeStrSize;
    CHAR16                      DriverTypeStr[512] = L"";
    CHAR16                      *PcieSlotStr;
    UINT8                       *PcieSlotBuff = NULL;
    UINT8                       PcieSlotSize = 0;
    STRING_REF                  StringRef = 0;
    
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    if(EFI_ERROR(Status)) return Status;
    
    for(i=0; i < PcieSlotSize; i++)
    {
        Status = sLEMSataPortOverride2Protocol->ReadPcieSlotStringRef(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &StringRef);
        if(EFI_ERROR(Status)) continue;
        
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_PCIE_NAME_STRUCT), &Temp);
        if(EFI_ERROR(Status)) return Status;
        
        Temp->Slot = PcieSlotBuff[i];
        Temp->Name = NULL;  //init
        
        Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &PcieSlotStr);
        if(EFI_ERROR(Status)) continue;
        pBS->SetMem(PcieSlotStr, 0x100, 0);
        
        Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &Temp->Name);
        if(EFI_ERROR(Status)) continue;
        pBS->SetMem(Temp->Name, 0x100, 0);
        
        DriverTypeStrSize = sizeof(DriverTypeStr);
        Status = HiiLibGetStringEx(sLEMSataPortOverride2Protocol->HiiHandle, StringRef, "en-US", &DriverTypeStrSize, DriverTypeStr);
        Swprintf(PcieSlotStr, L"%s:", DriverTypeStr);
        pBS->CopyMem (Temp->Name, PcieSlotStr, Wcslen(PcieSlotStr) * sizeof(CHAR16));
        
        Status = gCollectBootInfoProtocol->AddBootInfo(LEM_SlotName,i,Temp);
    }
    	
    return EFI_SUCCESS;
}

#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
/**
    Procedure:    CollectVMDNVMeInfo
    Description:  For change VMD NVMe Device name dynamic
    
    @param  
    
    @retval  EFI_STATUS
**/
EFI_STATUS
CollectVMDNVMeInfo()
{
    EFI_STATUS                              Status = EFI_SUCCESS;
    EFI_HANDLE                              *Handle = NULL ;
    UINTN                                   HandleCount = 0;
    EFI_NVM_EXPRESS_PASS_THRU_PROTOCOL      *NVMePassThru = NULL;
    UINT32                                  NamespaceId = 0xFFFFFFFF;
    IDENTIFY_CONTROLLER_DATA                *IdentifyData;
    EFI_DEVICE_PATH                         *devicePath = NULL;
    UINT8                                   i = 0,n = 0;
    UINT8                                   DeviceIndex = 0;
    PCI_DEVICE_PATH                         *PciDp = NULL;
    BOOLEAN                                 VMDControllerFound = FALSE;
    CHAR16                                  *VMDNVMeStr = NULL;
    VMD_NVME_DEVICE_TOTAL_NUM_VAR           VMDNVMeVar;

    Status = pBS->LocateHandleBuffer ( ByProtocol, 
                                       &gEfiNvmExpressPassThruProtocolGuid,
                                       NULL, 
                                       &HandleCount, 
                                       &Handle);
     if (!EFI_ERROR(Status)){
         for ( n = 0 ; n < HandleCount ; n++ )
         {
             Status = pBS->HandleProtocol(
                                         Handle[n],
                                         &gEfiNvmExpressPassThruProtocolGuid,
                                         &NVMePassThru
                                         );
             if (!EFI_ERROR(Status)){   
                 //get: devicePath of handle
                 pBS->HandleProtocol(
                                     Handle[n],
                                     &gEfiDevicePathProtocolGuid,
                                     &devicePath
                                     );
                 if (!EFI_ERROR(Status)){                 
                     while(!isEndNode(devicePath))
                     {
                         if((devicePath->Type == HARDWARE_DEVICE_PATH) && (devicePath->SubType == HW_PCI_DP))
                         {
                             PciDp = (PCI_DEVICE_PATH *)devicePath;
                             if( (PciDp->Device == VOLUME_MANAGEMENT_DEVICE_DEV) && (PciDp->Function == VOLUME_MANAGEMENT_DEVICE_FUN) )
                                 VMDControllerFound = TRUE;
                         }
                         devicePath = NEXT_NODE(devicePath);
                     }
                 }
                 
                 if(!VMDControllerFound) continue;
                 
                 NamespaceId = 0xFFFFFFFF;
                 while(TRUE){
                     Status = NVMePassThru->GetNextNamespace (NVMePassThru, &NamespaceId);
                     if(!EFI_ERROR(Status)){
                         Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &VMDNVMeStr);
                         if(EFI_ERROR(Status)) break;
                         pBS->SetMem(VMDNVMeStr, 0x100, 0);
                         
                         Status = pBS->AllocatePool(EfiBootServicesData, sizeof(IDENTIFY_CONTROLLER_DATA), &IdentifyData);
                         if(EFI_ERROR(Status)) break;
                         pBS->SetMem(IdentifyData, sizeof(IDENTIFY_CONTROLLER_DATA), 0);
                 
                         Status = NvmePassThruIdentifyCommand(NVMePassThru, NamespaceId, IdentifyData);
                         if (!EFI_ERROR(Status)){
                             for(i = 0; i < 40; i++){
                                 VMDNVMeStr[i] = (CHAR16)IdentifyData->ModelNumber[i];
                             }
                             Status = gCollectBootInfoProtocol->AddBootInfo(LEM_VMDNVMeName,DeviceIndex,VMDNVMeStr);
                             DeviceIndex++;
                         }
                         pBS->FreePool(IdentifyData);
                     }
                     
                     //the last namespace
                     if(Status == EFI_NOT_FOUND) break;
                     if(NamespaceId == 0xFFFFFFFF) break;
                 }
             }
         }
     }
     
     VMDNVMeVar.Present = VMDControllerFound;
     VMDNVMeVar.Num = DeviceIndex;
     Status = pRS->SetVariable( sVMDNVMeDeviceTotalNumVarName,
                                &gLenovoGlobalVariableGuid,
                                EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                sizeof(VMD_NVME_DEVICE_TOTAL_NUM_VAR),
                                &VMDNVMeVar
                               );

    return EFI_SUCCESS;
}
#endif
 
/**
    Procedure:    CollectPostInfo
    Description:  For change PCIE slot name dynamic
    
    @param  
    
    @retval  EFI_STATUS
**/
EFI_STATUS
CollectPostInfo()
{
	EFI_STATUS                         Status = EFI_SUCCESS;

	if(gCollectBootInfoProtocol == NULL) return EFI_UNSUPPORTED;
	Status = CollectSlotNameInfo();
	
#if (defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1)	
	Status = CollectVMDNVMeInfo();
#endif
	
    return Status;
}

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
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
