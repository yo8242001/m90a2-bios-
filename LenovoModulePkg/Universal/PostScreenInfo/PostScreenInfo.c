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
// $Header:\LenovoPkg\Universal\PostScreenInfo\PostScreenInfo.c   2013/5/22 10:00:15    Ivan $
//
// $Revision: 1.0 $
//
// $Date:2013/5/22 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\PostScreenInfo\PostScreenInfo.c $
//
// 2. 2015/12/1 13:31:07    IvanHu
//      USE DLIST gLemBootInfoList to get sata info
//
// 1. 2013/5/22 10:03:37    Ivan
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: PostScreenInfo.c
//
// Description: 
//      show post screen info
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "setup.h"
#include <CollectBootInfo.h>
#include <Protocol\AmiCpuInfo.h>
#include <Protocol\DevicePath.h>
#include <protocol\BlockIo.h>
#include <Library\LEMCSPLib.h>
#include "Protocol\LEMSataPortOverrideProtocol.h"
#include "Protocol\LEMDiskRelatedProtocol.h"
#include "Library\LEMBSPLib.h"
#include "GenericVar.h"
#include <Protocol\CollectBootInfoProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "PostScreenInfo.h"
#include <Protocol\MiscFunctionPortingProtocol.h> 


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define _48_BIT_ADDRESS_FEATURE_SET_SUPPORTED   0x0400

EFI_HANDLE  mPostScreenInfoProtocolHandle = NULL;
EFI_GUID    gEfiPostScreenInfoProtocolGuid = EFI_POST_SCREEN_INFO_PROTOCOL_GUID;

POST_SCREEN_INFO    *PostScreenInfoHeaderPoint = NULL;
EFI_POST_SCREEN_INFO_PROTOCOL  mPostScreenInfoProtocol;

UINTN   mTotalPSInfoCount = 0;//Total error count.
#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
VMD_NVME_DEVICE_TOTAL_NUM_VAR VMDNVMeVar;
#endif
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
EFI_STATUS HiiLibGetStringEx(
    IN EFI_HII_HANDLE HiiHandle, IN UINT16 StringId, IN CHAR8 *Language,
    IN OUT UINTN *StringSize, OUT EFI_STRING String
);

/**
    Procedure:  HexToAscii
    Description:  
        
    @param[in]UINT32 Data
    @param[in][out]CHAR16 *Ptr
    
    @retval void
    
**/
void HexToAscii(IN UINT32 Data,IN OUT CHAR16 *Ptr)
{
//LEM_D20101207_ShowMemory_011 >>
	UINT16 Quotient = 0,Residue = 0;
	Quotient = (UINT16)(Data / 10000);
	Ptr[0] = Quotient + 0x30;
    if (Quotient == 0)  Ptr[0] = 0x20; //(Space)
	Residue = (UINT16)(Data % 10000);
	Quotient = Residue / 1000;
	Ptr[1] = Quotient + 0x30;
	Residue = Residue % 1000;
	Quotient = Residue / 100;
	Ptr[2] = Quotient + 0x30;
	Residue = Residue % 100;
	Quotient = Residue / 10;
	Ptr[3] = Quotient + 0x30;
	Residue = Residue % 10;
	Ptr[4] = Residue + 0x30;
//LEM_D20101207_ShowMemory_011 <<
}

/**
    Procedure:  AddPostScreenInfoToList
    Description:  
        
    @param[in]UINT16 BlockNum
    @param[in]CHAR16 *String
    
    @retval void
    
**/
VOID AddPostScreenInfoToList(CHAR16 *String,UINT16 BlockNum)
{
    EFI_STATUS  Status;
    POST_SCREEN_INFO    *PostScreenInfoPoint, *Temp1, *Temp2;

    PostScreenInfoPoint = PostScreenInfoHeaderPoint;
    while(1) {
        Temp1 = PostScreenInfoPoint->NextPSInfo;
        if (Temp1->PSInfoBlockNum == 0xffff)  break;
        PostScreenInfoPoint = Temp1;
    }

	Status = pBS->AllocatePool(
        EfiBootServicesData,
        sizeof(POST_SCREEN_INFO),
        &Temp2);
    if (EFI_ERROR(Status)) return ;

    Temp2->PSInfoBlockNum = BlockNum;
    Temp2->PSInfoString = String;
    Temp2->NextPSInfo = Temp1;

    PostScreenInfoPoint->NextPSInfo = Temp2;

    mTotalPSInfoCount++;

    return ;
}

/**
    Procedure:  SwapEntries
    Description:  
        
    @param[in]CHAR8    *Data
    @param[in]UINT16   Size
    
    @retval void
    
**/
VOID SwapEntries (
    IN CHAR8    *Data,
    IN UINT16   Size
)
{
    UINT16  Index;
    CHAR8   Temp8;

    for (Index = 0; (Index+1) < Size; Index+=2) {
        Temp8           = Data[Index];
        Data[Index]     = Data[Index + 1];
        Data[Index + 1] = Temp8;
    }
}

