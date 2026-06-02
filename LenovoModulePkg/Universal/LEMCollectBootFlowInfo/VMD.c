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
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\VMD.c   2016/08/23 10:08:16  $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: VMD.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <BootOptions.h>
#include <Protocol/DevicePath.h>
#include <GenericVar.h>
#include <CollectBootInfo.h>
#include <Protocol/CollectBootInfoProtocol.h>
#include "LEMCollectBootFlowInfo.h"
#include "VmdVrocVolumeInfo.h"
#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
#include <Library\PrintLib.h>
#endif


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
EFI_DEVICE_PATH_PROTOCOL* _DiscoverPartition2(EFI_DEVICE_PATH_PROTOCOL *DevicePath);
 
/**
    Procedure:    GetVMDVolumeName
    Description:   
    
    @param  BOOT_OPTION *BootOption,
    @param[in][out] LEM_BOOT_DEVICE_INFO_STRUCT *TempNode
    
    @retval   
**/
VOID
GetVMDVolumeName(
    IN BOOT_OPTION *BootOption,
    IN OUT LEM_BOOT_DEVICE_INFO_STRUCT *TempNode
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_DEVICE_PATH_PROTOCOL        *TmpDevicePath, *VrocVolumeDp;
    VROC_VOLUME_INFO_PROTOCOL       *gVrocVolumeInfoProtocol = NULL;
    EFI_GUID gEfiVROCVolumeInfoProtocolGuid =  EFI_VROC_VOLUME_INFO_PROTOCOL_GUID;
    EFI_HANDLE                      VrocVolumeHandle = NULL;
    CHAR16                          *VMDVolumeName = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[VMD] GetVMDVolumeName entry \n")) ;
    
    VrocVolumeDp = BootOption->FilePathList;
    if (VrocVolumeDp->Type == MEDIA_DEVICE_PATH && VrocVolumeDp->SubType == MEDIA_HARDDRIVE_DP)
        VrocVolumeDp = _DiscoverPartition2(VrocVolumeDp);
    
    while(TRUE){
        Status = pBS->LocateDevicePath(&gEfiVROCVolumeInfoProtocolGuid, &VrocVolumeDp, &VrocVolumeHandle);
        if(!EFI_ERROR(Status)) break;
        
        TmpDevicePath = VrocVolumeDp;
        VrocVolumeDp = DPCut(TmpDevicePath);
        if (VrocVolumeDp == NULL){
            VrocVolumeHandle = NULL;
            break;
        }
    }
    if(VrocVolumeHandle == NULL){
        LEM_DEBUG (( DEBUG_VERBOSE, "  VrocVolumeHandle NULL \n")) ;
        return;
    }
    
    Status = pBS->HandleProtocol(VrocVolumeHandle, &gEfiVROCVolumeInfoProtocolGuid, &gVrocVolumeInfoProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "  Handle gEfiVROCVolumeInfoProtocolGuid %r \n",Status)) ;
    
    if(!TempNode->DriverName){
        Status = pBS->AllocatePool(EfiBootServicesData, 100, &TempNode->DriverName);
        if(EFI_ERROR(Status)) return;
        pBS->SetMem(TempNode->DriverName, 100, 0);
    }
    
    Status = pBS->AllocatePool(EfiBootServicesData, 0x100, &VMDVolumeName);
    if(EFI_ERROR(Status)) return;
    pBS->SetMem(VMDVolumeName, 0x100, 0);
    Swprintf(VMDVolumeName, L"%s %s (%s)",
        gVrocVolumeInfoProtocol->VendorID,
        gVrocVolumeInfoProtocol->ProductID,
        gVrocVolumeInfoProtocol->VolumeName);
    
    pBS->CopyMem(TempNode->DriverName, VMDVolumeName, Wcslen(VMDVolumeName) * sizeof(CHAR16));
    
    return;
}

#if defined LEM_VMDRaid_SUPPORT && LEM_VMDRaid_SUPPORT == 1
/*
HddType
0 - Non HDD
1 - Sata Raid
2 - VMD Raid
 */
