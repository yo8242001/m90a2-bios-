//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file OemInitDataTable.h
    This contains the initialization tables of the Super IO.
**/
#ifndef  _OEMINITDATATABLE_H_
#define  _OEMINITDATATABLE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>

/**
 *  SerialPortDecodeTable[]
 *   This table will only initialize the Serial port for debug purpose.
 *   For other registers, please fill PeiDecodeTable[].
 */
IO_DECODE_DATA SerialPortDecodeTable[]=
{
    // -----------------------------
    //|  BaseAdd | UID  | Type |
    // -----------------------------
    {IT8638_CONFIG_INDEX, 2, 0xFF},
    //Below decode is for DEBUG Mode
    {DEBUG_COM_PORT_ADDR, 0x00, dsUART},
};

/**
 *  SerialPortInitTable[]
 *   This table will only initialize the Serial port for debug purpose.
 *   For other registers, please fill PeiInitTable[].
 */
SIO_DEVICE_INIT_DATA SerialPortInitTable[]=
{
    // -----------------------------
    //|  Addr | DataMask  | DataValue |
    // -----------------------------
    //------------------------------------------------------------------
    // Enter Configuration Mode.
    //------------------------------------------------------------------
    {0x2E, 0x00, 0x87},
    {0x2E, 0x00, 0x01},
    {0x2E, 0x00, 0x55},
#if (IT8638_CONFIG_INDEX == 0x2E)
    {0x2E, 0x00, 0x55},
#else
    {0x2E, 0x00, 0xAA},
#endif

    //------------------------------------------------------------------
    // Before init all logical devices, program Global register if needed.
    //------------------------------------------------------------------
    {IT8638_CONFIG_INDEX, 0x00, 0x23},
    {IT8638_CONFIG_DATA,  0xFE, IT8638_CLOCK},


    //------------------------------------------------------------------
    // Initialize the Serial Port for debug usage. Default is COMA
    //------------------------------------------------------------------
    // Select device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, DEBUG_LDN_UART},
    // Program Base Addr
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_LO_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)(DEBUG_COM_PORT_ADDR & 0xFF)},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_HI_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)(DEBUG_COM_PORT_ADDR >> 8)},
    // Activate Device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_ACTIVATE_VALUE},
//EIP560667 [USI][Lenovo-AIO][M90a-2] COM Port can't work >>+    
    {IT8638_CONFIG_INDEX, 0x00, 0xF0},
    {IT8638_CONFIG_DATA,  0x00, 0x1},
//EIP560667 [USI][Lenovo-AIO][M90a-2] COM Port can't work <<+  

    //------------------------------------------------------------------
    // After init all logical devices,  Exit Configuration Mode.
    //------------------------------------------------------------------
    {IT8638_CONFIG_INDEX, 0x00, 0x02},
    {IT8638_CONFIG_DATA,  0x00, 0x02},

};


/**
 *  PeiDecodeTable[]
 *   This Table will be loaded in PeiInit.c
 */
IO_DECODE_DATA PeiDecodeTable[]=
{
    // -----------------------------
    //|  BaseAdd | UID  | Type |
    // -----------------------------
    {IT8638_CONFIG_INDEX, 2, 0xFF},
    //Decode for KBC
#if (IT8638_KEYBOARD_PRESENT)
    {0x60, 0, dsPS2K},                                  // KBC decode
#endif
    //Below decode is for recovery mode
#if (IT8638_RECOVERY_SUPPORT)
#if SerialRecovery_SUPPORT 
    {RECOVERY_COM_PORT_ADDR, 0x00, dsUART},
#endif
#endif
    //Below decode is for SIO generic IO decode
#if defined(IT8638_TOTAL_BASE_ADDRESS) && (IT8638_TOTAL_BASE_ADDRESS != 0)
    {IT8638_TOTAL_BASE_ADDRESS, IT8638_TOTAL_LENGTH, 0xFF},
#endif
    // !!!!Attention!!!!This is necessary
    // If your COM port number > 2 , you'd add more table for more COM ports.
    // Add more OEM IO decode below.
#if (IT8638_CIR_PORT_PRESENT)
    {0x3E0, 0x10, 0xFF},//for CIR
#endif
};

/**
 *  PeiInitTable[]
 *   This Table will be loaded in PeiInit.c
 */
