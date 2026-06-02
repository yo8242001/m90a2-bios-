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
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Library\OEMEMLib\OEMEMLibSmm.c
//
// $Revision: 1 $
//
// $Date:2015/06/15 10:04:58     $
//*************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Library\OEMEMLib\OEMEMLibSmm.c $
//
// 1. 2015/06/15 10:04:58	
//   Common Library for Lenovo/Think pkg&module
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: OEMEMLibSmm.c
//
// Description: 
//   This file include some library which are common for Lenovo/Think Pkg&modules
//
//<AMI_FHDR_END>
//************************************************************************


//------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------
#include <Efi.h>
#include <token.h>
#include <Dxe.h>
#include <Hob.h>
#include <AmiDxeLib.h>
#include <FFS.h>
#include <Library/OEMEMLib.h>
#include <LEMAcpi.h>
//------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------

/**
    Procedure:   EfiLibNamedEventSignal
    Description: Signal Special Event, Avoid redefinition error, only for LEM use.
     
    @param[in]EFI_GUID            *Name

    @retval EFI_STATUS

**/
EFI_STATUS
LEMEfiLibNamedEventSignal (
  IN EFI_GUID            *Name
  )
/*++

Routine Description:
  Signals a named event. All registered listeners will run.
  The listeners should register using EfiLibNamedEventListen() function.

  NOTE: For now, the named listening/signalling is implemented
  on a protocol interface being installed and uninstalled.
  In the future, this maybe implemented based on a dedicated mechanism.

Arguments:
  Name - Name to perform the signaling on. The name is a GUID.

Returns:
  EFI_SUCCESS if successfull.

--*/
{
  EFI_STATUS  Status;
  EFI_HANDLE  Handle;
  
  
  if(Name == NULL)  return  EFI_UNSUPPORTED;
  if(pSmst == NULL) return EFI_NOT_READY;
  
  Handle = NULL;
  Status = pSmst->SmmInstallProtocolInterface (
                  &Handle,
                  Name,
                  EFI_NATIVE_INTERFACE,
                  NULL
                  );
  if(EFI_ERROR(Status)) return  Status;
//  ASSERT_EFI_ERROR (Status);

  Status = pSmst->SmmUninstallProtocolInterface (
                  Handle,
                  Name,
                  NULL
                  );
//  ASSERT_EFI_ERROR (Status);

  return EFI_SUCCESS;
}

/**
    Stalls execution for a passed in number of microseconds

        
    @param PeiServices not used
    @param Microseconds the number of microseconds to stall execution

         
    @retval VOID

**/
//VOID LemDelay(VOID **PeiServices, UINT32 Microseconds)
//{
//    UINT64 DelayCount;
//    for (DelayCount = 0; DelayCount <= 10*Microseconds; DelayCount++);
//    return;
//}


/**
    Show the Windows sleeping state using Arg0 

    @param none

    @retval EFI_SUCCESS     Windows OS doing S4 or S5
            EFI_UNSUPPORTED Windows Sleeping state stored in PTS Arg0 is neither 4 or 5
            EFI_NOT_READY   GetVariable failed

**/
extern ACPI_SLEEPING_STATE_OPERATION_REGION      *mOsSleepStateTableAddr ; 

EFI_STATUS
StoreOsSleepingStates ()
{
    UINTN               *mWMIAddr = NULL;
    EFI_STATUS          Status    = EFI_SUCCESS ;
    UINTN               VariableSize;
    ACPI_SLEEPING_STATE_OPERATION_REGION    *SleepingState = NULL;
    
    
    VariableSize = sizeof(UINTN);
    Status = pRS->GetVariable(L"SleepStateMemAddr",
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &VariableSize,
                    &mWMIAddr);
    LEM_DEBUG (( DEBUG_VERBOSE , "[WMI] GetVariable WMIAcpiMemAddr %r \n",Status));
    if (EFI_ERROR(Status)) return EFI_NOT_READY;
    
    SleepingState = (ACPI_SLEEPING_STATE_OPERATION_REGION *)mWMIAddr;
    
    if(SleepingState->SleepingState == 04)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lem] Sleeping state = 04 \n"));
        return EFI_SUCCESS;
    }
    if(SleepingState->SleepingState == 05)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lem] Sleeping state = 05 \n"));
        return EFI_SUCCESS;
    }
    
    //Using global variable mOsSleepStateTableAddr
    /*
    if(mOsSleepStateTableAddr->SleepingState == 04)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lem] Sleeping state = 04 \n"));
        //return EFI_SUCCESS;
    }
    if(mOsSleepStateTableAddr->SleepingState == 05)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lem] Sleeping state = 05 \n"));
        //return EFI_SUCCESS;
    }
    */
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lem] Neither S4 nor S5 \n"));
    return EFI_UNSUPPORTED;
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
