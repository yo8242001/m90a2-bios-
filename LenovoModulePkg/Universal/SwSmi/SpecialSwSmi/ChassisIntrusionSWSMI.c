//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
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

//**********************************************************************
// $Header: 
//
// $Revision: 0 $
//
// $Date: $
//**********************************************************************
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Library\LEMCSPLib.h>
#include <Library\OEMEMLib.h>
#include "LenovoSpecialSwSmi.h"
#include <Library\LEMBoardLib.h>
#include <LEMChassisIntrusionLibSample.h>


/**
    Procedure:   DetectChassisIntrusion
    Description:  Check PAP and POP is presence 
    
    @param EAX = `SM' SHL 16 + DF20h 
                  BL = 01H ; detect chassis intrusion 
                  BL = 02H ; clear chassis intrusion flag, need password check(EDI) 
           EDI =  32-bit physical address of the hashed Administrator password buffer whose size is 12 bytes. If no password is set, this buffer should be filled with 0. If only Power-On password is set, the Power-On password is equal to the Administrator password. 
            
    @retval EAX - Bit 31: 1 = function not supported, 0 = function supported (newly added)
                  Bit 30: 1 = fail,    0 = success   (  instead of "EAX - Bit 30: 1 = Success,    0 = Fail" ) ; detect chassis intrusion 
            EAX - Bit0: 1= Chassis open ,0 = chassis closed 

**/
EFI_STATUS
DetectChassisIntrusion(
IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    BOOLEAN     ChassisIntrusionFlag = FALSE;
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMCheckChassisIntrusionRoutine(&ChassisIntrusionFlag);
#else
    Status = CheckChassisIntrusionRoutine(&ChassisIntrusionFlag);
#endif
#if LENOVO_ASSERT_EFI_ERROR
    ASSERT_EFI_ERROR(Status);
#endif
    if(EFI_ERROR(Status)){
        ChassisIntrusionFlag = FALSE;
        pOemSwSmiCpuState->RegEAX |= BIT30;
    }
    
    if(ChassisIntrusionFlag)
        pOemSwSmiCpuState->RegEAX |= BIT0;  //chassis intrusion open
    
    return Status;
}


/**
    Procedure:   ClearChassisIntrusionFlag
    Description: Check PAP and POP is presence 
    
    @param   EAX = `SM' SHL 16 + DF20h 
             BL = 01H ; detect chassis intrusion 
             BL = 02H ; clear chassis intrusion flag, need password check(EDI) 
             EDI =  32-bit physical address of the hashed Administrator password buffer whose size is 12 bytes. If no password is set, this buffer should be filled with 0. If only Power-On password is set, the Power-On password is equal to the Administrator password. 
            
    @retval  EAX - Bit 31: 1 = function not supported, 0 = function supported (newly added)
                   Bit 30: 1 = fail,    0 = success   (  instead of "EAX - Bit 30: 1 = Success,    0 = Fail" ) 
                  ; detect chassis intrusion 
             EAX - Bit0: 1= Chassis open ,0 = chassis closed 
  
**/
EFI_STATUS
ClearChassisIntrusionFlag(
IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
#if defined LEM_OEM_PORTING_STYLE && LEM_OEM_PORTING_STYLE == 1
    Status = LEMClearChassisIntrusionRoutine();
#else
    Status = ClearChassisIntrusionRoutine();
#endif
#if LENOVO_ASSERT_EFI_ERROR
    ASSERT_EFI_ERROR(Status);
#endif
    if(EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT30;
    }
    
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
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
