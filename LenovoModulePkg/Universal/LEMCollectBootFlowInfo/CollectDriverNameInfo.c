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
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\CollectDriverNameInfo.c   2015/11/18 10:08:16   IvanHu $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16   
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMCollectBootFlowInfo\CollectDriverNameInfo.c  $
//
// 1. 2015/11/18 10:08:16   IvanHu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: CollectDriverNameInfo.c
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
#include <LEMCommonDef.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern COLLECT_BOOT_INFO_PROTOCOL       *gCollectBootInfoProtocol;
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
    Procedure:   RemoveUefiFromString
    Description: function to remove the uefi: from device name
    
    @param  CHAR16 *String - point to the device name
    
    @retval  
**/
void RemoveIpvxFromString(CHAR16 *String)
{
    UINT16   i, StrIndex =0;

    for(i=0;i<4;i++){
        if((String[i] == 'I' && String[i+1] == 'P' && String[i+2] == '4') || (String[i] == 'I' && String[i+1] == 'P' && String[i+2] == '6'))
        {
        	for (i=i+3 ; i<60 ; i++,StrIndex++)
        	{
        		String[StrIndex] = String[i];
        		if (String[i] == L'\0') break;
        	}
        }
        if((String[i] == 'I' && String[i+1] == 'P' && String[i+2] == 'V' && String[i+3] == '4') || (String[i] == 'I' && String[i+1] == 'P' && String[i+2] == 'V'&& String[i+3] == '6'))
        {
        	for (i=i+4 ; i<60 ; i++,StrIndex++)
        	{
        		String[StrIndex] = String[i];
        		if (String[i] == L'\0') break;
        	}
        }
    }
}
 
/**
    Procedure:   RemoveUefiFromString
    Description: function to remove the uefi: from device name
    
    @param  CHAR16 *String - point to the device name
    
    @retval  
**/
void RemoveUefiFromString(CHAR16 *String)
{
    UINT16   i, StrIndex =0;

    for (i=0 ; i<60 ; i++)
    {
        if (StrIndex != 0)
        {
            String[StrIndex] = String[i];
            StrIndex++;
        }
            
        if ((String[i] == L':') && (StrIndex == 0))
        {
            i=i+1;
            String[StrIndex] = String[i];
            StrIndex++;
        }
        if (String[i] == L'\0') break;
    }
}
 
/**
    Procedure:   SwapEntries
    Description: function to remove the uefi: from device name
    
    @param  CHAR16 *String - point to the device name
    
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
    Procedure:   AddOtherDeviceName
    Description:  
    
    @param  
    
    @retval  EFI_STATUS
**/
EFI_STATUS
AddOtherDeviceName()
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT8                       Type,Index,i;
	CHAR16                      *String = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
    
    Status = pBS->AllocatePool(EfiBootServicesData, 100, &String);
    if(EFI_ERROR(Status))   return Status; 
    
    for(Type=LEM_USBKey;Type<LEM_Intervolume;Type++)
    {
    	for(Index=0;;Index++)
    	{    
    		Status = gCollectBootInfoProtocol->GetBootInfoByType(Type,Index,&pNode);  
    		if(EFI_ERROR(Status)) break;
    		if((pNode->DriverName == NULL) && (pNode->Description != NULL))
    		{
    		    pBS->SetMem(String, 100, 0);
    		    for(i=0;i<Wcslen(pNode->Description);i++)
    		    	String[i]=pNode->Description[i];
    		    String[i] = (CHAR16)'\0';
    		    
    			RemoveUefiFromString(String);
    			RemoveIpvxFromString(String);
    			LEM_DEBUG (( DEBUG_VERBOSE, "[IH] After Remove String = %S \n ",String));
    			
            	Status = pBS->AllocatePool(EfiBootServicesData, 100, &pNode->DriverName);
            	pBS->SetMem(pNode->DriverName,100,0);        	
            	pBS->CopyMem(pNode->DriverName,String,100);
    		}
    	}
    }
    return EFI_SUCCESS;
}

