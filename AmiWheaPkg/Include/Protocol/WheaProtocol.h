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
// $Header: /Alaska/SOURCE/Modules/Whea/WheaProtocol.h 1     11/30/12 6:26a Niranjanin $
//
// $Revision: 1 $
//
// $Date: 11/30/12 6:26a $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/SOURCE/Modules/Whea/WheaProtocol.h $
// 
// 1     11/30/12 6:26a Niranjanin
// [TAG]  		EIP96691
// [Category]  	Improvement
// [Description]  	Whea Enhancements for label 08
// [Files]  		WheaBoard.sdl,WheaProtocol.cif,WheaProtcol.h,WheaInclude.cif
// ,WheaInclude.h,Whea.h,Whea.cif,WheaCore.sdl,WheaEinj.h,
// WheaErrorLib.h,WheaErst.c,WheaHest.c,WheaHest.h,
// WheaInit.c,WheaInit.h,WheaOsc.asl
// 
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:  WheaProtocol.h
//
// Description:
//  WHEA Protocol Definition
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _EFI_WHEA_PROTOCOL_H
#define _EFI_WHEA_PROTOCOL_H

EFI_FORWARD_DECLARATION (EFI_WHEA_PROTOCOL);

//
// Error type definition
//
typedef enum {
    XpfMce         = 0,
    XpfCmc         = 1,
    XpfNmi         = 2,
    IpfMca         = 3,
    IpfCmc         = 4,
    IpfCpe         = 5,
    PcieRootAer    = 6,
    PcieDeviceAer  = 7,
    PcieBridgeAer  = 8,
    GenericHw      = 9
} WHEA_ERROR_SOURCE_TYPE;

typedef
EFI_STATUS
(EFIAPI *ADD_BERT_ERROR_RECRD) (
  IN EFI_WHEA_PROTOCOL     *EfiWheaProtocol,
  IN UINT8                 *ErrRecord,
  IN UINT32                Size,
  IN UINT8                 ErrorType,
  IN UINT8                 SeverityType
);


typedef
EFI_STATUS
(EFIAPI *ADD_HEST_ERROR_SOURCE) (
  IN EFI_WHEA_PROTOCOL       *EfiWheaProtocol,
  IN UINT8                   *ErrSource,
  IN UINT32                   Flags,
  IN WHEA_ERROR_SOURCE_TYPE   WheaErrtype
);

typedef
VOID
(EFIAPI *WHEA_ERROR_LOG)(
  IN UINT32             ErrorType,
  IN UINT32             ErrorSeverity,
  IN VOID               *ErrData
);

typedef struct _EFI_WHEA_PROTOCOL {
  ADD_BERT_ERROR_RECRD       AddBertErrorRecord;
  ADD_HEST_ERROR_SOURCE      AddHestErrorSource;
  WHEA_ERROR_LOG             WheaErrLog;
} EFI_WHEA_PROTOCOL;

extern EFI_GUID gEfiWheaProtocolGuid;
extern EFI_GUID gEfiSmmWheaProtocolGuid;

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
