//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


//**********************************************************************
// $Header: \...\OemCloudBootEnable.c  4   08/17/20  Anna $
//
// $Revision: 4 $
//
// $Date: 08/17/20 $ 
//**********************************************************************
// Revision History
// ----------------
// $Log: \...\OemCloudBootEnable.c $
// 
// 1   12/13/19  Anna   Initial Version
// 2   01/10/20  Anna   Not limit the Max Number of NIC Private Data
// 3   03/03/20  Anna   Add function to collect Descriptions of HTTPs 
//                      Boot options user input under setup 
// 4   08/17/20  Anna   Add Lenovo Win VDI Support 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  OemCloudBootEnable.c
//
// Description:	 This file contains code for OEM Template
//               initialization
//
//<AMI_FHDR_END>
//**********************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Setup.h>
//EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25>>--
//#include <Protocol\CollectBootInfoProtocol.h>
//#include <CollectBootInfo.h>
//EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25<<--
#include <Library/UefiLib.h>

#include "AmiNetworkPkg\UefiNetworkStack\Common\HttpBootDxe\HttpBootDxe.h"
#include <Library\UefiBootManagerLib.h>
#include <Library\DevicePathLib.h>

#include "boot.h"
#include <Library/LnvDevicePathLib.h> 
extern UINTN gBootOptionCount;
extern BOOT_DATA* gBootData;

//----------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------

// Function Prototype(s)

