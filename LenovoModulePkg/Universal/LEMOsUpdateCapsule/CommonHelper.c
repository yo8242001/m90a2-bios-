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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include "AutoId.h"
#include "minisetup.h"
#include <token.h>
#include <AmiHobs.h>
#include <Library\HobLib.h>
#include "commonoem.h"
#include "AMITSEOem.h"
#include "LogoLib.h"
#if SUPPORT_ESRT
#include "Protocol/AmiReflashProtocol.h"
#endif
#include "GenericVar.h"
#include <Setup.h>
#include "DeviceFirmwareUpdGuid.h"
#include <Protocol/AmiUsbController.h> //EIP577480  [USI][Lenovo-AIO][M90a2] "Disable PowerButton and USB keyboard during WU progress" >>+
#include <Library/BaseMemoryLib.h> //EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.++

#define UBUNTU_FWUPX64_STRING           L"Linux-Firmware-Updater"

//EIP577480  [USI][Lenovo-AIO][M90a2] "Disable PowerButton and USB keyboard during WU progress" >>+
#if defined EMUL6064_SUPPORT && (EMUL6064_SUPPORT == 1)
#include <Protocol/Emul6064Trap.h>
EFI_EMUL6064TRAP_PROTOCOL *gEmulationTrap = NULL;
#endif
//EIP577480  [USI][Lenovo-AIO][M90a2] "Disable PowerButton and USB keyboard during WU progress" <<+

EFI_STATUS ConvertBmpToUgaBltWrapper(
  IN  VOID      *BmpImage,
  IN  UINTN     BmpImageSize,
  IN OUT VOID   **UgaBlt,
  IN OUT UINTN  *UgaBltSize,
  OUT UINTN     *PixelHeight,
  OUT UINTN     *PixelWidth);

UINT8   OSLanguage = LEM_OS_LANGUAGE_EN;

VOID
LEMOsUpdateCapsuleGetOSLanguage(
  UINT8 *OSLanguage
);

/**
    IsBiosCapsuleUpdate

    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
IsBiosCapsuleUpdate()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    RECOVERY_IMAGE_HOB          *RecoveryHob = NULL;
    
    
    RecoveryHob = GetFirstGuidHob(&gAmiRecoveryImageHobGuid);
    if(RecoveryHob == NULL) return FALSE;
    
    if((RecoveryHob->Status == EFI_SUCCESS) && (RecoveryHob->Address != 0)){
        return TRUE;
    }
    
    return FALSE;
}

/**
    BootNextIsLinuxFwupdater

    @param UINT16 BootNumber
    
    @retval BOOLEAN
    
**/
BOOLEAN
BootNextIsLinuxFwupdater(UINT16 BootNumber)
{
    BOOT_DATA *pBootData = NULL;
    CHAR16 *String = UBUNTU_FWUPX64_STRING;
    UINTN StringLen = 0;
    
    
    if(BootNumber == 0xffff) return TRUE;
    
    pBootData = BootGetBootData(BootNumber);
    LEM_DEBUG (( DEBUG_VERBOSE , "pBootData = %p\n" , pBootData )) ;
    if ( pBootData == NULL ) return FALSE ;
    StringLen = (Wcslen(String)) * sizeof(CHAR16);
    
    if(MemCmp(pBootData->Name, String, StringLen) == 0) {
        return TRUE;
    }
	
    return FALSE;
}

/**
    DestroyLinuxFwupdaterOption

    @param 
    
    @retval void
    
**/
void
DestroyLinuxFwupdaterOption()
{
    UINTN BootOrderSize = 0,StringLen = 0;
    UINT16 *BootOrder;
    BOOT_DATA *pBootData = NULL;
    UINT8 i = 0, j = 0;
    CHAR16 *String = UBUNTU_FWUPX64_STRING;
    CHAR16 BootOptionName[9] = {0};
    
    StringLen = (Wcslen(String)) * sizeof(CHAR16);
    
    BootOrder = VarGetNvramName(L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrderSize);
    
    for(i = 0; i < BootOrderSize/sizeof(UINT16); i++) {
        
        pBootData = BootGetBootData(BootOrder[i]);
        if(MemCmp(pBootData->Name, String, StringLen) == 0) {
            
            SPrint(BootOptionName, sizeof(BootOptionName), L"Boot%04X", BootOrder[i]);
            VarSetNvramName(BootOptionName, &gEfiGlobalVariableGuid, 0, 0, 0);
            
            for(j = i; j < BootOrderSize/sizeof(UINT16); j++) {
                BootOrder[j] = BootOrder[j+1];
            }

            VarSetNvramName(L"BootOrder",
                            &gEfiGlobalVariableGuid,
                            EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                            BootOrder,
                            BootOrderSize - sizeof(UINT16));
            return;
        }
    }

    return;
}