/**
    Procedure:  GetSataPortValueString
    Description:  
        
    @param[in]UINT8    PortIndex, 
    @param[in]CHAR16*   StrBuffer,
    @param[in]UINTN     BufferLenth
    
    @retval void
    
**/
/*
EFI_STATUS 
GetSataPortValueString(
  UINT8    PortIndex,  
  CHAR16*   StrBuffer,
  UINTN     BufferLenth      
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       HandleCount;
    EFI_HANDLE                  *HandleBuffer;
    UINT8                       Index;
    EFI_DEVICE_PATH_PROTOCOL    *DevicePath;
    EFI_DEVICE_PATH_PROTOCOL    *DevicePathNode;
    PCI_DEVICE_PATH             *PciDevicePath;
	EFI_DISK_INFO_PROTOCOL	    *DiskInfo = NULL;
  	UINT32                      IdeChannel = 0;
  	UINT32                      IdeDevice = 0;
    UINT32                      BufferSize = 0;
    IDENTIFY_DATA               *IdentifyDriveInfo = NULL;
    CHAR8                       ModelNumber[42];
    UINTN                       StrLength1,StrLength2,i,j;
    CHAR16                      *ATATypeString =  L"Hard Disk "; 
    CHAR16                      *ATAPITypeString = L"CD/DVD ROM ";
    CHAR16                      *DeviceTypeString;

    Status = pBS->LocateHandleBuffer (
                          ByProtocol,
                          &gDiskInfoProtocolGuid,
                          NULL,
                          &HandleCount,
                          &HandleBuffer
                          );
    if (EFI_ERROR(Status)) return Status;

    for (Index = 0; Index < HandleCount; Index++) {
        Status = pBS->HandleProtocol (
                    HandleBuffer[Index],
                    &gEfiDevicePathProtocolGuid,
                    (VOID *) &DevicePath
                    );
        ASSERT_EFI_ERROR(Status);

        DevicePathNode = DevicePath;
        while (!isEndNode (DevicePathNode)) {
            if ((DevicePathNode->Type == HARDWARE_DEVICE_PATH) && 
                (DevicePathNode->SubType == HW_PCI_DP)) {
                PciDevicePath = (PCI_DEVICE_PATH *) DevicePathNode;
                break;
            }

            DevicePathNode = NEXT_NODE (DevicePathNode);
        }

        if (PciDevicePath == NULL) continue;

        Status = pBS->HandleProtocol (
                            HandleBuffer[Index],
                            &gDiskInfoProtocolGuid,
                            &DiskInfo
                            );
        ASSERT_EFI_ERROR (Status);

        Status = DiskInfo->WhichIde(DiskInfo,&IdeChannel,&IdeDevice);
        if(EFI_ERROR(Status)) continue; 
        
        //Check Controller.
        if(PortIndex == 0) {
            //Check IDE mode or AHCI mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 0 && IdeDevice == 0)) break; 

        } else  if(PortIndex == 1) {
            //Check IDE mode or AHCI mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 1 && IdeDevice == 0)) break; 

        } else  if(PortIndex == 2) {
            //Check IDE mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 0 && IdeDevice == 1)) break; 

            //Check AHCI mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 2 && IdeDevice == 0)) break; 

        } else  if(PortIndex == 3) {
            //Check IDE mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 1 && IdeDevice == 1)) break; 
        
            //Check AHCI mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 3 && IdeDevice == 0)) break; 

        } else  if(PortIndex == 4) {
            //Check IDE mode.
            if ((PciDevicePath->Device == L_SATA1_DEV && PciDevicePath->Function == L_SATA1_FUN) && \
                (IdeChannel == 0 && IdeDevice == 0)) break; 
        
            //Check AHCI mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 4 && IdeDevice == 0)) break; 

        } else  if(PortIndex == 5) {
            //Check IDE mode.
            if ((PciDevicePath->Device == L_SATA1_DEV && PciDevicePath->Function == L_SATA1_FUN) && \
                (IdeChannel == 1 && IdeDevice == 0)) break; 
        
            //Check AHCI mode.
            if ((PciDevicePath->Device == L_SATA0_DEV && PciDevicePath->Function == L_SATA0_FUN) && \
                (IdeChannel == 5 && IdeDevice == 0)) break; 

        }
        
    }//end for 

    //Not found,return;
    if(Index == HandleCount) return EFI_DEVICE_ERROR;

    //Found one,read its model number.
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyDriveInfo);
    if(EFI_ERROR(Status))return Status;

    pBS->SetMem(IdentifyDriveInfo, sizeof (IDENTIFY_DATA), 0);
    BufferSize = sizeof (IDENTIFY_DATA);
    Status = DiskInfo->Identify (DiskInfo,IdentifyDriveInfo,&BufferSize);
    if(EFI_ERROR(Status))return Status;

    pBS->SetMem(ModelNumber, 42, 0);
    pBS->CopyMem (ModelNumber, IdentifyDriveInfo->Model_Number_27, 40);
    SwapEntries (ModelNumber, 40);
    ModelNumber[40] = '\0';     // Truncate it at ?? characters

    if (!(IdentifyDriveInfo->General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA)) {
        DeviceTypeString = ATATypeString;
    } else {
        DeviceTypeString = ATAPITypeString;
    }

    StrLength1 = Strlen(ModelNumber);
    StrLength2 = Wcslen(DeviceTypeString);

    MemCpy((UINT8*)StrBuffer,(UINT8*)DeviceTypeString,StrLength2*sizeof(UINT16));    

    for(i=0,j=StrLength2; i<StrLength1;i++,j++)
        StrBuffer[j] = ModelNumber[i];

    StrBuffer[j] = 0;

    if (IdentifyDriveInfo) {
        pBS->FreePool (IdentifyDriveInfo);
        IdentifyDriveInfo = NULL;
    }
    
    return  Status;
}
*/
/**
    Procedure:  ShowRaidModeSATAHDInfo
    Description:  
        
    @param[in]UINT16 BlockNum
    
    @retval void
    
**/
/*
VOID ShowRaidModeSATAHDInfo(UINT16 BlockNum)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    IDENTIFY_DATA                   *pHDIdentity = NULL;
    CHAR8                           *NewString;
    CHAR8                           ModelNumber[42];
    UINT64                          NumSectors = 0;
    UINT64                          DriveSizeInBytes = 0;
    UINTN                           RemainderInBytes = 0;
    UINT32                          DriveSizeInGB = 0;
    UINTN                           NumTenthsOfGB = 0;
    UINT8                           PortNumber,MaxSataPortNum;
	UINTN                           NoneStrLenth,StrLenth1, StrLenth2,StrLenth3, i, j;
    CHAR16                          *SATAHDInfo[SETUP_MAX_HDD_NUMBER];
    CHAR16                          *SATAPort[SETUP_MAX_HDD_NUMBER] = { L"SATA 1: ",
                                                     L"SATA 2: ",
                                                     L"SATA 3: ",
                                                     L"SATA 4: ",
                                                     L"SATA 5: ",
                                                     L"SATA 6: "
                                                   };
    CHAR16                          *NoHddString = L"None";
    EFI_GUID gEfiLEMSataPortOverrideProtocolGuid = EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID;
    EFI_GUID gEfiLEMDiskRelatedProtocolGuid = EFI_LEM_DISK_RELATED_PROTOCOL_GUID;
    LEM_DISK_RELATED_PROTOCOL   *LemDiskRelatedPortocol = NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;

    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status))   MaxSataPortNum = SETUP_MAX_HDD_NUMBER;

    Status = LemHddPortOverrideProtocol->ReadMaxSataPortNum(&MaxSataPortNum);
    if(EFI_ERROR(Status))   MaxSataPortNum = SETUP_MAX_HDD_NUMBER;
    
    //allocate memory!!!
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &pHDIdentity);
    if(EFI_ERROR(Status)) return;

    //Init memory!!!
    MemSet(pHDIdentity,sizeof(IDENTIFY_DATA),0);

    //Allocate String Buffer.
    Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &NewString);
    ASSERT_EFI_ERROR(Status);
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
    if(EFI_ERROR(Status)) return;

    for(PortNumber=0;PortNumber<MaxSataPortNum;PortNumber++) {
        Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(PortNumber,pHDIdentity);
        if(EFI_ERROR(Status)) continue;
        if(*(UINT16*)pHDIdentity == 0) {
            Status = GetSataPortValueString(PortNumber,(UINT16*)NewString,0x100);
            if(EFI_ERROR(Status)) {
                //--------- update no SATA HD string start------------------//
                StrLenth3 = Wcslen(NoHddString);
                //--------- update no SATA HD string end------------------//    
            } else {
                StrLenth3 = Wcslen((UINT16*)NewString);
            }

            NoneStrLenth = Wcslen(NoHddString);
            StrLenth1 = Wcslen(SATAPort[PortNumber]);

            Status = pBS->AllocatePool(
                EfiBootServicesData,
                (StrLenth1+StrLenth3)*2 + sizeof(L"\0"),
                &SATAHDInfo[PortNumber]);
            for(i=0; i<StrLenth1; i++) {
                SATAHDInfo[PortNumber][i] = SATAPort[PortNumber][i];
            }            
            for(i=StrLenth1,j=0; j<StrLenth3; i++,j++) {
                if(StrLenth3 <= NoneStrLenth)
                    SATAHDInfo[PortNumber][i] = NoHddString[j];
                else
                    SATAHDInfo[PortNumber][i] = ((UINT16*)NewString)[j];
            }
            SATAHDInfo[PortNumber][i] = '\0';
            AddPostScreenInfoToList(SATAHDInfo[PortNumber],BlockNum); 
            continue;               
        }

        pBS->SetMem(NewString, 0x100, 0);
        MemSet(ModelNumber,sizeof(ModelNumber),0);
        MemCpy(ModelNumber, pHDIdentity->Model_Number_27, 40);
        SwapEntries (ModelNumber, 40);
        ModelNumber[40] = '\0';           // Truncate it at ?? characters

        //
        // For HardDisk append the size. Otherwise display atapi
        //

        if (!(pHDIdentity->General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA)) {
    
            if (pHDIdentity->Command_Set_Supported_83 & _48_BIT_ADDRESS_FEATURE_SET_SUPPORTED) {
                NumSectors = pHDIdentity->LBA_48;
            } else {
                NumSectors = pHDIdentity->Addressable_Sector_60;
            }
    
            DriveSizeInBytes = Mul64(NumSectors, 512);
            DriveSizeInGB = (UINT32) Div64(DriveSizeInBytes, 1000000000, &RemainderInBytes);
            //Convert the Remainder, which is in bytes, to number of tenths of a Decimal GB.
            NumTenthsOfGB = RemainderInBytes / 100000000;
    
//            Sprintf(NewString, "%s (%d.%dGB)", ModelNumber, DriveSizeInGB, NumTenthsOfGB);
            Sprintf(NewString, "Hard Disk %s", ModelNumber);
        } else {
//            Sprintf(NewString, "%s ATAPI", ModelNumber);
            Sprintf(NewString, "CD/DVD ROM %s", ModelNumber);
        }

        //--------- update SATA HD infor start ------------------//
        StrLenth1 = Wcslen(SATAPort[PortNumber]);
        for(i=0; NewString[i]!=0; i++);
        StrLenth2 = i;
        Status = pBS->AllocatePool(
            EfiBootServicesData,
            (StrLenth1+StrLenth2)*2 + sizeof(L"\0"),
            &SATAHDInfo[PortNumber]);
        for(i=0; i<StrLenth1; i++) {
            SATAHDInfo[PortNumber][i] = SATAPort[PortNumber][i];
        }            
        for(i=StrLenth1,j=0; j<StrLenth2; i++,j++) {
            SATAHDInfo[PortNumber][i] = (UINT16)NewString[j];
        }
        SATAHDInfo[PortNumber][i] = '\0';
        AddPostScreenInfoToList(SATAHDInfo[PortNumber],BlockNum);
        //--------- update SATA HD infor end ------------------//

    }

    if(NewString) pBS->FreePool (NewString);


}
*/

