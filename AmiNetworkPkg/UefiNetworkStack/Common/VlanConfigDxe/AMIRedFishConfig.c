//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#if(AMIRedFishVlan_SUPPORT)
#define VLANSTR_SIZE   100
#define MAX_VLAN_VALUE    4095
#define MIN_VLAN_VALUE    0

#include "VlanConfigImpl.h"
#include <Library/AmiNetworkPostManagerLib.h>
#include <Library/AMIRedFishVlan.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/BaseLib.h>
#include <Include/Base.h>
#include <Library/NetLib.h>

GLOBAL_REMOVE_IF_UNREFERENCED CONST CHAR8  HexString[] = "0123456789ABCDEFabcdef";
REDFISH_VLAN_CONFIG_DATA            *gRedfishVlanData;
extern VLAN_CONFIG_PRIVATE_DATA     *PrivateDataTmp;
REDFISH_VLAN_CONFIG_MASTER          *gRedfishVlanMasterData; 
extern BOOLEAN gRemoveVlan;
/**
  Function to install RedfishVlanConfigProtocol.

  @param[in]    ImageHandle           Handle of device to bind driver to.

  @retval EFI_SUCCESS           RedfishVlanConfigProtocol Installed Successfully.
  @retval Others                Fail to install RedfishVlanConfigProtocol.
**/
EFI_STATUS
RedfishVlanConfigInit (
  IN EFI_HANDLE  ImageHandle
  )
{
    EFI_STATUS Status;
    EFI_REDFISH_VLAN_CONFIG_PROTOCOL *RedfishVlanConfig;
    
    DEBUG((DEBUG_INFO,"\nIn %a ENTRY", __FUNCTION__));
    RedfishVlanConfig = AllocateZeroPool( sizeof(EFI_REDFISH_VLAN_CONFIG_PROTOCOL) );
    
    RedfishVlanConfig->Version = REDFISH_VLAN_CONFIG_PROTOCOL_V1;
    RedfishVlanConfig->SetData = EfiRedfishVlanConfigSetData;
    RedfishVlanConfig->GetData = EfiRedfishVlanConfigGetData;
    
    //
    //Installing the Redfish Vlan Config protocol.
    //
    
    Status = gBS->InstallMultipleProtocolInterfaces (
            &ImageHandle,
            &gEfiRedfishVlanConfigProtocolGuid,
            RedfishVlanConfig,
            NULL
    );
    DEBUG((DEBUG_INFO,"\nIn %a, InstallMultipleProtocolInterfaces Status :: %r", __FUNCTION__, Status));
    return Status;
}

/**
  Function to set the redfish vlan data to global variable.

  @param[in]    This            Redfish Vlan Protocol.
  @param[in]    VLANConfigData  Buffer which contains the array of redfish vlan config data.          
  @param[in]    DataSize        Size of the buffer which contains the array of redfish vlan config data.          

  @retval EFI_SUCCESS           Redfish Vlan Data set Successfully.
  @retval Others                Fail to set Redfish Vlan Data.

**/

EFI_STATUS
EFIAPI
EfiRedfishVlanConfigSetData (
 IN EFI_REDFISH_VLAN_CONFIG_PROTOCOL    *This,
 IN REDFISH_VLAN_CONFIG_DATA            *VLANConfigData,
 IN UINTN                               DataSize
 )
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    UINTN                               Index = 0,  VlanCount = 0;
    UINTN                               Count = 0;
    
    if(DataSize == 0){
        gRemoveVlan = TRUE;
        gNumberOfRedfishVlan = 0;
        return Status;
    }
        
    VlanCount = DataSize / (UINTN)sizeof(REDFISH_VLAN_CONFIG_DATA);
    gRedfishVlanData = AllocatePool(DataSize);
    
    for(Index = 0 ; Index < VlanCount ; Index++)
    {
        if(VLANConfigData[Index].VLANID < MIN_VLAN_VALUE || VLANConfigData[Index].VLANID > MAX_VLAN_VALUE)
            continue;
        
        CopyMem (&gRedfishVlanData[Count], &VLANConfigData[Index], sizeof(REDFISH_VLAN_CONFIG_DATA));
        Count++;
    }
    gNumberOfRedfishVlan = Count;
    return Status;
}

