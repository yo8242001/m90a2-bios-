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
// Name:  WheaErrorLib.h
//
// Description:
//  Contains error section guids, error structures for various error
//  from UEFI spec and defines 
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _EFI_WHEA_ERROR_LIB_H
#define _EFI_WHEA_ERROR_LIB_H


#include "SmmWheaInit.h"
#include <Include/WheaInclude.h>
#pragma pack(1)

//
//UEFI 2.1 Spec platform memory error
//

//
//Generic Error Status Block
//
typedef struct _GEN_ERR_STS{
  UINT32   BlockSts;
  UINT32   RawDataOffset;
  UINT32   RawDataLen;
  UINT32   DataLen;
  UINT32   ErrSeverity;
} GEN_ERR_STS;


//
// Error Data Type struct for Boot Error Region table
//
typedef struct _ERR_DATA_TYPE_DEF{
  UINT32  ErrTypeGUIDDword0;
  UINT16  ErrTypeGUIDWord0;
  UINT16  ErrTypeGUIDWord1;
  UINT8   ErrTypeGUIDByte0;
  UINT8   ErrTypeGUIDByte1;
  UINT8   ErrTypeGUIDByte2;
  UINT8   ErrTypeGUIDByte3;
  UINT8   ErrTypeGUIDByte4;
  UINT8   ErrTypeGUIDByte5;
  UINT8   ErrTypeGUIDByte6;
  UINT8   ErrTypeGUIDByte7;
} ERR_DATA_TYPE_DEF;

//
//Generic Error Data Entry
//
typedef struct _GEN_ERR_DATA_ENTRY{
  ERR_DATA_TYPE_DEF  SectionType;
  UINT32             ErrorSeverity;
  UINT16             Revison;
  UINT8              ValidBits;
  UINT8              Flags;
  UINT32             ErrDataLen;
  UINT8              FRU_ID[16];
  UINT8              FRU_Text[20];
} GEN_ERR_DATA_ENTRY;
#pragma pack()


#define REVISION_HEST         0x201
#define FRU_STRING_VALID      0X02

//
// Platform Memory error definitions
//
#define PLATFORM_MEM_ERROR_STATUS_VALID             0x000000001
#define PLATFORM_MEM_PHY_ADDRESS_VALID              0x000000002
#define PLATFORM_MEM_PHY_ADDRESS_MASK_VALID         0x000000004
#define PLATFORM_MEM_NODE_VALID                     0x000000008
#define PLATFORM_MEM_CARD_VALID                     0x000000010
#define PLATFORM_MEM_MODULE_VALID                   0x000000020
#define PLATFORM_MEM_BANK_VALID                     0x000000040
#define PLATFORM_MEM_DEVICE_VALID                   0x000000080
#define PLATFORM_MEM_ROW_VALID                      0x000000100
#define PLATFORM_MEM_COLUMN_VALID                   0x000000200
#define PLATFORM_MEM_BIT_POS_VALID                  0x000000400
#define PLATFORM_MEM_REQUESTOR_ID_VALID             0x000000800
#define PLATFORM_MEM_RESPONDER_ID_VALID             0x000001000
#define PLATFORM_MEM_TARGET_ID_VALID                0x000002000
#define PLATFORM_MEM_ERROR_TYPE_VALID               0x000004000

#define FLAG_PRIMARY                        0X01

#define UNCORRECTABLE_ERR_VALID             0X11
#define CORRECTABLE_ERR_VALID               0X12

#define PCIE_BUS_CORRECTABLE                1 << 12
#define PCIE_BUS_UNCORRECTABLE_NON_FATAL    1 << 13
#define PCIE_BUS_UNCORRECTABLE_FATAL        1 << 14
#define PCIE_COM_CORRECTABLE                1 << 15
#define PCIE_COM_UNCORRECTABLE_NON_FATAL    1 << 16
#define PCIE_COM_UNCORRECTABLE_FATAL        1 << 17

extern EFI_GUID gEfiWheaPlatformMemoryErrorSectionGuid;
extern EFI_GUID gEfiWheaPcieErrorSectionGuid;
extern EFI_GUID gEfiWheaPcieBusErrorSectionGuid;
extern EFI_GUID gEfiWheaPcieComErrorSectionGuid;


#endif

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
