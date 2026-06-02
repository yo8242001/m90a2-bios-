//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.            **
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
//<AMI_FHDR_START>
//
// Name:  SmmWheaInit.c
//
// Description:	This file contains SMM related Whea code
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#include "SmmWheaInit.h"
#include "WheaErst.h"
#include "WheaEinj.h"


WHEA_MODULE_PRIVATE_DATA   *mWheaData;
WHEA_INTERFACE             *mWheaInterface,*mNonSmmWheaInterface;
EFI_EVENT                    gReadyToBootEvent;


//
//Uncorrectable Generic Hardware error source
//
GEN_HW_ERRSOURCE 	UncorrErrSource = {

     GEN_HW_ERR_TYPE, SOURCE_ID0, RELATED_SOURCE_ID_NO_ALT, RECORD_SECTION_ENABLE,
     ERR_SOURCE_ENABLED, RECORDS_PREALLOCATE1, SECTIONS_PER_RECORD1,4096 ,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_QWORD, REG_BIT_OFFSET0, WHEA_ACCESS_QWORD, 0,
     NOTIFY_TYPE_NMI, sizeof (HW_ERR_NOTIFY), 0, 0, INT_VECTOR_NMI, 0,0,0,0 ,4096
};

//
//Correctable Generic Hardware error source
//
GEN_HW_ERRSOURCE 	CorrErrSource = {
     GEN_HW_ERR_TYPE, SOURCE_ID1, RELATED_SOURCE_ID_NO_ALT, RECORD_SECTION_ENABLE,
     ERR_SOURCE_ENABLED, RECORDS_PREALLOCATE1, SECTIONS_PER_RECORD1, 4096,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_QWORD, REG_BIT_OFFSET0, WHEA_ACCESS_QWORD, 0,
     NOTIFY_TYPE_POLLED, sizeof (HW_ERR_NOTIFY),0x3e,POLL_INTERVAL, INT_VECTOR_NMI,0,0,0,0, 4096
};

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure:   WheaZeroMemory
//
// Description: Clears the buffer
//
// Input:       void    *Buffer,
//              UINTN   Size
//
// Output:      None
//
// Modified:
//
// Referrals:
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
void
WheaZeroMemory (
    void                            *Buffer,
    UINTN                           Size
 )
{
    UINT8   *Ptr;
    Ptr = Buffer;
    while (Size--) {
        *(Ptr++) = 0;
    }
}




//<AMI_PHDR_START>
//---------------------------------------------------------------------------
//
// Procedure: SmmInitializeWhea
//
// Description: Entry point for Whea driver.If Whea is enabled in setup,installs the 
//         	Wheaprotocol.Initialize respective WHEA components    
// Input: 
//  ImageHandle     - The firmware allocated handle for the EFI image.
//  SystemTable     - A pointer to the EFI System Table.
//
// Output: 
//	  EFI_STATUS always returns EFI_SUCCESS 
//
//---------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
SmmInitializeWhea (
  IN EFI_HANDLE             ImageHandle,
  IN EFI_SYSTEM_TABLE       *SystemTable
  )
{

 EFI_STATUS			              Status;
 EFI_SMM_SW_DISPATCH2_PROTOCOL *SwDispatch = NULL;
EFI_SMM_SW_REGISTER_CONTEXT   SwContext;
 EFI_HANDLE                    SwHandle;
  EFI_HANDLE                    NewHandle;
    EFI_WHEA_PROTOCOL		*WheaProtocol;

    Status = gSmst->SmmAllocatePool(EfiRuntimeServicesData,sizeof(WHEA_INTERFACE),&mWheaInterface);
    if (EFI_ERROR(Status)) {
      return Status;
    }


    Status = gBS->LocateProtocol(&gEfiWheaProtocolGuid, NULL, &WheaProtocol);

  if (EFI_ERROR (Status)) {
      DEBUG ((EFI_D_ERROR, "Couldn't find gEfiWheaProtocolGuid protocol: %r\n", Status));
      return Status;
    }
    mNonSmmWheaInterface = WHEA_INTERFACE_INSTANCE_FROM_THIS(WheaProtocol);
  mWheaInterface->WheaData= mNonSmmWheaInterface->WheaData;
  mWheaData = mWheaInterface->WheaData;
    //
    // Install SW SMI handlers, Handler functions are available in respective 
    // source files.
    //

    Status = gSmst->SmmLocateProtocol (&gEfiSmmSwDispatch2ProtocolGuid, NULL, &SwDispatch);
    if (EFI_ERROR (Status)) {
      //DEBUG ((EFI_D_ERROR, "Couldn't find SmmSwDispatch protocol: %r\n", Status));
      return Status;
    }  


    SwContext.SwSmiInputValue = ERST_EXECUTE_OPERATION_CMD;
    Status = SwDispatch->Register (SwDispatch, ErstSWSMIHandler, &SwContext, &SwHandle);
    ASSERT_EFI_ERROR(Status);
   

    SwContext.SwSmiInputValue	= EINJ_BEGIN_INJ_CMD;
    Status	= SwDispatch->Register(SwDispatch, EinjSWSMIHandler, &SwContext, &SwHandle);
    ASSERT_EFI_ERROR(Status);
   

    //
    //Initialize respective WHEA components
    //+ create ACPI tables and save their address to mWheaData it will
    //  be addeded to RSDT by SetWheaAcpiTables function
    //+ Allocate respective component run time memory, initialize
    //  global variables
    //

    WheaErstInit();
    WheaEinjInit();

    //
    //Add Generic Hardware Error Source (One for correctable and Uncorrectable by default to support Einj).
    //This can be used by all drivers to log generic error data.
    //
    WheaProtocol->AddHestErrorSource(WheaProtocol, (UINT8*)&UncorrErrSource, 0, GEN_HW_ERR_TYPE);
    WheaProtocol->AddHestErrorSource(WheaProtocol, (UINT8*)&CorrErrSource, 0, GEN_HW_ERR_TYPE);


  mWheaInterface->EfiWheaProtocol.AddBertErrorRecord= 0;
  mWheaInterface->EfiWheaProtocol.AddHestErrorSource= 0;
  mWheaInterface->EfiWheaProtocol.WheaErrLog        = &WheaLogErrInfo;
  mWheaInterface->Signature = EFI_WHEA_INTERFACE_SIGNATURE;

    NewHandle = NULL;
    Status = gSmst->SmmInstallProtocolInterface (
                   &NewHandle,
                   &gEfiSmmWheaProtocolGuid ,
                   EFI_NATIVE_INTERFACE,
                   &(mWheaInterface->EfiWheaProtocol)
                   );


  return EFI_SUCCESS;

}
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2011, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
