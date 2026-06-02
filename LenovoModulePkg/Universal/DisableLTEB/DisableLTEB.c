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
// $Header:\Lenovo\OEMEM\DisableLTEB\DisableLTEB.c   2013/6/3 16:47:15    Ivan $
//
// $Revision: 1.0 $
//
// $Date:2013/6/3 16:47:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Lenovo\OEMEM\DisableLTEB\DisableLTEB.c $
//
// 1. 2013/6/3 16:47:15 Ivan
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: DisableLTEB.c
//
// Description: 
//      create a ready to boot event to disable LegacyToEFIBoot functon.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <Dxe.h>
#include <Token.h>
#include <Setup.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#define SKIP_LTEB_EVENT_GUID  \
    {0x1461421A, 0x57C3, 0x4163, 0x9A, 0xFC, 0x53, 0x12, 0x29, 0xCA, 0x92, 0x52}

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
    Procedure:   EfiLibNamedEventSignal
    Description:  
 
    @param[in]EFI_GUID            *Name
    
    @retval  EFI_STATUS

**/
EFI_STATUS
EfiLibNamedEventSignal (
  IN EFI_GUID            *Name
  )
{
  EFI_STATUS  Status;
  EFI_HANDLE  Handle;

  Handle = NULL;
  Status = pBS->InstallProtocolInterface (
                  &Handle,
                  Name,
                  EFI_NATIVE_INTERFACE,
                  NULL
                  );
  ASSERT_EFI_ERROR (Status);

  Status = pBS->UninstallProtocolInterface (
                  Handle,
                  Name,
                  NULL
                  );
  ASSERT_EFI_ERROR (Status);

  return EFI_SUCCESS;
}
 
/**
    Procedure:   DisableLTEB
    Description:  
 
    @param[in]EFI_EVENT Event,
    @param[in]VOID          *Context
    
    @retval   

**/
VOID DisableLTEB(
	IN EFI_EVENT	Event,
	IN VOID			*Context
)
{
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT

    EFI_STATUS	Status = EFI_SUCCESS;
    EFI_GUID	gSetupGuid = SETUP_GUID;
    EFI_GUID    SkipLTEBProtocolGuid = SKIP_LTEB_EVENT_GUID;
    UINTN       VarSize = sizeof(SETUP_DATA);
    SETUP_DATA  SetupData;
    
    
    Status = pRS->GetVariable(L"Setup",&gSetupGuid, NULL, &VarSize, &SetupData);
    
    if(!EFI_ERROR(Status)){
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
        if(SetupData.BootOptionFilter == 1){//if Legacy Only,disable LTEB function
#else
        //if disable Csm module, means Pure EFI mode, then no need LTEB
        if(1){
#endif
            Status = EfiLibNamedEventSignal(&SkipLTEBProtocolGuid);
        }
    }
#endif
    
    return;
}    
/**
    Procedure:   DisableLTEB_EntryPoint
    Description:   create a ready to boot event to disable LegacyToEFIBoot functon.
    
    @param[in]EFI_HANDLE           ImageHandle
    @param[in]EFI_SYSTEM_TABLE    *SystemTable

    @retval  EFI_STATUS

**/
EFI_STATUS DisableLTEBEntryPoint(
	IN EFI_HANDLE		ImageHandle,
	IN EFI_SYSTEM_TABLE	*SystemTable
)
{
    EFI_STATUS  Status;
    EFI_EVENT	ReadyToBootEvent;

	InitAmiLib(ImageHandle, SystemTable);

    Status = CreateReadyToBootEvent(
 		TPL_CALLBACK,
 		DisableLTEB,
 		NULL,
		&ReadyToBootEvent
 		);

    return	Status;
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