//----------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------
/** <copy from HttpBootConfig.c>
  Add new boot option for HTTP boot.

  @param[in]  Private             Pointer to the driver private data.
  @param[in]  UsingIpv6           Set to TRUE if creating boot option for IPv6.
  @param[in]  Description         The description text of the boot option.
  @param[in]  Uri                 The URI string of the boot file.

  @retval EFI_SUCCESS             The boot option is created successfully.
  @retval Others                  Failed to create new boot option.

**/
EFI_STATUS
HttpBootAddBootOption (
  IN   HTTP_BOOT_PRIVATE_DATA   *Private,
  IN   BOOLEAN                  UsingIpv6,
  IN   CHAR16                   *Description,
  IN   CHAR16                   *Uri
  )
{
  EFI_DEV_PATH                      *Node;
  EFI_DEVICE_PATH_PROTOCOL          *TmpDevicePath;
  EFI_DEVICE_PATH_PROTOCOL          *NewDevicePath;
  UINTN                             Length;
  CHAR8                             AsciiUri[URI_STR_MAX_SIZE];
  EFI_STATUS                        Status;
  UINTN                             Index;
  EFI_BOOT_MANAGER_LOAD_OPTION      NewOption;

  NewDevicePath = NULL;
  Node          = NULL;
  TmpDevicePath = NULL;

  if (StrLen (Description) == 0) {
    return EFI_INVALID_PARAMETER;
  }

  //
  // Convert the scheme to all lower case.
  //
  for (Index = 0; Index < StrLen (Uri); Index++) {
    if (Uri[Index] == L':') {
      break;
    }
    if (Uri[Index] >= L'A' && Uri[Index] <= L'Z') {
      Uri[Index] -= (CHAR16)(L'A' - L'a');
    }
  }

  //
  // Only accept empty URI, or http and https URI.
  //
  //
  // AMI PORTING STARTS
  //
  
  // Only accept either http or https URI because for empty URI, 
  // BDS will already create an HTTP boot option for empty URI.
#if (NET_PKG_AMI_PORTING_ENABLE == 1)
  if(StrLen(Uri) == 0)
      return EFI_INVALID_PARAMETER;
  if((StrnCmp(Uri, L"http://", 7) != 0) && (StrnCmp(Uri, L"https://", 8) != 0))
      return EFI_INVALID_PARAMETER;
#else
  if ((StrLen (Uri) != 0) && (StrnCmp (Uri, L"http://", 7) != 0) && (StrnCmp (Uri, L"https://", 8) != 0)) {
    return EFI_INVALID_PARAMETER;
  }
#endif  
  
  
  //
  // AMI PORTING ENDS
  // 
  
  //
  // Create a new device path by appending the IP node and URI node to
  // the driver's parent device path
  //
  if (!UsingIpv6) {
    Node = AllocateZeroPool (sizeof (IPv4_DEVICE_PATH));
    if (Node == NULL) {
      Status = EFI_OUT_OF_RESOURCES;
      goto ON_EXIT;
    }
    Node->Ipv4.Header.Type    = MESSAGING_DEVICE_PATH;
    Node->Ipv4.Header.SubType = MSG_IPv4_DP;
    SetDevicePathNodeLength (Node, sizeof (IPv4_DEVICE_PATH));
  } else {
    Node = AllocateZeroPool (sizeof (IPv6_DEVICE_PATH));
    if (Node == NULL) {
      Status = EFI_OUT_OF_RESOURCES;
      goto ON_EXIT;
    }
    Node->Ipv6.Header.Type     = MESSAGING_DEVICE_PATH;
    Node->Ipv6.Header.SubType  = MSG_IPv6_DP;
    SetDevicePathNodeLength (Node, sizeof (IPv6_DEVICE_PATH));
  }
  TmpDevicePath = AppendDevicePathNode (Private->ParentDevicePath, (EFI_DEVICE_PATH_PROTOCOL*) Node);
  FreePool (Node);
  if (TmpDevicePath == NULL) {
    return EFI_OUT_OF_RESOURCES;
  }
  //
  // Update the URI node with the input boot file URI.
  //
  UnicodeStrToAsciiStrS (Uri, AsciiUri, sizeof (AsciiUri));
  Length = sizeof (EFI_DEVICE_PATH_PROTOCOL) + AsciiStrSize (AsciiUri);
  Node = AllocatePool (Length);
  if (Node == NULL) {
    Status = EFI_OUT_OF_RESOURCES;
    FreePool (TmpDevicePath);
    goto ON_EXIT;
  }
  Node->DevPath.Type    = MESSAGING_DEVICE_PATH;
  Node->DevPath.SubType = MSG_URI_DP;
  SetDevicePathNodeLength (Node, Length);
  CopyMem ((UINT8*) Node + sizeof (EFI_DEVICE_PATH_PROTOCOL), AsciiUri, AsciiStrSize (AsciiUri));
  NewDevicePath = AppendDevicePathNode (TmpDevicePath, (EFI_DEVICE_PATH_PROTOCOL*) Node);
  FreePool (Node);
  FreePool (TmpDevicePath);
  if (NewDevicePath == NULL) {
    Status = EFI_OUT_OF_RESOURCES;
    goto ON_EXIT;
  }

  //
  // Add a new load option.
  //
  Status = EfiBootManagerInitializeLoadOption (
                 &NewOption,
                 LoadOptionNumberUnassigned,
                 LoadOptionTypeBoot,
                 LOAD_OPTION_ACTIVE,
                 Description,
                 NewDevicePath,
                 NULL,
                 0
                 );
  if (EFI_ERROR (Status)) {
    goto ON_EXIT;
  }

  Status = EfiBootManagerAddLoadOptionVariable (&NewOption, (UINTN) -1);
  EfiBootManagerFreeLoadOption (&NewOption);

ON_EXIT:

  if (NewDevicePath != NULL) {
    FreePool (NewDevicePath);
  }

  return Status;
}
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemCloudBootOptionEnabled
//
// Description: This function is adding the Cloud Boot Option into boot sequence.             
//
// Input:       VOID
//
// Output:      VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID 
EFIAPI 
OemCloudBootOptionEnabled (
        VOID
 ){
    EFI_STATUS 				    Status = EFI_SUCCESS;
    EFI_GUID          		    SetupGuid = SETUP_GUID;
    SETUP_DATA          	    SetupData;
    UINTN                	    VarSize;
    UINT8           			Index = 0;
//EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25>>--
//    UINT16          			MaxNicBootCount = 0;
//    COLLECT_BOOT_INFO_PROTOCOL  *CollectBootInfoPro = NULL;
//    LEM_BOOT_DEVICE_INFO_STRUCT *pNode = NULL;
//    BOOLEAN                     IsAddCloudBootOption = TRUE;
//EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25<<--	
    CHAR16  					*OemCloudBootOptionName = CONVERT_TO_WSTRING(LENOVO_CLOUD_BOOT_DESCRIPTION);
    CHAR16  					OemCloudBootOptionUrl[100] = L"https://";
    CHAR16                      *PrivateDataVar = CONVERT_TO_WSTRING(NETWOR_PRIVATE_DATA_PTR_VARIABLE);
    UINT8                       *PrivateDataPtr = NULL;
    UINTN                       TempPtr = 0;
    BOOLEAN                     IsDeleteData = FALSE;
    
    CHAR16                     *OemWinVdiBootOptionName = CONVERT_TO_WSTRING(LENOVO_WIN_VDI_BOOT_DESCRIPTION);
    CHAR16                      OemWinVdiBootOptionUrl[100] = L"https://"; 
 //EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25>>++   
    UINT8                       IfCloudBootOptionFound = 0;
    //Get Cloud Boot option existence flag.
	VarSize = sizeof (UINT8);
    Status  = gRT->GetVariable(L"IfCloudBootOptionFound",
                               &SetupGuid,
                               NULL,
                               &VarSize,
                               &IfCloudBootOptionFound );


 //EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25<<++   
    //Check if Https Support enabled
    VarSize = sizeof(SETUP_DATA);
    Status = gRT->GetVariable( L"Setup", 
                              &SetupGuid, 
                              NULL,
                              &VarSize, 
                              &SetupData );
    if( EFI_ERROR (Status)
        ||(SetupData.HttpsBoot == 0)) //if HTTPs Boot disabled, return
        return;
//EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25>>-- 
/*
    Status = gBS->LocateProtocol(&gCollectBootInfoProtocolGuid, 
                                  NULL, 
                                  &CollectBootInfoPro);
 
    if (!EFI_ERROR (Status)) {
        Status = CollectBootInfoPro->GetMaxIndexNumByType(LEM_Network, &MaxNicBootCount);
        //check if cloud boot option has already exist in boot sequence
        for(Index = 0;Index< MaxNicBootCount; Index++){
            Status = CollectBootInfoPro->GetBootInfoByType(LEM_Network, (UINT16)Index, &pNode);
            if (!EFI_ERROR (Status)) {
                  while (pNode != NULL)
                  { 
                      if (!Wcscmp(pNode->Description, OemCloudBootOptionName)
                           || !Wcscmp(pNode->Description, OemWinVdiBootOptionName)  ){
                          IsAddCloudBootOption = FALSE;
                          break;
                      }
                      pNode = pNode->Next; 
                  }
            }
        }
    }   
       
	if( IsAddCloudBootOption == FALSE)
		return;
*/
//EIP580095	[Lenovo][USI][M90a-2] Please implement two common patch for CloudBoot_v25<<-- 
	//Get the address where store the NetWork Private Data collected during POST
    VarSize = 0;
    Status  = gRT->GetVariable(PrivateDataVar,
                               &SetupGuid,
                               NULL,
                               &VarSize,
                               NULL );

    if(EFI_ERROR (Status) && Status != EFI_BUFFER_TOO_SMALL)
        return;
	
	PrivateDataPtr = AllocateZeroPool(VarSize); 
    if(PrivateDataPtr == NULL)
	    return;
    Status  = gRT->GetVariable(PrivateDataVar,
                               &SetupGuid,
                               NULL,
                               &VarSize,
                               PrivateDataPtr );

    if(EFI_ERROR (Status)){
        FreePool(PrivateDataPtr);
        return;
    }

    StrCat(OemCloudBootOptionUrl, CONVERT_TO_WSTRING(LENOVO_CLOUD_BOOT_URI));
    StrCat(OemWinVdiBootOptionUrl, CONVERT_TO_WSTRING(LENOVO_WIN_VDI_BOOT_URI));
    for(Index = 0;Index < VarSize ; Index +=sizeof(void *)){
        
        TempPtr = * ((UINTN *)(PrivateDataPtr+Index));

        if(((HTTP_BOOT_PRIVATE_DATA  *)TempPtr)->Signature == HTTP_BOOT_PRIVATE_DATA_SIGNATURE){
            //If it is an valid network Private struct, add boot option onto it
            if(((IfCloudBootOptionFound&0x01) == 0)&&(SetupData.CLOUD_BOOT_SUPPORT == 1)){
                Status = HttpBootAddBootOption ((HTTP_BOOT_PRIVATE_DATA  *)TempPtr,
                                                 FALSE, //IPv4
                                                 OemCloudBootOptionName,
                                                 OemCloudBootOptionUrl);
                LVIF_DEBUG (( DEBUG_INFO , "Add cloud boot option status = %r \n", Status));
                
                if(Status == EFI_SUCCESS){
                    IsDeleteData = TRUE;
                }
            }
            
            if(((IfCloudBootOptionFound&0x20) == 0)&&(SetupData.WinVdiHttpsBoot == 1)){
                Status = HttpBootAddBootOption ((HTTP_BOOT_PRIVATE_DATA  *)TempPtr,
                                                 FALSE, //IPv4
                                                 OemWinVdiBootOptionName,
                                                 OemWinVdiBootOptionUrl);
                LVIF_DEBUG (( DEBUG_INFO , "Add vdi boot option status = %r \n", Status));
                if(Status == EFI_SUCCESS){
                    IsDeleteData = TRUE;
                }
            }
        }
    }
	
    if(IsDeleteData == TRUE){
        VarSize = 0;
        gRT->SetVariable(PrivateDataVar,
                        &SetupGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS,
                        VarSize,
                        NULL );      
    }
    
	FreePool(PrivateDataPtr);   
        
    return;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   CollectCustomHttpsBootOption
//
// Description: This function is collecting the Descriptions of HTTPs Boot option user input.            
//
// Input:       VOID
//
// Output:      VOID
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID 
EFIAPI
CollectCustomHttpsBootOption(
        void
){
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT16          CustomBootCount = 0;
    UINTN           TempIndex,Index;
    CHAR16          *VarName = L"CustomHttpDescriptionList";
    CHAR16          *OemCloudBootOptionName = CONVERT_TO_WSTRING(LENOVO_CLOUD_BOOT_DESCRIPTION);
    CHAR16          *Description = NULL;
    CHAR16          *TempStr = NULL;
    EFI_GUID        SetupGuid = SETUP_GUID;
    SETUP_DATA      SetupData;
    UINTN           VarSize = 0;
    
    VarSize = sizeof(SETUP_DATA);
    Status = gRT->GetVariable( L"Setup", 
                              &SetupGuid, 
                              NULL,
                              &VarSize, 
                              &SetupData );
    if( !EFI_ERROR (Status)
        &&(SetupData.CustomHttpsBoot == 0)) 
		//if HTTPs Boot disabled, return
        return;
    
    Description = AllocateZeroPool(CUSTOM_HTTPS_BOOT_MAX_NUMBER * DESCRIPTION_STR_MAX_SIZE * 2);
    if(Description == NULL)
        return;

    VarSize = 0;
    for(Index =0;Index < gBootOptionCount;Index ++){

        if( ((gBootData[Index].DevicePath->Type == BBS_DEVICE_PATH) && (gBootData[Index].DevicePath->SubType == BBS_BBS_DP)) ||
            (gLoadOptionHidden && (gBootData[Index].Active & LOAD_OPTION_HIDDEN))  )
        {
            continue;
        }
        else if ( Wcscmp(gBootData[Index].Name,OemCloudBootOptionName) == 0
                  ||!IsNonemptyUriDevicePath(gBootData[Index].DevicePath) ) 
            continue ;
        
        TempStr = gBootData[Index].Name;
        for(TempIndex = 0; TempIndex < VarSize;TempIndex +=StrLen(Description+TempIndex)+1){
            if( !Wcscmp(TempStr, Description+TempIndex)){
                break;
            } 
        }
        if((TempIndex >= VarSize)
             &&(CustomBootCount <= DESCRIPTION_STR_MAX_SIZE)){
            //copy description string to list
            StrnCpy(Description+VarSize,TempStr,StrLen(TempStr));
            CustomBootCount++;
            VarSize+= StrLen(TempStr)+1;
        }   
    }
    if(CustomBootCount != 0){
        //Attach the CustomBootCount to last
        Description[VarSize]=(UINT16)CustomBootCount; 
        
        gRT->SetVariable(L"CustomHttpDescriptionList",
                          &SetupGuid,
                          EFI_VARIABLE_BOOTSERVICE_ACCESS,
                          (VarSize+1)*2,
                          Description );     
    }
    
    FreePool(Description);
    return;
}

