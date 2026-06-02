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

    @param CONST EFI_GUID  *Protocol
    @param VOID            *Interface
    @param EFI_HANDLE      Handle
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EFIAPI
OverrideCptFlashProtocol (
      IN CONST EFI_GUID  *Protocol,
      IN VOID            *Interface,
      IN EFI_HANDLE      Handle
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_FLASH_PROTOCOL          *AmiFlashProtocol = NULL;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    
    LEM_DEBUG (( DEBUG_INFO, "[LEM] OverrideCptFlashProtocol entry \n"));
    
#if defined(BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
#if defined(DEFAULT_BIOS_GUARD_STATE) && (DEFAULT_BIOS_GUARD_STATE == 1)
    //Bios Guard enable, perdiscpt from rom not support
    return Status;
#endif
#endif  //#if defined(BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
    
    Status = pSmst->SmmLocateProtocol (&gLEMComputraceSmmProtocolGuid, NULL, &ComputraceProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = pSmst->SmmLocateProtocol(&gAmiSmmFlashProtocolGuid, NULL, &AmiFlashProtocol);
    if (EFI_ERROR(Status)) return Status;
    
    MemCpy(ComputraceProtocol->FlashProtocol, AmiFlashProtocol, sizeof(AMI_FLASH_PROTOCOL));
    ComputraceProtocol->ValidFlashProtocol = 1;
    LEM_DEBUG (( DEBUG_INFO, "[LEM] smm ValidFlashProtocol \n"));
    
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
