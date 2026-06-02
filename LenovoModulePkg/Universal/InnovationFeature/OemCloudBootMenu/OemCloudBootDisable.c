//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//**********************************************************************
// $Header: \...\OemCloudBootDisable.c  4   08/17/20  Anna $
//
// $Revision: 4 $
//
// $Date: 08/17/20 $ 
//**********************************************************************
// Revision History
// ----------------
// $Log: \...\OemCloudBootDisable.c $
// 
// 1   12/13/19  Anna   Initial Version
// 2   01/10/20  Anna   Add function to control CRB Default/Custom HTTPs Boot option
// 3   04/01/20  Anna   Modify code struct and reduce the redundancy 
// 4   08/17/20  Anna   EIP553113: Add patch to skip Realtek Lan HTTP Boot option to become orphan  
//                      ones results in device path changing.
//                      Add Lenovo Win VDI Support
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  OemCloudBootDisable.c
//
// Description:	 This file contains code for OEM Template
//               initialization 
//
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include "Token.h"
#include <AmiDxeLib.h>
#include <setup.h> 
#include <CollectBootInfo.h> 
#include <Library\UefiLib.h> 
#include <Protocol\CollectBootInfoProtocol.h>
#include <Library\MemoryAllocationLib.h>
#include <Uefi/UefiSpec.h>
#include <Protocol\DevicePath.h>
#include <BootOptions.h>

#define LENOVO_CLOUD_STRING           L"Lenovo Cloud"
#define LENOVO_WIN_VDI_STRING         L"Win VDI Boot"
//----------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------
 UINT8           CloudBootSupport = 0;
 UINT8           WinVdiBootSupport = 0;
 UINT8           CustomBootSupport = 0;
 
 typedef enum {
     HTTPsBootURIFill,
     HTTPsBootURIEmpty,
     HTTPsBootURIMax  //Not Https Boot device path
 } OEM_HTTPS_BOOT_URI_NODE_TYPE;

//----------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------

// Function Prototype(s)

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   HttpBootUriNodeParse
//
// Description: This function is called to hidden the Cloud Boot Option in boot sequence              
//              
// Input:       BootOptinNo     Number of Boot option to check
//
// Output:      HTTPsBootURIFill        Boot option was HTTPs Boot Option and URI device node is empty
//              HTTPsBootURIEmpty       Boot Option is not Boot Option or URI device node is not empty
//              HTTPsBootURIMax         Not Https Boot device path
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
UINT8
EFIAPI
HttpBootUriNodeParse(
        IN UINT16 BootOptinNo
){
    EFI_STATUS                    Status = EFI_SUCCESS;   
    EFI_DEVICE_PATH_PROTOCOL      *MsgDp = NULL;
    OEM_HTTPS_BOOT_URI_NODE_TYPE  TempUriType = HTTPsBootURIMax; 
    UINTN                         FilePathLength = 0;
    DLINK                         *Link = NULL;
    BOOT_OPTION                   *Option = NULL;
    
    if(BootOptinNo == 0xFFFF)
        return TempUriType; 

    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
        if(BootOptinNo != Option->BootOptionNumber)
           continue;
        
        FilePathLength = Option->FilePathListLength;
        MsgDp = Option->FilePathList;
        do{
            if(MsgDp == NULL)
                return TempUriType;
            
            if ((MsgDp->Type == MESSAGING_DEVICE_PATH)
                 &&(MsgDp->SubType == MSG_URI_DP) ){
                if ((MsgDp->Length[0] == 4)
                      &&(MsgDp->Length[1] == 0)){
                    TempUriType = HTTPsBootURIEmpty; 
                }else{ 
                    TempUriType = HTTPsBootURIFill;
                }
                break;
            }
            FilePathLength -= MsgDp->Length[0] + MsgDp->Length[1]*0x100;
            MsgDp = NEXT_NODE(MsgDp);
        }while(FilePathLength > 4);//4 is the length of END_OF_NODE 
    }
    
    return TempUriType;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   IsBootOptionDisabled