/**
    Procedure:  ShowSATAHDInfo
    Description:  
        
    @param[in]UINT16 BlockNum
    
    @retval void
    
**/
VOID ShowSATAHDInfoByProtocol(UINT16 BlockNum)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           CheckPortNumber, MaxSataPortNum = 0;
    UINTN                           StrLenth,Size,i;
    COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol =NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;
    PORT_PRESENT_VAR                PortPresent;   
    CHAR16                          *SATAHDInfo[SETUP_MAX_HDD_NUMBER];
    CHAR16                          *SATAPortStr = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *pNode = NULL;
    
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return ;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status))   MaxSataPortNum = SETUP_MAX_HDD_NUMBER;
    
    Status = LemHddPortOverrideProtocol->ReadMaxSataPortNum(&MaxSataPortNum);
    if(EFI_ERROR(Status))   MaxSataPortNum = SETUP_MAX_HDD_NUMBER;
    
    Size = sizeof(PORT_PRESENT_VAR);
    Status = pRS->GetVariable( sPortPresentVarName, \
                                   &gLenovoGlobalVariableGuid, \
                                   NULL, \
                                   &Size ,\
                                   &PortPresent
                                   );
    if(EFI_ERROR(Status)) return;
 
    for(CheckPortNumber=0;CheckPortNumber<MaxSataPortNum;CheckPortNumber++){
    	
    	if(!PortPresent.Present[CheckPortNumber]) continue;
    	Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_Sata,CheckPortNumber,&pNode);
    	if(((CHAR16*)pNode->ExtendInfo == NULL) || EFI_ERROR(Status)) continue;
    	
    	if (SATAPortStr)  Status = pBS->FreePool(SATAPortStr);
    	SATAPortStr = NULL;
    	Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &SATAPortStr);
    	if(EFI_ERROR(Status))   continue;
    	pBS->SetMem(SATAPortStr, 0x100, 0);
    	
        if(pNode->DeviceName != NULL) {
    	    Swprintf(SATAPortStr, L"SATA %d: %s%s",CheckPortNumber,(CHAR16*)pNode->ExtendInfo,pNode->DeviceName);    	
		}else {
            Swprintf(SATAPortStr, L"SATA %d: %s",CheckPortNumber,(CHAR16*)pNode->ExtendInfo);  
    	}
    	StrLenth = Wcslen(SATAPortStr);
        Status = pBS->AllocatePool(
                     EfiBootServicesData,
                     (StrLenth)*2+ sizeof(L"\0"),
                     &SATAHDInfo[CheckPortNumber]);

        for(i=0; i<StrLenth; i++) {
            SATAHDInfo[CheckPortNumber][i] = SATAPortStr[i];
        } 
                
        //for(i=StrLenth1,j=0; j<StrLenth2; i++,j++) {
        //    SATAHDInfo[CheckPortNumber][i] = (pNode->DeviceName)[j];
        //}
        SATAHDInfo[CheckPortNumber][i] = '\0';
        AddPostScreenInfoToList(SATAHDInfo[CheckPortNumber],BlockNum);       
    }
}
#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
/**
    Procedure:  ShowPcieDeviceInformation
    Description:  
        
    @param[in]UINT16 BlockNum
    
    @retval void
    
**/
VOID ShowVMDNVMeDeviceInformation(UINT16 BlockNum)
{
    EFI_STATUS Status = EFI_SUCCESS;   
    COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol = NULL ;
    UINT8                           index = 0;
    CHAR16                          *Temp = NULL;
    CHAR16                          *PostScreenStr;
    UINTN                           PostScreenStrSize = 81 * sizeof(CHAR16);

    Status = pBS->LocateProtocol ( &gCollectBootInfoProtocolGuid , NULL ,
                            &gCollectBootInfoProtocol ) ;
    if ( EFI_ERROR(Status) ) return ;
    
    for( index = 0 ; index < VMDNVMeVar.Num ; index++ )
    {
        Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_VMDNVMeName,index,&Temp);     
        if(EFI_ERROR(Status)) return;
        
        Status = pBS->AllocatePool(EfiBootServicesData, PostScreenStrSize, &PostScreenStr);
        if(EFI_ERROR(Status)) continue;
        pBS->SetMem(PostScreenStr, PostScreenStrSize, 0);
        
        Swprintf(PostScreenStr, L"NVMe Device %d under VMD: %s", index + 1, Temp);
        
        AddPostScreenInfoToList(PostScreenStr,BlockNum);
    }

    return;
}
#endif

