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
#include <Setup.h>
#include <GenericVar.h>
#include "LEMComputraceApi.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID     gAbtSetupGuid;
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
    Get Variable Is Per Dis

    @param 
    
    @retval UINT8
        1 - is Perdiscpt; 0 - not Perdiscpt
    
**/
UINT8
CptGetVariableIsPerDis(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              gSetupData;
    UINTN                   VariableSize = 0;
    EFI_GUID                gEfiSetupGuid = SETUP_GUID;
    ABT_SETUP_DATA          AbtSetupData;
    UINTN                   AbtVariableSize = 0;
    
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                              &gEfiSetupGuid,
                              NULL,
                              &VariableSize,
                              &gSetupData);
    if(!EFI_ERROR(Status)){
        if(gSetupData.ComputraceAction == 2)//Permanently Disabled
            return 1;
    }
    
    AbtVariableSize = sizeof(ABT_SETUP_DATA);
    Status = pRS->GetVariable( L"AbtSetup",
                              &gAbtSetupGuid,
                              NULL,
                              &AbtVariableSize,
                              &AbtSetupData);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] GetVariable AbtSetup %r \n",Status));
    if(!EFI_ERROR(Status)){
        if(AbtSetupData.Option == 2)//Permanently Disabled
            return 1;
    }
    
    return 0;
}

/**
    Set Variable To Per Dis

    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CptSetVariableToPerDis(
    IN  LEM_COMPUTRACE_PROTOCOL   *This
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    SETUP_DATA              gSetupData;
    UINT32                  SetupAtt = 0;
    UINTN                   VariableSize = 0;
    EFI_GUID                gEfiSetupGuid = SETUP_GUID;
    ABT_SETUP_DATA          AbtSetupData;
    UINT32                  AbtSetupAtt = 0;
    UINTN                   AbtVariableSize = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CptSetVariableToPerDis entry \n"));
    
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                              &gEfiSetupGuid,
                              &SetupAtt,
                              &VariableSize,
                              &gSetupData);
    if(!EFI_ERROR(Status))
    {
        if(gSetupData.ComputraceAction != 2)
        {
            gSetupData.ComputraceAction = 2;    //Permanently Disabled
            
            Status = pRS->SetVariable( L"Setup",
                    &gEfiSetupGuid,
                    SetupAtt,
                    VariableSize,
                    &gSetupData);
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetVariable Setup %r \n",Status));
        }
    }
    
    AbtVariableSize = sizeof(ABT_SETUP_DATA);
    Status = pRS->GetVariable( L"AbtSetup",
                              &gAbtSetupGuid,
                              &AbtSetupAtt,
                              &AbtVariableSize,
                              &AbtSetupData);
    LEM_DEBUG (( DEBUG_INFO, "[LEM] GetVariable AbtSetup %r \n",Status));
    if(!EFI_ERROR(Status))
    {
        if(AbtSetupData.Option != 2)
        {
            AbtSetupData.Option = 2;    //Permanently Disabled
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CptSetVariableToPerDis AbtSetupData.Option = %x \n",AbtSetupData.Option));
            Status = pRS->SetVariable( L"AbtSetup",
                    &gAbtSetupGuid,
                    AbtSetupAtt,
                    AbtVariableSize,
                    &AbtSetupData);
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SetVariable AbtSetup %r \n",Status));
        }
    }
    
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