//
// Description: This function is called to check if input Boot Option is disabled               
//              in boot sequence 
//
// Input:       LEM_BOOT_DEVICE_INFO_STRUCT      *TempNode 
//
// Output:      TRUE     - Input boot option will be disabled
//              FALSE    - Input boot option will be not disabled
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

BOOLEAN
EFIAPI
IsBootOptionDisabled(  
IN    LEM_BOOT_DEVICE_INFO_STRUCT      *TempNode
){
	OEM_HTTPS_BOOT_URI_NODE_TYPE  DeviceType = HTTPsBootURIMax;
	CHAR16                       *OemCloudBootOptionName = CONVERT_TO_WSTRING(LENOVO_CLOUD_BOOT_DESCRIPTION);
	CHAR16                       *OemWinVdiBootOptionName = CONVERT_TO_WSTRING(LENOVO_WIN_VDI_BOOT_DESCRIPTION);
    
	DeviceType = HttpBootUriNodeParse(TempNode->BootOptionNumber);
    if(DeviceType == HTTPsBootURIMax)
        return FALSE;
    
    if(DeviceType == HTTPsBootURIEmpty){
        //Boot option is created by BDS module with empty URI
        return DEFAULT_HTTPS_BOOT_OPTION_DISABLED;
    }else{
        //URI Device path node is not empty
        if(!Wcscmp(TempNode->Description, OemCloudBootOptionName)){
            //Boot option description is "Lenovo Cloud"

            if((CloudBootSupport == 0) || (CustomBootSupport == 0))
                //Setup "Lenovo Cloud Services" is disabled	
                return TRUE;
        }else if(!Wcscmp(TempNode->Description, OemWinVdiBootOptionName)){
            //Boot option description is "Lenovo Cloud"

            if((WinVdiBootSupport == 0) || (CustomBootSupport == 0))
                //Setup "Win VDI Boot" is disabled 
                return TRUE;
       }else{
            //Boot option description is input by user under setup.
            if(CustomBootSupport == 0)
               //Setup "HTTPs Boot" is disabled	
               return TRUE;
        }
    }

	return FALSE;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   ProcessBootOptionDisabled
//
// Description: This function is to process Boot Option disabled
//
// Input:       COLLECT_BOOT_INFO_PROTOCOL      *BootInfoPro
//              UINT16                           NetworkCount
// Output:      void
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID
EFIAPI
ProcessBootOptionDisabled(  
IN    COLLECT_BOOT_INFO_PROTOCOL      *BootInfoPro,
IN    UINT16                           NetworkCount
){
    EFI_STATUS                      Status = EFI_SUCCESS; 
    UINT16                          Index = 0; 
    LEM_BOOT_INFO_STRUCT            *BootInfo = NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT     *pNode = NULL;
    DLINK                           *Link = NULL;
    BOOT_OPTION                     *Option = NULL;
    
    for(Index = 0;Index < NetworkCount;Index++){
        BootInfo = NULL;
        Status = BootInfoPro->GetBootInfo(LEM_Network, (UINT16)Index, &BootInfo);
        
        pNode = BootInfo->Data;
        LVIF_DEBUG ((DEBUG_INFO, "[CloudBoot]:pNode->Description=%s\n", pNode->Description));
        if (!EFI_ERROR (Status)&&(pNode != NULL)) {   
            // If the first node is disabled, remove it
            if(IsBootOptionDisabled(pNode)){
                //disabled it in BootOrder var
                FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
                   if(Option->BootOptionNumber == pNode->BootOptionNumber)
                       Option->Attributes &= ~LOAD_OPTION_ACTIVE;
                }
                //remove it from boot sequence
                pNode->BootOptionNumber = 0xffff;
                BootInfo->Data = pNode->Next; 
            }
            
            //Check remaining node, if it is disabled, remove it
            while (pNode->Next != NULL){ 
                LVIF_DEBUG ((DEBUG_INFO, "[CloudBoot]:pNode->Description=%s\n", pNode->Next->Description));
                if(IsBootOptionDisabled(pNode->Next)){
				    //disabled it in BootOrder var
                    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
                        if(Option->BootOptionNumber == pNode->Next->BootOptionNumber)
                            Option->Attributes &= ~LOAD_OPTION_ACTIVE;
                    }
					//remove it from boot sequence
                    pNode->Next->BootOptionNumber = 0xffff;
                    pNode->Next = pNode->Next->Next;
                    continue;
                } 
                pNode = pNode->Next; 
            }
        } 
    }   
    return;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemHttpsBootOptionDisabled
//
// Description: This function is called to disable the HTTPs Boot Option in boot sequence              
//              
// Input:       void
//
// Output:      void
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

VOID
EFIAPI
OemHttpsBootOptionDisabled(  
        VOID     
){
   
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_GUID            SetupGuid = SETUP_GUID;
    SETUP_DATA          SetupData;
    UINTN               SetupDataVariableSize = sizeof(SETUP_DATA);
    UINT8               CloudBootOptionCount = 0;
    UINT8               WinVdiBootOptionCount = 0;
    UINT8               IfCloudBootOptionFound = 0;
	DLINK               *Link;
    BOOT_OPTION         *Option;
    UINT16              NetworkBootCount = 0;
    UINT16              Index = 0;
    
    COLLECT_BOOT_INFO_PROTOCOL      *CollectBootInfoPro = NULL;
    LVIF_DEBUG ((DEBUG_INFO, "[CloudBoot]:%a Enter\n", __FUNCTION__));
    
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &CollectBootInfoPro);
    if(EFI_ERROR(Status)) 
        return;
    //Get MAX number of Network cards in boot info struct
    Status = CollectBootInfoPro->GetMaxIndexNumByType(LEM_Network, &NetworkBootCount); 
    LVIF_DEBUG ((DEBUG_INFO, "[CloudBoot]:NetworkBootCount=%x\n", NetworkBootCount));
    if(NetworkBootCount == 0)
        return;   
  
    Status = pRS->GetVariable(L"Setup", 
                              &SetupGuid, 
                              NULL,
                              &SetupDataVariableSize, 
                              &SetupData );
          
    CloudBootSupport = SetupData.CLOUD_BOOT_SUPPORT;
    CustomBootSupport = SetupData.CustomHttpsBoot;
    WinVdiBootSupport = SetupData.WinVdiHttpsBoot;
    LVIF_DEBUG ((DEBUG_INFO, "[CloudBoot]:CloudBootSupport=%x, CustomBootSupport=%x, WinVdiBootSupport = %x\n", CloudBootSupport, CustomBootSupport, WinVdiBootSupport));
    
    ProcessBootOptionDisabled(CollectBootInfoPro, NetworkBootCount);
 //EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25>>++   
	
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
        if(!MemCmp(Option->Description, LENOVO_CLOUD_STRING, ((Wcslen(LENOVO_CLOUD_STRING) + 1) * sizeof(CHAR16)))){
            CloudBootOptionCount++;
        }
        if(!MemCmp(Option->Description, LENOVO_WIN_VDI_STRING, ((Wcslen(LENOVO_WIN_VDI_STRING) + 1) * sizeof(CHAR16)))){
            WinVdiBootOptionCount++;
        }
    }
        
    LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] CloudBootOptionCount=%x, WinVdiBootOptionCount=%x\n",CloudBootOptionCount,WinVdiBootOptionCount));

    if(NetworkBootCount != CloudBootOptionCount){
        FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
            if(!MemCmp(Option->Description, LENOVO_CLOUD_STRING, ((Wcslen(LENOVO_CLOUD_STRING) + 1) * sizeof(CHAR16))))
            {
                LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] delete LENOVO_CLOUD_STRING boot option\n"));
                DeleteBootOption(BootOptionList,Option);
            }
        }
    }
    if(NetworkBootCount != WinVdiBootOptionCount){
        FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
            if(!MemCmp(Option->Description, LENOVO_WIN_VDI_STRING, ((Wcslen(LENOVO_WIN_VDI_STRING) + 1) * sizeof(CHAR16))))
            {
                LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] delete LENOVO_WIN_VDI_STRING boot option\n"));
                DeleteBootOption(BootOptionList,Option);
            }
        }
    }

    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
        if(!MemCmp(Option->Description, LENOVO_CLOUD_STRING, ((Wcslen(LENOVO_CLOUD_STRING) + 1) * sizeof(CHAR16))))
        {
            IfCloudBootOptionFound |= 0x01;
            LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] found LENOVO_CLOUD_STRING boot option\n"));

        }else if(!MemCmp(Option->Description, LENOVO_WIN_VDI_STRING, ((Wcslen(LENOVO_WIN_VDI_STRING) + 1) * sizeof(CHAR16)))){
            IfCloudBootOptionFound |= 0x20; 
            LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] found LENOVO_WIN_VDI_STRING boot option\n"));
        }
    }
    //Set Cloud Boot option existence flag.
    Status = pRS->SetVariable( L"IfCloudBootOptionFound", // Do not change this string
                                &SetupGuid,
                                EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                sizeof (UINT8),
                                &IfCloudBootOptionFound
                                );
    LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] IfCloudBootOptionFound var set :%r\n",Status));

 //EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25<<++    
    return;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   SearchDevicePathNodebyType
