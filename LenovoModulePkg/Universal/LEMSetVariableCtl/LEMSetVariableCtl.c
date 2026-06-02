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
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	LEMSetVariableCtl.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <Efi.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\SmmServiceProtocol.h>
#include <Protocol\LegacyBiosExt.h>
#include <AMIVfr.h>
#include "LEMSetVariableCtl.h"

#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
#ifndef LTEB_GUID
#define LTEB_GUID  \
    {0xC8BCA618, 0xBFC6, 0x46B7, 0x8D, 0x19, 0x83, 0x14, 0xE2, 0xE5, 0x6E, 0xC1}
#endif
#endif	//#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT

/**
     Procedure:   InSmmFunction
     Description:  
     
     @param 
     
     @retval   
**/
EFI_STATUS InSmmFunction(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	
    GET_SET_IN_LENOVO_SMI_PROTOCOL *LGetSetInLenovoSmiProtocol = NULL;
    EFI_HANDLE  gIsInLenovoSmiProtocolHandle = NULL;
	EFI_GUID    gEfiIsInLenovoSmiProtocolGuid = EFI_IS_IN_LENOVO_SMI_PROTOCOL_GUID;

	if(!pSmst) return EFI_DEVICE_ERROR; //not in SMM
	
	//PERF_START (NULL,"LEMSetVariableCtl InSmmFunction", NULL, 0);

	Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(BOOLEAN), &WhetherIsInLemSmiNow);
	if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;
	LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SmmAllocatePool %r",Status));
	*WhetherIsInLemSmiNow = FALSE;    //Init to FALSE

    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(GET_SET_IN_LENOVO_SMI_PROTOCOL), &LGetSetInLenovoSmiProtocol);
    if(EFI_ERROR(Status)) return EFI_UNSUPPORTED;
    
	LGetSetInLenovoSmiProtocol->SetInLenovoSmi = Set_IS_IN_LENOVO_SMI;
	LGetSetInLenovoSmiProtocol->GetInLenovoSmi = Get_IS_IN_LENOVO_SMI;

    Status = pSmst->SmmInstallProtocolInterface(
                    &gIsInLenovoSmiProtocolHandle,
                    &gEfiIsInLenovoSmiProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    LGetSetInLenovoSmiProtocol
	                );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] SmmInstallProtocolInterface %r \n",Status));

    //PERF_END (NULL,"LEMSetVariableCtl InSmmFunction", NULL, 0);
	return Status;
}
 
/**
     Procedure:   NotInSmmFunction
     Description:  
     
     @param 
     
     @retval   
**/
EFI_STATUS NotInSmmFunction(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;  

	EFI_GUID guidTseSetupEnter = AMITSE_SETUP_ENTER_GUID;
    EFI_EVENT   SetupEnterEvent;
	VOID        *pSetupRegistration;

    EFI_EVENT   AMILegacyBootEvent;
	EFI_EVENT	ReadyToBootEvent;
    VOID		*Registration;

#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
	EFI_GUID    pLTEBGuid = LTEB_GUID;	
    EFI_EVENT   Event;
#endif	//#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] NotInSmmFunction entry..\n"));
	
	//PERF_START (NULL,"LEMSetVariableCtl NotInSmmFunction", NULL, 0);
	//Set LemIsNotInRunTimeNow when EnterSetup
    Status = RegisterProtocolCallback(
        	&guidTseSetupEnter, LemIsNotInRunTimeNow,
        	NULL,&SetupEnterEvent, &pSetupRegistration
        );

	//Set LemIsInRunTimeNow when LegacyBoot
    Status = RegisterProtocolCallback(
        	&gAmiLegacyBootProtocolGuid,
        	LemIsInRunTimeNow,
        	NULL, &AMILegacyBootEvent, &Registration
    );

	//Set LemIsInRunTimeNow when ReadyToBoot
	Status = CreateReadyToBootEvent(
			TPL_CALLBACK,
			LemIsInRunTimeNow,
			NULL,
			&ReadyToBootEvent 
	);

#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT
	//Clear LemIsNotInRunTimeNow when LegacyToEfi function support
    Status = pBS->CreateEventEx( EVT_NOTIFY_SIGNAL,
			TPL_CALLBACK,
			LemIsNotInRunTimeNow,
			NULL,
			&pLTEBGuid,
			&Event);
#endif	//#if defined LEGACY_TO_EFI_DEFAULT && LEGACY_TO_EFI_DEFAULT

    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] NotInSmmFunction exit..\n"));
	
	//PERF_END (NULL,"LEMSetVariableCtl NotInSmmFunction", NULL, 0);
	return EFI_SUCCESS;
}
 
/**
     Procedure:   LNVSmiSetVariableControlEntry
     Description:  DXE Entry Point for LNVSmiSetVariableControl Driver. 
     
     @param EFI_HANDLE          - ImageHandle
     @param EFI_SYSTEM_TABLE*   - SystemTable
     
     @retval  EFI_STATUS 
**/
EFI_STATUS
LNVSmiSetVariableControlEntry (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    InitAmiLib(ImageHandle, SystemTable);

    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NotInSmmFunction);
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
