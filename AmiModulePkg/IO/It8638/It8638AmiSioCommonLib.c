//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file It8638AmiSioLib.c
    This contains the get table functions of the Super IO.
**/
#include <Token.h>
#include <Protocol/AmiSio.h>

/**
    Enter SIO Configuration Mode

    @param  None

    @retval None
**/
VOID It8638EnterConfig()
{    
    IoWrite8(0x2E, 0x87);
    IoWrite8(0x2E, 0x01);
    IoWrite8(0x2E, 0x55);
#if (IT8638_CONFIG_INDEX == 0x2E)
    IoWrite8(0x2E, 0x55);
#else
    IoWrite8(0x2E, 0xAA);
#endif    
}

/**
    Exit SIO Configuration Mode

    @param  None

    @retval None
**/
VOID It8638ExitConfig()
{    
    IoWrite8(IT8638_CONFIG_INDEX, 0x02);
    IoWrite8(IT8638_CONFIG_DATA,  0x02);    
}

/**
    Select Logical Device with Logical Device Number(LDN).

    @param  Ldn  Logical Device Configure Area will be switched with this value.

    @retval None
**/
VOID It8638SelectLdn(UINT8 Ldn)
{
    IoWrite8(IT8638_CONFIG_INDEX, IT8638_LDN_SEL_REGISTER);
    IoWrite8(IT8638_CONFIG_DATA, Ldn);
}
