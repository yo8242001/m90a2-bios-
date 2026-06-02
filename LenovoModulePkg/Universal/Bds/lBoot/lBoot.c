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
// $Header:\Universal\OemExBootOrder\lBoot\lBoot.c   2015/03/24 15:38:35     $
//
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\lBoot\lBoot.c $
//
// 2. 
//
// 1. 2015/03/24 11:00:11 $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: lBoot.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <Token.h>
#include <Efi.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\DevicePath.h>
#include "lBoot.h"

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

/**
    GetVendorDefinedDeviceType

    @param EFI_DEVICE_PATH_PROTOCOL        *DevicePath,
    @param UINTN                           DpLength
    
    @retval UINT8
    
**/
UINT8
GetVendorDefinedDeviceType(
    EFI_DEVICE_PATH_PROTOCOL        *DevicePath,
    UINTN                           DpLength
)
{
    EFI_DEVICE_PATH_PROTOCOL    *DpStart = DevicePath;
    EFI_DEVICE_PATH_PROTOCOL    *Dp = DevicePath;
    
    BOOLEAN     IsFloopyDevice = FALSE;
    BOOLEAN     IsHardDriveDevice = FALSE;
    BOOLEAN     IsCdRomDevice = FALSE;
    BOOLEAN     IsUsbDevice = FALSE;
    BOOLEAN     IsNetworkDevice = FALSE;
    BOOLEAN     IsBEVDevice = FALSE;
    BOOLEAN     IsUnknownDevice = FALSE;
    BOOLEAN     IsNvmeDevice = FALSE;

    while(1)
    {
        if((Dp->Type == MEDIA_DEVICE_PATH) && (Dp->SubType == MEDIA_CDROM_DP)) IsCdRomDevice = TRUE;
        if((Dp->Type == MEDIA_DEVICE_PATH) && (Dp->SubType == MEDIA_HARDDRIVE_DP)) IsHardDriveDevice = TRUE;
        
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_USB_DP)) IsUsbDevice = TRUE;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_IPv4_DP)) IsNetworkDevice = TRUE;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_IPv6_DP)) IsNetworkDevice = TRUE;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_ATAPI_DP)) IsHardDriveDevice = TRUE;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_SATA_DP)) IsHardDriveDevice = TRUE;
        
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_SCSI_DP)) return Removable_lBoot_Device_Type;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_1394_DP)) return Removable_lBoot_Device_Type;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_UART_DP)) return Removable_lBoot_Device_Type;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_SASEX_DP)) return Removable_lBoot_Device_Type;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_ISCSI_DP)) return Removable_lBoot_Device_Type;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_VLAN_DP)) return Removable_lBoot_Device_Type;
        if((Dp->Type == MESSAGING_DEVICE_PATH) && (Dp->SubType == MSG_NVME_DP)) return NVMe_lBoot_Device_Type;

        if((Dp->Type == BBS_DEVICE_PATH) && (Dp->SubType == BBS_BBS_DP)){
            if(((BBS_BBS_DEVICE_PATH *)Dp)->DeviceType == BBS_TYPE_FLOPPY) IsFloopyDevice = TRUE;
            if(((BBS_BBS_DEVICE_PATH *)Dp)->DeviceType == BBS_TYPE_HARDDRIVE) IsHardDriveDevice = TRUE;
            if(((BBS_BBS_DEVICE_PATH *)Dp)->DeviceType == BBS_TYPE_CDROM) IsCdRomDevice = TRUE;
            if(((BBS_BBS_DEVICE_PATH *)Dp)->DeviceType == BBS_TYPE_USB) IsUsbDevice = TRUE;
            if(((BBS_BBS_DEVICE_PATH *)Dp)->DeviceType == BBS_TYPE_EMBEDDED_NETWORK) IsNetworkDevice = TRUE;
            if(((BBS_BBS_DEVICE_PATH *)Dp)->DeviceType == BBS_TYPE_BEV) IsBEVDevice = TRUE;
            if(((BBS_BBS_DEVICE_PATH *)Dp)->DeviceType == BBS_TYPE_UNKNOWN) IsUnknownDevice = TRUE;
        }

        // ??? SdCard ???
        if(((UINT8*)Dp + sizeof(EFI_DEVICE_PATH_PROTOCOL)) > ((UINT8*)DpStart + DpLength)) break;
        Dp = (EFI_DEVICE_PATH_PROTOCOL *)((UINT8 *)Dp + (((Dp)->Length[0]) | ((Dp)->Length[1] << 8)));
    }
    
    if(IsFloopyDevice && !IsHardDriveDevice) return Removable_lBoot_Device_Type;
    if(IsUsbDevice) return Removable_lBoot_Device_Type;
    else{
        if(IsHardDriveDevice) return Fixed_lBoot_Device_Type;
    }
    if(IsCdRomDevice) return Optical_lBoot_Device_Type;
    if(IsNvmeDevice) return NVMe_lBoot_Device_Type;
    
    if(IsNetworkDevice) return Network_lBoot_Device_Type;
    if(IsBEVDevice) return BEV_lBoot_Device_Type;
    
    return Unknown_lBoot_Device_Type;
}