//
// Description: This function is called to search special device node in given device path          
//              
// Input:       EFI_DEVICE_PATH_PROTOCOL *  Pointer to device path to search
//              UINTN Length                Length of device path input
//              UINT8 Type                  Type of device node to search
//              UINT8 SubType               SubType of device node to search
//              BOOLEAN RmFlag              Flag to remove the device node from device path after finding it; 
//                                          TRUE:Remove   FALSE:Not remove
//              
// Output:      EFI_DEVICE_PATH_PROTOCOL * Return pointer to device node; 
//                                         If RmFlag true, pointer the end of whole device path;
//                                         If RmFlag false,pointer to special device node if found, NULL if not found.
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_DEVICE_PATH_PROTOCOL * 
SearchDevicePathNodebyType(
        EFI_DEVICE_PATH_PROTOCOL *Dp, 
        UINTN Length,
        UINT8 Type,
        UINT8 SubType,
        BOOLEAN RmFlag
){
    EFI_DEVICE_PATH_PROTOCOL *DpNode = Dp;
    BOOLEAN                   Found = FALSE;
    
    if(Dp == NULL || Length <= 4)
        return NULL;
    
    for( ;(UINT8 *)DpNode < (UINT8 *)Dp + Length ;){
        if (DpNode->Type == Type && DpNode->SubType == SubType){
            if(RmFlag) {
               //Remove this node
                Length -= NODE_LENGTH(DpNode);
                MemCpy( (UINT8 *)DpNode, 
                        (UINT8 *)DpNode + NODE_LENGTH(DpNode),
                        Length - ((UINT8 *)DpNode - (UINT8 *)Dp)); 
                continue;
            }else{
                //Found special node
                Found = TRUE;
                break;
            }
        }
        DpNode = NEXT_NODE(DpNode);
    } 
    
    return (Found || RmFlag)? DpNode: NULL;  
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   RestoreOrphanHttpBootOptions
//
// Description: This function is called to handle orphan HTTPs Boot Option which 
//              result in device path changing 
//              
// Input:       void
//
// Output:      void
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID 
RestoreOrphanHttpBootOptions(
        VOID
){
    DLINK       *Link = NULL;
    BOOT_OPTION *Option = NULL;
    EFI_DEVICE_PATH_PROTOCOL *MacDp = NULL;
    EFI_DEVICE_PATH_PROTOCOL *TempDp = NULL;
    
    DLINK       *Link2 = NULL;
    BOOT_OPTION *Option2 = NULL;
    EFI_DEVICE_PATH_PROTOCOL *MacDp2 = NULL;
    EFI_DEVICE_PATH_PROTOCOL *TempDp2 = NULL;
    
    EFI_DEVICE_PATH_PROTOCOL *NewDp = NULL;
    UINTN                     NewLength = 0;
    
    LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] RestoreOrphanHttpBootOptions Start\n"));
    
    FOR_EACH_BOOT_OPTION(BootOptionList,Link,Option){
        if ( Option->GroupHeader || Option->FwBootOption|| IsBootOptionWithDevice(Option)|| IsLegacyBootOption(Option) )
            continue;
        //Check if this UEFI Orphan option is HTTP boot option configured by user
        TempDp = SearchDevicePathNodebyType(Option->FilePathList,Option->FilePathListLength,MESSAGING_DEVICE_PATH,MSG_URI_DP,FALSE);
        if(TempDp == NULL || NODE_LENGTH(TempDp) == 4)
            continue;
        //Get MAC node
        MacDp = SearchDevicePathNodebyType(Option->FilePathList,Option->FilePathListLength,MESSAGING_DEVICE_PATH,MSG_MAC_ADDR_DP,FALSE);
                       
        LVIF_DEBUG (( DEBUG_INFO, "    [LVIF-CloudBoot] Find Orphan Http Boot Option No:%x - Description:%s\n",Option->BootOptionNumber,Option->Description));   
        //UEFI Orphan Http Boot option found, and try to find boot option under same device
        FOR_EACH_BOOT_OPTION(BootOptionList,Link2,Option2){
               if (Option2->GroupHeader || !(Option2->FwBootOption)|| !IsBootOptionWithDevice(Option2)||IsLegacyBootOption(Option2))
                   continue;
               
               //UEFI option not orphan, check if there is MAC device node in boot option device path
               MacDp2 = SearchDevicePathNodebyType(Option2->FilePathList,Option2->FilePathListLength,MESSAGING_DEVICE_PATH,MSG_MAC_ADDR_DP,FALSE);
               if ( MacDp2 == NULL )
                   continue;
                              
               if (MemCmp(MacDp,MacDp2,NODE_LENGTH(MacDp)) == 0){ //MAC SAME
                   
                   LVIF_DEBUG (( DEBUG_INFO, "    [LVIF-CloudBoot] Recombine device path from OptionNo:%x - %s\n",Option2->BootOptionNumber,Option2->Description));
                   
                   (Option)->DeviceHandle = (Option2)->DeviceHandle;
                   
                   //Recombine boot option device path based on another boot option under same device
                   NewDp = (EFI_DEVICE_PATH_PROTOCOL *)Malloc(Option->FilePathListLength + 4 * 0x6); // reserve another 4 B|D|F nodes region. 
                   NewLength = 0;
                   //Copy nodes before first B|D|F node
                   TempDp = SearchDevicePathNodebyType(Option->FilePathList,Option->FilePathListLength,HARDWARE_DEVICE_PATH,HW_PCI_DP,FALSE);
                   NewLength += (UINT8 *)TempDp - (UINT8 *)(Option->FilePathList);
                   MemCpy(NewDp,Option->FilePathList,NewLength);
                   Option->FilePathListLength -= NewLength;
                   
                   //Copy device node related to B|D|F from another one 
                   TempDp2 = Option2->FilePathList;
                   for( ; (UINT8 *)TempDp2 < (UINT8 *)(Option2->FilePathList) + Option2->FilePathListLength; TempDp2=NEXT_NODE(TempDp2)){
                      if (TempDp2->Type == HARDWARE_DEVICE_PATH && TempDp2->SubType == HW_PCI_DP){
                          MemCpy( (UINT8 *)NewDp + NewLength, TempDp2, NODE_LENGTH(TempDp2));  
                          NewLength += NODE_LENGTH(TempDp2);
                      }   
                   } 
                   //Copy remaining nodes except B|D|F related nodes 
                   TempDp2 = SearchDevicePathNodebyType(TempDp,Option->FilePathListLength,HARDWARE_DEVICE_PATH,HW_PCI_DP,TRUE);
                   MemCpy((UINT8 *)NewDp + NewLength,TempDp,(UINT8 *)TempDp2 - (UINT8 *)TempDp);
                   NewLength += (UINT8 *)TempDp2 - (UINT8 *)TempDp;
                   LVIF_DEBUG (( DEBUG_INFO, "    [LVIF-CloudBoot] New device path recombine over\n"));
                   //Recombine over
                   pBS->FreePool(Option->FilePathList);
                   Option->FilePathList = NewDp;
                   Option->FilePathListLength = NewLength;
                   break;
               }      
         }
    }
    LVIF_DEBUG (( DEBUG_INFO, "[LVIF-CloudBoot] RestoreOrphanHttpBootOptions End\n"));
    return;
}
