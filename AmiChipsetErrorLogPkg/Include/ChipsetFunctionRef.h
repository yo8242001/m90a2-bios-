//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/** @file  ChipsetFunctionRef.h
  This header file contains the ChipsetFunctionRef.h definition.

**/

#ifndef _CHIPSET_FUNCTIONREF_H_
#define _CHIPSET_FUNCTIONREF_H_

#ifndef _EFI_REDIR_ELOG_PROTOCOL_H_
//
// LogType Defines
//
typedef enum {
  EfiElogRedirSmSMBIOS,
  EfiElogRedirSmIPMI,
  EfiElogRedirSmMachineCritical,
  EfiElogRedirSmASF,
  EfiElogRedirSmOEM,
  EfiSmElogRedirMax
} EFI_SM_ELOG_REDIR_TYPE;
#endif

//
// Error Log Record 
//
#pragma pack(1)
#ifndef _AMI_SMBIOS_ELOG_SUPPORT_H_
typedef struct {
    UINT8 RecordType;  // Always EFI_EVENT_LOG_TYPE_OEM_EFI_STATUS_CODE
    EFI_STATUS_CODE_TYPE  StatusCodeType;
    EFI_STATUS_CODE_VALUE StatusCodeValue;
} EFI_STATUS_CODE_ELOG_INPUT;
#endif

#ifndef _IPMINETFNSTORAGEDEFINITIONS_H_
typedef struct {
  UINT16  RecordId;
  UINT8   RecordType;
  UINT32  TimeStamp;
  UINT16  GeneratorId;
  UINT8   EvMRevision;
  UINT8   SensorType;
  UINT8   SensorNumber;
  UINT8   EventDirType;
  UINT8   OEMEvData1;
  UINT8   OEMEvData2;
  UINT8   OEMEvData3;
} EFI_SEL_RECORD_DATA;
#endif
#pragma pack()

//
// Report Error Log in PEI section
//
VOID
LogDataPeiLib (
    IN  UINT8                  *Record,
    IN  EFI_SM_ELOG_REDIR_TYPE DataType
    );

//
// Report Error Log in DXE section
//
VOID
LogDataDxeLib (
    IN  UINT8                  *Record,
    IN  EFI_SM_ELOG_REDIR_TYPE DataType
    );

//
// Report Error Log in SMM section
//
VOID
LogDataSmmLib(
    IN  UINT8                  *Record,
    IN  EFI_SM_ELOG_REDIR_TYPE DataType
    );

#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