SIO_DEVICE_INIT_DATA PeiInitTable[]=
{
    // -----------------------------
    //|  Addr | DataMask  | DataValue |
    // -----------------------------

    //------------------------------------------------------------------
    // Enter Configuration Mode.
    //------------------------------------------------------------------
    {0x2E, 0x00, 0x87},
    {0x2E, 0x00, 0x01},
    {0x2E, 0x00, 0x55},
#if (IT8638_CONFIG_INDEX == 0x2E)
    {0x2E, 0x00, 0x55},
#else
    {0x2E, 0x00, 0xAA},
#endif

    //------------------------------------------------------------------
    // Before init all logical devices, program Global register if needed.
    //------------------------------------------------------------------
    {IT8638_CONFIG_INDEX, 0x00, 0x23},
    {IT8638_CONFIG_DATA,  0xFE, IT8638_CLOCK},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_GPIO},
#if (IT8638_SERIAL_PORT2_PRESENT)    
    {IT8638_CONFIG_INDEX, 0x00, 0x25},
    {IT8638_CONFIG_DATA,  0x7F, 0x00},
    {IT8638_CONFIG_INDEX, 0x00, 0x26},
    {IT8638_CONFIG_DATA,  0x0C, 0x00},
#endif
    //------------------------------------------------------------------
    // Initialize KBC if exist
    //------------------------------------------------------------------
#if (IT8638_KEYBOARD_PRESENT)
    // Select device KEYBOARD
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_PS2K},
    // Program Base Addr
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_HI_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, 0x00},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_LO_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, 0x60},
    
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE2_HI_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, 0x00},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE2_LO_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, 0x64},

    // Program Interrupt
    {IT8638_CONFIG_INDEX, 0x00, IT8638_IRQ1_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, 0x01},
    // Activate Device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_ACTIVATE_VALUE},
    
    // Select device Mouse
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_PS2M},
    // Program Interrupt
    {IT8638_CONFIG_INDEX, 0x00, IT8638_IRQ1_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, 0x0C},
    // Activate Device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_ACTIVATE_VALUE},
#else
    // Deactivate Device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_PS2K},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_DEACTIVATE_VALUE},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_PS2M},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_DEACTIVATE_VALUE},
#endif //IT8638_KEYBOARD_PRESENT

//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control >+
    // Select device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_BRAM},
    // Program Base Addr
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_LO_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)(IT8638_BRAM_BASE_ADDRESS & 0xFF)},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_HI_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)(IT8638_BRAM_BASE_ADDRESS >> 8)},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE2_LO_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)((IT8638_BRAM_BASE_ADDRESS+2) & 0xFF)},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE2_HI_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)((IT8638_BRAM_BASE_ADDRESS+2) >> 8)},
	
    // Activate Device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_ACTIVATE_VALUE},  
//EIP562393 [USI][Lenovo-AIO][M90a-2] Hyper Smart Fan Control <+

//EIP587026 [Lenovo][USI][M90a-2] EC Rot - Enable IO Port 0xB00 to 0xB04 and MMIO feature. >>    
    // Select device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_SMFI},
    // Program Base Addr
    {IT8638_CONFIG_INDEX, 0x00, 0xF5},
    {IT8638_CONFIG_DATA,  0x00, 0x00},
    {IT8638_CONFIG_INDEX, 0x00, 0xF6},
    {IT8638_CONFIG_DATA,  0x00, 0x0B},
    {IT8638_CONFIG_INDEX, 0x00, 0xFC},
    {IT8638_CONFIG_DATA,  0x00, 0x0E},
    // Activate Device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_ACTIVATE_VALUE},
//EIP587026 [Lenovo][USI][M90a-2] EC Rot - Enable IO Port 0xB00 to 0xB04 and MMIO feature. <<
    
    //------------------------------------------------------------------
    // Initialize Serial Port and Floppy Controller for Recovery
    //------------------------------------------------------------------
#if (IT8638_RECOVERY_SUPPORT)
    // Select device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, RECOVERY_LDN_UART},
    // Program Base Addr
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_LO_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)(RECOVERY_COM_PORT_ADDR & 0xFF)},
    {IT8638_CONFIG_INDEX, 0x00, IT8638_BASE1_HI_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, (UINT8)(RECOVERY_COM_PORT_ADDR >> 8)},
    // Activate Device
    {IT8638_CONFIG_INDEX, 0x00, IT8638_ACTIVATE_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_ACTIVATE_VALUE},

