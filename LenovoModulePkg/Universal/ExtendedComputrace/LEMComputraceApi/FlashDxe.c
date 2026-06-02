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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Flash.h>
#include <Protocol\AmiFlash.h>
#include "LEMComputraceApi.h"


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

/**
    Override Cpt Flash Protocol

    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval 
    
**/
VOID
OverrideCptFlashProtocol(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_FLASH_PROTOCOL          *AmiFlashProtocol = NULL;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    
    if(Event) pBS->CloseEvent (Event);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] OverrideCptFlashProtocol entry \n"));
    
#if defined(BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
#if defined(DEFAULT_BIOS_GUARD_STATE) && (DEFAULT_BIOS_GUARD_STATE == 1)
    //Bios Guard enable, perdiscpt from rom not support
    LEM_DEBUG (( DEBUG_INFO, "  warning !, bios guard enabled, LEM_COMPUTRACE_PROTOCOL.PermanentlyRemoval not supported  \n"));
    return;
#endif
#endif  //#if defined(BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
    
    Status = pBS->LocateProtocol (&gLEMComputraceDxeProtocolGuid, NULL, &ComputraceProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol(&gAmiFlashProtocolGuid, NULL, &AmiFlashProtocol);
    if(EFI_ERROR(Status))
    {
        return;
    }
    
    MemCpy(ComputraceProtocol->FlashProtocol, AmiFlashProtocol, sizeof(AMI_FLASH_PROTOCOL));
    ComputraceProtocol->ValidFlashProtocol = 1;
    LEM_DEBUG (( DEBUG_INFO, "[LEM] dxe ValidFlashProtocol \n"));
    
    return;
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