/**
  Function to get the redfish vlan data available in the global variable.

  @param[in]     This               Buffer which contains the array of redfish vlan config data.          
  @param[out]    VLANConfigData     Vlan Id to be checked.
  @param[out]    DataSize           Vlan Id to be checked.
  
  @retval EFI_SUCCESS           Redfish Vlan Data obtained Successfully.
  @retval Others                Failed to get Redfish Vlan Data.

**/

EFI_STATUS
EFIAPI
EfiRedfishVlanConfigGetData (
 IN EFI_REDFISH_VLAN_CONFIG_PROTOCOL     *This,         
 OUT REDFISH_VLAN_CONFIG_DATA            **VLANConfigData,
 OUT UINTN                               *DataSize
 )
{ 
    
    EFI_STATUS                  Status;
    UINTN                       Index = 0;
    UINTN                       NumberOfVlan = 0;
    UINT8                       *NVData = (UINT8*)NULL;
    UINTN                       NVDataSize = 0;
    REDFISH_VLAN_MASTER_DATA    *RedfishVlanMasterData = (REDFISH_VLAN_MASTER_DATA *)NULL;
    
    Status = GetVariable2 (
                L"VlanConfigMaster",
                &gRedfishVlanMasterGuid,
                (void**)&NVData,
                &NVDataSize 
     );
    if(!(EFI_ERROR(Status)))
     {
        RedfishVlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(NVData + sizeof(UINT16));
        NumberOfVlan =(NVDataSize - sizeof(UINT16))/sizeof(REDFISH_VLAN_MASTER_DATA);
     }
    // MEMORY ALLOCATION
    *VLANConfigData = AllocateZeroPool(NumberOfVlan * sizeof(REDFISH_VLAN_CONFIG_DATA));
    for (Index = 0; Index < NumberOfVlan; Index ++)
     {
         CopyMem(&(*VLANConfigData)[Index].MacAddress , &RedfishVlanMasterData[Index].MacAddress,sizeof(EFI_MAC_ADDRESS));
         (*VLANConfigData)[Index].VLANID = RedfishVlanMasterData[Index].VLANID;
         (*VLANConfigData)[Index].VLANEnable = 1;
         AsciiStrCpy((*VLANConfigData)[Index].ID,RedfishVlanMasterData[Index].ID);
     }
    *DataSize = NumberOfVlan * sizeof(REDFISH_VLAN_CONFIG_DATA);
    return Status;
}

/**
  Convert the mac address into a hexadecimal encoded "-" seperated string.

  @param[in]  Mac     The mac address.
  @param[in]  Len     Length in bytes of the mac address.
  @param[in]  VlanId  VLAN ID of the network device.
  @param[out] Str     The storage to return the mac string.

**/
VOID
MacAddrToStr (
  IN  EFI_MAC_ADDRESS  *Mac,
  IN  UINT32           Len,
  IN  UINT16           VlanId,
  OUT CHAR16           *Str
  )
{
  UINT32  Index;
  CHAR16  *String;

  for (Index = 0; Index < Len; Index++) {
    Str[3 * Index]      = (CHAR16) HexString[(Mac->Addr[Index] >> 4) & 0x0F];
    Str[3 * Index + 1]  = (CHAR16) HexString[Mac->Addr[Index] & 0x0F];
    Str[3 * Index + 2]  = L':';
  }

  String = &Str[3 * Index - 1] ;
  if (VlanId != 0) {
    String += UnicodeSPrint (String, 6 * sizeof (CHAR16), L"\\%04x", (UINTN) VlanId);
  }

  *String = L'\0';
}

