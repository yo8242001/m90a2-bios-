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
  Main file of the component, Entry function is implemented in herein.

**/

#include <Guid/FmpCapsule.h>
#include <Library/HobLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiLib.h>
#include <Library/ManufactureLib.h>
#include <Library/FmpDevLockLib.h>
#include <Library/LnvCapsuleUpdateLib.h>
#include <Protocol/RomHoleReplacementProtocol.h>
#include <Setup.h>
#include <Token.h>
#include <DevFwUpdProtocol.h>
#include <DevLaunchFmp.h>
#include <DevFmpCapAuth.h>
#include <DevFmpPlatInfo.h>
#include <Library/BaseMemoryLib.h> 	//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update +

typedef struct _LNV_DEV_FW_UPD_SETUP_PROTOCOL {
    EFI_STATUS (*DevFwUpdSetup) (EFI_HANDLE*, EFI_CAPSULE_HEADER*) ;
} LNV_DEV_FW_UPD_SETUP_PROTOCOL ;

LNV_DEV_FW_UPD_SETUP_PROTOCOL LnvDevFwUpdSetupProto ;
EFI_GUID LnvDevFwUpdSetupProtocolGuid =
            {0X1A775604, 0XDD95, 0X42B8, 0XB0, 0X97, 0X72, 0XB0, 0XDE, 0XDA, 0X94, 0X89} ;

//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update >>++
#if defined(IT8638_SUPPORT) && (IT8638_SUPPORT != 0)
#define BRAM_INDX_PORT               IT8638_BRAM_BASE_ADDRESS
#define BRAM_DATA_PORT               IT8638_BRAM_BASE_ADDRESS + 1
#endif
//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update <<++

//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update >>++
/**
Get The EC Device Firmware Version, report Device's GUID and Version to elink
      Input:        EFI_GUID*  DevGuid, 
                    UINT32*   DevVersion
      Output:       EFI_STATUS
**/
EFI_STATUS
ReportCurrent_EC_FW_Version (
    IN EFI_GUID*  DevGuid,
    IN UINT32*   DevVersion
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      ECESRTMajorVersion = 0x00010000; //Lenovo Spec defined fixed Major Value 0x00010000, do not changed!!!  
    UINT32                      ECActualVersion = 0; 
    EFI_GUID                    ECDeviceGuid = PROJ_EC_DEVICE_NAME;

    
    if (!CompareGuid(DevGuid, &ECDeviceGuid)) return Status;

    //Get the EC Device Version for DevVersion by your project
    IoWrite8(BRAM_INDX_PORT, 0x10);
    ECActualVersion = IoRead8(BRAM_DATA_PORT);
    
    //Final version, will report to EC Device ESRT
    *DevVersion = ECESRTMajorVersion+ECActualVersion;    
    
    
    return Status;
}
//EIP596389 [Lenovo][USI][M90a-2] EC ESRT Table Update <<++

/**
  Notify function for freezing the device.

  It will check the manufacture bit and lock the device after manufacture
  process.

**/
VOID
EFIAPI
FreezeDeviceNotify (
    IN EFI_EVENT        Event ,
    IN VOID             *Context
)
{
    EFI_GUID    DevGuid = {0} ;

    if ( CheckMfgDone() )
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LECFWU] Manufacture process over, freeze the device\n" )) ;
        while ( (LnvNextDevInList(&DevGuid) != EFI_OUT_OF_RESOURCES) )
        {
            if ( LnvDevToFreeze(&DevGuid) )
            {
                LEM_DEBUG (( DEBUG_VERBOSE ,
                        "[LDEVFWUPD] Freeze the device to allow no utility to program it\n" )) ;
                FreezeDevice ( &DevGuid ) ;
            }
        }
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LECFWU] In manufacture process, keep the device unfrozen\n" )) ;
    }
}

/**
  Freeze the device.

  It is wrapper, the freeze action should check the manufacture bit, so it
  depend on the RomHoleReplacementProtocolGuid, the function check the
  protocol and use the different way to freeze the Embedded Controller
  Device.

  The routine always run and the notification signaled by this routine will
  decide if freeze the specific device.
**/
VOID
FreezeDeviceWrapper (
    VOID
)
{
    VOID                            *Registration ;
    EFI_STATUS                      Status ;
    ROMHOLE_REPLACEMENT_PROTOCOL    *RomHoleReplacementProtocol ;

    Status = gBS->LocateProtocol ( &gRomHoleReplacementProtocolGuid , NULL ,
                                    &RomHoleReplacementProtocol ) ;
    if ( !EFI_ERROR(Status) )
    {
        FreezeDeviceNotify ( NULL , NULL ) ;
    }
    else
    {
        EfiCreateProtocolNotifyEvent (
                &gRomHoleReplacementProtocolGuid ,
                TPL_CALLBACK ,
                FreezeDeviceNotify ,
                NULL ,
                &Registration
                ) ;
    }
}

