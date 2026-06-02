//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
// $Header: /Alaska/SOURCE/Modules/Whea/WheaEinj.c 6     7/25/11 2:27a Manishj $
//
// $Revision: 6 $
//
// $Date: 7/25/11 2:27a $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/SOURCE/Modules/Whea/WheaEinj.c $
// 
// 6     7/25/11 2:27a Manishj
// [TAG]  		EIP63203
// [Category]  	Bug Fix
// [Severity]  	Minor
// [Symptom]  	Redhat Linux 6.1 reports APEI: Can not request iomem region
// <0000000079b3003e-0000000079b3003f> for GARs.
// [RootCause]  	Use of memory type as EfiACPIMemoryNVS to allocate memory
// for error records and addresses in the ERST.
// [Solution]  	Change memory type allocated error records and addresses
// in the ERST is changed from EfiACPIMemoryNVS to EfiReservedMemoryType.
// This resolved the error message. 
// [Files]  		WheaHest.c
// WheaErst.h
// WheaErst.c
// WheaEinj.c
// Whea.h
// 
// 1     4/13/07 5:14p Koti
//
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		WheaEinj.c
//
// Description:	Updates the Error Injection ACPI Table and contains the Handler for error injection 
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>


#include "WheaEinj.h"

extern	WHEA_MODULE_PRIVATE_DATA	*mWheaData;

INIT_WHEA_NMI_HOOK* InitWheaNmiHookList[] = {INIT_WHEA_NMI_HOOK_LIST NULL};

UINT64			*mTrigActTblOffset;
WHEA_EINJ_REGISTERS	*EINJInjActMemRegAddr;
UINT8			*TrigErrActPtr;

WHEA_EINJ_ACPI_TABLE EinjTable = { 

  //AcpiHeader 
  {EINJ_SIG,sizeof(WHEA_EINJ_ACPI_TABLE),ACPI_REV1,0,"AMI",0x4a4e49452E494D41,0,0x2E494D41,0},
	 
  //Inj Header
  {sizeof (WHEA_SERIALIZATION_HEADER), WHEA_RESERVED,WHEA_EINJ_INSTR_ENTRIES},

  {  
    //EinjBeginInject
    {BEGIN_INJECT_OPERATION, WHEA_WRITE_REG_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0, 
     0, WHEA_BYTE_MASK },

    //EinjGetTriggerErrActionTable
    {GET_TRIGGER_ERROR_ACTION_TABLE, WHEA_READ_REG,WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM , REG_BIT_WIDTH_QWORD, REG_BIT_OFFSET0, WHEA_ACCESS_QWORD, 0, 
     0, WHEA_QWORD_MASK},

    //EinjSetErrorType
    {SET_ERROR_TYPE, WHEA_WRITE_REG, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM , REG_BIT_WIDTH_DWORD, REG_BIT_OFFSET0, WHEA_ACCESS_DWORD, 0, 
     0, WHEA_DWORD_MASK},

    //EinjGetErrorType
    {GET_ERROR_TYPE, WHEA_READ_REG, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_DWORD, REG_BIT_OFFSET0, WHEA_ACCESS_DWORD, 0, 
     0, WHEA_DWORD_MASK},

    //EinjEndOperation
    {END_OPERATION, WHEA_WRITE_REG_VALUE, WHEA_CLEAR_FLAG ,WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_WORD, REG_BIT_OFFSET0, WHEA_ACCESS_WORD , 0, 
     0, WHEA_WORD_MASK},

    //EinjExecOperation
    {EXECUTE_OPERATION, WHEA_WRITE_REG_VALUE,WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSIO, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE,SMIPORT,
     EINJ_BEGIN_INJ_CMD, WHEA_BYTE_MASK},

    //EinjCheckBusyStatus
    {CHECK_BUSY_STATUS, WHEA_READ_REG_VALUE, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_BYTE, REG_BIT_OFFSET0, WHEA_ACCESS_BYTE, 0,
     01,WHEA_CHK_BUSY_STS_MASK },

    //EinjGetCommandStatus
    {GET_COMMAND_STATUS, WHEA_READ_REG, WHEA_CLEAR_FLAG, WHEA_RESERVED,
     WHEA_ENTRY_ADDRID_SYSMEM, REG_BIT_WIDTH_WORD, REG_BIT_OFFSET0, WHEA_ACCESS_WORD, 0, 
     0, WHEA_GET_CMD_STS_MASK }

  }

};

