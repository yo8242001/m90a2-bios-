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
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Setup.h>
#include <Protocol\LegacyBiosExt.h>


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

#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT == 1
/**
    CustomizeCsm16ConfigCallback
    
    1. Set Csm16Feature Csm16HeadlessI19Retry
       Skip "Remove disks or other media press any key to restart"
                   "Reboot and select proper boot device"
                   
    @param EFI_EVENT Event
    @param *Context
    
    @retval VOID
    
**/
VOID
CustomizeCsm16ConfigCallback (
    EFI_EVENT Event,
    VOID      *Context
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_LEGACY_BIOS_EXT_PROTOCOL    *gBiosExtensions = NULL;
    
    Status = pBS->LocateProtocol(
        &gEfiLegacyBiosExtProtocolGuid, NULL,  (VOID **)&gBiosExtensions);
    LEM_DEBUG (( DEBUG_VERBOSE, "  Locate LEGACY_BIOS_EXT_PROTOCOL %r \n",Status));
    if (EFI_ERROR(Status)) return;
    
    Status = gBiosExtensions->Csm16Configuration(Csm16FeatureSet, Csm16HeadlessI19Retry, NULL);
    LEM_DEBUG (( DEBUG_VERBOSE, "  Csm16Configuration Csm16HeadlessI19Retry %r \n",Status));
    if (EFI_ERROR(Status)) return;
    
    return;
}
#endif

/**
    OemCustomizeCsm16ConfigEntryPoint
                   
    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
OemCustomizeCsm16ConfigEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_EVENT       Event = NULL;
    VOID            *gProtocolNotifyRegistration = NULL;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] OemCustomizeCsm16ConfigEntryPoint entry\n"));

#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT == 1
    Status = pBS->CreateEvent( EFI_EVENT_NOTIFY_SIGNAL,
                                TPL_NOTIFY,
                                CustomizeCsm16ConfigCallback,
                                NULL,
                                &Event );
    ASSERT_EFI_ERROR(Status);
    if(EFI_ERROR(Status)) return Status;

    Status = pBS->RegisterProtocolNotify(
                                &gBdsAllDriversConnectedProtocolGuid,
                                Event,
                                &gProtocolNotifyRegistration);
    ASSERT_EFI_ERROR(Status);
    if(EFI_ERROR(Status)) return Status;
#endif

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
