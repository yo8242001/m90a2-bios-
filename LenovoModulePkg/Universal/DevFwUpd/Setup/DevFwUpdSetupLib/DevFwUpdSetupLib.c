//*****************************************************************************
//*****************************************************************************
//**                                                                         **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd  **
//**                                                                         **
//**                           All Rights Reserved.                          **
//**                                                                         **
//**  Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                          **
//**                                                                         **
//**                         Phone (86)-512-57360204                         **
//**                                                                         **
//*****************************************************************************

/** @file
  Update the device firmware in setup page.
**/

#include <Uefi.h>
#include <Protocol/HiiConfigAccess.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/AmiReflashProtocol.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/FileExplorerLib.h>
#include <Library/DevicePathLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PrintLib.h>
#include <Library/LnvCapsuleUpdateLib.h>
#include <Token.h>
#include <Setup.h>

typedef struct _LNV_DEV_FW_UPD_SETUP_PROTOCOL {
    EFI_STATUS (*DevFwUpdSetup) (EFI_HANDLE*, EFI_CAPSULE_HEADER*) ;
} LNV_DEV_FW_UPD_SETUP_PROTOCOL ;

LNV_DEV_FW_UPD_SETUP_PROTOCOL *LnvDevFwUpdSetupProto ;
EFI_GUID LnvDevFwUpdSetupProtocolGuid =
            {0X1A775604, 0XDD95, 0X42B8, 0XB0, 0X97, 0X72, 0XB0, 0XDE, 0XDA, 0X94, 0X89} ;