/**
    Procedure:  ShowPcieDeviceInformation
    Description:  
        
    @param[in]UINT16 BlockNum
    
    @retval void
    
**/
VOID ShowPcieDeviceInformation(UINT16 BlockNum)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_SATA_PORT_OVERRIDE2_PROTOCOL  *sLEMSataPortOverride2Protocol = NULL;
    UINT8                           MaxPcieSlotNum = 0, MaxPcieNvmeNum = 0, i = 0, j = 0, k = 0;
    LEM_DISK_RELATED2_PROTOCOL      *sLEMDiskRelated2Protocol = NULL;
    IDENTIFY_CONTROLLER_DATA        *IdentifyData;
    CHAR16                          ModelNumber[41];    //size of ModelNumber + null terminate
    CHAR16                          *PostScreenStr;
    UINTN                           PostScreenStrSize = 81 * sizeof(CHAR16);    //size of device name <M.2 Driver 1> + size of ModelNumber + null terminate
    CHAR16                          PcieSlotStr[40] = L""; //L"PCIE SLOT 0"
    UINTN                           StrSize;
    CHAR16                          PcieNvmeStr[40] = L""; //L"PCIE SLOT 0"
    STRING_REF                      StrName;
    UINT8                           *PcieSlotBuff = NULL;
    UINT8                           PcieSlotSize = 0;