//EIP577480  [USI][Lenovo-AIO][M90a2] "Disable PowerButton and USB keyboard during WU progress" >>+
/**
    DisablePWRButton

    @param 
    
    @retval 
    
**/
VOID
LEM_DisablePWRButton(
)
{
    UINT8   Data = 0;
    // Disable PWR Button SMI
    IoWrite16(PM_BASE_ADDRESS + 0x02, IoRead16(PM_BASE_ADDRESS + 0x02) & 0xFEDF);

    #if defined L_AMD_Platform && L_AMD_Platform==1
    // Disable PWR Button SMI
     Data = ReadSbSmiIo8(0xac);
     gLNVPowerState = Data & (BIT6+BIT7);
     Data &= ~(BIT06+BIT7); // Disable PBtn
     WriteSbSmiIo8 (0xac,Data); 
    #endif

//    OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);
}

/**
 * Procedure to Wait till KBC I/P buffer is free..
 *
 * @retval EFI_SUCCESS KBC I/P buffer is free.
 * @retval EFI_TIMEOUT Wait for KBC I/P buffer free is Timeout.
 * @retval EFI_NO_RESPONSE KBC is not supproted.
 *
 */
static EFI_STATUS KbcIbFree(VOID)
{
    UINT32      i;
#if defined(KBC_SUPPORT)
#if (KBC_SUPPORT == 0)
    return EFI_NO_RESPONSE;
#endif
#else
    if( (IoRead8( 0x64 ) == 0xFF) )
        return EFI_NO_RESPONSE;
#endif
    for (i = 0; i < 0x100000; i++) {
        if (!(IoRead8(0x64) & BIT01)) return EFI_SUCCESS;
    }
    return EFI_TIMEOUT;
}
 
/**
 * Procedure to Disable USB Keyboard
 *
 */
VOID LEM_DisableUSBKBD(VOID)
{
    EFI_STATUS                      Status;
    EFI_KBC_ACCESS_CONTROL          gUsbRtKbcAccessControl = NULL;
    UINT8                           gKbcPortData;
    EFI_GUID                        gEfiUsbProtocolGuid = EFI_USB_PROTOCOL_GUID;
    
#if AMIUSB_SUPPORT == 1
#if USB_DRIVER_MAJOR_VER >= 10
    EFI_USB_PROTOCOL        *UsbProtocol = NULL;
    URP_STRUC               UrpStruc;    
    
    Status = pBS->LocateProtocol(&gEfiUsbProtocolGuid, NULL, (VOID**)&UsbProtocol);
    if (EFI_ERROR(Status)) return;
    // UsbRtKbcAccessControl control whether KBC access in USB module should be blocked or not
    UrpStruc.ApiData.KbcControlCode = 1;    
    gUsbRtKbcAccessControl = UsbProtocol->UsbRtKbcAccessControl;
    if (gUsbRtKbcAccessControl != NULL) gUsbRtKbcAccessControl(UrpStruc.ApiData.KbcControlCode);
#else
    UINTN    VariableSize = sizeof(UINTN);
    EFI_GUID AmiGlobalVariableGuid = AMI_GLOBAL_VARIABLE_GUID;
    Status = pRS->GetVariable (L"USB_POINT", \
                &AmiGlobalVariableGuid, NULL, &VariableSize, &gUsbRtKbcAccessControl);
    if (EFI_ERROR(Status)) return;
    // Directly invoke th UsbRtKbcAccessContol avoiding to call outside SMM.
    if (gUsbRtKbcAccessControl != NULL) gUsbRtKbcAccessControl(1);
#endif
#endif

    // Disable KBC.
#if defined EMUL6064_SUPPORT && (EMUL6064_SUPPORT == 1)
    Status = pBS->LocateProtocol(&gNonSmmEmul6064TrapProtocolGuid, NULL, (VOID**)&gEmulationTrap);
    if (!EFI_ERROR(Status)) {
#if defined KBCEMULATION_DRIVER_VERSION && (KBCEMULATION_DRIVER_VERSION >= 4)
        if (!gEmulationTrap->GetTrapStatus(gEmulationTrap)) gEmulationTrap = NULL;
#endif
        if (gEmulationTrap) gEmulationTrap->TrapDisable(gEmulationTrap);
    } else gEmulationTrap = NULL;    
#endif
    Status = KbcIbFree();
    if (!EFI_ERROR(Status)) IoWrite8(0x64, 0xad);
    if (!((gKbcPortData = IoRead8(0x21)) & BIT01)) IoWrite8(0x21, gKbcPortData | BIT01);
}
//EIP577480  [USI][Lenovo-AIO][M90a2] "Disable PowerButton and USB keyboard during WU progress" <<+


