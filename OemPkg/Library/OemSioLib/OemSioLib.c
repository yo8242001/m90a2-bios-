//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//
// $Header: $
//
// $Revision: $
//
// $Date: $
//
//*****************************************************************************
//<AMI_FHDR_START>
//
// Name:        OemSioLib.c
//
// Description: This file contains function code to acess SIO.
//              
//
//<AMI_FHDR_END>
//*****************************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Efi.h>
#include "token.h"
#include <AmiCspLib.h>
//-#include <Library/OemSioLib.h>
//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Oem Porting for BRAM Bank 0 Address
#if defined IT8638_SUPPORT && IT8638_SUPPORT == 1
#define BRAM_INDX_PORT              IT8638_BRAM_BASE_ADDRESS
#define BRAM_DATA_PORT              IT8638_BRAM_BASE_ADDRESS + 1
#else
#define BRAM_INDX_PORT              0
#define BRAM_DATA_PORT              0
#endif

//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. >>++
#define BRAM_Bank1_INDX_PORT        BRAM_INDX_PORT + 2
#define BRAM_Bank1_DATA_PORT        BRAM_DATA_PORT + 2
//EIP567526 [USI][Lenovo-AIO][M90a-2]In BIOS Setup Menu,the EC Version is wrong. <<++

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)


//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// PPI Definition(s)

// Function Definition(s)

UINT8 BRAM_Read_Data(UINT8 offset)
{
    IoWrite8(BRAM_INDX_PORT, offset);
    return IoRead8(BRAM_DATA_PORT);
}

VOID BRAM_Write_Data(UINT8 offset, UINT8 data)
{
    IoWrite8(BRAM_INDX_PORT, offset);
    IoWrite8(BRAM_DATA_PORT, data);
}

//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error. >>++
UINT8 BRAM_Bank1_Read_Data(UINT8 offset)
{
    IoWrite8(BRAM_Bank1_INDX_PORT, offset);
    return IoRead8(BRAM_Bank1_DATA_PORT);
}

VOID BRAM_Bank1_Write_Data(UINT8 offset, UINT8 data)
{
    IoWrite8(BRAM_Bank1_INDX_PORT, offset);
    IoWrite8(BRAM_Bank1_DATA_PORT, data);
}
//EIP577348 [USI][Lenovo-AIO][M90a-2] smbios structures value has error. <<++

VOID Hwm_Write_Data(UINT8 Reg, UINT8 And, UINT8 Or)
{
    UINT8   Temp8 = 0;
    IoWrite8(IT8638_HWM_BASE_ADDRESS+5, Reg);
    Temp8 = IoRead8(IT8638_HWM_BASE_ADDRESS+6);
    Temp8 &= And;
    Temp8 |= Or;
    IoWrite8(IT8638_HWM_BASE_ADDRESS+5, Reg);
    IoWrite8(IT8638_HWM_BASE_ADDRESS+6, Temp8);
}

VOID ITE_SIO_ENFG(VOID)
{

    UINT8   SioCfg[4]={ 0x87,  
                        0x01,
                        0x55,
            #if (IT8638_CONFIG_INDEX == 0x2E)
                        0x55        //UINT8 Value;        //if WrRd=0 wait for this data to come    
            #else
                        0xAA        //UINT8 Value;        //if WrRd=0 wait for this data to come    
            #endif
                       };

    UINT8   i;
    
    //SIO enter CFG  
    for(i = 0; i < 4; i++)
        IoWrite8(IT8638_CONFIG_INDEX, SioCfg[i]);    
}

VOID ITE_SIO_EXFG(VOID)
{
    IoWrite8(IT8638_CONFIG_INDEX,0x02);
    IoWrite8(IT8638_CONFIG_DATA,0x02);

}

VOID ITE_SIO_SLDN(
    IN  UINT8 LDN
)
{
    IoWrite8(IT8638_CONFIG_INDEX,0x07);
    IoWrite8(IT8638_CONFIG_DATA,LDN);
}

UINT8 ITE_SIO_READ(
    IN  UINT8 address
)
{
    IoWrite8(IT8638_CONFIG_INDEX,address);
    return IoRead8(IT8638_CONFIG_DATA);
}


VOID ITE_SIO_Write(
    IN  UINT8 address,
    IN  UINT8 data
)
{
    IoWrite8(IT8638_CONFIG_INDEX,address);
    IoWrite8(IT8638_CONFIG_DATA,data);
}

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
