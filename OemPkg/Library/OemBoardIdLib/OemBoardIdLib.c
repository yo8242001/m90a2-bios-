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
// Name:        OemBoardIdLib.c
//
// Description: This file contains function code to get OEM bard ID.
//              
//
//<AMI_FHDR_END>
//*****************************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------

#include <Efi.h>
#include <Library\GpioLib.h>
#include <Sb.h>
#include <AmiGpioConfig.h>
#include <AmiGpioLib.h>
#include <AmiSbGpio.h>     // for GPIO table
#include <Pins/GpioPinsVer2H.h>
#include <OemPkg\Include\Library\OemBoardIdLib.h>

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)



static GPIO_INIT_CONFIG BoardId_GPIO_Table[] =
{        
    {GPIO_VER2_H_GPP_K0,   {GpioPadModeGpio,      GpioHostOwnDefault,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID0
    {GPIO_VER2_H_GPP_K1,   {GpioPadModeGpio,      GpioHostOwnDefault,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID1
    {GPIO_VER2_H_GPP_K2,   {GpioPadModeGpio,      GpioHostOwnDefault,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID2
    {GPIO_VER2_H_GPP_K3,   {GpioPadModeGpio,      GpioHostOwnDefault,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID3
    {GPIO_VER2_H_GPP_K4,   {GpioPadModeGpio,      GpioHostOwnDefault,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID4
    {GPIO_VER2_H_GPP_K5,   {GpioPadModeGpio,      GpioHostOwnDefault,    GpioDirIn,      GpioOutDefault, GpioIntDefault,            GpioPlatformReset, GpioTermNone  }}, //BRD_ID5    
};


/*
static GPIO_INIT_CONFIG BoardNonGPU_GPIO_Table[] =
{        
    {GPIO_CNL_H_GPP_B5,  {GpioPadModeNative1, GpioHostOwnDefault, GpioDirDefault, GpioOutDefault, GpioIntDefault, GpioPlatformReset, GpioTermNone}},
};

BOOLEAN GpioPorted = FALSE;
*/

UINT8 BoardId = 0xFF;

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

EFI_STATUS BoardIdInit(VOID)
{

    EFI_STATUS    Status = EFI_SUCCESS;
    UINT16        BoardIdTableSize =0;
    
    BoardIdTableSize= (UINT16)sizeof(BoardId_GPIO_Table)/ sizeof(GPIO_INIT_CONFIG);     
    Status=GpioConfigurePads (BoardIdTableSize, (GPIO_INIT_CONFIG *)BoardId_GPIO_Table); 
    //-GpioPorted = TRUE;
    return Status;

}

//<AMI_PHDR_START>
//----------------------------------------------------------------------------
//
// Procedure:   OemGetBoardId
//
// Description: This function provides a OemBoardIdLib library to get OEM board ID
//              
//
// Parameters:  VOID
//              
//
// Returns:     Return OEM board ID
//              
//
// Notes:      
//
//EIP589933 [Lenovo][USI][M90a-2] M930Z-2¡§TCG Security Device¡¨BIOS item has error <</*
//Update BOARD ID by Spec.(M90a-2_M838z-2_v0.3_sch_MM_12182020_1.pdf)
//     GPIO Pin                                       K5| K4| K3| K2| K1| K0
// BOARD ID MAP                                      ID5|ID4|ID3|ID2|ID1|ID0
//--------------------------------------------------------------------------
//(1)M90a-2  w/GPU     TPM w/  computrace --Q570 LI    0 | 0 | 0 | 0 | 0 | 0
//(2)M90a-2    UMA     TPM w/  computrace --Q570 LI    0 | 0 | 0 | 0 | 0 | 1
//(3)M838z-2 w/GPU w/o TPM w/o computrace --B460 LC    0 | 0 | 0 | 0 | 1 | 0
//(4)M930z-2 w/GPU w/o TPM w/o computrace --Q570 LC    0 | 0 | 0 | 0 | 1 | 1
//(5)M838z-2   UMA w/o TPM w/o computrace --B460 LC    0 | 0 | 0 | 1 | 0 | 0
//EIP589933 [Lenovo][USI][M90a-2] M930Z-2¡§TCG Security Device¡¨BIOS item has error <<*/
//--------------------------------------------------------------------------
//<AMI_PHDR_END>

UINT8 OemGetBoardId (VOID)
{

    UINT32       BrdId0K0=0;
    UINT32       BrdId1K1=0;
    UINT32       BrdId2K2=0;
    UINT32       BrdId3K3=0;
    UINT32       BrdId4K4=0;
    UINT32       BrdId5K5=0;
    EFI_STATUS   Status = EFI_SUCCESS;
    
    //Status = BoardIdInit(); //EIP568554[USI][Lenovo-AIO][M90a-2][Internal] Resolve all ASSERT in DEBUG_MODE--

    if(BoardId == 0xFF){
        GpioGetInputValue (GPIO_VER2_H_GPP_K0,  &BrdId0K0);
        GpioGetInputValue (GPIO_VER2_H_GPP_K1,  &BrdId1K1);
        GpioGetInputValue (GPIO_VER2_H_GPP_K2,  &BrdId2K2);
        GpioGetInputValue (GPIO_VER2_H_GPP_K3,  &BrdId3K3);
        GpioGetInputValue (GPIO_VER2_H_GPP_K4,  &BrdId4K4);
        GpioGetInputValue (GPIO_VER2_H_GPP_K5,  &BrdId5K5);

        BoardId = (UINT8)((BrdId5K5<< 5)|(BrdId4K4<< 4)|(BrdId3K3<< 3)|(BrdId2K2<< 2)|(BrdId1K1<< 1)|BrdId0K0);
    }
    
    BoardId &=0x3F;
    return BoardId;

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