/** 
Update the REDFISH_VLAN_CONFIG_DATA to REDFISH_VLAN_MASTER_DATA
**/
VOID ConstructVlanMasterdata(REDFISH_VLAN_MASTER_DATA *VlanMaster, 
        REDFISH_VLAN_CONFIG_DATA  *RedFishVlanData,
        UINT16  *IdIndex)
{
    CHAR8   IDNAME[12];
    
    VlanMaster->VLANID = RedFishVlanData->VLANID;
    CopyMem(&VlanMaster->MacAddress,&RedFishVlanData->MacAddress, sizeof(EFI_MAC_ADDRESS));   
    
    if(AsciiStrnCmp(RedFishVlanData->ID,"oob",3) == 0){
        (*IdIndex)++;
        AsciiSPrint( IDNAME, sizeof(CHAR8)*9, "VLAN%04d", *IdIndex);
        AsciiStrCpy(VlanMaster->ID, IDNAME);
    }
    else
        AsciiStrCpy(VlanMaster->ID, RedFishVlanData->ID);
}
/** 
Remove the VLAN of Master Vlan variable if the Mac is not available in Redfish
**/
VOID RemoveCurruntMacVlan(EFI_VLAN_CONFIG_PROTOCOL *VlanConfig, CHAR16 *MacString)
{
    REDFISH_VLAN_MASTER_DATA    *OldVlanMasterData;
    UINTN                       MasterIndex = 0, NumberofNVDataSize = 0;
    UINT8                       *NVData = (UINT8*)NULL;
    UINTN                       NVDataSize =0, UpdateNVDataSize =0;
    UINT16                      UpdateIdIndex = 0;
    EFI_STATUS                  Status;
    CHAR16                      OldVlanMasterDataMacString[MAX_MAC_STRING_LEN];
    
    Status = GetVariable2(L"VlanConfigMaster", &gRedfishVlanMasterGuid,(void**)&NVData,&NVDataSize );
    if(!EFI_ERROR(Status)){
        REDFISH_VLAN_MASTER_DATA     *VlanMasterData = (REDFISH_VLAN_MASTER_DATA *)NULL;
        UINT8                        *UpdateNvData = (UINT8*)NULL;
        
        NumberofNVDataSize = (NVDataSize - sizeof(UINT16))/sizeof(REDFISH_VLAN_MASTER_DATA);
        OldVlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(NVData + sizeof(UINT16));
        
        UpdateNvData = (UINT8* )AllocateZeroPool( ((NumberofNVDataSize )*sizeof(REDFISH_VLAN_MASTER_DATA)) + sizeof(UINT16));
        VlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(UpdateNvData + sizeof(UINT16));
        
        for(MasterIndex = 0; MasterIndex <NumberofNVDataSize; MasterIndex++ ){
            MacAddrToStr (&OldVlanMasterData[MasterIndex].MacAddress,6,0,OldVlanMasterDataMacString);
            if( ! StrCmp(OldVlanMasterDataMacString, MacString)){
                Status = VlanConfig->Remove(VlanConfig, OldVlanMasterData[MasterIndex].VLANID);
                continue;
            }
            
            VlanMasterData[UpdateIdIndex].VLANID = OldVlanMasterData[MasterIndex].VLANID;
            CopyMem(&VlanMasterData[UpdateIdIndex].MacAddress,&OldVlanMasterData[MasterIndex].MacAddress,sizeof(EFI_MAC_ADDRESS));  
            AsciiStrCpy(VlanMasterData[UpdateIdIndex].ID, OldVlanMasterData[MasterIndex].ID);
            ++UpdateIdIndex;
        }
        if(UpdateIdIndex){
            ((REDFISH_VLAN_CONFIG_MASTER *)UpdateNvData)->IDIndex =  ((REDFISH_VLAN_CONFIG_MASTER *)NVData)->IDIndex;
            UpdateNVDataSize = (( UpdateIdIndex *sizeof(REDFISH_VLAN_MASTER_DATA)) + sizeof(UINT16));
        }
        Status = gRT->SetVariable(L"VlanConfigMaster", 
                &gRedfishVlanMasterGuid, 
                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
                UpdateNVDataSize, UpdateNvData);
    }
}
/**
  Collect the Redfish Data and update the data Setup and NVRAM variable

  @param[in]  VLAN_CONFIG_PRIVATE_DATA  VLAN Private data pointer.
**/

