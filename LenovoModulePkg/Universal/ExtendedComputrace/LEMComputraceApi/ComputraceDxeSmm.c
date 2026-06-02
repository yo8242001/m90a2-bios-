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
#include <GenericVar.h>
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
    Get Cpt Current Status

    @param LEM_COMPUTRACE_PROTOCOL   *This
    @param UINT8                  *CurrentStatus
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetCptCurrentStatus(
    IN  LEM_COMPUTRACE_PROTOCOL   *This,
    IN OUT UINT8                  *CurrentStatus
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       VariableSize;
    UINT8                       ComputraceFlag = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[computrace] GetCptCurrentStatus entry \n"));
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"CptEnableFlag",
//-    Status = pRS->GetVariable( L"ComputraceEnableFlag",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VariableSize,
                              &ComputraceFlag);
    
    *CurrentStatus = ComputraceFlag;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  get CurrentStatus %x \n",*CurrentStatus));
    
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
