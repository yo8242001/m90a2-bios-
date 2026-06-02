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
// $Header:\Lenovo\OEMEM\HddSecurity\HdpEraseApp\HdpEraseAppTse.c   2012/12/1 16:54:53 DerekLun $
//
// $Revision: 1 $
//
// $Date:2012/12/1 16:54:57  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Lenovo\OEMEM\HddSecurity\HdpEraseApp\HdpEraseAppTse.c $
//
// 1. 2012/12/1 16:55:06	DerekLun
//   Support Lenovo HDP Erase Application Feature
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: HdpEraseAppTse.c
//
// Description: 
//		This file will be used by TSE
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <efi.h>
#include <AmiLib.h>
#include <AUTOID.h>
#include <AmiDxeLib.h>
#include "bootflow.h"
#include <GenericVar.h>
#include <HdpSetupScreenVfr.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN gEnterSetup;

VOID _BootFlowSetActiveControl( BOOT_FLOW *bootFlowPtr );
VOID _BootFlowSetActivePage( BOOT_FLOW *bootFlowPtr );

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
    Procedure:  ClearAPPFlag
    Description:This routine will Clear the HDP ERASE Enable flag, this flag is
                set by application.
        
    @param[in]
    
    @retval   
    
**/
void ClearAPPFlag(
)
{
	EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       SetupEnable = 0;

    Status = pRS->SetVariable (
                LEMHDPERASEAppEnableVarName,
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS \
                | EFI_VARIABLE_RUNTIME_ACCESS,
                0,
                &SetupEnable
                );

    return  ;
}
 
/**
    Procedure:  ClearSetupEnableFlag
    Description: This routine will Clear the Enter to SETUP Enable flag, this flag is
                 set by application.
        
    @param[in]
    
    @retval   
    
**/
void ClearSetupEnableFlag(
)
{
	EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       SetupEnable = 0;
    
    Status = pRS->SetVariable (
                LemEnterToSetupVarName,
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS \
                | EFI_VARIABLE_RUNTIME_ACCESS,
                0,
                &SetupEnable
                );

    return  ;
}
 
/**
    Procedure:  SetupEnablePresent
    Description:This routine will return if the SETUP_ENABLE flag is set or not
                This flag should be set by Application.
  
        
    @param[in]
    
    @retval   BOOLEAN
    
**/
BOOLEAN
SetupEnablePresent()
{
	EFI_STATUS	Status;
	UINTN		VariableSize;
	UINT8		data;

	VariableSize = sizeof(UINT8);
	Status = pRS->GetVariable (
	             LemEnterToSetupVarName,
                 &gLenovoGlobalVariableGuid,
                 NULL,
                 &VariableSize,
                 &data
                 );


	if(EFI_ERROR(Status) || data!=0x55)	return	FALSE;
	return	TRUE;
}
 
/**
    Procedure:  HdpEraseAppCommandPresent
    Description:This routine will return if the HDPERASE_SETUP_ENABLE flag is set or not
                This flag should be set by Application.
  
        
    @param[in]
    
    @retval   BOOLEAN
    
**/
BOOLEAN
HdpEraseAppCommandPresent()
{
	EFI_STATUS	Status;
	UINTN		VariableSize;
	UINT8		data;

	VariableSize = sizeof(UINT8);
	Status = pRS->GetVariable (
	             LEMHDPERASEAppEnableVarName,
                 &gLenovoGlobalVariableGuid,
                 NULL,
                 &VariableSize,
                 &data
                 );


	if(EFI_ERROR(Status) || data!=0x55)	return	FALSE;
	return	TRUE;
}
 
/**
    Procedure:  ProcessHdpAppRequest
    Description:This routine will handle 'enter to setup' request and 'Hdp Erase'
                Request.
  
        
    @param[in]
    
    @retval    
    
**/
VOID
ProcessHdpAppRequest(VOID)
{
	BOOT_FLOW bootFlowPtr;


	//check setup enable
	if(SetupEnablePresent())	{ClearSetupEnableFlag(); gEnterSetup =TRUE;}
	//
	//1.Check the hdp erase app request is present?
	//
	if(!HdpEraseAppCommandPresent())	return	;


	bootFlowPtr.PageClass = /*0x10;*/HDPERASE_FORM_SET_CLASS;
	bootFlowPtr.PageSubClass = 0;
	bootFlowPtr.PageFormID = /*HDD_SEC_CONFIG_FORM_ID;*/HDPERASE_FORMID;

	_BootFlowSetActivePage( (BOOT_FLOW*)&bootFlowPtr );
	_BootFlowSetActiveControl( (BOOT_FLOW*)&bootFlowPtr );

	ClearAPPFlag();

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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
