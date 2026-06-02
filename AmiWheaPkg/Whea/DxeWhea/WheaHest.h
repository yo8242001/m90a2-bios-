//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//**********************************************************************
// $Header: 
//
// $Date: 
//
//$ Revision History  :  
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:  WheaHest.h
//
// Description:
//  Contains structures for Hardware error source
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _EFI_HEST_H
#define _EFI_HEST_H

#define HEST_SIG 0x54534548
#define AMI_HEST 0x5453454820494D41



#define REVISION_HEST               0x201

#define SOURCE_ID0                  0
#define SOURCE_ID1                  1
#define RELATED_SOURCE_ID_NO_ALT    0xffff
#define RECORD_SECTION_ENABLE       0x03
#define ERR_SOURCE_ENABLED          0x01
#define RECORDS_PREALLOCATE1        0x01
#define SECTIONS_PER_RECORD1        0x01
#define NOTIFY_TYPE_NMI             0x04
#define NOTIFY_TYPE_POLLED          0
#define NOTIFY_TYPE_SCI             3
#define INT_VECTOR_NMI              2

//
//Validation bits Uefi spec2.1
//
#define FRU_ID_VALID        0x01
#define FRU_STRING_VALID    0X02
#define FRU_STRING_ID_VALID 0x03

#define MEM_UNCORRECTABLE_FATAL  1 << 5

//
//UEFI defined Mmeory Error type for Platform Memory Error
//
# define PLATFORM_MEM_ERROR_TYPE_SINGLE_BIT_ECC 0x02
# define PLATFORM_MEM_ERROR_TYPE_MULTI_BIT_ECC  0x03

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

EFI_STATUS
AddHestErrorRecord(
  IN EFI_WHEA_PROTOCOL       *EfiWheaProtocol,
  IN UINT8                   *ErrSource,
  IN UINT32                   Flags,
  IN WHEA_ERROR_SOURCE_TYPE   WheaErrType
);

EFI_STATUS
WheaHestInit(
);

VOID
EinjLog(
IN UINT32 ErrorType
);
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