#endif //IT8638_RECOVERY_SUPPORT

    //------------------------------------------------------------------
    // Program and initialize some logical device if needed.
    //------------------------------------------------------------------    
    
    //ITE Application Note for the issue VCC3 Leakage.
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_GPIO},
    {IT8638_CONFIG_INDEX, 0x00, 0x23},
    {IT8638_CONFIG_DATA,  0xBF, 0x40},//    LDN 07 0x23<6>=1
    //ITE Application Note Reserved register need to keep default.
    {IT8638_CONFIG_INDEX, 0x00, 0x23},
    {IT8638_CONFIG_DATA,  0x5F, 0x00},//    LDN 07 0x23<7,5>=0   
    {IT8638_CONFIG_INDEX, 0x00, 0x2B},
    {IT8638_CONFIG_DATA,  0x4F, 0x00},//    LDN 07 0x2B<7,5,4>=0   
    //ITE Application Note for the issue COM port can't wake with eSPI.
#if (ESPI_SUPPORT)
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_UART1},
    {IT8638_CONFIG_INDEX, 0x00, 0xF0},
    {IT8638_CONFIG_DATA,  0xFE, 0x01},
#if (IT8638_SERIAL_PORT2_PRESENT)
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_UART2},
    {IT8638_CONFIG_INDEX, 0x00, 0xF0},
    {IT8638_CONFIG_DATA,  0xFE, 0x01},    
#endif
#endif
    //ITE Application Note for CPU high loading.
    {IT8638_CONFIG_INDEX, 0x00, IT8638_LDN_SEL_REGISTER},
    {IT8638_CONFIG_DATA,  0x00, IT8638_LDN_ENV},
    {IT8638_CONFIG_INDEX, 0x00, 0x70},
    {IT8638_CONFIG_DATA,  0x00, 0x00},//    LDN 04 0x70=0   
    //------------------------------------------------------------------
    // After init all logical devices, program Global register if needed.
    //------------------------------------------------------------------

    //------------------------------------------------------------------
    // After init all logical devices,  Exit Configuration Mode.
    //------------------------------------------------------------------
    {IT8638_CONFIG_INDEX, 0x00, 0x02},
    {IT8638_CONFIG_DATA,  0x00, 0x02},
};


///---------------------------------------------------------------------
///This table will be filled when COMs isBeforeActivate.
///---------------------------------------------------------------------
SIO_DEVICE_INIT_DATA   DxeComInitTableBeforeActive[] = {
    //-----------------------------
    //| Reg8 | AndData8  | OrData8  |
    //-----------------------------
    //Base on OEM board.
    //Program COM Clock Registers.
    {0xF0, 0xF9, 0x00}, //BIT2-1: 00:24MHz/13 01:24MHz/12 Others reserved\no effect when com1 disabled
    {0xF0, 0xF9, 0x00}, //BIT2-1: Enable/disable COM2 RS485 mode\no effect when com2 disabled
};


///---------------------------------------------------------------------
///This table will be filled when GPIO isBeforeActivate.
///---------------------------------------------------------------------
//#if IT8638_GPIO_PORT_PRESENT
SIO_DEVICE_INIT_DATA   DxeGpioInitTableBeforeActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------
    //Base on OEM board.
    //Program Global Configuration Registers.
    //These registers ask enter LDN== first.
    {0x07, 0x00, IT8638_LDN_GPIO},  //

//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail >>++
    {0x07, 0x00, IT8638_LDN_ENV},
    {0xF4, 0x00, 0x60},
//EIP568882 [USI][Lenovo-AIO][M90a-2] BIOS Item "After Power loss" test fail <<++
    
}; //DxeGpioInitTableBeforeActive

///---------------------------------------------------------------------
///This table will be filled when GPIO isAfterActivate.
///---------------------------------------------------------------------
SIO_DEVICE_INIT_DATA   DxeGpioInitTableAfterActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------    
    //Program Global Configuration Registers.
    //These registers ask enter LDN== first.
    {0x07, 0x00, IT8638_LDN_GPIO},  //
    
}; //DxeGpioInitTableAfterActive

///---------------------------------------------------------------------
///This table will be filled when ENV isBeforeActivate.
///---------------------------------------------------------------------
SIO_DEVICE_INIT_DATA   DxeEnvInitTableBeforeActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------
    {0x07, 0x00, IT8638_LDN_ENV},
    //ITE Application Note for the issue BAT is not default.
    {0xF0, 0x7A, 0x00},             //0xF0<7:2>and<0>=0b
    {0xF1, 0x00, 0xFF},             //0xF1=0xFF
    {0xF2, 0x00, 0x00},             //0xF2=0x00
    {0xF3, 0x00, 0x00},             //0xF3=0x00
    {0xF4, 0x00, 0x00},             //0xF4=0x00
    {0xF5, 0x3F, 0x00},             //0xF5<7,6>=0,0b
    {0xFA, 0x00, 0x00},             //0xFA=0x00
    {0xFB, 0xF3, 0x0C},             //0xFB<3,2>=1,1b

}; //DxeEnvInitTableBeforeActive

