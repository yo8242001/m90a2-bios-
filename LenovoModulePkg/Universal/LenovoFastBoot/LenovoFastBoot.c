//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoModulePkg\Universal\LenovoFastBoot\LenovoFastBoot.c $
//
// 1. 2020/07/31
//   Lenovo FastBoot module with common patch code changes ( EIP460138 & EIP516995(EDU), EIP502824 & EIP535086(USBBootable))
//
//******************************************************************************

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <Token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Include/LEMFastBoot.h>
#include <Library/OEMEMLib.h>
#include <Protocol/UsbIo.h>
#include <Protocol/AmiUsbController.h>
#include <Protocol/AmiSmbios.h>
#include <Protocol/Variable.h>
#include <Protocol/FastBootProtocol2.h>
#include <Protocol/RomHoleReplacementProtocol.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <Library/PrintLib.h> //EIP606669 [USI][Lenovo-AIO][M90a-2] Add Fast boot Check Boot Device Type patch code ++
#include <AmiCspLib.h>
#include <FastBoot2.h>
#include <OemExBootOrderCommon.h>
#include <OA2RomHoleData.h>

//----------------------------------------------------------------------
// Define(s)
//----------------------------------------------------------------------
#define USB_CLASS_MASS_STORAGE      8
#define PROTOCOL_BOT                0x50

//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------

UINT16 GetDmiType11Handle()
{
    EFI_STATUS               Status;
    EFI_GUID                 gAmiSmbiosProtocolGuid  = AMI_SMBIOS_PROTOCOL_GUID;
    AMI_SMBIOS_PROTOCOL      *AmiSmbiosProtocol = NULL;
    UINT8                    *StructureFoundPtr = NULL;
    UINT16                   StructureSize = 0;
    UINT16                   Type11Handle = 0;
    
     Status = pBS->LocateProtocol (&gAmiSmbiosProtocolGuid, NULL, &AmiSmbiosProtocol);
     
     if(!EFI_ERROR(Status)){
           Status = AmiSmbiosProtocol->SmbiosUpdateHeader();
           if(!EFI_ERROR(Status)){
               Status = AmiSmbiosProtocol->SmbiosReadStrucByType(11, 1, &StructureFoundPtr, &StructureSize);
               if(!EFI_ERROR(Status)){
                   Type11Handle = ((SMBIOS_STRUCTURE_HEADER *)StructureFoundPtr)->Handle;
               }
           }
     }
     
     if(StructureFoundPtr) 
         pBS->FreePool(StructureFoundPtr);
       
     return Type11Handle;
}

EFI_STATUS CheckIsLEMEDU()
{
    EFI_STATUS              Status;
    CHAR8                   *OSString5[] = {"INVALID","onekeyrecovery"};
    EFI_GUID                gEfiSmbiosNvramGuid = {0x4b3082a3, 0x80c6, 0x4d7e, { 0x9c, 0xd0, 0x58, 0x39, 0x17, 0x26, 0x5d, 0xf1 }};
    UINTN                   Size = 100;   
    CHAR16                  Type11VariableName[20];
    CHAR16                  Type11VariableName2[20];
    CHAR8                   License[100];
    UINT16                  Type11Handle = 0;
    UINT8                   i;
    BOOLEAN                 LicenseEqu = FALSE;
    
    Type11Handle = GetDmiType11Handle();
    
    if (Type11Handle){
        Swprintf(Type11VariableName, L"DmiVar0b%04x0400", Type11Handle);
        Swprintf(Type11VariableName2, L"DmiVar0B%04x0400", Type11Handle);
    }else{
        ///
        /// Keep fast boot enable if no smbios Type 11.
        ///
        return EFI_SUCCESS;
    }

    Status = pRS->GetVariable(Type11VariableName, &gEfiSmbiosNvramGuid, NULL, &Size, &License);

    if(Status == EFI_NOT_FOUND){
        ///
        /// never flash EDU license.
        ///
        Status = pRS->GetVariable(Type11VariableName2, &gEfiSmbiosNvramGuid, NULL, &Size, &License);
        if(Status == EFI_NOT_FOUND){
            return EFI_SUCCESS;
        }
    }

    if(!EFI_ERROR(Status)){
        for(i=0; i<(sizeof(OSString5)/sizeof(CHAR8*)); i++){
            if(Strcmp(License,OSString5[i]) == 0){
                //LVIF_DEBUG((DEBUG_INFO, "License is 'INVALID' or 'onekeyrecovery'\n"));
                LicenseEqu = TRUE;
            }           
        }
		
        if(LicenseEqu)
        {
            return EFI_SUCCESS;
        }else
        {
            return EFI_UNSUPPORTED;
        }
    }
    ///
    /// Had flash EDU license, and the License equal "INVALID".
    ///
    return EFI_SUCCESS; 
}