VOID CollectRedfishVlanData(VLAN_CONFIG_PRIVATE_DATA  *PrivateData )
{
   
    CHAR16                              MacString [MAX_MAC_STRING_LEN];
    CHAR16                              RedfishMacString [MAX_MAC_STRING_LEN],OldVlanMasterDataMacString[MAX_MAC_STRING_LEN];
    UINTN                               Index = 0, MacSize;
    EFI_MAC_ADDRESS                     MacAddress;
    EFI_STATUS                          Status;
    UINT8                               *NVData = (UINT8*)NULL;
    UINTN                               NVDataSize =0, UpdateNVDataSize =0;    
    
    
    REDFISH_VLAN_MASTER_DATA            *OldVlanMasterData;
    UINT8                               *UpdateNvData = (UINT8*)NULL;
    REDFISH_VLAN_MASTER_DATA            *VlanMasterData = (REDFISH_VLAN_MASTER_DATA *)NULL;
    UINT16                              UpdateIdIndex = 0;
    BOOLEAN                             MacAvailable = FALSE;
    UINT16                              IdIndex=0;
    
    // Get the MacAddress from ControllerHandle
    NetLibGetMacAddress(PrivateData->ControllerHandle, &MacAddress, &MacSize);
    MacAddrToStr (&MacAddress, 6, 0, MacString);
    
    for(Index = 0; Index < gNumberOfRedfishVlan; Index++){
        MacAddrToStr (&gRedfishVlanData[Index].MacAddress,6,0,RedfishMacString);
        if(! StrCmp(RedfishMacString, MacString)){
            MacAvailable = TRUE;
        }
    }
    if(!MacAvailable){
        RemoveCurruntMacVlan(PrivateData->VlanConfig, MacString);
        return;
    }
    
    Status = GetVariable2(L"VlanConfigMaster", &gRedfishVlanMasterGuid,(void**)&NVData,&NVDataSize );
    if(!EFI_ERROR(Status)){
        UINTN MasterIndex = 0, NumberofNVDataSize = 0;
        BOOLEAN FoundVlan= FALSE,AddMasterVlan = FALSE;
        
        NumberofNVDataSize = (NVDataSize - sizeof(UINT16))/sizeof(REDFISH_VLAN_MASTER_DATA);
        OldVlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(NVData + sizeof(UINT16));
        IdIndex = ((REDFISH_VLAN_CONFIG_MASTER *)NVData)->IDIndex;
        UpdateNvData = (UINT8* )AllocateZeroPool( ((NumberofNVDataSize + gNumberOfRedfishVlan)*sizeof(REDFISH_VLAN_MASTER_DATA)) + sizeof(UINT16));
        VlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(UpdateNvData + sizeof(UINT16));
        
        for(MasterIndex = 0; MasterIndex <NumberofNVDataSize; MasterIndex++ ){
            
            for(Index = 0; Index < gNumberOfRedfishVlan; Index++){
                
                MacAddrToStr (&OldVlanMasterData[MasterIndex].MacAddress,6,0,OldVlanMasterDataMacString);
                MacAddrToStr (&gRedfishVlanData[Index].MacAddress,6,0,RedfishMacString);
                if(StrCmp(RedfishMacString, MacString)){
                    continue;
                }
                if(StrCmp(OldVlanMasterDataMacString, MacString)){
                    AddMasterVlan = TRUE;
                    break;
                }
                
                if(!(CompareMem(&gRedfishVlanData[Index].MacAddress, &OldVlanMasterData[MasterIndex].MacAddress, sizeof(EFI_MAC_ADDRESS)))){
                    if (gRedfishVlanData[Index].VLANID == OldVlanMasterData[MasterIndex].VLANID){
                        FoundVlan = TRUE;
                        // Update the Vlan to setup
                        Status = PrivateData->VlanConfig->Set(PrivateData->VlanConfig, gRedfishVlanData[Index].VLANID, 0);
                        if(!EFI_ERROR(Status)){
                            //Copy the Vlan data to set VlanConfigMaster NVRAM
                            ConstructVlanMasterdata(&VlanMasterData[UpdateIdIndex], &gRedfishVlanData[Index], &IdIndex);
                            ++UpdateIdIndex;
                        }
                        break;
                    }
                    if(! AsciiStrCmp(gRedfishVlanData[Index].ID, OldVlanMasterData[MasterIndex].ID)){
                        FoundVlan = TRUE;
                        
                        PrivateData->VlanConfig->Remove(PrivateData->VlanConfig, OldVlanMasterData[MasterIndex].VLANID);
                        // Update the Vlan to setup
						Status = PrivateData->VlanConfig->Set(PrivateData->VlanConfig, gRedfishVlanData[Index].VLANID, 0);
                        if(!EFI_ERROR(Status)){
                            //Copy the Vlan data to set VlanConfigMaster NVRAM
                            ConstructVlanMasterdata(&VlanMasterData[UpdateIdIndex], &gRedfishVlanData[Index], &IdIndex);
                            ++UpdateIdIndex;
                        }
                        break;
                    }
                }
            }
            if(AddMasterVlan){
                //Copy the Vlan data to set VlanConfigMaster NVRAM
                VlanMasterData[UpdateIdIndex].VLANID = OldVlanMasterData[MasterIndex].VLANID;
                CopyMem(&VlanMasterData[UpdateIdIndex].MacAddress , &OldVlanMasterData[MasterIndex].MacAddress,sizeof(EFI_MAC_ADDRESS));  
                AsciiStrCpy(VlanMasterData[UpdateIdIndex].ID, OldVlanMasterData[MasterIndex].ID);
                ++UpdateIdIndex;
            }
            if(FoundVlan == FALSE && AddMasterVlan == FALSE){
                //Remove the Vlan from setup if Vlan not came Redfish
                Status = PrivateData->VlanConfig->Remove(PrivateData->VlanConfig, OldVlanMasterData[MasterIndex].VLANID);
            }
            FoundVlan = FALSE;
            AddMasterVlan = FALSE;
        }
        // Add new Vlan to Master variable
        for( Index = 0; Index < gNumberOfRedfishVlan; Index++){
            FoundVlan = FALSE;
            if( AsciiStrnCmp("oob", gRedfishVlanData[Index].ID, 3) ==0 ){
                MacAddrToStr (&gRedfishVlanData[Index].MacAddress,6,0,RedfishMacString);
                if(StrCmp(RedfishMacString, MacString))
                    continue;
                for(MasterIndex = 0; MasterIndex < UpdateIdIndex ; MasterIndex++){
                    if(!(CompareMem(&gRedfishVlanData[Index].MacAddress, &VlanMasterData[MasterIndex].MacAddress, sizeof(EFI_MAC_ADDRESS)))){
                        if (gRedfishVlanData[Index].VLANID == VlanMasterData[MasterIndex].VLANID){
                            FoundVlan = TRUE;
                        }
                    }
                }
                if(FoundVlan)
                    continue;
                Status = PrivateData->VlanConfig->Set(PrivateData->VlanConfig, gRedfishVlanData[Index].VLANID, 0);
                if(!EFI_ERROR(Status)){
                    //Copy the Vlan data to set VlanConfigMaster NVRAM
                    ConstructVlanMasterdata(&VlanMasterData[UpdateIdIndex], &gRedfishVlanData[Index], &IdIndex);
                    ++UpdateIdIndex;
                }
            }
        }
    }
    else{
        UpdateNvData = (UINT8* )AllocateZeroPool( (gNumberOfRedfishVlan*sizeof(REDFISH_VLAN_MASTER_DATA)) + sizeof(UINT16));
                 
        VlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(UpdateNvData + sizeof(UINT16));
        for(Index = 0; Index < gNumberOfRedfishVlan; Index++){
                        
            MacAddrToStr (&gRedfishVlanData[Index].MacAddress,6,0,RedfishMacString);
            if(StrCmp(RedfishMacString, MacString))
                continue;
            
            // Update the Vlan to setup
            Status = PrivateData->VlanConfig->Set(PrivateData->VlanConfig, gRedfishVlanData[Index].VLANID, 0);
            //copy gRedfishVlanData data to nvram
            if(!EFI_ERROR(Status)){
                //Copy the Vlan data to satVlanConfigMaster NVRAM
                ConstructVlanMasterdata(&VlanMasterData[UpdateIdIndex], &gRedfishVlanData[Index], &IdIndex);
                ++UpdateIdIndex;
            }
        }
    }
    if(UpdateIdIndex){
        ((REDFISH_VLAN_CONFIG_MASTER *)UpdateNvData)->IDIndex =  IdIndex;
        UpdateNVDataSize = (( UpdateIdIndex *sizeof(REDFISH_VLAN_MASTER_DATA)) + sizeof(UINT16));
    }
    
    Status = gRT->SetVariable(L"VlanConfigMaster", 
            &gRedfishVlanMasterGuid, 
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE, 
            UpdateNVDataSize, UpdateNvData);
    
    if(UpdateNvData != NULL)
        FreePool(UpdateNvData);
}

