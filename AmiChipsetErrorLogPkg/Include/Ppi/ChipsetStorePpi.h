//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/** @file Ppi/ChipsetStorePpi.h
  This header file contains the ChipsetStorePpi.h definition.

**/

#ifndef _CHIPSET_STORE_PPI_H_
#define _CHIPSET_STORE_PPI_H_

#define AMI_PEI_CHIPSET_ERROR_STORE_PPI_GUID \
{ 0x23a2a231, 0x4982, 0x2311, {0x75, 0xb6, 0xc, 0xab, 0x75, 0x21, 0xa5, 0x43 } }

#define AMI_CHIPSET_ERROR_LOG_HOB_GUID \
{ 0x5a2b453c, 0x9b4a, 0x3b4b, {0xb5, 0x12, 0x52, 0x9a, 0x42, 0xb4, 0x79, 0x23} }

//
// The PEI Error Log Structure define
//
typedef struct {
    UINT8                  DataRaw[30];
    EFI_SM_ELOG_REDIR_TYPE DataType;
    UINT16                 LogCount;
} PEI_LOG_RECORD_HEADER;

typedef struct _AMI_PEI_CHIPSET_ERROR_STORE_PPI AMI_PEI_CHIPSET_ERROR_STORE_PPI;

/**
  Stores Error Logs.

  @param[in]  *This         Chipset Log Data Ppi.
  @param[in]  **PeiServices pointer to the Pei Services table.
  @param[in]  *Data         Error Log structure.
  
  @retval  EFI_SUCCESS Function executed successfully.
  
**/
typedef
EFI_STATUS
(EFIAPI *AMI_PEI_CHIPSET_ERROR_STORE)(
    IN  AMI_PEI_CHIPSET_ERROR_STORE_PPI *This,
    IN  CONST EFI_PEI_SERVICES          **PeiServices,
    IN  UINT8                           *Data,
    IN  EFI_SM_ELOG_REDIR_TYPE          DataType
    );

//
// Store the Error Log ppi structure
//
typedef struct _AMI_PEI_CHIPSET_ERROR_STORE_PPI {
    AMI_PEI_CHIPSET_ERROR_STORE  PeiChipsetErrorStore;
} AMI_PEI_CHIPSET_ERROR_STORE_PPI;

extern EFI_GUID gAmiChipsetErrorLogHobGuid;
extern EFI_GUID gAmiPeiChipsetErrorStorePpiGuid;

#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
