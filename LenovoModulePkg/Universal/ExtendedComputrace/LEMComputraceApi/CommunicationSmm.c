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
    CptSmmCommunicationHandler

    @param EFI_HANDLE DispatchHandle
    @param CONST VOID *Context
    @param *CommBuffer
    @param UINTN *CommBufferSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
EFIAPI
CptSmmCommunicationHandler(
  IN EFI_HANDLE DispatchHandle, IN CONST VOID *Context,
  IN OUT VOID *CommBuffer, IN OUT UINTN *CommBufferSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CPT_SMM_COMMUNICATE_DATA    *CptSmmCommunicateData = (CPT_SMM_COMMUNICATE_DATA *)CommBuffer;
    LEM_COMPUTRACE_PROTOCOL     *ComputraceProtocol = NULL;
    
    
    LEM_DEBUG(( DEBUG_VERBOSE , "[LEM] CptSmmCommunicationHandler \n"));
    
    if(CptSmmCommunicateData->Signature != '$CPT')
    {
        Status = EFI_UNSUPPORTED;
        goto exit;
    }
    
    Status = pSmst->SmmLocateProtocol (&gLEMComputraceSmmProtocolGuid, NULL, &ComputraceProtocol);
    LEM_DEBUG(( DEBUG_VERBOSE , "[LEM] Locate ComputraceSmmProtocol %r \n",Status));
    if(EFI_ERROR(Status)) goto exit;
    
    switch (CptSmmCommunicateData->FunctionNumber)
    {
        case CPT_PERMANENTLY_REMOVAL:
            Status = ComputraceProtocol->PermanentlyRemoval(ComputraceProtocol);
            LEM_DEBUG(( DEBUG_INFO , "[LEM] PermanentlyRemoval %r \n",Status));
            break;
            
        case CPT_SMMSW_UNREGISTER:
            Status = ComputraceProtocol->CptSmmSwUnRegister(ComputraceProtocol);
            LEM_DEBUG(( DEBUG_INFO , "[LEM] CptSmmSwUnRegister %r \n",Status));
            break;
            
        default:
            Status = EFI_INVALID_PARAMETER;
            break;
    }
    
exit:
    CptSmmCommunicateData->Function_Status = Status;
    
    //need always return EFI_SUCCESS here !
    //The message was successfully posted
    return EFI_SUCCESS;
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
