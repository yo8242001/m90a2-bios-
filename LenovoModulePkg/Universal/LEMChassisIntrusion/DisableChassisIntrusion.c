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
// $Header:\LenovoPkg\Universal\LEMChassisIntrusion\DisableChassisIntrusion.c   2013/11/05 15:49:11 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/05 15:49:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMChassisIntrusion\DisableChassisIntrusion.c $
//
// 1. 2013/11/05 15:49:11 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: DisableChassisIntrusion.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\Variable.h>
#include "ChassisSetup.h"
#include <Setup.h>
#include <Include\GenericVar.h>
#include <Library\OEMEMLib.h>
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
    Procedure:   DisableChassisIntrusionDetect
    Description: Module entry point,disable chassis intrusion. 
    
    @param  EFI_HANDLE         ImageHandle
    @param  EFI_SYSTEM_TABLE   *SystemTable
    
    @retval 
**/
EFI_STATUS 
DisableChassisIntrusionDetect(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINTN               VariableSize;
    SETUP_DATA          gSetupData;
    EFI_GUID            gEfiSetupGuid = SETUP_GUID;
    AMITSESETUP         AMITSESetupVar;
    UINT32              Attributes = 0;
    
    
    InitAmiLib( ImageHandle, SystemTable );
    
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable( L"AMITSESetup",
        &gAmiTseSetupVarGuid,
        NULL,
        &VariableSize,
        &AMITSESetupVar
    );

//LEM_SK_D20150625_ClearChassisErr >>>
    if(EFI_ERROR(Status)) {
  //if(EFI_ERROR(Status) || (CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0))) {
//LEM_SK_D20150625_ClearChassisErr <<<
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable( L"Setup",
                            &gEfiSetupGuid,
                            &Attributes,
                            &VariableSize,
                            &gSetupData
                        );

        if((!EFI_ERROR(Status)) && (gSetupData.Chassis_Intrusion_Enable == 1)) {
            gSetupData.Chassis_Intrusion_Enable = 0;
            Status = pRS->SetVariable( L"Setup",
                                &gEfiSetupGuid,
                                Attributes,
                                VariableSize,
                                &gSetupData
                            );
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