//-    COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol = NULL;
//-    LSPO_PCIE_SLOT_NVME             *PcieSlotNvme = NULL;
//-    LEM_BOOT_DEVICE_INFO_STRUCT     *TempNode = NULL;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] ShowPcieDeviceInformation start \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Protocol);
    if(EFI_ERROR(Status)) return;
//-    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
//-    if(EFI_ERROR(Status)) return;
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieSlotPrintedBuffer(sLEMSataPortOverride2Protocol, &PcieSlotBuff, &PcieSlotSize);
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadPcieSlotPrintedBuffer %r PcieSlotSize %x \n",Status,PcieSlotSize));
    if(!EFI_ERROR(Status)){
        for(i=0; i<PcieSlotSize; i++){
            
            Status = sLEMSataPortOverride2Protocol->ReadPcieSlotStringRef(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &StrName);
            if(!EFI_ERROR(Status)){
                StrSize = sizeof(PcieSlotStr);
                pBS->SetMem(PcieSlotStr, sizeof(PcieSlotStr), 0);
                Status = HiiLibGetStringEx(sLEMSataPortOverride2Protocol->HiiHandle, StrName, "en-US", &StrSize, PcieSlotStr);
                if(!EFI_ERROR(Status)){
                    
                    Status = sLEMSataPortOverride2Protocol->ReadMaxPcieNvmeNum(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], &MaxPcieNvmeNum);
                    LEM_DEBUG (( DEBUG_INFO, "[LSPO] ReadMaxPcieNvmeNum %r MaxPcieNvmeNum %x \n",Status,MaxPcieNvmeNum));
                    
                    //no pcie nvme device present
                    if(MaxPcieNvmeNum == 0){
                        
                        Status = pBS->AllocatePool(EfiBootServicesData, PostScreenStrSize, &PostScreenStr);
                        if(EFI_ERROR(Status)) continue;
                        pBS->SetMem(PostScreenStr, PostScreenStrSize, 0);
                        
                        //show Pcie slot string
                        Swprintf(PostScreenStr, L"%s:", PcieSlotStr);
                        
                        AddPostScreenInfoToList(PostScreenStr, BlockNum);
                        continue;
                    }
                    
                    //show pcie nvme ModelNumber
                    for(j=0; j<MaxPcieNvmeNum; j++){
                        
                        Status = sLEMDiskRelated2Protocol->GetPcieNvmeIdentifyData(PcieSlotBuff[i], j, &IdentifyData);
                        LEM_DEBUG (( DEBUG_INFO, "[LSPO] GetPcieNvmeIdentifyData Slot %x NvmeIndex %x %r \n",PcieSlotBuff[i],j,Status));
                        if(EFI_ERROR(Status)) continue;
                        
//-                        Status = sLEMSataPortOverride2Protocol->ReadPcieNvme(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], j, &PcieSlotNvme);
//-                        if(!EFI_ERROR(Status))
//-                        {
//-                            Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_PCIESlot0 + PcieSlotBuff[i], PcieSlotNvme->PsdIndex, &TempNode);
//-                            if(!EFI_ERROR(Status) && TempNode)
//-                            {
//-                                while(TRUE){
//-                                    if(TempNode->BootOptionAttribute.INTEL_OPTANE_DEVICE) break;
//-                                    
//-                                    if(TempNode->Next == NULL) break;
//-                                    TempNode = TempNode->Next;
//-                                }
                                
//-                                if(TempNode->BootOptionAttribute.INTEL_OPTANE_DEVICE)
//-                                {
//-                                    LEM_DEBUG (( DEBUG_INFO, "[LSPO] Intel Optane Device \n" ));
//-                                    continue;
//-                                }
//                            }
//-                        }
                        
                        Status = sLEMSataPortOverride2Protocol->ReadPcieNvmeStringRef(sLEMSataPortOverride2Protocol, PcieSlotBuff[i], j, &StrName);
                        StrSize = sizeof(PcieNvmeStr);
                        pBS->SetMem(PcieNvmeStr, sizeof(PcieNvmeStr), 0);
                        Status = HiiLibGetStringEx(sLEMSataPortOverride2Protocol->HiiHandle, StrName, "en-US", &StrSize, PcieNvmeStr);
                        MemSet(ModelNumber, sizeof(ModelNumber), 0);
                        for(k = 0; k < 40; k++){
                            ModelNumber[k] = (CHAR16)IdentifyData->ModelNumber[k];
                        }
                        
                        Status = pBS->AllocatePool(EfiBootServicesData, PostScreenStrSize, &PostScreenStr);
                        if(EFI_ERROR(Status)) continue;
                        pBS->SetMem(PostScreenStr, PostScreenStrSize, 0);
                        
                        Swprintf(PostScreenStr, L"%s: %s", PcieNvmeStr,ModelNumber);
                        
                        AddPostScreenInfoToList(PostScreenStr, BlockNum);
                    }
                }
            }
        }
    }
    
    LEM_DEBUG (( DEBUG_INFO, "[LSPO] ShowPcieDeviceInformation end \n"));
    
    return;
}

