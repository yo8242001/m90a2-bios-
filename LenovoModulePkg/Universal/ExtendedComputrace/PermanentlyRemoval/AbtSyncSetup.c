//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Include\OA2RomHoleData.h>
#include <Library\OEMEMLib.h>
#include <Protocol\LEMComputraceProtocol.h>
#include <DXE.h>
#include <AmiLib.h>
#include <Setup.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>
EFI_GUID AbtSetupGuid = {0xc7f83eaa, 0xbde5, 0x49aa, { 0xaf, 0x79, 0x85, 0x3f, 0xc0, 0x54, 0xe9, 0xab } };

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
    Computrace Permanently Removal

    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval
    
**/

VOID AbtSyncSetup(VOID)
{
        EFI_STATUS              Status = EFI_SUCCESS;
        SETUP_DATA              gSetupData;
        UINTN                   VariableSize = 0;
        EFI_GUID                gEfiSetupGuid = SETUP_GUID;
        ABT_SETUP_DATA          AbtSetupData;
        UINT32                  AbtSetupAtt = 0;
        UINTN                   AbtVariableSize = 0;
        
        LEM_DEBUG (( DEBUG_VERBOSE , "ABTSyncSetupComputrace come\n")) ;
        
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable( L"Setup",
                                  &gEfiSetupGuid,
                                  &AbtSetupAtt,
                                  &VariableSize,
                                  &gSetupData);
        LEM_DEBUG (( DEBUG_VERBOSE , "ABTSyncSetupComputrace get Setup : %r\n",Status)) ;
        
        AbtVariableSize = sizeof(ABT_SETUP_DATA);
        Status = pRS->GetVariable( L"AbtSetup",
                                  &AbtSetupGuid,
                                  NULL,
                                  &AbtVariableSize,
                                  &AbtSetupData);
        LEM_DEBUG (( DEBUG_VERBOSE , "ABTSyncSetupComputrace get AbtSetup : %r\n",Status)) ;
        LEM_DEBUG (( DEBUG_VERBOSE, "  AbtSetupData = %x \n",AbtSetupData));
        if(!EFI_ERROR(Status)){
          gSetupData.ComputraceAction=AbtSetupData.Option;
        Status = pRS->SetVariable( L"Setup",
                                &gEfiSetupGuid,
                                AbtSetupAtt,
                                VariableSize,
                                &gSetupData);
            LEM_DEBUG (( DEBUG_VERBOSE , "ABTSyncSetupComputrace set AbtSetup : %r\n",Status)) ;
        }
        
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