/**
 * Check First Boot Device.
 * 
 * @retval EFI_SUCCESS            Boot option check pass.   
 * @retval EFI_UNSUPPORTED        Boot option changed and device path is not the same.       
 */

EFI_STATUS 
EFIAPI 
FastbootCheckFirstBootDevice()
{
    EFI_STATUS                Status;
    UINTN                     VarSize = 0;
    EFI_GUID                  pSetupGuid = SETUP_GUID;
    SETUP_DATA                SetupData = {0};
    UINT32                    Attributes = 0;
//EIP606669 [USI][Lenovo-AIO][M90a-2] Add Fast boot Check Boot Device Type patch code >>++
    UINT16                   *BootOrder = NULL;
    UINTN                     BootOrderSize = 0;
    EFI_LOAD_OPTION           *BootOption = NULL;
    UINTN                     BootOptionSize = 0; 
    CHAR16                    BootOptionName[BOOT_OPTION_NAME_MAX];
    EFI_DEVICE_PATH_PROTOCOL  *Dp = NULL;
    CHAR16                    *Description = NULL;
//EIP606669 [USI][Lenovo-AIO][M90a-2] Add Fast boot Check Boot Device Type patch code <<++
    
    VarSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable(L"Setup", &pSetupGuid, &Attributes, &VarSize, &SetupData);

    if(!EFI_ERROR(Status)){
        if(SetupData.FirstBootDevice != EX_BOOT_ORDER_OPTION){
            return EFI_UNSUPPORTED;
        }
    }
    
//EIP606669 [USI][Lenovo-AIO][M90a-2] Add Fast boot Check Boot Device Type patch code >>++
    BootOrderSize = 0;
    Status = GetEfiVariable(L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrderSize, (VOID**)&BootOrder);
    if (EFI_ERROR(Status)){
        DEBUG((DEBUG_INFO, "Get BootOrder: %r\n", Status));
        return EFI_SUCCESS;  
    }
    
    UnicodeSPrint (BootOptionName, sizeof(BootOptionName), L"Boot%04X", BootOrder[0]);
    
    Status = GetEfiVariable(BootOptionName, &gEfiGlobalVariableGuid, NULL, &BootOptionSize, (VOID**)&BootOption);       
    if (EFI_ERROR(Status)) {
        return EFI_UNSUPPORTED;
    }
    
    Description = (CHAR16 *)(BootOption + 1);
    Dp = (EFI_DEVICE_PATH_PROTOCOL *)((UINT8*)Description + (Wcslen(Description) + 1) * sizeof(CHAR16));
    
    if (Dp->Type == MEDIA_DEVICE_PATH && Dp->SubType == MEDIA_HARDDRIVE_DP) {
        return EFI_SUCCESS;
    }else{
        return EFI_UNSUPPORTED;
    }
//EIP606669 [USI][Lenovo-AIO][M90a-2] Add Fast boot Check Boot Device Type patch code <<++
    
    return EFI_SUCCESS;

}

//EIP606669 [USI][Lenovo-AIO][M90a-2] Add Fast boot Check Boot Device Type patch code >>++
/**
 * Check first boot device type.
 * 
 * @retval EFI_SUCCESS            Boot option Type check pass.   
 * @retval EFI_UNSUPPORTED        First boot device type is not SATA/PCIE/VMD.       
 */
EFI_STATUS 
EFIAPI 
FastbootCheckBootDeviceType()
{
    EFI_STATUS                Status;
    BOOT_ORDER_ITEM           *CurrentBootOrderItem = NULL;
    UINTN                     CurrentBootOrderItemSize=0;  
    
    Status = GetEfiVariable(ExPrimaryBootOrderVarName, &gExBootManagerGuid, NULL, &CurrentBootOrderItemSize, &CurrentBootOrderItem );
    if (EFI_ERROR (Status) || (CurrentBootOrderItemSize == 0) || (CurrentBootOrderItem == NULL)) {
        return EFI_SUCCESS;
    }
    
    if(CurrentBootOrderItem[0].Type < OEM_SATA_PORT0) return EFI_UNSUPPORTED;
    
    return EFI_SUCCESS;
}
//EIP606669 [USI][Lenovo-AIO][M90a-2] Add Fast boot Check Boot Device Type patch code <<++