/**
    Procedure:  ShowSATAHDInfo
    Description:  
        
    @param[in]UINT16 BlockNum
    
    @retval void
    
**/
VOID ShowSATAHDInfo(UINT16 BlockNum)
{
    EFI_STATUS                      Status;
    CHAR8                           *NewString = NULL;
    IDENTIFY_DATA                   *IdentifyDriveInfo = NULL;
    CHAR8                           ModelNumber[42];
    UINT64                          NumSectors = 0;
    UINT64                          DriveSizeInBytes = 0;
    UINTN                           RemainderInBytes = 0;
    UINT32                          DriveSizeInGB = 0;
    UINTN                           NumTenthsOfGB = 0;
    UINT8                           CheckPortNumber,MaxSataPortNum = 0; //J_20090514_008 ++
	UINTN                           StrLenth1, StrLenth2,StrLenth3, i, j;//J_20090514_008 -, ii;
    CHAR16                          *SATAHDInfo[SETUP_MAX_HDD_NUMBER];
    CHAR16                          *NoHddString = L"None";
    CHAR16                          *SATAPortStr = NULL;
    EFI_GUID gEfiLEMSataPortOverrideProtocolGuid = EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID;
    EFI_GUID gEfiLEMDiskRelatedProtocolGuid = EFI_LEM_DISK_RELATED_PROTOCOL_GUID;
    LEM_DISK_RELATED_PROTOCOL   *LemDiskRelatedPortocol = NULL;
    LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;
    PORT_PRESENT_VAR            PortPresent;
    UINTN                       Size;


    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status))   MaxSataPortNum = SETUP_MAX_HDD_NUMBER;
    

    Status = LemHddPortOverrideProtocol->ReadMaxSataPortNum(&MaxSataPortNum);
    if(EFI_ERROR(Status))   MaxSataPortNum = SETUP_MAX_HDD_NUMBER;
    
    Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
    if(EFI_ERROR(Status)) return;
    
    Size = sizeof(PORT_PRESENT_VAR);
    Status = pRS->GetVariable( sPortPresentVarName, \
                                   &gLenovoGlobalVariableGuid, \
                                   NULL, \
                                   &Size ,\
                                   &PortPresent
                                   );
    if(EFI_ERROR(Status)) return;
    
    for(CheckPortNumber=0;CheckPortNumber<MaxSataPortNum;CheckPortNumber++)  //J_20090514_008 ++
    { 
        if(!PortPresent.Present[CheckPortNumber]) continue;

        if (NewString)  Status = pBS->FreePool(NewString);
        NewString = NULL;
        Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &NewString);

        if(EFI_ERROR(Status))   continue;
        pBS->SetMem(NewString, 0x100, 0);
        
        if (SATAPortStr)  Status = pBS->FreePool(SATAPortStr);
        SATAPortStr = NULL;
        Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &SATAPortStr);

        if(EFI_ERROR(Status))   continue;
        pBS->SetMem(SATAPortStr, 0x100, 0);

        if (IdentifyDriveInfo)  Status = pBS->FreePool(IdentifyDriveInfo);
        IdentifyDriveInfo = NULL;
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof (IDENTIFY_DATA), &IdentifyDriveInfo);
        if(EFI_ERROR(Status))   continue;
        pBS->SetMem(IdentifyDriveInfo, sizeof (IDENTIFY_DATA), 0);
            
        Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(CheckPortNumber,IdentifyDriveInfo);
        if(EFI_ERROR(Status)) {
           Swprintf(SATAPortStr, L"SATA %d: ",CheckPortNumber);
           StrLenth1 = Wcslen(SATAPortStr);
           StrLenth3 = Wcslen(NoHddString);
           Status = pBS->AllocatePool(
                        EfiBootServicesData,
                        (StrLenth1+StrLenth3)*2 + sizeof(L"\0"),
                        &SATAHDInfo[CheckPortNumber]);

           for(i=0; i<StrLenth1; i++) {
               SATAHDInfo[CheckPortNumber][i] = SATAPortStr[i];
           }            
           for(i=StrLenth1,j=0; j<StrLenth3; i++,j++) {
               SATAHDInfo[CheckPortNumber][i] = NoHddString[j];
           }
           SATAHDInfo[CheckPortNumber][i] = '\0';
           AddPostScreenInfoToList(SATAHDInfo[CheckPortNumber],BlockNum);
           
           continue;
        }
                   
        pBS->SetMem(ModelNumber, 42, 0);
        pBS->CopyMem (ModelNumber, IdentifyDriveInfo->Model_Number_27, 40);
        SwapEntries (ModelNumber, 40);
        ModelNumber[40] = '\0';           // Truncate it at ?? characters
        
        //
        // For HardDisk append the size. Otherwise display atapi
        //
        if (!(IdentifyDriveInfo->General_Config_0 & EFI_ATAPI_DEVICE_IDENTIFY_DATA)) {
        
            if (IdentifyDriveInfo->Command_Set_Supported_83 & _48_BIT_ADDRESS_FEATURE_SET_SUPPORTED) {
                NumSectors = IdentifyDriveInfo->LBA_48;
            } else {
                NumSectors = IdentifyDriveInfo->Addressable_Sector_60;
            }
        
            DriveSizeInBytes = Mul64(NumSectors, 512);
            DriveSizeInGB = (UINT32) Div64(DriveSizeInBytes, 1000000000, &RemainderInBytes);
            //Convert the Remainder, which is in bytes, to number of tenths of a Decimal GB.
            NumTenthsOfGB = RemainderInBytes / 100000000;
        
//                Sprintf(NewString, "%s (%d.%dGB)", ModelNumber, DriveSizeInGB, NumTenthsOfGB);
            Sprintf(NewString, "Hard Disk %s", ModelNumber);
         } else {
//                Sprintf(NewString, "%s ATAPI", ModelNumber);
            Sprintf(NewString, "CD/DVD ROM %s", ModelNumber);
         }        
           //--------- update SATA HD infor start ------------------//
         Swprintf(SATAPortStr, L"SATA %d: ",CheckPortNumber);
         StrLenth1 = Wcslen(SATAPortStr);
         for(i=0; NewString[i]!=0; i++);

         StrLenth2 = i;
         Status = pBS->AllocatePool(
                 EfiBootServicesData,
                 (StrLenth1+StrLenth2)*2 + sizeof(L"\0"),
                 &SATAHDInfo[CheckPortNumber]);
         
         for(i=0; i<StrLenth1; i++) {
             SATAHDInfo[CheckPortNumber][i] = SATAPortStr[i];
         } 
           
         for(i=StrLenth1,j=0; j<StrLenth2; i++,j++) {
             SATAHDInfo[CheckPortNumber][i] = (UINT16)NewString[j];
         }
         SATAHDInfo[CheckPortNumber][i] = '\0';
         AddPostScreenInfoToList(SATAHDInfo[CheckPortNumber],BlockNum);
    }
    
    if (IdentifyDriveInfo) {
        pBS->FreePool(IdentifyDriveInfo);
        IdentifyDriveInfo = NULL; //J_20090514_008 ++
    }

    if(NewString) {
        pBS->FreePool (NewString);
        NewString = NULL;       //J_20090514_008 ++
    }
    
    if(SATAPortStr) {
        pBS->FreePool (SATAPortStr);
        SATAPortStr = NULL;       
    }

   return ;
}