/**
    Procedure:   AddSlotStorageDeviceName
    Description:  
    
    @param  
    
    @retval  EFI_STATUS
**/
EFI_STATUS
AddSlotStorageDeviceName()
{
	EFI_STATUS                  Status = EFI_SUCCESS;
	UINT8                       Type,Index;
	CHAR16                      *String = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;

    Status = pBS->AllocatePool(EfiBootServicesData, 100, &String);
    if(EFI_ERROR(Status))   return Status; 
    
    for(Type=LEM_PCIESlot0; Type<=LEM_PCIESlot31; Type++)
    {
    	for(Index=0; Index<16; Index++)
    	{    
    		Status = gCollectBootInfoProtocol->GetBootInfoByType(Type, Index, &pNode);
    		if(EFI_ERROR(Status)) break;
    		if((pNode->DriverName == NULL) && (pNode->Description != NULL))
    		{
    		    pBS->SetMem(String, 100, 0);
    		    
    		    Swprintf(String, L"PCIE Slot %d: Mass Storage Driver %x ",Type-LEM_PCIESlot0,Index); 
    		    LEM_DEBUG (( DEBUG_VERBOSE, "[IH] After Remove String = %S \n ",String));
    			
            	Status = pBS->AllocatePool(EfiBootServicesData, 100, &pNode->DriverName);
            	pBS->SetMem(pNode->DriverName, 100, 0);
            	pBS->CopyMem(pNode->DriverName, String, 100);
    		}
    	}
    }
    return EFI_SUCCESS;
}
 
