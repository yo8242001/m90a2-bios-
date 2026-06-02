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
// $Header:LenovoPkg\Universal\LEMChassisIntrusion\ChassisIntrusion.c  2013/5/6 11:19:26 Cliff $
//
// $Revision: 1 $
//
// $Date:2013/11/5 11:19:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\LEMChassisIntrusion\ChassisIntrusion.c$
//
// 1. 2013/11/5 11:19:38 Cliff $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ChassisIntrusion.c
//
// Description: 
//       
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\Variable.h>
#include <ChassisSetup.h>
#include <Setup.h>
#include <Include\GenericVar.h>
#include <Library\LEMCSPLib.h>
#include <Include\AMIVfr.h>
#include <Library\OEMEMLib.h>
#include <Library\LEMBoardLib.h>
#include <LEMChassisIntrusionLibSample.h>


//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:   ChassisIntrusionCallback
    Description: callback event. 
    
    @param  EFI_EVENT Event
    @param  VOID *Context
    
    @retval 
**/
VOID ChassisIntrusionCallback(IN EFI_EVENT Event, IN VOID *Context)
{
    EFI_STATUS          Status;
    UINTN               VariableSize;
    SYSTEM_ACCESS       SystemAccessVar;
    AMITSESETUP         AMITSESetupVar;
    EFI_GUID            gEfiSetupGuid = SETUP_GUID;
    EFI_GUID            gSysAccessGuid = SYSTEM_ACCESS_GUID;
    EFI_GUID            gAMITSESetupGuid = AMITSESETUP_GUID;
    
    if (Event) pBS->CloseEvent(Event);

    VariableSize = sizeof(SYSTEM_ACCESS);
    
    Status = pRS->GetVariable(
                             L"SystemAccess",
                             &gSysAccessGuid,
                             NULL,
                             &VariableSize,
                             &SystemAccessVar
                             );
    
    if(EFI_ERROR(Status)) SystemAccessVar.Access = SYSTEM_PASSWORD_USER;  //assume user access

    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable( L"AMITSESetup",
                              &gAMITSESetupGuid,
                              NULL,
                              &VariableSize,
                              &AMITSESetupVar
                              );
    
    if(EFI_ERROR(Status)) AMITSESetupVar.AdminPassword[0] = 0;  //assume Admin password not set

    // check if clear bit or not, only admin access can clear this bit
    if((SystemAccessVar.Access == SYSTEM_PASSWORD_ADMIN) && (CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0) == FALSE)) {  
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMClearChassisIntrusionRoutine();
#else
    Status = ClearChassisIntrusionRoutine();
#endif
#if LENOVO_ASSERT_EFI_ERROR
        ASSERT_EFI_ERROR(Status);
#endif

    }
    
    return ;
}
 
/**
    Procedure:   ChassisIntrusion_Init
    Description: Module entry point,Register protocol callback. 
    
    @param  EFI_EVENT Event
    @param  VOID *Context
    
    @retval 
**/
EFI_STATUS ChassisIntrusion_Init(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS          Status;
    EFI_EVENT           ChassisSetupEnterEvent;
    VOID                *pChassisSetupRegistration;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    //register enter setup callback event
    Status = RegisterProtocolCallback(
        &gAmiTseSetupVarGuid, ChassisIntrusionCallback,
        NULL,&ChassisSetupEnterEvent, &pChassisSetupRegistration
        );
    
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