/**
  Install AmiReflashProtocol for setup device firmware update.
**/
EFI_STATUS
LnvDevFwUpdSetup (
    EFI_HANDLE          *Handle ,
    EFI_CAPSULE_HEADER  *CapHdr
)
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] Handle = %p , CapHdr = %p\n" , Handle , CapHdr )) ;
    ProduceDevReflashProtocol ( Handle , CapHdr ) ;

    return EFI_SUCCESS ;
}

/**
  Install LnvDevFwUpdSetup protocol, it should only be invoked in setup and
  flash
**/
VOID
InstallDevFwUpdSetupProto (
    VOID
)
{
    EFI_STATUS  Status ;

    LnvDevFwUpdSetupProto.DevFwUpdSetup = LnvDevFwUpdSetup ;

    Status = gBS->InstallProtocolInterface (
                    &gImageHandle ,
                    &LnvDevFwUpdSetupProtocolGuid ,
                    EFI_NATIVE_INTERFACE ,
                    &LnvDevFwUpdSetupProto
                    ) ;
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "[LDEVFWUPD] Install LnvDevFwUpdSetup protocol %r\n" ,
                Status )) ;
}
/**
  Get the capsule HOB and create device AmiReflash protocol if the capsule
  can be found in device list.

  Use global handle gImageHandle.

**/
VOID
EFIAPI
ProduceDevsReflashProtocol (
    VOID
)
{
    VOID                                    *HobList ;
    EFI_CAPSULE_HEADER                      *FwCapHdr ;
    EFI_GUID                                DevGuid = {0} ;
    UINT8                                   CapsuleGuidCount = 0 ;
    EFI_HANDLE                              LnvCapHandle ;

    for ( HobList = GetFirstHob(EFI_HOB_TYPE_UEFI_CAPSULE) ; HobList != NULL ;
            HobList = GetNextHob(EFI_HOB_TYPE_UEFI_CAPSULE, GET_NEXT_HOB(HobList)) )
    {
        FwCapHdr = (EFI_CAPSULE_HEADER*)((EFI_HOB_UEFI_CAPSULE*)HobList)->BaseAddress ;

        if( LnvDevListFound(&FwCapHdr->CapsuleGuid) )
        {
            UINT32      BootFlow = BOOT_FLOW_CONDITION_OS_UPD_CAP ;
            EFI_GUID    guidBootFlow = BOOT_FLOW_VARIABLE_GUID ;

            LnvCapHandle = NULL ;
            ProduceDevReflashProtocol ( &LnvCapHandle , FwCapHdr ) ;

            gRT->SetVariable (
                        L"BootFlow" ,
                        &guidBootFlow ,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                        sizeof(BootFlow) ,
                        &BootFlow ) ;
            LEM_DEBUG (( DEBUG_VERBOSE ,
                        "Found the suitable and trusted image file, set BootFlow to Update Capsule\n" )) ;
        }
    }
}

/**
  Entry of the DevFwUpd component.

  It check if the image for the device is present, set the BootFlow to flash if
  yes.

  It depend on setup item 'windows firmware update', only work when the item
  is enabled.

  @param ImageHandle Image handle.
  @param SystemTable Pointer to the system table.

  @return The status the entry return, it will invoke many UEFI protocol,
          so the status is the which those protocol return.
**/
EFI_STATUS
EFIAPI
DevFwUpdEntry (
    IN  EFI_HANDLE          ImageHandle ,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    BOOLEAN     AllowWufu = FALSE ;
    EFI_STATUS  Status ;
    SETUP_DATA  Setup ;
    UINTN       SetupSize = sizeof(SETUP_DATA) ;
    EFI_GUID    SetupGuid = SETUP_GUID ;

    LEM_DEBUG (( DEBUG_VERBOSE , "[LDEVFWUPD] %a running\n" , __FUNCTION__ )) ;

    Status = gRT->GetVariable (
                L"Setup" ,
                &SetupGuid ,
                NULL ,
                &SetupSize ,
                &Setup ) ;
    if ( !EFI_ERROR(Status) && (Setup.WindowsUEFIFirmwareUpdate == 1) )
        AllowWufu = TRUE ;
    else
    {
        LEM_DEBUG (
            ( DEBUG_VERBOSE , "[LDEVFWUPD]Get 'Setup' fail or WFU feature is disabled by setup policy\n" )
                    ) ;
    }

    if ( AllowWufu )
    {
        AddDevsEsre () ;
        ProduceDevsReflashProtocol () ;
    }

    FreezeDeviceWrapper () ;

    InstallDevFwUpdSetupProto () ;

    return  EFI_SUCCESS ;
}