//Boot to USB when USB higher priority than harddisk
/**
 * Check USB bootable or not.
 * 
 * @retval EFI_SUCCESS            Boot option check pass.   
 * @retval EFI_UNSUPPORTED        Boot option changed and device path is not the same.       
 */

EFI_STATUS 
EFIAPI 
FastbootCheckUSBBootable()
{
    EFI_STATUS                Status;
    BOOT_ORDER_ITEM           *BootOrderItem = NULL;
    UINTN                     BootOrderItemSize=0;
    UINTN                     BootOrderUSBHDDIndex, BootOrderUSBCDROMIndex = 0;
    UINTN                     BootOrderCurIndex = 0xFF;
    UINTN                     NumberOfHandles;
    EFI_HANDLE                *HandleBuffer;
    EFI_USB_IO_PROTOCOL       *UsbIo;
    EFI_USB_DEVICE_DESCRIPTOR DevDesc;
    EFI_USB_INTERFACE_DESCRIPTOR  IfDesc;
    UINTN                     Index;
    BOOLEAN                   IsUSBMASS = FALSE;
    EFI_BLOCK_IO_PROTOCOL     *BlkIo;
    USB_MASS_DEV              *MassDev;
    DEV_INFO                  *DevInfo;
    EFI_GUID                  gFastBootVariableGuid = FAST_BOOT_VARIABLE_GUID;
    EFI_GUID                  FastBootPolicyGuid = FAST_BOOT_POLICY_PROTOCOL2_GUID;
    FAST_BOOT_POLICY2         *gFastBootPolicy;
    
    Status = GetEfiVariable(L"LEMFastBootOrder", &gFastBootVariableGuid, NULL, &BootOrderItemSize, &BootOrderItem);
    if (EFI_ERROR (Status) || (BootOrderItemSize == 0) || (BootOrderItem == NULL)) {
        return EFI_SUCCESS;
    }

    Status = gBS->LocateProtocol(&FastBootPolicyGuid, NULL, (VOID**)&gFastBootPolicy);
    for (Index=0; Index<BootOrderItemSize / sizeof(BOOT_ORDER_ITEM); Index++) {
        if (OEM_USB_HDD == BootOrderItem[Index].Type){
            BootOrderUSBHDDIndex = Index;
        }
        if (OEM_USB_CDROM == BootOrderItem[Index].Type){
            BootOrderUSBCDROMIndex = Index;
        }
        if (gFastBootPolicy->BootOptionNumber == BootOrderItem[Index].Option){
            BootOrderCurIndex = Index;
        }
    }
    if (BootOrderCurIndex == 0xFF){
        DEBUG((DEBUG_ERROR, "[LVIF-FastBoot]: BootOrderCurIndex get fail.\n"));
        return EFI_UNSUPPORTED;
    }
    if ((BootOrderUSBHDDIndex >= BootOrderCurIndex) && (BootOrderUSBCDROMIndex >= BootOrderCurIndex)){
        return EFI_SUCCESS;
    }
    
    NumberOfHandles = 0;
    HandleBuffer = NULL;
    Status = gBS->LocateHandleBuffer(ByProtocol, &gEfiBlockIoProtocolGuid, 
                    NULL, &NumberOfHandles, &HandleBuffer);
    if (EFI_ERROR (Status) || (NumberOfHandles == 0) || (HandleBuffer == NULL)) {
        return EFI_SUCCESS;
    }
    for (Index = 0; Index < NumberOfHandles; Index++) {
        //
        // Get the Usb IO interface.
        //
        Status = gBS->HandleProtocol(
                HandleBuffer[Index],
                &gEfiUsbIoProtocolGuid,
                (VOID **) &UsbIo
                );
        if (EFI_ERROR (Status)) {
            continue;
        }
        
        Status = UsbIo->UsbGetDeviceDescriptor (UsbIo, &DevDesc);
        if (DevDesc.DeviceClass == 0) {
            //
            // If Class in Device Descriptor is set to 0, use the Class, SubClass and
            // Protocol in Interface Descriptor instead.
            //
            Status = UsbIo->UsbGetInterfaceDescriptor (UsbIo, &IfDesc);
            if (!EFI_ERROR (Status) && (IfDesc.InterfaceClass == USB_CLASS_MASS_STORAGE) && (IfDesc.InterfaceProtocol == PROTOCOL_BOT)) {
                IsUSBMASS = TRUE;
 //               return EFI_UNSUPPORTED;
            }
          }else if(DevDesc.DeviceClass == USB_CLASS_MASS_STORAGE){
              IsUSBMASS = TRUE;
//            return EFI_UNSUPPORTED;
        }

        DEBUG((DEBUG_ERROR, "[LVIF-FastBoot]:USB IsUSBMASS=%d.\n", IsUSBMASS));
        if(IsUSBMASS){
            Status = gBS->HandleProtocol(HandleBuffer[Index], 
                    &gEfiBlockIoProtocolGuid, (VOID**)&BlkIo);
            if (EFI_ERROR(Status)) {
                DEBUG((DEBUG_ERROR, "[LVIF-FastBoot]:gEfiBlockIoProtocolGuid=%s.\n", Status));
                IsUSBMASS = FALSE;
                continue;
            }
            MassDev = USB_MASS_DEV_FROM_THIS(BlkIo, BlockIoProtocol);
            DevInfo = (DEV_INFO*)MassDev->DevInfo;
            DEBUG((DEBUG_INFO, "[LVIF-FastBoot]:bPhyDevType=%d.\n", DevInfo->PhyDevType));
            if (((DevInfo->PhyDevType == USB_MASS_DEV_CDROM) && (BootOrderUSBCDROMIndex < BootOrderCurIndex)) ||
                    ((DevInfo->PhyDevType != USB_MASS_DEV_CDROM) && (BootOrderUSBHDDIndex < BootOrderCurIndex)))
                return EFI_UNSUPPORTED;
            else {
                IsUSBMASS = FALSE;
                continue;
            }
        }
    }
    return EFI_SUCCESS;
}

