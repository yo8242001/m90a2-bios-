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
// $Header:LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0140\CheckForPresenceofPassword.c   2013/08/07 14:15:11 CliffZhu $
//
// $Revision: 1 $
//
// $Date:2013/08/07 14:15:11  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\SwSmi\BiosSwSmi\534D0140\CheckForPresenceofPassword.c  $
//
// 1. 2013/08/07 14:15:11 CliffZhu $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: CheckForPresenceofPassword.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Setup.h>
#include <GenericVar.h>
#include <AMIVfr.h>
#include <Protocol/SmmBase.h>
#include <Protocol/SmmSwDispatch.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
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
    CheckForPresenceofPassword
    Check the presence of Supervisor Password
    
    AH = 01h
    BL = 00h

    @param EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
CheckForPresenceofPassword(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
	)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    EFI_GUID                gAMITSESetupGuid = AMITSESETUP_GUID;
    AMITSESETUP             AMITSESetupVar;
    UINTN                   VariableSize;

    pOemSwSmiCpuState->RegECX = 0;

    //Get PAP
    VariableSize = sizeof(AMITSESETUP);
    Status = pRS->GetVariable ( L"AMITSESetup",
                      &gAMITSESetupGuid,
                      NULL,
                      &VariableSize,
                      &AMITSESetupVar );
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo OEM BIOS Services] CheckForPresenceofPassword GetVariable AMITSESetup %r \n",Status )) ;
    if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.AdminPassword,LEM_PASSWORD_LENGTH,0)== FALSE)
        pOemSwSmiCpuState->RegECX = 1;
    // New password require no verify POP
//-    else if(!EFI_ERROR(Status) && CmpBufferData(AMITSESetupVar.UserPassword,LEM_PASSWORD_LENGTH,0) == FALSE)
//-        pOemSwSmiCpuState->RegECX = 1;

    if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX = 0x80000000;  
         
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
