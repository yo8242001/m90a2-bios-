//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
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
// $Header:
//
// $Revision: 
//
// $Date: 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <OemSioLib.h>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

UINT8 BRAM_Read_Data(UINT8 offset); //EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >*

VOID BRAM_Write_Data(UINT8 offset, UINT8 data);

//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error. >>++
UINT8 BRAM_Bank1_Read_Data(UINT8 offset);

VOID BRAM_Write_Data(UINT8 offset, UINT8 data);
//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error. <<++


VOID Hwm_Write_Data(UINT8 Reg, UINT8 And, UINT8 Or);

VOID ITE_SIO_ENFG(VOID);

VOID ITE_SIO_EXFG(VOID);

VOID ITE_SIO_SLDN(
    IN  UINT8 LDN
);

UINT8 ITE_SIO_READ(
    IN  UINT8 address
);

VOID ITE_SIO_Write(
    IN  UINT8 address,
    IN  UINT8 data
);

/****** DO NOT WRITE BELOW THIS LINE *******/
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
