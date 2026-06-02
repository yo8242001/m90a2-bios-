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

/** @file Protocol/ChipsetOutputProtocol.h
  This header file contains the ChipsetOutputProtocol.h definition.

**/

#ifndef _CHIPSET_OUTPUT_PROTOCOL_H_
#define _CHIPSET_OUTPUT_PROTOCOL_H_

#define AMI_CHIPSET_ERROR_REPORT_PROTOCOL_GUID \
    {0x17DA10B0, 0x71CA, 0x4A5E, 0xA9, 0xB8, 0xCB, 0x55, 0xA5, 0x89, 0x40, 0x8A}

typedef struct _AMI_CHIPSET_ERROR_REPORT_PROTOCOL AMI_CHIPSET_ERROR_REPORT_PROTOCOL;

/**
  Call the report error log function to report error log.

  @param[in]  *This   AMI_CHIPSET_ERROR_REPORT_PROTOCOL.
  @param[in]  *Record Error log structure.
  
  @retval  EFI_SUCCESS Report error log success
  
**/
typedef
EFI_STATUS
(EFIAPI *AMI_CHIPSET_ERROR_REPORT) (
    IN  AMI_CHIPSET_ERROR_REPORT_PROTOCOL *This,
    IN  UINT8                             *Record,
    IN  EFI_SM_ELOG_REDIR_TYPE            DataType
    );

//
// The AMI_CHIPSET_ERROR_REPORT_PROTOCOL structure
//
typedef struct _AMI_CHIPSET_ERROR_REPORT_PROTOCOL {
    AMI_CHIPSET_ERROR_REPORT  ChipsetErrorReport;
} AMI_CHIPSET_ERROR_REPORT_PROTOCOL;
//
// CHIPSET_ERROR_REPORT_INSTANCE instance
//
typedef struct _CHIPSET_ERROR_REPORT_INSTANCE {
    EFI_HANDLE                        NewHandle;
    AMI_CHIPSET_ERROR_REPORT_PROTOCOL mChipsetErrorData;
} CHIPSET_ERROR_REPORT_INSTANCE;

EFI_GUID gAmiChipsetErrorReportProtocolGuid;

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