/**
  Invoked by setup page, will update device firmware.
**/
VOID
DevFwUpdSetupFmpCallback(
    EFI_HII_HANDLE  HiiHandle ,
    UINT16          Class ,
    UINT16          SubClass ,
    UINT16          Key
)
{
    EFI_STATUS                      Status ;
    EFI_DEVICE_PATH_PROTOCOL        *File ;
    EFI_HANDLE                      FileHandle ;
    FILEPATH_DEVICE_PATH            *FilePath ;
    EFI_BROWSER_ACTION              Action ;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *SimpleFileSystem ;
    EFI_FILE_PROTOCOL               *Root , *FilePathHandle ;
    UINT8                           *FileBuffer = NULL ;
    UINTN                           FileBufferSize = 0 ;
    EFI_GUID                        DevTypeGuid = {0} ;
    UINTN                           TotalStrLen = 0 ;
    UINT16                          DevTypeIndex = 0 ;
    EFI_GUID                        *DevTypeArray = NULL ;
    CHAR16                          *UserInteractiveString = NULL;
    UINTN                           CurrentPosition = 0 ;
    EFI_INPUT_KEY                   EfiKey ;
    EFI_HANDLE                      SetupReflashHandle = NULL ;
    EFI_REFLASH_PROTOCOL            *AmiReflash ;

    Action = GetCallbackParameters()->Action ;
    if ( !( EFI_BROWSER_ACTION_CHANGING == Action ||
                EFI_BROWSER_ACTION_CHANGED == Action ) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] Current Action is %d\n" ,
                    Action )) ;
        return ;
    }
    else if ( Key != DEV_FW_UPD_SETUP_KEY )
        return ;

    Status = gBS->LocateProtocol ( &LnvDevFwUpdSetupProtocolGuid , NULL ,
                    &LnvDevFwUpdSetupProto ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Locate DevFwUpdSetup protocol %r\n" ,
                    Status )) ;
        return ;
    }

    Status = ChooseFile ( NULL , L".bin" , NULL , &File ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "[LDEVFWUPD] Error: Chosen file return %r\n" ,
                    Status )) ;
        return ;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] Chosen %s\n" ,
                    ConvertDevicePathToText(File, FALSE, FALSE) )) ;
    }

    FilePath = (FILEPATH_DEVICE_PATH*)File ;
    while ( !IsDevicePathEnd(FilePath) )
    {
        if ( DevicePathType(FilePath) == MEDIA_DEVICE_PATH &&
                DevicePathSubType(FilePath) == MEDIA_FILEPATH_DP )
            break ;
        FilePath = (FILEPATH_DEVICE_PATH*)NextDevicePathNode(FilePath) ;
    }
    if ( IsDevicePathEnd(FilePath) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                "[LDEVFWUPD] Error: Haven't file device path\n" )) ;
        return ;
    }

    Status = gBS->LocateDevicePath ( &gEfiSimpleFileSystemProtocolGuid ,
                    &File ,
                    &FileHandle ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Locate SimpleFileSystem %r\n" ,
                    Status )) ;
        return ;
    }

    Status = gBS->HandleProtocol ( FileHandle ,
                    &gEfiSimpleFileSystemProtocolGuid ,
                    &SimpleFileSystem ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Handle SimpleFileSystem return %r\n" ,
                    Status )) ;
        return ;
    }
    Status = SimpleFileSystem->OpenVolume ( SimpleFileSystem , &Root ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Open volume return %r\n" ,
                    Status )) ;
        return ;
    }

    Status = Root->Open (
                    Root ,
                    &FilePathHandle ,
                    FilePath->PathName ,
                    EFI_FILE_MODE_READ ,
                    0 ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Open file return %r\n" , Status )) ;
        return ;
    }

    Status = FilePathHandle->SetPosition ( FilePathHandle , -1 ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: SetFilePosition return %r\n" ,
                    Status )) ;
    }
    Status = FilePathHandle->GetPosition ( FilePathHandle , &FileBufferSize ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: GetFilePosition return %r\n" ,
                    Status )) ;
    }
    Status = FilePathHandle->SetPosition ( FilePathHandle , 0 ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: SetFilePosition return %r\n" ,
                    Status )) ;
    }
    FileBuffer = AllocatePages (
                    EFI_SIZE_TO_PAGES (
                        FileBufferSize + sizeof(EFI_CAPSULE_HEADER) ) ) ;
    if ( FileBuffer == NULL )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Haven't enough buffer for file\n" )) ;
        return ;
    }
    Status = FilePathHandle->Read ( FilePathHandle ,
                &FileBufferSize ,
                FileBuffer+sizeof(EFI_CAPSULE_HEADER) ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Read file return %r\n" , Status )) ;
        return ;
    }

    ((EFI_CAPSULE_HEADER*)FileBuffer)->CapsuleImageSize =
                                        (UINT32)FileBufferSize+sizeof(EFI_CAPSULE_HEADER) ;
    ((EFI_CAPSULE_HEADER*)FileBuffer)->HeaderSize =
                                        sizeof(EFI_CAPSULE_HEADER) ;
    LEM_DEBUG (( DEBUG_ERROR , "[LDEVFWUPD] Prepare User Interactive , FileBuffer = %p\n" , FileBuffer )) ;
    while ( (LnvNextDevInList(&DevTypeGuid) != EFI_OUT_OF_RESOURCES) )
    {
        UINTN VaList[] = { DevTypeIndex , (UINTN)&DevTypeGuid } ;
        TotalStrLen += SPrintLengthAsciiFormat ( "DevType#%d %g\n" , (VA_LIST)VaList ) ;
        ++DevTypeIndex ;
    }
    TotalStrLen += SPrintLengthAsciiFormat (
                        "Select DevType index to flash device\n" ,
                        NULL ) ;
    UserInteractiveString = AllocateZeroPool ( (TotalStrLen+1)*sizeof(CHAR16) ) ;
    if ( UserInteractiveString == NULL )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Haven't enough buffer for file\n" )) ;
        return ;
    }
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LDEVFWUPD] UserInteractiveString unicode length = %d\n" ,
                TotalStrLen )) ;
    DevTypeArray = AllocateZeroPool ( DevTypeIndex*sizeof(EFI_GUID) ) ;
    if ( DevTypeArray == NULL )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Haven't enough buffer for file\n" )) ;
        return ;
    }
    ZeroMem ( &DevTypeGuid , sizeof(EFI_GUID) ) ;
    DevTypeIndex = 0 ;
    while ( (LnvNextDevInList(&DevTypeGuid) != EFI_OUT_OF_RESOURCES) )
    {
        CurrentPosition += UnicodeSPrint (
                                &UserInteractiveString[CurrentPosition] ,
                                (TotalStrLen+1)*2 , L"DevType#%d %g\n" , 
                                DevTypeIndex , &DevTypeGuid ) ;
        CopyGuid ( &DevTypeArray[DevTypeIndex] , &DevTypeGuid ) ;
        ++DevTypeIndex ;
    }
    UnicodeSPrint (
            &UserInteractiveString[CurrentPosition] ,
            (TotalStrLen+1)*2 ,
            L"Select DevType index to flash device\n" ) ; 
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LDEVFWUPD] UserInteractive String..\n%s\n" ,
                UserInteractiveString )) ;

    gST->ConOut->OutputString ( gST->ConOut , UserInteractiveString ) ;
    while ( TRUE )
    {
        gST->ConIn->ReadKeyStroke ( gST->ConIn , &EfiKey ) ;
        if ( EfiKey.UnicodeChar >= 0x30 && EfiKey.UnicodeChar <= 0x39 )
            break ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] Input character is %c\n" ,
                    EfiKey.UnicodeChar )) ;
    }

    DevTypeIndex = EfiKey.UnicodeChar - 0x30 ;
    CopyGuid ( &((EFI_CAPSULE_HEADER*)FileBuffer)->CapsuleGuid ,
                &DevTypeArray[DevTypeIndex] ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] CopyGuid Finished\n" )) ;
    LnvDevFwUpdSetupProto->DevFwUpdSetup ( &SetupReflashHandle , 
            (EFI_CAPSULE_HEADER*)FileBuffer ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] DevFwUpdSetup finished\n" )) ;
    Status = gBS->HandleProtocol ( SetupReflashHandle ,
                        &gAmiReflashProtocolGuid , &AmiReflash ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                    "[LDEVFWUPD] Error: Handle AmiReflash protocol return %r\n" ,
                    Status )) ;
        return ;
    }
    Status = AmiReflash->CapUpdProgress ( AmiReflash ) ;
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LDEVFWUPD] Update device firmware return %r\n" ,
                Status )) ;

    FreePool ( UserInteractiveString ) ;
    FreePool ( DevTypeArray ) ;
    FreePages ( FileBuffer ,
                    EFI_SIZE_TO_PAGES (
                        FileBufferSize + sizeof(EFI_CAPSULE_HEADER) ) ) ;

    return ;
}
