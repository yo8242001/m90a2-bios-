//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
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

//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:  WheaErrorLib.c
//
// Description:
//  This file provides function to update the error block of generic Hardware
//  error source and enables to view the log in vent viewer when error occurs 
//
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>


#include "WheaErrorLib.h"


extern WHEA_HEST_ACPI_TABLE HestTable;
extern GEN_HW_ERRSOURCE UncorrErrSource;
extern GEN_HW_ERRSOURCE CorrErrSource;



//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name :  WheaLogErrInfo
//
// Description:
//  The error data block is updated based on error type
//
// Input:
//  IN UINT32 ErrorType      - The type of error that needs to be injected
//  IN UINT32 ErrorSeverity  - The Data of the Error thats needs to be injected
//  IN VOID   *ErrData       - Severity of the error 
// Output:
//  None
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
VOID
WheaLogErrInfo(
IN UINT32 ErrorType,
IN UINT32 ErrorSeverity,
IN VOID   *ErrData
)
{

  GEN_ERR_DATA_ENTRY     *ErrEntry;
  PLATFORM_MEM_ERR_SEC   *MemErrData;
  PCIE_ERROR_DATA        *PcieErrData;
  PCIX_BUS_ERR_SEC       *PcixBusErrData;
  PCI_PCIX_COM_ERR_SEC   *PcixComErrData;
  GEN_ERR_STS            *ErrStsBlkPtr;



  if (ErrorSeverity == ERR_SEVERITY_FATAL) {
    //
    // Get the offset for the Generic Error Status Block of the Uncorrectable Block (from the error status pointer)
    //
    ErrStsBlkPtr = (GEN_ERR_STS *) (UncorrErrSource.RegisterRegion.Address  + sizeof(UINT64));

    ErrStsBlkPtr->BlockSts      = UNCORRECTABLE_ERR_VALID;  //11
    ErrStsBlkPtr->ErrSeverity   = ERR_SEVERITY_FATAL;

    //
    // Get the offset for the Generic Error Data Entry of the Uncorrectable Block 
    //
    ErrEntry = (GEN_ERR_DATA_ENTRY *) ((UINTN)ErrStsBlkPtr + sizeof(GEN_ERR_STS));

    ErrEntry->ErrorSeverity = ERR_SEVERITY_FATAL; 
    ErrEntry -> Revison = REVISION_HEST;
    ErrEntry -> ValidBits = FRU_STRING_VALID;
    ErrEntry -> Flags     = FLAG_PRIMARY;
    Strcpy( &ErrEntry -> FRU_Text[0],"UncorrectedErr");

  } else {

    //
    // Get the offset for the Generic Error Status Block of the Correctable Block (from  the error status pointer)
    //
     ErrStsBlkPtr = (GEN_ERR_STS *) (CorrErrSource.RegisterRegion.Address + sizeof(UINT64)) ;

     ErrStsBlkPtr->BlockSts 	= CORRECTABLE_ERR_VALID;
     ErrStsBlkPtr->ErrSeverity 	= ERR_SEVERITY_CORRECTED;

    //
    // Get the offset for the Generic Error Data Entry of the Correctable Block
    //
    ErrEntry = (GEN_ERR_DATA_ENTRY *) ((UINTN)ErrStsBlkPtr + sizeof(GEN_ERR_STS));


    ErrEntry->ErrorSeverity  = ERR_SEVERITY_CORRECTED;
    ErrEntry -> Revison      = REVISION_HEST;
    ErrEntry -> ValidBits    = FRU_STRING_VALID;
    ErrEntry -> Flags        = FLAG_PRIMARY;
    Strcpy(&ErrEntry -> FRU_Text[0],"CorrectedErr");


  }
  switch (ErrorType) {

    case MEM_UNCORRECTABLE_FATAL:
    case MEM_CORRECTABLE:

      //
      // Calculate offset for Uncorrectable Error Block
      //  
      MemErrData = (PLATFORM_MEM_ERR_SEC *) ((UINTN)ErrEntry + sizeof(GEN_ERR_DATA_ENTRY));

      //
      // Uncorrected Generic Error Status Block
      //
      ErrStsBlkPtr->DataLen = sizeof (GEN_ERR_DATA_ENTRY)+sizeof (PLATFORM_MEM_ERR_SEC);

      //
      // Set error section type GUID
      //
      CopyMem(&ErrEntry->SectionType, &gEfiWheaPlatformMemoryErrorSectionGuid, sizeof(EFI_GUID));

      // 
      // Adjust Error status block error data size to add new error log
      //
      ErrEntry->ErrDataLen = sizeof(PLATFORM_MEM_ERR_SEC);

      //
      // Set valid Error data fields
      //
      CopyMem(MemErrData, ErrData, sizeof(PLATFORM_MEM_ERR_SEC));

      break;


    case PCIE_UNCORRECTABLE_FATAL:
    case PCIE_CORRECTABLE:
       
      //
      // Calculate offset for next error data log  
      //
      PcieErrData = (PCIE_ERROR_DATA *) ((UINTN)ErrEntry + sizeof(GEN_ERR_DATA_ENTRY));
    
      //
      // Uncorrected Generic Error Status Block
      //
      ErrStsBlkPtr->DataLen       = sizeof (GEN_ERR_DATA_ENTRY)+sizeof (PCIE_ERROR_DATA);

      //
      // Adjust Error status block error data size to add new error log
      //
      ErrEntry->ErrDataLen = sizeof(PCIE_ERROR_DATA);

      //
      // Set error section type GUID
      //
      CopyMem(&ErrEntry->SectionType, &gEfiWheaPcieErrorSectionGuid, sizeof(EFI_GUID));
   
      //
      // Set Error data fields
      //
      CopyMem(PcieErrData, ErrData, sizeof(PCIE_ERROR_DATA));
          
      break;

     case PCIE_BUS_UNCORRECTABLE_FATAL:
     case PCIE_BUS_CORRECTABLE:

      //
      // Calculate offset for next error data log
      //
      PcixBusErrData = (PCIX_BUS_ERR_SEC *) ((UINTN)ErrEntry + sizeof(GEN_ERR_DATA_ENTRY));
    
      //
      // corrected Generic Error Status Block
      //
      ErrStsBlkPtr->DataLen = sizeof (GEN_ERR_DATA_ENTRY)+sizeof (PCIX_BUS_ERR_SEC);

      //
      // Adjust Error status block error data size to add new error log
      //
      ErrEntry->ErrDataLen = sizeof(PCIX_BUS_ERR_SEC);

      //
      // Set error section type GUID
      //
      CopyMem(&ErrEntry->SectionType, &gEfiWheaPcieBusErrorSectionGuid, sizeof(EFI_GUID));
   
      //
      // Set Error data fields
      //
      CopyMem(PcixBusErrData, ErrData, sizeof(PCIX_BUS_ERR_SEC));
      break;
   
           
     
    case PCIE_COM_UNCORRECTABLE_FATAL:
    case PCIE_COM_CORRECTABLE:
      //
      // Calculate offset for next error data log
      //
      PcixComErrData = (PCI_PCIX_COM_ERR_SEC *) ((UINTN)ErrEntry + sizeof(GEN_ERR_DATA_ENTRY));
    
      //
      // Uncorrected Generic Error Status Block
      //
      ErrStsBlkPtr->DataLen = sizeof (GEN_ERR_DATA_ENTRY)+sizeof (PCI_PCIX_COM_ERR_SEC);

      //
      // Adjust Error status block error data size to add new error log
      //
      ErrEntry->ErrDataLen = sizeof(PCI_PCIX_COM_ERR_SEC);

      //
      // Set error section type GUID
      //
      CopyMem(&ErrEntry->SectionType, &gEfiWheaPcieComErrorSectionGuid, sizeof(EFI_GUID));
   
      //
      // Set Error data fields
      //
      CopyMem(PcixComErrData, ErrData, sizeof(PCI_PCIX_COM_ERR_SEC));
      break;
  
    default:
      break;

   }

}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
