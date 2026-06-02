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
// $Header:\LenovoPkg\Universal\WarmResetFlag\EFIShell\WarmResetFlagShell.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\WarmResetFlag\EFIShell\WarmResetFlagShell.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: WarmResetFlagShell.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>

#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#include <LEMTseEsa.h>
#endif

#include <Protocol\LEMPostFlagProtocol.h>       //LEM_D20150616_FL_EIP220970
#include <AMIVfr.h>
#include <Library\LEMBSPLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_RESET_SYSTEM   OldReset;

#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#if defined WARM_RESET_FALG_BSU_SUPPORT && WARM_RESET_FALG_BSU_SUPPORT == 1
BOOLEAN     InLemBSU = FALSE;
BOOLEAN     BSUPressEscReset = FALSE;
BOOLEAN     BSUPressF10Reset = FALSE;
#endif
#endif

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    EfiLenovoResetSystem
    Description:  Entry S5 SMI clear Warm Reset Flag entry point
        
    @param[in] EFI_RESET_TYPE ResetType,
    @param[in] EFI_STATUS     ResetStatus,
    @param[in] UINTN          DataSize,
    @param[in] CHAR16         *ResetData OPTIONAL
    
    @retval VOID
    
**/
VOID
EfiLenovoResetSystem(
    IN EFI_RESET_TYPE ResetType,
    IN EFI_STATUS     ResetStatus,
    IN UINTN          DataSize,
    IN CHAR16         *ResetData OPTIONAL
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#if defined WARM_RESET_FALG_BSU_SUPPORT && WARM_RESET_FALG_BSU_SUPPORT == 1
    if(InLemBSU && (BSUPressEscReset || BSUPressF10Reset)){
        OldReset(ResetType,ResetStatus,DataSize,ResetData);
    }
#endif
#endif
    
    IoWrite8(SW_SMI_IO_ADDRESS , WARM_RESET_FLAG_SMI_VALUE);
    OldReset(ResetType,ResetStatus,DataSize,ResetData);
}

/**
    Procedure:    HookResetService
    Description:   
        
    @param[in] EFI_EVENT Event,
    @param[in] VOID *Context
    
    @retval VOID
    
**/
VOID HookResetService(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    UINT32 CRC32 = 0;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HookResetService\n"));
    OldReset = pRS->ResetSystem;
    pRS->ResetSystem = EfiLenovoResetSystem;

//need update the CRC of runtime service table.
    pRS->Hdr.CRC32 = 0;
    pBS->CalculateCrc32(pRS, pRS->Hdr.HeaderSize, &CRC32);
    pRS->Hdr.CRC32 = CRC32;    
    
    if(Event) pBS->CloseEvent(Event);
}

#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#if defined WARM_RESET_FALG_BSU_SUPPORT && WARM_RESET_FALG_BSU_SUPPORT == 1

/**
    Procedure:    HookTseSetupEnter
    Description:   
        
    @param[in] EFI_EVENT Event,
    @param[in] VOID *Context
    
    @retval VOID
    
**/
VOID HookTseSetupEnter(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    InLemBSU = TRUE;
    HookResetService(Event, Context);
}

/**
    Procedure:    HookBSUPressESCReset
    Description:   
        
    @param[in] EFI_EVENT Event,
    @param[in] VOID *Context
    
    @retval VOID
    
**/
VOID HookBSUPressESCReset(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    BSUPressEscReset = TRUE;
    pBS->CloseEvent(Event);
}

/**
    Procedure:    HookBSUPressF10Reset
    Description:   
        
    @param[in] EFI_EVENT Event,
    @param[in] VOID *Context
    
    @retval VOID
    
**/
VOID HookBSUPressF10Reset(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    BSUPressF10Reset = TRUE;
    pBS->CloseEvent(Event);
}
#endif
#endif


/**
    Lenovo ResetSystem (Virtual Notify Event)

    This function will be invoked to convert runtime pointers to virtual address
    
    @param EFI_EVENT - Not used.
    @param VOID - Not used.

    @return VOID
*/ 
VOID LnvResetSystemVirtualNotifyEvent (
    EFI_EVENT               Event,
    VOID                    *Context
)
{
    pRS->ConvertPointer(0, (VOID **)&OldReset);
}
/**
    Procedure:    WarmResetFlagShellEntry
    Description:  Entry
        
    @param[in] EFI_HANDLE          ImageHandle,
    @param[in] EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS WarmResetFlagShellEntry(
    IN EFI_HANDLE          ImageHandle,
    IN EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
 
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
    EFI_EVENT   AfterReadyToBootEvent;
    VOID       *AfterReadyToBootReg = NULL;
    EFI_GUID    gAfteReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID;

#if defined WARM_RESET_FALG_BSU_SUPPORT && WARM_RESET_FALG_BSU_SUPPORT == 1
    EFI_EVENT       Event;
    VOID            *Registration = NULL;
    EFI_GUID        AmitseSetupEnterGuid = AMITSE_SETUP_ENTER_GUID;
#endif
#endif    
     
//    InitAmiLib(ImageHandle,SystemTable);
    InitAmiRuntimeLib(ImageHandle, SystemTable, NULL, LnvResetSystemVirtualNotifyEvent);

#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
    Status = RegisterProtocolCallback(
        &gAfteReadyToBootGuid, HookResetService,
        NULL,&AfterReadyToBootEvent, &AfterReadyToBootReg
        );
#endif
    
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
#if defined WARM_RESET_FALG_BSU_SUPPORT && WARM_RESET_FALG_BSU_SUPPORT == 1
    Status = RegisterProtocolCallback(
        &AmitseSetupEnterGuid, HookTseSetupEnter,
        NULL,&Event, &Registration
        );
    
    Status = RegisterProtocolCallback(
        &gLemTseSetupSaveAndResetEventGuid, HookBSUPressF10Reset,
        NULL,&Event, &Registration
        );
    
    Status = RegisterProtocolCallback(
        &gLemTseSetupPressESCResetEventGuid, HookBSUPressESCReset,
        NULL,&Event, &Registration
        );
#endif
#endif
    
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