/**
To set Vlan data entered from setup to Master Vlan data
 **/

VOID
UpdateMasterSetupCallbackAdd(
        EFI_MAC_ADDRESS  *MacAddress, 
        UINT16  ConfigVlanId 
        )
{
    EFI_STATUS                Status;
    UINT8                     *NVData = (UINT8*)NULL;
    UINTN                     NVDataSize = 0;
    CHAR8                     IDNAME[12];
    Status = EFI_NOT_FOUND;
    
    Status = GetVariable2 (
                             L"VlanConfigMaster",
                             &gRedfishVlanMasterGuid,
                             (void**)&NVData,
                             &NVDataSize 
                      );
    if(!EFI_ERROR(Status))
    {
        REDFISH_VLAN_MASTER_DATA    *VlanMasterData = (REDFISH_VLAN_MASTER_DATA *)NULL;
        UINT16                      IdIndexTemp =0;
        UINTN                       i = 0, NumberofNVDataSize = 0;
        REDFISH_VLAN_MASTER_DATA    *VlanMasterDataOld = (REDFISH_VLAN_MASTER_DATA *)NULL;
        
        VlanMasterDataOld = (REDFISH_VLAN_MASTER_DATA *)(NVData + sizeof(UINT16));
        NumberofNVDataSize = (NVDataSize - sizeof(UINT16))/sizeof(REDFISH_VLAN_MASTER_DATA);
        
        for( i =0 ; i < NumberofNVDataSize; i++)
        {
            if(VlanMasterDataOld[i].VLANID == ConfigVlanId && !(CompareMem(&VlanMasterDataOld[i].MacAddress, MacAddress, sizeof(EFI_MAC_ADDRESS))))
                goto END;
        }
        
        NVData = ReallocatePool(NVDataSize, NVDataSize+sizeof(REDFISH_VLAN_MASTER_DATA), NVData);
        if(NVData == NULL)
            goto END;
        ((REDFISH_VLAN_CONFIG_MASTER *)NVData)->IDIndex++;
        IdIndexTemp = ((REDFISH_VLAN_CONFIG_MASTER *)NVData)->IDIndex;
        VlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(NVData + NVDataSize);
        NVDataSize =  NVDataSize+sizeof(REDFISH_VLAN_MASTER_DATA);
        AsciiSPrint(
                     IDNAME,
                     sizeof(CHAR8)*9,
                     "VLAN%04d",
                     IdIndexTemp
                     );
        AsciiStrCpy(VlanMasterData->ID, IDNAME);
        CopyMem(&VlanMasterData->MacAddress , MacAddress ,sizeof(EFI_MAC_ADDRESS));
        VlanMasterData->VLANID = ConfigVlanId;
        
        Status = gRT->SetVariable(
                              L"VlanConfigMaster",
                              &gRedfishVlanMasterGuid,
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                              NVDataSize,
                              NVData
                              );
    }
    else{
        NVData = (UINT8* )AllocateZeroPool(sizeof(REDFISH_VLAN_CONFIG_MASTER));
        if(NVData == NULL)
            goto END;
        gRedfishVlanMasterData = (REDFISH_VLAN_CONFIG_MASTER *)(NVData);
        NVDataSize = sizeof(REDFISH_VLAN_CONFIG_MASTER);
        gRedfishVlanMasterData->IDIndex = 1; 
        
        // Constructing ID NAME and assigning to Master NV data
        AsciiSPrint(
                     IDNAME,
                     sizeof(CHAR8)*9,
                     "VLAN%04d",
                     gRedfishVlanMasterData->IDIndex
                     );
        AsciiStrCpy(gRedfishVlanMasterData->IDArray.ID, IDNAME);
        CopyMem(&gRedfishVlanMasterData->IDArray.MacAddress ,MacAddress,sizeof(EFI_MAC_ADDRESS));
             
         // Getting VLANID and assigning to NV data      
        gRedfishVlanMasterData->IDArray.VLANID = ConfigVlanId;
               
        Status = gRT->SetVariable(
                                L"VlanConfigMaster",
                                &gRedfishVlanMasterGuid,
                                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                NVDataSize,
                                NVData
                                );
        }
     
     FreePool(NVData);
     END:
         return ;
}
/**
 To remove Vlan data from Master Vlan data which is entered through setup 
  **/