EFI_STATUS
GetRaidHddInfo
(
    UINT16  BootOptionNumber,
    UINT8   *HddType
)
{
    CHAR16      BootOptionName[9];
    EFI_STATUS  Status;
    UINT32      Attributes;
    UINTN       VarSize = 0;
    UINT8*      Data;
    EFI_DEVICE_PATH_PROTOCOL*      DevPath, *TempDevicePath;
    BOOLEAN     VmdPciDpFound = FALSE;
    PCI_DEVICE_PATH     *PciDp = NULL;
    
    
    UnicodeSPrint (BootOptionName, sizeof (BootOptionName), L"Boot%04x", BootOptionNumber);
    Status = pRS->GetVariable(BootOptionName, &gEfiGlobalVariableGuid, &Attributes, &VarSize, NULL);
    if(Status != EFI_BUFFER_TOO_SMALL)
    {
        *HddType = 0;
        return  EFI_UNSUPPORTED;
    }
    Status = pBS->AllocatePool (EfiBootServicesData, VarSize, (VOID **) &Data);
    if(EFI_ERROR(Status))
    {
        *HddType = 0;
        return  EFI_UNSUPPORTED;
    }
    Status = pRS->GetVariable(BootOptionName, &gEfiGlobalVariableGuid, &Attributes, &VarSize, (VOID*)Data);

    (UINTN)DevPath = (UINTN)(((UINTN)Data) + sizeof(UINT32) + sizeof(UINT16)); // Length and Attribute
    (UINTN)DevPath += (UINTN)((StrLen((CHAR16*)DevPath) + 1) * sizeof(CHAR16));
    TempDevicePath = DevPath;
    
    if((DevPath->Type == MEDIA_DEVICE_PATH) &&
       (DevPath->SubType == MEDIA_HARDDRIVE_DP))
    {
        UINTN                       HandleCount;
        UINTN                       i;
        EFI_HANDLE                  *Handles;
        
        Status = pBS->LocateHandleBuffer(ByProtocol, &gEfiDevicePathProtocolGuid, NULL, &HandleCount, &Handles);
        if(EFI_ERROR(Status) || !HandleCount)
        {
            *HddType = 0;
            return EFI_UNSUPPORTED;
        }

        for(i = 0 ; i < HandleCount ; i++)
        {
            Status = pBS->HandleProtocol (Handles[i], &gEfiDevicePathProtocolGuid, (VOID **)&DevPath);
            VmdPciDpFound = FALSE;
            while (!IsDevicePathEndType (DevPath)) 
            {
                //LEM_DEBUG (( DEBUG_VERBOSE, "GetRaidHddInfo 001 DevPath->Type = %x DevPath->SubType = %x \n",DevPath->Type,DevPath->SubType));
                
                // After Observing, VMD Raid Device doesn't have PCI HW device path
                if((DevPath->Type == HARDWARE_DEVICE_PATH) &&
                   (DevPath->SubType == HW_PCI_DP))
                {
                    PciDp = (PCI_DEVICE_PATH *)DevPath;
                    if( (PciDp->Device == VOLUME_MANAGEMENT_DEVICE_DEV) && (PciDp->Function == VOLUME_MANAGEMENT_DEVICE_FUN) )
                        VmdPciDpFound = TRUE;
                }

                if((DevPath->Type == MEDIA_DEVICE_PATH) &&
                   (DevPath->SubType == MEDIA_HARDDRIVE_DP))
                {
                    if(!MemCmp(DevPath, TempDevicePath, DevicePathNodeLength(DevPath)))
                    {
                        LEM_DEBUG (( DEBUG_VERBOSE, "  001 Match Boot%04x , VmdPciDpFound %x \n",BootOptionNumber, VmdPciDpFound));
                        if(VmdPciDpFound)
                            *HddType = 2;
                        else
                            *HddType = 1;
                        
                        pBS->FreePool(Data);
                        
                        return EFI_SUCCESS;
                    }

                }
              DevPath = NextDevicePathNode (DevPath);
            }
        }
    }
    
    while (!IsDevicePathEndType (DevPath)) 
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "GetRaidHddInfo 002 DevPath->Type = %x DevPath->SubType = %x \n",DevPath->Type,DevPath->SubType));
        
        // After Observing, VMD Raid Device doesn't have PCI HW device path
        if((DevPath->Type == HARDWARE_DEVICE_PATH) &&
           (DevPath->SubType == HW_PCI_DP))
        {
            PciDp = (PCI_DEVICE_PATH *)DevPath;
            if( (PciDp->Device == VOLUME_MANAGEMENT_DEVICE_DEV) && (PciDp->Function == VOLUME_MANAGEMENT_DEVICE_FUN) )
                VmdPciDpFound = TRUE;
        }
        
        if((DevPath->Type == MEDIA_DEVICE_PATH) &&
           (DevPath->SubType == MEDIA_HARDDRIVE_DP))
        {
            if(VmdPciDpFound)
                *HddType = 2;
            else
                *HddType = 1;
            
            pBS->FreePool(Data);
            
            return EFI_SUCCESS;
        }
      DevPath = NextDevicePathNode (DevPath);
    }
    pBS->FreePool(Data);

    *HddType = 0;
    return EFI_UNSUPPORTED;
}
#endif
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