/**
 * FastBoot ReadyToBoot callback.
 *    
 * @param[in]   Event          The Event that is being processed.
 * @param[in]   Context        The Event Context.
 *
 */

VOID 
EFIAPI 
LEMFastBootReadyToBootNotify(
    IN EFI_EVENT Event, 
    IN VOID *Context
)
{
    EFI_STATUS                  Status;
    BOOT_ORDER_ITEM             *BootOrderItem = NULL;
    UINTN                       BootOrderItemSize = 0;
    EFI_GUID                    FastBootPolicyGuid = FAST_BOOT_POLICY_PROTOCOL2_GUID;
    FAST_BOOT_POLICY2           *gFastBootPolicy;
    EFI_GUID                    gFastBootVariableGuid = FAST_BOOT_VARIABLE_GUID;
    
    DEBUG ((DEBUG_INFO,"[LVIF-FastBoot]:%a Enter\n", __FUNCTION__));
    Status = gBS->LocateProtocol(&FastBootPolicyGuid, NULL, (VOID**)&gFastBootPolicy);
    if(gFastBootPolicy->InFastBootPath == FALSE){
        Status = GetEfiVariable(ExPrimaryBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize, &BootOrderItem );
        if (!EFI_ERROR (Status)) {
            gRT->SetVariable(L"LEMFastBootOrder",
                    &gFastBootVariableGuid,
                    EFI_VARIABLE_NON_VOLATILE |
                    EFI_VARIABLE_BOOTSERVICE_ACCESS |
                    EFI_VARIABLE_RUNTIME_ACCESS,
                    BootOrderItemSize,
                    (VOID *)BootOrderItem);
        }
    } 
}

/**
 * LenovoFastBoot runtime callback entry point.
 *    
 * @param[in]   ImageHandle               The firmware allocated handle for the EFI image. 
 * @param[in]   SystemTable               A pointer to the EFI System Table.
 *
 * @retval EFI_SUCCESS                    The entry point is executed successfully.
 */

EFI_STATUS
EFIAPI
LenovoFastBootConstructor (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS          Status;
    EFI_EVENT           Event;
    
    InitAmiLib(ImageHandle, SystemTable);
    DEBUG ((DEBUG_INFO, "[LVIF-FastBoot]::%a Enter\n", __FUNCTION__));
    
    Status = CreateReadyToBootEvent(TPL_CALLBACK,
            LEMFastBootReadyToBootNotify,
            NULL,
            &Event);
    return EFI_SUCCESS;
}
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
