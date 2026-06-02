//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbCspDxeLib.c
    This file contains code for Sorth Bridge platform
    initialization in the Library stage

**/
#include <Token.h>
#include <BootOptions.h>
#include <Library/PrintLib.h>

//
// GUID Definition(s)
//
extern EFI_HANDLE GetPhysicalBlockIoHandle(EFI_HANDLE BlockIoHandle);
extern UINTN DevicePathToNameString(EFI_DEVICE_PATH_PROTOCOL *DevicePath, CHAR16 *Name, UINTN NameSize);
extern UINTN RemoveTrailingSpaces(CHAR16 *Name, UINTN NumberOfCharacters);
extern EFI_DEVICE_PATH_PROTOCOL* GetFirstDevicePathNodeOfType(EFI_DEVICE_PATH_PROTOCOL *Dp, UINT8 Type);

/**
 * Return the handle of the device for this child handle
 *
 * @param[in] Handle The child handle
 * @param[out] IpType The IP type (IP4/IP6) that this handle corresponds to.
 * @param[out] Uri TRUE if this an URI device path.
 *
 * @return EFI_HANDLE the handle of the Wifi controller itself.
 */
EFI_HANDLE GetPhysicalWifiCardHandle(EFI_HANDLE Handle, UINT8 *IpType, BOOLEAN *Uri) {
    EFI_LOAD_FILE_PROTOCOL *LoadFile;
    EFI_DEVICE_PATH_PROTOCOL *DevicePath, *Dp, *TmpDevicePath, *TmpDp, *MsgDp;
    EFI_STATUS Status;
    EFI_HANDLE NewHandle;

    Status = pBS->HandleProtocol(
        Handle, &gEfiLoadFileProtocolGuid, (VOID**)&LoadFile
    );
    if (EFI_ERROR(Status)) return Handle;

    Status = pBS->HandleProtocol(
        Handle, &gEfiDevicePathProtocolGuid, (VOID**)&DevicePath
    );
    if (EFI_ERROR(Status)) return Handle;
    MsgDp = DevicePath;
    do{
        MsgDp = GetFirstDevicePathNodeOfType(MsgDp, MESSAGING_DEVICE_PATH);
        if (MsgDp == NULL) return Handle;
        if (MsgDp->SubType == MSG_WIFI_DP) break;
        MsgDp=NEXT_NODE(MsgDp);
    }while(TRUE); 
    
    MsgDp=NEXT_NODE(MsgDp);
    if (isEndNode(MsgDp)) return Handle;
    TmpDevicePath = TmpDp = DPCopy(DevicePath);
    Dp = (EFI_DEVICE_PATH_PROTOCOL*)((UINT8*)MsgDp - (UINT8*)DevicePath + (UINT8*)TmpDp);
    Dp->Type = END_DEVICE_PATH;
    Dp->SubType = END_ENTIRE_SUBTYPE;
    SET_NODE_LENGTH(Dp,sizeof(*Dp));
    Status = pBS->LocateDevicePath(&gEfiDevicePathProtocolGuid, &TmpDp, &NewHandle);
    pBS->FreePool(TmpDevicePath);
    if (EFI_ERROR(Status) || TmpDp!=Dp) return Handle;
    Handle = NewHandle;
    if (IpType != NULL) *IpType = 0;
    if (Uri != NULL) *Uri = FALSE;
    
    do{
        MsgDp = GetFirstDevicePathNodeOfType(MsgDp, MESSAGING_DEVICE_PATH);
        if (MsgDp == NULL) return Handle;
        switch (MsgDp->SubType){
            case MSG_IPv4_DP: case MSG_IPv6_DP:
                if (IpType != NULL) *IpType = MsgDp->SubType;
                break;
            case MSG_URI_DP:
                if (Uri != NULL) *Uri = TRUE;
                break;
            default:
                break;
        }
        MsgDp=NEXT_NODE(MsgDp);
    }while(TRUE);

    return Handle;
}

/**
 * Create a string description for the Wifi boot option.
 *
 * @param Option The Boot option to create the string description
 * @param Name The buffer to fill with the description string
 * @param NameSize The size of the buffer for the description string
 *
 * @retval Number of Unicode characters printed into the Name buffer excluding the terminating zero.
 */
UINTN ConstructWifiBootOptionNameByHandle(
    BOOT_OPTION *Option, CHAR16 *Name, UINTN NameSize
){
    EFI_HANDLE               Handle;
    EFI_HANDLE               OldHandle;
    CHAR16                   ControllerName[1024];
    CHAR16                   *Prefix;
    CHAR16                   *Prefix2;
    EFI_DEVICE_PATH_PROTOCOL *DevicePath;        
    UINTN                    NumberOfCharacters;
    UINT8                    IpType;
    BOOLEAN                  HttpBoot;

    if (Option->DeviceHandle == INVALID_HANDLE) return 0;

    Handle = GetPhysicalBlockIoHandle(Option->DeviceHandle);
    if (Handle != Option->DeviceHandle) return 0;

    OldHandle = Handle;         
    Handle = GetPhysicalWifiCardHandle(Option->DeviceHandle,&IpType,&HttpBoot);
    
    if (Handle == OldHandle) {
        return 0;
    }
           
    if (IpType == MSG_IPv4_DP) {
        Prefix = L"IPv4 ";
    } else if (IpType == MSG_IPv6_DP) {
        Prefix = L"IPv6 ";
    }
              
    if (HttpBoot) {
      Prefix2 = L"HTTP ";
    } else {
      Prefix2 = L"PXE ";
    }

    pBS->HandleProtocol(Option->DeviceHandle, &gEfiDevicePathProtocolGuid, (VOID**)&DevicePath);
    //DEBUG((DEBUG_INFO, "WiFi: Device Path = %S\n", ConvertDevicePathToText(DevicePath, 1, 1)));            
    
    if (!DevicePathToNameString(DevicePath, ControllerName, NameSize)) return 0;

    NumberOfCharacters = UnicodeSPrint(Name, NameSize, L"%s%s%s", Prefix2, Prefix, ControllerName);
    return RemoveTrailingSpaces(Name, NumberOfCharacters);
}