///---------------------------------------------------------------------
///This table will be filled when HWM isAfterActivate.
///---------------------------------------------------------------------
SIO_DEVICE_INIT_DATA   DxeHwmInitTableAfterActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------
    //Base on OEM board.
    // Configuration Setting
    {0x13, 0x8F, 0x70}, //13h[6-4] 1:Enable Fan Tac3-1
    {0x0C, 0xEF, 0x10}, //0Ch[4] 1:Enable Fan Tac4
    //ITE Application Note for the issue SMI#,Beep,Alter,active frequently.
    //FAN Tachometer limiter set to 0xFF
    {0x10, 0x00, 0xFF}, //10h=0xFF
    {0x11, 0x00, 0xFF}, //11h=0xFF
    {0x12, 0x00, 0xFF}, //12h=0xFF
    {0x1B, 0x00, 0xFF}, //1Bh=0xFF
    {0x1C, 0x00, 0xFF}, //1Ch=0xFF
    {0x1D, 0x00, 0xFF}, //1Dh=0xFF
    {0x84, 0x00, 0xFF}, //84h=0xFF
    {0x85, 0x00, 0xFF}, //85h=0xFF
    //Voltage H/L limit set to 0xFF/0x00
    {0x30, 0x00, 0xFF}, //30h=0xFF
    {0x32, 0x00, 0xFF}, //32h=0xFF
    {0x34, 0x00, 0xFF}, //34h=0xFF
    {0x36, 0x00, 0xFF}, //36h=0xFF
    {0x38, 0x00, 0xFF}, //38h=0xFF
    {0x3A, 0x00, 0xFF}, //3Ah=0xFF
    {0x3C, 0x00, 0xFF}, //3Ch=0xFF
    {0x3E, 0x00, 0xFF}, //3Eh=0xFF
    {0x31, 0x00, 0x00}, //31h=0x00
    {0x33, 0x00, 0x00}, //33h=0x00
    {0x35, 0x00, 0x00}, //35h=0x00
    {0x37, 0x00, 0x00}, //37h=0x00
    {0x39, 0x00, 0x00}, //39h=0x00
    {0x3B, 0x00, 0x00}, //3Bh=0x00
    {0x3D, 0x00, 0x00}, //3Dh=0x00
    {0x3F, 0x00, 0x00}, //3Fh=0x00
    
    {0x00, 0xBE, 0x41},  //Bit0 = 1 Startup of monitoring operations Bit6 = 1 Start update VBAT voltage.
}; // DXE_HWM_Init_Table_After_Active

SIO_DEVICE_INIT_DATA   DxeSmfiInitTableBeforeActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------
    //Base on OEM board.
    //Program Global Configuration Registers.
    //These registers ask enter LDN== first.
    {0x07, 0x00, IT8638_LDN_SMFI},  //


}; //DxeSmfiInitTableBeforeActive

SIO_DEVICE_INIT_DATA   DxeBramInitTableBeforeActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------
    //Base on OEM board.
    //These registers ask enter LDN== first.
    {0x07, 0x00, IT8638_LDN_BRAM},  //


}; //DxeBramInitTableBeforeActive

SIO_DEVICE_INIT_DATA   DxePmc2InitTableBeforeActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------
    //Base on OEM board.
    //Program Global Configuration Registers.
    //These registers ask enter LDN== first.
    {0x07, 0x00, IT8638_LDN_PMC2},  //
    {0x64,0x00, (UINT8)(IO9B >> 8)},     //MailBox Base Address MSB Register
    {0x65,0x00, (UINT8)(IO9B & 0xFF)},   //MailBox Base Address LSB Register


}; //DxePmc2InitTableBeforeActive

SIO_DEVICE_INIT_DATA   DxeSmbusInitTableBeforeActive[] = {
    //-----------------------------
    //| Reg16 | AndData8  | OrData8  |
    //-----------------------------
    //Base on OEM board.
    //Program Global Configuration Registers.
    //These registers ask enter LDN== first.
    {0x07, 0x00, IT8638_LDN_SMBUS},  //


}; //DxeSmbusInitTableBeforeActive

#ifdef __cplusplus
}
#endif
#endif

