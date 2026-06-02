//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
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
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:    OemSwSmiDispatchProtocol.h
//
// Description:
//
//<AMI_FHDR_END>
//*****************************************************************************
#ifndef _OEM_SW_SMI_DISPATCH_PROTOCOL_H_
#define _OEM_SW_SMI_DISPATCH_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif


#pragma pack(push,1)

#define EFI_OEM_SWSMI_DISPATCH_PROTOCOL_GUID \
    { 0xa94a369e, 0x3e9b, 0x4d41, 0x8f, 0xc6, 0xa7, 0xc, 0x83, 0xad, 0xd2, 0x52 }

extern EFI_GUID gEfiOemSwSmiDispatchProtocolGuid;


typedef struct _EFI_OEM_SWSMI_CPU_STATE {
    UINT32        RegEAX;   //will set to 0 to fill output status
    UINT32        RegEAX2;  //for LnvOemSwSmiLib
    UINT32        RegEBX;
    UINT32        RegECX;
    UINT32        RegEDX;
    UINT32        RegESI;
    UINT32        RegEDI;
    UINT32        RegDS;
    UINT32        RegES;
}EFI_OEM_SWSMI_CPU_STATE;

typedef EFI_STATUS (EFIAPI *EFI_OEM_SWSMI_HANDLER) (
    IN OUT EFI_OEM_SWSMI_CPU_STATE    *OemSwSmiCpuState
);

typedef enum _OEM_SWSMI_VALUE_WIDTH{
    OemSwSmiValueWidthByte,
    OemSwSmiValueWidthWord,
    OemSwSmiValueWidthDword,
    OemSwSmiValueWidthMax
}OEM_SWSMI_VALUE_WIDTH;

typedef struct _BIOS_SWSMI_CONTEXT {
    UINT8                    SubFuncInBL;
    UINT8                    PswRetryCnt;
    UINT8                    PswRetryMaxCnt;
    BOOLEAN                  Report0199Error;
    EFI_OEM_SWSMI_HANDLER    SubFunction;
}BIOS_SWSMI_CONTEXT;

typedef struct {
    UINTN                    OemSwSmiValue;
    OEM_SWSMI_VALUE_WIDTH    SwSmiValueWidth;
    EFI_OEM_SWSMI_HANDLER    OemSwSmiHandler;
}EFI_OEM_SWSMI_DISPATCH_CONTEXT;


typedef struct _EFI_OEM_SWSMI_DISPATCH_PROTOCOL EFI_OEM_SWSMI_DISPATCH_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_OEM_SWSMI_REGISTER) (
    IN EFI_OEM_SWSMI_DISPATCH_PROTOCOL   *This,
    IN EFI_OEM_SWSMI_DISPATCH_CONTEXT    *DispatchContext,
    IN EFI_HANDLE                        DispatchHandle
);

typedef EFI_STATUS (EFIAPI *EFI_OEM_SWSMI_UNREGISTER) (
    IN EFI_OEM_SWSMI_DISPATCH_PROTOCOL   *This,
    IN EFI_HANDLE                        DispatchHandle
);


struct _EFI_OEM_SWSMI_DISPATCH_PROTOCOL {
    EFI_OEM_SWSMI_REGISTER        Register;
    EFI_OEM_SWSMI_UNREGISTER      UnRegister;
};

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