/**
    Show Installed Memory Info
    
    @param UINT16 BlockNum
    
    @retval VOID
    
**/
VOID ShowMemoryTestingInfo(UINT16 BlockNum)
{
#define LNV_POSTSCREEN_MEMINFO_STR_LEN     64   //32 * sizeof(CHAR16)   //L"Installed Memory: 131072MB"
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           MemorySize = -1;
    UINT32          memSize = 0;
    CHAR16          *MemoryTesting;
    CHAR16          *Str1 = L"MB";
    EFI_MISC_FUNCTION_PORTING_PROTOCOL *pMiscFunctionPortingProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] ShowMemoryTestingInfo entry \n"));
    
    Status = pBS->LocateProtocol(&gMiscFunctionPortingProtocolGuid,
                                 NULL,
                                (VOID **)&pMiscFunctionPortingProtocol);
    LEM_DEBUG (( DEBUG_INFO, "  Locate gMiscFunctionPortingProtocolGuid %r \n",Status));
    if(EFI_ERROR(Status)) return;
    
    Status = pMiscFunctionPortingProtocol->GetMemorySizeValue(&MemorySize);
    LEM_DEBUG (( DEBUG_INFO, "  GetMemorySizeValue %r MemorySize %d \n",Status, MemorySize));
    if(EFI_ERROR(Status)) return;
    if(MemorySize == -1) return;
    
    memSize = (UINT32)MemorySize;
    
    //---------Memory Testing------------------//
    Status = pBS->AllocatePool( EfiBootServicesData,
                      LNV_POSTSCREEN_MEMINFO_STR_LEN,
                      &MemoryTesting );
    if(EFI_ERROR(Status)) return;
    pBS->SetMem ((VOID *)MemoryTesting, LNV_POSTSCREEN_MEMINFO_STR_LEN, 0);
    Swprintf(MemoryTesting, L"Installed Memory: %ld%s",memSize,Str1);   //long int
    
    AddPostScreenInfoToList(MemoryTesting, BlockNum);
    
    return;
}
 