VOID
UpdateMasterSetupCallbackRemove(
        VLAN_CONFIG_PRIVATE_DATA  *PrivateData, 
        EFI_VLAN_CONFIG_PROTOCOL  *VlanConfig,
        VLAN_CONFIGURATION        *Configuration
        )
{
    EFI_STATUS                    Status;
    REDFISH_VLAN_MASTER_DATA      *Masterdata;
    REDFISH_VLAN_MASTER_DATA      *RemoveRedfishVlanMasterData;
    UINTN                         NVDataSize = 0, NVDatatmpSize = 0, OldData, AftRemCount = 0, NoOfNvData, MacSize =0, Index =0;
    UINT8                         *NVData = (UINT8*)NULL, *NVDatatmp = (UINT8*)NULL;
    EFI_MAC_ADDRESS               MacAddress;
    BOOLEAN                       isFound = FALSE;
    SetMem( &MacAddress, sizeof( EFI_MAC_ADDRESS ), 0);
    
    Status = GetVariable2 (
                    L"VlanConfigMaster",
                    &gRedfishVlanMasterGuid,
                    (void**)&NVData,
                    &NVDataSize 
                    );
    if(EFI_ERROR(Status))
          return;
    
    RemoveRedfishVlanMasterData = (REDFISH_VLAN_MASTER_DATA *)(NVData + sizeof(UINT16));
    NoOfNvData =(NVDataSize - sizeof(UINT16))/sizeof(REDFISH_VLAN_MASTER_DATA);
    NVDatatmp = AllocateZeroPool(NVDataSize);
    Masterdata = (REDFISH_VLAN_MASTER_DATA *)(NVDatatmp + sizeof(UINT16));
    NetLibGetMacAddress( PrivateData->ControllerHandle, &MacAddress, &MacSize);
    for (OldData = 0,Index=0; OldData < NoOfNvData; OldData++){
        isFound =FALSE;
        for (Index = 0; Index < PrivateData->NumberOfVlan; Index++) {
               if (Configuration->VlanList[Index] != 0){ 
               if(PrivateData->VlanId[Index] == RemoveRedfishVlanMasterData[OldData].VLANID && 
                       !(CompareMem(&MacAddress, &RemoveRedfishVlanMasterData[OldData].MacAddress, sizeof(EFI_MAC_ADDRESS))))//Mac)
               {
                   Status = VlanConfig->Remove (VlanConfig, PrivateData->VlanId[Index]);
                   if(Status == EFI_SUCCESS){
                       isFound = TRUE;
                       break;
                   }
               }
            }
        }
        if(isFound)
            continue;
        AsciiStrCpy(Masterdata[AftRemCount].ID,RemoveRedfishVlanMasterData[OldData].ID);
        CopyMem(&Masterdata[AftRemCount].MacAddress , &RemoveRedfishVlanMasterData[OldData].MacAddress,sizeof(EFI_MAC_ADDRESS));
        Masterdata[AftRemCount].VLANID = RemoveRedfishVlanMasterData[OldData].VLANID;
        AftRemCount++;
    }
    if(AftRemCount){
        ((REDFISH_VLAN_CONFIG_MASTER *)NVDatatmp)->IDIndex = ((REDFISH_VLAN_CONFIG_MASTER *)NVData)->IDIndex;
        NVDatatmpSize = sizeof(UINT16)+ (sizeof(REDFISH_VLAN_MASTER_DATA)* (AftRemCount));
    }
    else
        NVDatatmpSize = 0;
    Status = gRT->SetVariable(
              L"VlanConfigMaster",
              &gRedfishVlanMasterGuid,
              EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
              NVDatatmpSize,
              NVDatatmp
              );
    if(NVDatatmp != NULL)
        FreePool(NVDatatmp);   
}
#endif