//TSE_POST_STATUS PostManagerGetPostStatus(VOID);
LOGO_TYPE GetLogoType(UINT8 *ImageData);
EFI_STATUS LEMOsUpdateCapsuleWrap (BOOT_FLOW *bootFlowPtr)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
//#if SUPPORT_ESRT
    EFI_GUID                        ReflashGuid = EFI_REFLASH_PROTOCOL_GUID;
    UINT8                           *ImageData = NULL;
    UINTN                           ImageSize       = 0;
    UINTN                           CoordinateX     = 0;
    UINTN                           CoordinateY     = 0;
    UINTN                           Width           = 0;
    UINTN                           Height          = 0;
    UINTN                           LogoType        = 0;
    UINTN                           UgaBltSize      = 0;
    UINTN                           unBufferWidth   = 0;
    EFI_BADGING_DISPLAY_ATTRIBUTE   Attribute = EfiBadgingDisplayAttributeCustomized;
    EFI_UGA_PIXEL                   *UgaBlt = NULL;
    EFI_REFLASH_PROTOCOL            *ReFlash = NULL;
    EFI_GUID                        gInstallSystemUpdateGuid = LENOVO_INSTALL_SYSTEM_UPDATE_GUID;
    EFI_GUID                        gLenovoSystemFlashingGuid = LENOVO_SYSTEM_FLASHING_BIOS_EN_GUID;
    EFI_GUID                        gLenovoSystemFlashingBiosEnGuid = LENOVO_SYSTEM_FLASHING_BIOS_EN_GUID;
    EFI_GUID                        gLenovoSystemFlashingBiosZhGuid = LENOVO_SYSTEM_FLASHING_BIOS_ZH_GUID;
    EFI_GUID                        gLenovoSystemFlashingDeviceFirmwareEnGuid = LENOVO_SYSTEM_FLASHING_DEVICE_FIRMWARE_EN_GUID;
    EFI_GUID                        gLenovoSystemFlashingDeviceFirmwareZhGuid = LENOVO_SYSTEM_FLASHING_DEVICE_FIRMWARE_ZH_GUID;
    BOOLEAN                         AdjustSize = FALSE;
    UINTN                           NoHandles , ReflashHandleIndex ;
    EFI_HANDLE                      *ReFlashHandles ;
    BOOLEAN                         DoUpdateFW = FALSE; //EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.++
    LEM_DEBUG (( DEBUG_VERBOSE , "%a Enter\n" , __FUNCTION__ )) ;
    LEMOsUpdateCapsuleGetOSLanguage(&OSLanguage);
    
    DrawQuietBootLogoHook();
    
    SETUP_DEBUG_TSE ("\nEntering OsUpdateCapsuleWrap");
    // Status = gBS->LocateProtocol (&ReflashGuid, NULL, &ReFlash);
    Status = gBS->LocateHandleBuffer ( ByProtocol , &ReflashGuid , NULL ,
                    &NoHandles , &ReFlashHandles ) ;
    if (!EFI_ERROR (Status))
    {
//EIP577480  [USI][Lenovo-AIO][M90a2] "Disable PowerButton and USB keyboard during WU progress" >>+
        LEM_DisablePWRButton();
        LEM_DisableUSBKBD();
//EIP577480  [USI][Lenovo-AIO][M90a2] "Disable PowerButton and USB keyboard during WU progress" <<+
//        Status = ReFlash->GetDisplayImage (ReFlash, &CoordinateX,  &CoordinateY, &ImageData);       //Recovery module have to allocate and send the image data
//        SETUP_DEBUG_TSE ("\nGetDisplayImage status is %x", Status);
//        if(!EFI_ERROR (Status)){
//            Attribute = EfiBadgingDisplayAttributeCustomized;   //and wont free the memory
//            Height = 0;
//            Width = 0;
//            LogoType = GetLogoType (ImageData);
            
//            if (BMP_Logo ==  LogoType)          //Draw only for BMP image
//            {
//                Status = ConvertBmpToUgaBltWrapper(
//                    ImageData,
//                    ImageSize,
//                    &UgaBlt,
//                    &UgaBltSize,
//                    &Height,
//                    &Width );
//                SETUP_DEBUG_TSE ("\nStatus for blt wrap is %x", Status);
//                unBufferWidth = Width;
//                SETUP_DEBUG_TSE ("\nCoordinateX  is %x CoordinateY is %x", CoordinateX, CoordinateY);
//                SETUP_DEBUG_TSE ("\nDrawing the string");
//                DrawBltBuffer (UgaBlt, Attribute, Width, Height, CoordinateX, CoordinateY, unBufferWidth);
//            }
//            SETUP_DEBUG_TSE ("\nCalling CapUpdProgress");
//        }else
        {
            //Status = GetGraphicsBitMapFromFV( &gInstallSystemUpdateGuid, (VOID**)&ImageData, &ImageSize );
            
            if(IsBiosCapsuleUpdate()){
                if(OSLanguage == LEM_OS_LANGUAGE_EN) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingBiosEnGuid, sizeof(EFI_GUID));
                if(OSLanguage == LEM_OS_LANGUAGE_ZH) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingBiosZhGuid, sizeof(EFI_GUID));
            }else{
                if(OSLanguage == LEM_OS_LANGUAGE_EN) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingDeviceFirmwareEnGuid, sizeof(EFI_GUID));
                if(OSLanguage == LEM_OS_LANGUAGE_ZH) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingDeviceFirmwareZhGuid, sizeof(EFI_GUID));
            }
            
            Status = GetGraphicsBitMapFromFV( &gLenovoSystemFlashingGuid, (VOID**)&ImageData, &ImageSize );
            if(!EFI_ERROR(Status)){
                Status = DrawImage(
                        ImageData,
                        ImageSize,
                        CA_AttributeCenterBottom,
                        CoordinateX,
                        CoordinateY,
                        AdjustSize,
                        &Width,
                        &Height
                        );
            }
        }
        
        //Destroy linux fwupdater boot option regardless of success or failure
        DestroyLinuxFwupdaterOption();
        
        for ( ReflashHandleIndex = 0 ; ReflashHandleIndex < NoHandles ;
                ++ReflashHandleIndex )
        {
            DoUpdateFW = FALSE; //EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.++
            Status = gBS->HandleProtocol (
                        ReFlashHandles[ReflashHandleIndex] ,
                        &ReflashGuid ,
                        (VOID**)&ReFlash
                        ) ;
            if ( EFI_ERROR(Status) )
            {
                LEM_DEBUG (( DEBUG_WARN ,
                        "[LDEVFWUPD] Warning: Locate Handle(%p) %r\n" ,
                        ReFlashHandles[ReflashHandleIndex] , Status )) ;
            }

//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.>>++
            {
                  EFI_CAPSULE_HEADER  *DevFmpCapHdr ;
                  EFI_GUID ImageCapsuleGuid = OEM_ESRT_FIRMWARE_GUID;

                  if ( *(UINT32*)(ReFlash+1) == SIGNATURE_32('L', 'D', 'F', 'U') )
                  {

                      DevFmpCapHdr = *(EFI_CAPSULE_HEADER**)((UINT32*)(ReFlash+1) + 1) ;

                      if (!CompareGuid(&DevFmpCapHdr->CapsuleGuid, &ImageCapsuleGuid))
                      {
                          if(OSLanguage == LEM_OS_LANGUAGE_EN) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingDeviceFirmwareEnGuid, sizeof(EFI_GUID));
                          if(OSLanguage == LEM_OS_LANGUAGE_ZH) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingDeviceFirmwareZhGuid, sizeof(EFI_GUID));
                          DoUpdateFW = TRUE;
                      }
                  }

                  else
                  {

                      if(IsBiosCapsuleUpdate())
                      {
                          if(OSLanguage == LEM_OS_LANGUAGE_EN) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingBiosEnGuid, sizeof(EFI_GUID));
                          if(OSLanguage == LEM_OS_LANGUAGE_ZH) gBS->CopyMem(&gLenovoSystemFlashingGuid, (VOID*)&gLenovoSystemFlashingBiosZhGuid, sizeof(EFI_GUID));
                          DoUpdateFW = TRUE;
                      }
                      
                  }

                  if(DoUpdateFW)
                  {
                      Status = GetGraphicsBitMapFromFV( &gLenovoSystemFlashingGuid, (VOID**)&ImageData, &ImageSize );
                      if(!EFI_ERROR(Status))
                      {
                          Status = DrawImage(
                                  ImageData,
                                  ImageSize,
                                  CA_AttributeCenterBottom,
                                  CoordinateX,
                                  CoordinateY,
                                  AdjustSize,
                                  &Width,
                                  &Height );
                      }
                  }
              }          
//EIP605467 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0407.<<++
            
            Status = ReFlash->CapUpdProgress (ReFlash);
        }
        // The ReFlash protocol is for both system firmware and device firmware.<br/>
        // It will trigger reset when flash system firmware, when flash device
        // firmware, it is designed that the reset is triggered by the routine and
        // always cold type.<br/>
        // So when you program the firmware no matter which type, the reset will always
        // be triggered.
        gRT->ResetSystem (EfiResetCold, EFI_SUCCESS, 0, NULL);
    }
//#endif
    SETUP_DEBUG_TSE ("\nExiting OsUpdateCapsuleWrap");
    LEM_DEBUG (( DEBUG_VERBOSE , "%a Exit\n" , __FUNCTION__ )) ;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