/**
    Procedure: ShowCPUInfo
    Description: 

    @param  

    @retval 
     
**/
VOID ShowCPUInfo(UINT16 BlockNum)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    CHAR8                   *CpuBrandString = NULL;
    CHAR16                  *CpuString;
	CHAR16                  *Str1 = L"Main Processor: ";
	UINTN                   StrLenth1, StrLenth2, i, j;
    EFI_GUID                gAmiCpuInfoProtocolGuid = AMI_CPU_INFO_PROTOCOL_GUID;
    AMI_CPU_INFO_PROTOCOL   *Cpu;
    UINTN                   CpuNumber = 0;
    AMI_CPU_INFO            *GetCpuInfo = NULL;

    Status = pBS->LocateProtocol (&gAmiCpuInfoProtocolGuid, NULL, &Cpu);
    if (EFI_ERROR(Status)) return;

    Cpu->GetCpuInfo(Cpu, CpuNumber, &GetCpuInfo);
    CpuBrandString = GetCpuInfo->BrandString;

    if(CpuBrandString == NULL) return;

//--------------Main Processor:-----------------//
    StrLenth1 = Wcslen(Str1);
    StrLenth2 = Strlen(CpuBrandString);
	Status = pBS->AllocatePool(
        EfiBootServicesData,
        (StrLenth1+StrLenth2)*2 + sizeof(L"\0"),
        &CpuString);
    for(i=0; i<StrLenth1; i++)
        CpuString[i] = Str1[i];
    for(i=StrLenth1,j=0; j<StrLenth2; i++,j++)
        CpuString[i] = (CHAR16)(CpuBrandString[j]);
    CpuString[i] = '\0';
    AddPostScreenInfoToList(CpuString,BlockNum);

    return ;
}

/**
    Procedure:  ShowPostScreenInfoBlock1
    Description:  
        
    @param[in] 
    
    @retval void
    
**/
VOID ShowPostScreenInfoBlock1()
{
    UINT16  BlockNum;

    BlockNum = 1; //Block1

    //cpu info.
    ShowCPUInfo(BlockNum);

    //memory info.
    ShowMemoryTestingInfo(BlockNum);

    return;
}

/**
    Procedure:  ShowPostScreenInfoBlock2
    Description:  
        
    @param[in] 
    
    @retval void
    
**/
VOID ShowPostScreenInfoBlock2()
{
    UINT16  BlockNum;

    BlockNum = 2; //Block2
#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN VarSize = sizeof(VMD_NVME_DEVICE_TOTAL_NUM_VAR);
   
    Status = pRS->GetVariable( sVMDNVMeDeviceTotalNumVarName, \
                               &gLenovoGlobalVariableGuid, \
                               NULL, \
                               &VarSize ,\
                               &VMDNVMeVar
                               );
    if (!EFI_ERROR(Status) && VMDNVMeVar.Present == 1){
        ShowVMDNVMeDeviceInformation(BlockNum);
    }else{
        ShowPcieDeviceInformation(BlockNum);
    }
}
#else
    ShowPcieDeviceInformation(BlockNum);
#endif
    ShowSATAHDInfoByProtocol(BlockNum);
    
    //HDD info.
    //ShowSATAHDInfo(BlockNum);
    return;
}

/**
    Procedure:  PostScreenInfoFunction
    Description:  
        
    @param[in] 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS PostScreenInfoFunction()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    POST_SCREEN_INFO *PostScreenInfoEndPoint;


	Status = pBS->AllocatePool(
        EfiBootServicesData,
        sizeof(POST_SCREEN_INFO),
        &PostScreenInfoEndPoint);

    PostScreenInfoEndPoint->PSInfoBlockNum = 0xffff;
    PostScreenInfoEndPoint->PSInfoString = NULL;
    PostScreenInfoEndPoint->NextPSInfo = NULL;

	Status = pBS->AllocatePool(
        EfiBootServicesData,
        sizeof(POST_SCREEN_INFO),
        &PostScreenInfoHeaderPoint);

    PostScreenInfoHeaderPoint->PSInfoBlockNum = 0x0000;
    PostScreenInfoHeaderPoint->PSInfoString = NULL;
    PostScreenInfoHeaderPoint->NextPSInfo = PostScreenInfoEndPoint;

    //Add Block1 post message!
    ShowPostScreenInfoBlock1();

    //Add Block2 post message!
    ShowPostScreenInfoBlock2();

	return EFI_SUCCESS;
}
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function >>+
VOID
InstallPostScreenInfoProtocol(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    if(Event) pBS->CloseEvent (Event);
    
    Status = PostScreenInfoFunction();
    
    mPostScreenInfoProtocol.PostScreenInfoHeader = PostScreenInfoHeaderPoint;

    Status = pBS->InstallProtocolInterface (
            &mPostScreenInfoProtocolHandle,
            &gEfiPostScreenInfoProtocolGuid,
            EFI_NATIVE_INTERFACE,
            &mPostScreenInfoProtocol);
    
    return;
}
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function <<+
/**
    Procedure:  PostScreenInfoEntry
    Description:  
        
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS PostScreenInfoEntry(
	IN EFI_HANDLE		ImageHandle,
	IN EFI_SYSTEM_TABLE	*SystemTable
	)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function >>*	
    EFI_EVENT                   gEvent = NULL;
    VOID                        *gRegistration;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = RegisterProtocolCallback(
            &gEfiBootManagerPolicyProtocolGuid,
            InstallPostScreenInfoProtocol,
            NULL,
            &gEvent,
            &gRegistration
         );
//EIP586045 [Lenovo][USI][M90A-2] Add Fast Boot function <<*
    return Status;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