/**
    Procedure:   CollectPostSataNameInfo
    Description:  
    
    @param  
    
    @retval  EFI_STATUS
**/
EFI_STATUS
CollectPostSataNameInfo()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8                       PrintPort,MaxPrintPoart,i;
    UINT16                      SubTypeDefault = 0;
    UINTN                       Size;
    CHAR16                       *TypeString = NULL;
    //CHAR8                       ModelNumber[42];
    CHAR16                      *NameString = NULL;
    IDENTIFY_DATA               *IdentifyDriveInfo = NULL;
    PORT_PRESENT_VAR            PortPresent;
    LEM_DISK_RELATED_PROTOCOL   *LemDiskRelatedPortocol = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL ,*pTemp = NULL;
    LEM_BOOT_OPTION_ATTRIBUTE   BootOptionAttribute;
    LEM_SATA_MODE               LemSataMode = LEM_SATA_MODE_INVALID;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pNode);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
    if(EFI_ERROR(Status)) return Status;
    
    Size = sizeof(PORT_PRESENT_VAR);
    Status = pRS->GetVariable( sPortPresentVarName, 
                               &gLenovoGlobalVariableGuid, 
                               NULL, 
                               &Size ,
                               &PortPresent
                               );
    if(EFI_ERROR(Status)) return Status;
    
    for(PrintPort=0;PrintPort<SETUP_MAX_HDD_NUMBER;PrintPort++)
    {
        pBS->SetMem(&BootOptionAttribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE),0);
        
        if(!PortPresent.Present[PrintPort]) continue;
        MaxPrintPoart = PrintPort;
        
        //if (TypeString)  Status = pBS->FreePool(TypeString);
        //TypeString = NULL;
        Status = pBS->AllocatePool(EfiBootServicesData, 30, &TypeString);
        if(EFI_ERROR(Status))   continue;
        pBS->SetMem(TypeString, 30, 0);
       
        if (NameString)  Status = pBS->FreePool(NameString);
        NameString = NULL;
        Status = pBS->AllocatePool(EfiBootServicesData, 100, &NameString);
        if(EFI_ERROR(Status))   continue;
        pBS->SetMem(NameString, 100, 0);
        
        
        if (IdentifyDriveInfo)  Status = pBS->FreePool(IdentifyDriveInfo);
        IdentifyDriveInfo = NULL;
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyDriveInfo);
        if(EFI_ERROR(Status))   continue;
        
        pBS->SetMem(IdentifyDriveInfo, sizeof (IDENTIFY_DATA), 0);
        
        Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(PrintPort,IdentifyDriveInfo);
        if(EFI_ERROR(Status)){
        	pBS->CopyMem (TypeString, L"None", 30);       	
        }else{
            Status = LemDiskRelatedPortocol->GetControllerConfigurationMode(PrintPort, &LemSataMode);
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PrintPort %x LemSataMode = %x \n",PrintPort,LemSataMode));
            if(LemSataMode == LEM_SATA_MODE_AHCI) BootOptionAttribute.LEM_AHCI = 1;
            
            //pBS->SetMem(ModelNumber, 42, 0);
            //pBS->CopyMem (ModelNumber, IdentifyDriveInfo->Model_Number_27, 40);
            //SwapEntries (ModelNumber, 40);
            //ModelNumber[40] = '\0';           // Truncate it at ?? characters
            //LEM_DEBUG (( DEBUG_VERBOSE, "  ModelNumber = %s \n",ModelNumber));
            
            for (i = 0; i < 40; i ++) {
            	NameString[i] = (CHAR16)(IdentifyDriveInfo->Model_Number_27)[i];
            }
            SwapEntries (NameString, 40);
            if (!(IdentifyDriveInfo->General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA)) {
                pBS->CopyMem (TypeString, L"Hard Disk ", 30);
             } else {
                 BootOptionAttribute.LEM_CDROM = 1;
                 pBS->CopyMem (TypeString, L"CD/DVD ROM ", 30);
             }
        }
        Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_Sata,PrintPort,&pNode);   
        if(!EFI_ERROR(Status))
        {
        	Status = pBS->AllocatePool(EfiBootServicesData, 100, &pNode->DeviceName);
        	pBS->SetMem(pNode->DeviceName,100,0);
        	pBS->CopyMem(pNode->DeviceName,NameString,100);
        	
        	if(pNode->DriverName == NULL) pNode->DriverName = pNode->DeviceName;
        	
        	if(BootOptionAttribute.LEM_CDROM) (pNode->BootOptionAttribute).LEM_CDROM = 1;
        	pNode->ExtendInfo = (VOID*)TypeString;
        	
        }
        else
        {
            Status = pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_BOOT_DEVICE_INFO_STRUCT), &pTemp);
        	pBS->SetMem(pTemp,sizeof(LEM_BOOT_DEVICE_INFO_STRUCT),0);
        	pTemp->BbsIndex = 0xffff;
        	pTemp->BootOptionNumber = 0xffff;
        	pBS->CopyMem(&pTemp->BootOptionAttribute,&BootOptionAttribute,sizeof(LEM_BOOT_OPTION_ATTRIBUTE));
        	if(NameString[0] != '\0')
        	{
        	    Status = pBS->AllocatePool(EfiBootServicesData, 100, &pTemp->DeviceName);
        	    pBS->SetMem(pTemp->DeviceName,100,0);
        	    pBS->CopyMem(pTemp->DeviceName,NameString,100);
        	}
        	if(pTemp->DriverName == NULL) pTemp->DriverName = pTemp->DeviceName;
        	pTemp->ExtendInfo = (VOID*)TypeString;
        	Status = gCollectBootInfoProtocol->AddBootInfo(LEM_Sata,PrintPort,pTemp);  
        }
    }
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   CollectDriverNameInfo
    Description:  
    
    @param  
    
    @retval  EFI_STATUS
**/
EFI_STATUS
CollectDriverNameInfo()
{
	EFI_STATUS                         Status = EFI_SUCCESS;

	if(gCollectBootInfoProtocol == NULL) return EFI_UNSUPPORTED;
	
	Status = CollectPostSataNameInfo();
	
	Status = AddSlotStorageDeviceName();
	
	Status = AddOtherDeviceName();
	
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
