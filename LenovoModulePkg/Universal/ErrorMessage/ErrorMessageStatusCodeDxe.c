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
// $Header:\Universal\LEMStatusCode\LEMStatusCodeCommon.c   2013/10/31 17:56:25   $
//
// $Revision: 1 $
//
// $Date: 2013/10/31 17:56:38 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMStatusCode\LEMStatusCodeCommon.c $
//
// 1. 2013/10/31 17:56:41	
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMStatusCodeCommon.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\LegacyBiosExt.h>
#include "ErrorMessageStatusCode.h"
#include <Protocol\LEMErrorMessage.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
BOOLEAN ErrorPresence8998 = FALSE;
BOOLEAN ErrorPresence8999 = FALSE;

EFI_GUID        gEfiErrorStringTableProtocolGuid = EFI_ERROR_STRING_TABLE_PROTOCOL_GUID;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

STATUS_CODE_TO_BYTE_MAP* ErrorMessageCheckPointStatusCodes[] =
{
    //#define EFI_PROGRESS_CODE 0x00000001
    CHECKPOINT_PROGRESS_CODES_MAP,
    //#define EFI_ERROR_CODE 0x00000002
    CHECKPOINT_ERROR_CODES_MAP
    //#define EFI_DEBUG_CODE 0x00000003
};

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:    ProgramErrorStringTable
    Description:  Event to Program mErrorStringTable[] in ErrorMessage.c
        
    @param[in]EFI_EVENT     Event
    @param[in]VOID          *Context
    
    @retval VOID
    
**/
VOID ProgramErrorStringTable(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    LENOVO_ERROR_STRING_TABLE_PROTOCOL      *gLenovoErrorStringTableProtocol = NULL;
    BOOLEAN         ErrorPresence = FALSE;
    
    if(Event) pBS->CloseEvent(Event);
    
    Status = pBS->LocateProtocol(&gEfiErrorStringTableProtocolGuid, NULL, &gLenovoErrorStringTableProtocol);
    if(EFI_ERROR(Status)) return;
    
    if(ErrorPresence8998 == TRUE){
        gLenovoErrorStringTableProtocol->GetSetErrorPresenceInErrorTable(0x8998, TRUE, &ErrorPresence);     //Get ErrorPresence
        if(!ErrorPresence){  //ErrorPresence is FALSE
            ErrorPresence = TRUE;
            gLenovoErrorStringTableProtocol->GetSetErrorPresenceInErrorTable(0x8998, FALSE, &ErrorPresence);    //Set ErrorPresence
        }
    }
    
    if(ErrorPresence8999 == TRUE){
        gLenovoErrorStringTableProtocol->GetSetErrorPresenceInErrorTable(0x8999, TRUE, &ErrorPresence);     //Get ErrorPresence
        if(!ErrorPresence){  //ErrorPresence is FALSE
            ErrorPresence = TRUE;
            gLenovoErrorStringTableProtocol->GetSetErrorPresenceInErrorTable(0x8999, FALSE, &ErrorPresence);    //Set ErrorPresence
        }
    }
    
    return;
}

/**
    Procedure:    ErrorMessageSimpleStatus
    Description:  Simple Status Code handler that generates beep codes for a certain types of
                  progress and error codes defined by the BEEP_PROGRESS_CODES_MAP and BEEP_ERROR_CODES_MAP mapping tables.
  
    @param[in]EFI_PEI_SERVICES *PeiServices, - pointer to the PEI Boot Services table
    @param[in]EFI_STATUS_CODE_TYPE Type - the type and severity of the error that occurred
    @param[in]EFI_STATUS_CODE_VALUE Value - the Class, subclass and Operation that caused the error
    
    @retval EFI_STATUS
    
**/
EFI_STATUS ErrorMessageSimpleStatus(
    IN VOID *PeiServices,
    IN EFI_STATUS_CODE_TYPE Type, IN EFI_STATUS_CODE_VALUE Value
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINT8           n;
    UINT32          CodeTypeIndex = STATUS_CODE_TYPE(Type) - 1;
    EFI_EVENT       Event;
    VOID            *Registration;
    static BOOLEAN  RunOnce = FALSE;
    
    
    if (CodeTypeIndex >= sizeof(ErrorMessageCheckPointStatusCodes)/sizeof(STATUS_CODE_TO_BYTE_MAP*) )
        return EFI_SUCCESS;
    
    n=FindByteCode(ErrorMessageCheckPointStatusCodes[CodeTypeIndex],Value);
    
    if(!RunOnce){
        Status = RegisterProtocolCallback(
                &gEfiErrorStringTableProtocolGuid,
                ProgramErrorStringTable,
                NULL, &Event, &Registration
            );
        
        RunOnce = TRUE;
    }
    
    if( (Type & EFI_ERROR_CODE) != EFI_ERROR_CODE ) return EFI_SUCCESS;
    
    if(DXE_LEGACY_OPROM_NO_SPACE == Value) ErrorPresence8998 = TRUE;
    if(DXE_PCI_BUS_OUT_OF_RESOURCES == Value) ErrorPresence8999 = TRUE;
    
    return EFI_SUCCESS;
}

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