/**
    SetlBootVariable

    @param CHAR16       *sName,
    @param UINT16       BootOrder
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetlBootVariable(
    IN CHAR16       *sName,
    IN UINT16       BootOrder
)
{
    static EFI_DEVICE_PATH_PROTOCOL EndOfDevicePathNode = {
        END_DEVICE_PATH, END_ENTIRE_SUBTYPE, {sizeof(EFI_DEVICE_PATH_PROTOCOL),0}
    };
    
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_GUID        EfiVariableGuid = EFI_GLOBAL_VARIABLE;
    UINTN           OptionSize;
    EFI_LOAD_OPTION *Option=NULL;
    EFI_DEVICE_PATH_PROTOCOL *FilePathList;
    UINTN           FilePathListLength;
    
    CHAR16          BootVarName[15]; //Boot0000
    EFI_GUID        LenovoBootOptionGuid = LENOVO_BOOT_OPTION_GUID;
    UINT8           *lBootVariable = NULL;
    UINTN           CopyLength = 0;
    
    LENOVO_DEVICE_TYPE_DEVICE_PATH  *LemDevTypeDp = NULL;

    Status = GetEfiVariable(
            sName, &EfiVariableGuid, NULL, &OptionSize, (VOID**)&Option
    );
    if(EFI_ERROR(Status)) return Status;
    
    FilePathList = (EFI_DEVICE_PATH_PROTOCOL*)
                            (   //skip the header
                                (UINT8*)(Option+1)
                                //skip the string
                                +(Wcslen((CHAR16*)(Option+1))+1)*sizeof(CHAR16)
                    );
    FilePathListLength = Option->FilePathListLength;
    
    LemDevTypeDp = (LENOVO_DEVICE_TYPE_DEVICE_PATH *)MallocZ(sizeof(LENOVO_DEVICE_TYPE_DEVICE_PATH));
    LemDevTypeDp->Vendor.Header.Type = MESSAGING_DEVICE_PATH;
    LemDevTypeDp->Vendor.Header.SubType = MSG_VENDOR_DP;
    LemDevTypeDp->Vendor.Header.Length[0] = (UINT8)(sizeof(LENOVO_DEVICE_TYPE_DEVICE_PATH));
    LemDevTypeDp->Vendor.Header.Length[1] = (UINT8)((sizeof(LENOVO_DEVICE_TYPE_DEVICE_PATH))>>8);
    LemDevTypeDp->Vendor.Guid = LenovoBootOptionGuid;
    LemDevTypeDp->VendorDefinedData = GetVendorDefinedDeviceType(FilePathList, FilePathListLength);
    
    lBootVariable = MallocZ(OptionSize + sizeof(LENOVO_DEVICE_TYPE_DEVICE_PATH) + sizeof(EFI_DEVICE_PATH_PROTOCOL));
    CopyLength = sizeof(EFI_LOAD_OPTION) + (Wcslen((CHAR16*)(Option+1))+1)*sizeof(CHAR16);
    //copy EFI_LOAD_OPTION + Description
    MemCpy(lBootVariable, (UINT8 *)Option, CopyLength);
    
    //copy LENOVO_DEVICE_TYPE_DEVICE_PATH
    MemCpy(lBootVariable + CopyLength, (UINT8 *)LemDevTypeDp, sizeof(LENOVO_DEVICE_TYPE_DEVICE_PATH));
    CopyLength = CopyLength + sizeof(LENOVO_DEVICE_TYPE_DEVICE_PATH);
    
    //copy EndOfDevicePathNode
    MemCpy(lBootVariable + CopyLength, (UINT8 *)&EndOfDevicePathNode, sizeof(EFI_DEVICE_PATH_PROTOCOL));
    CopyLength = CopyLength + sizeof(EFI_DEVICE_PATH_PROTOCOL);
    
    //copy L"Boot%04X" FilePathList
    MemCpy(lBootVariable + CopyLength, (UINT8 *)(FilePathList), OptionSize - (sizeof(EFI_LOAD_OPTION) + (Wcslen((CHAR16*)(Option+1))+1)*sizeof(CHAR16)));
    
    Swprintf(BootVarName,L"lBoot%04X",BootOrder);
    Status = pRS->SetVariable(
            BootVarName,
            &LenovoBootOptionGuid,
    //This variable attributes doesn¡¯t have NV attribute to save in NV RAM
            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,//|EFI_VARIABLE_NON_VOLATILE
            (OptionSize + sizeof(LENOVO_DEVICE_TYPE_DEVICE_PATH) + sizeof(EFI_DEVICE_PATH_PROTOCOL)),
            lBootVariable
        );
    
    pBS->FreePool(Option);
    pBS->FreePool(lBootVariable);
    return Status;
}

/**
    lBootReadyToBootEvent

    @param EFI_EVENT        Event,
    @param VOID             *Context
    
    @retval VOID
    
**/
VOID lBootReadyToBootEvent(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    EfiVariableGuid = EFI_GLOBAL_VARIABLE;
    
    UINTN       BootOrderSize,i;
    UINT16      *BootOrder = NULL;
    CHAR16      BootVarName[15]; //Boot0000
    
    PERF_START (NULL,"lBoot", NULL, 0);
    
    Status = GetEfiVariable( L"BootOrder",
                    &EfiVariableGuid, NULL, &BootOrderSize, (VOID**)&BootOrder
                );
    if (!EFI_ERROR(Status))
    {
        for(i=0; i< BootOrderSize/sizeof(UINT16); i++){
            Swprintf(BootVarName,L"Boot%04X",BootOrder[i]);
            SetlBootVariable(BootVarName, BootOrder[i]);
        }
    }
    
    if(BootOrder) pBS->FreePool(BootOrder);
    
    PERF_END (NULL,"lBoot", NULL, 0);
    return;
}

/**
    EntryPoint

    @param ImageHandle     Image handle
    @param SystemTable     Pointer to the UEFI System Table.
    
    @retval EFI_STATUS
    
**/
EFI_STATUS lBootEntry(
    IN EFI_HANDLE          ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_EVENT   ReadyToBootEvent;
    
    InitAmiLib(ImageHandle,SystemTable);

    Status = CreateReadyToBootEvent(
                TPL_CALLBACK,
                lBootReadyToBootEvent,
                NULL,
                &ReadyToBootEvent
            );

    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