TRIG_ERR_ACT	TrigErrActTable ={sizeof (TRIG_ERR_ACT),0,sizeof (TRIG_ERR_ACT),0}; 


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name:    InitWheaNmiHook
//
// Description:
//  This routine calls the hooks registered for NMI.
//
// Input:
// VOID
//
// Output:
//  EFI_STATUS
//      EFI_SUCCESS - Function call success. 
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
InitWheaNmiHook (
 
)
{
    EFI_STATUS	Status= EFI_SUCCESS;
    UINTN i;
    for(i=0; InitWheaNmiHookList[i]; i++) {
         Status = InitWheaNmiHookList[i]();
    }
    return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure: WheaEinjInit
//
// Description:Sets error injection capabilities of the platform,Creates Einj  Address Range,
//	       Updates the Einjtable information .Copies the Einj table to boot memory space,
//	       Updates the ACPI table address in WHEA private data structure which is shared 
//	       by a protocol interface
//
// Input: None
//
// Output:  Status - Out of resources if allaocate pool fails
//           Success otherwise  	
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
WheaEinjInit(
)
{

  EFI_STATUS 		Status;
  WHEA_EINJ_ACPI_TABLE  *EinjTablePtr;

  //
  //Create Einj  Address Range and Buffer to be used by Einj serial instruction
  //
  Status = gBS->AllocatePool(EfiReservedMemoryType, sizeof(WHEA_EINJ_REGISTERS) ,&EINJInjActMemRegAddr);  
  if (EFI_ERROR(Status)) {
    return EFI_OUT_OF_RESOURCES;
  }

  WheaZeroMemory(EINJInjActMemRegAddr, sizeof(WHEA_EINJ_REGISTERS));


  EinjTable.InjectionInstEntry[0].RegisterRegion.Address  = (UINT64) ((UINTN)&EINJInjActMemRegAddr -> EinjBeginInjReg);
  EinjTable.InjectionInstEntry[1].RegisterRegion.Address  = (UINT64) ((UINTN)&EINJInjActMemRegAddr -> EinjGetTriActTblReg);
  EinjTable.InjectionInstEntry[2].RegisterRegion.Address  = (UINT64) ((UINTN)&EINJInjActMemRegAddr -> EinjSetErrTypeReg);
  EinjTable.InjectionInstEntry[3].RegisterRegion.Address  = (UINT64) ((UINTN)&EINJInjActMemRegAddr -> EinjGetErrTypeReg);
  EinjTable.InjectionInstEntry[4].RegisterRegion.Address  = (UINT64) ((UINTN)&EINJInjActMemRegAddr -> EinjEndOperReg);
  EinjTable.InjectionInstEntry[6].RegisterRegion.Address  = (UINT64) ((UINTN)&EINJInjActMemRegAddr -> EinjChkBusyStsReg);
  EinjTable.InjectionInstEntry[7].RegisterRegion.Address  = (UINT64) ((UINTN)&EINJInjActMemRegAddr -> EinjCmdStsReg);

  //
  //set error injection capabilities of the platform	
  //	
  EINJInjActMemRegAddr->EinjGetErrTypeReg = MEM_CORRECTABLE | MEM_UNCORRECTABLE_FATAL;



  //
  //Copy EINJ ACPI table to boot memory space
  //
  Status = gBS->AllocatePool (EfiBootServicesData, sizeof(WHEA_EINJ_ACPI_TABLE), &EinjTablePtr);
  if (EFI_ERROR(Status)) {
    return Status;
  }
  gBS->CopyMem(EinjTablePtr, &EinjTable, sizeof(WHEA_EINJ_ACPI_TABLE));

  mWheaData->Einj = EinjTablePtr;

  
  Status = gBS->AllocatePool(EfiReservedMemoryType, sizeof (TRIG_ERR_ACT),&TrigErrActPtr);
   if (EFI_ERROR(Status)) {
    return EFI_OUT_OF_RESOURCES;
  }
  
  gBS -> CopyMem (TrigErrActPtr ,&TrigErrActTable,sizeof (TRIG_ERR_ACT));

 
  return EFI_SUCCESS;

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure: EinjLog
//
// Description:Fills the error info for injected error and calls fucntion to log error
//
// Input:  ErrorType - The type of error that needs to be injected
//
// Output: None
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
EinjLog (
IN UINT32 ErrorType
)
{
  PLATFORM_MEM_ERR_SEC      MemErrorData;
  EFI_STATUS                Status;
  EFI_WHEA_PROTOCOL         *SmmWheaProtocolInterface = NULL;
  //
  // Locating the SmmWheaProtocol.
  //
  Status = gSmst->SmmLocateProtocol (
          &gEfiSmmWheaProtocolGuid,
          NULL,
          &SmmWheaProtocolInterface );
  DEBUG ((EFI_D_INFO, "Locating gEfiSmmWheaProtocolGuid Status: %r\n", Status));
  if(!EFI_ERROR(Status)){
      if (ErrorType == MEM_UNCORRECTABLE_FATAL ) {
          //
          //Logging a Uncorrectable Fatal error
          //
          MemErrorData.ValidBits = 0xA9;
          MemErrorData.ErrSts = 0x400;
          SmmWheaProtocolInterface->WheaErrLog(ErrorType,ERR_SEVERITY_FATAL,&MemErrorData);
          } 
      else {
          //
          //Logging a parity memory error of correctable type
          //
          MemErrorData.MemErrType = 0X08;
          MemErrorData.ValidBits = 0x000004000;
          SmmWheaProtocolInterface->WheaErrLog(ErrorType ,ERR_SEVERITY_CORRECTED,&MemErrorData);
          }
  }
  return Status;
}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Procedure: EinjSWSMIHandler
//
// Description:This is the EINJ Software SMI handler that OS calls on injection of error.
//		Invoked on reads from SW SMI port with value EINJ_BEGIN_INJ_CMD	
//
// Input:  DispatchHandle  - EFI Handle
//         DispatchContext - Pointer to the EFI_SMM_SW_DISPATCH_CONTEXT  
//
// Output:  None
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
EFIAPI
 EinjSWSMIHandler (
  IN EFI_HANDLE                        DispatchHandle,
  IN CONST EFI_SMM_SW_REGISTER_CONTEXT *RegisterContext,
  IN OUT EFI_SMM_SW_CONTEXT            *DispatchContext,
  IN OUT UINTN                         *CommBufferSize
)
{

  UINT32                ErrorType;
  UINT16                OperationStatus = EINJ_CMD_INVALID_ACCESS;
  EFI_STATUS            Status=EFI_SUCCESS;

  //
  // Set busy status bit
  //
  EINJInjActMemRegAddr->EinjChkBusyStsReg = WHEA_SET_BUSY_BIT;

  //
  //Get Injection error type
  //   
  ErrorType = EINJInjActMemRegAddr->EinjSetErrTypeReg;

  //
  //set BlockStatus and ErrorSeverity of Generic Error Status Block
  //   
  //Set the data of Error status block and Generic error data entry
  //
  if ((ErrorType == MEM_UNCORRECTABLE_FATAL ) || (ErrorType == MEM_CORRECTABLE )) { 
    OperationStatus = EINJ_CMD_SUCCEESS;
    
  
    Status = EinjLog(ErrorType); 
 
    //
    //Set address of trigger action table
    //
    EINJInjActMemRegAddr->EinjGetTriActTblReg = (UINT64)((UINTN)TrigErrActPtr);
  }

  //
  //Set action command status	
  //
  EINJInjActMemRegAddr->EinjCmdStsReg = OperationStatus;

  //
  // Clear busy status bit
  //	
  EINJInjActMemRegAddr->EinjChkBusyStsReg = WHEA_RESET_BUSY_BIT;

  if(!EFI_ERROR(Status)){
      //
      //If Uncorrectable fatal error Generate NMI
      //
      if (ErrorType == MEM_UNCORRECTABLE_FATAL ) {
          Status = InitWheaNmiHook ();
      }
  }
  return Status;
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

