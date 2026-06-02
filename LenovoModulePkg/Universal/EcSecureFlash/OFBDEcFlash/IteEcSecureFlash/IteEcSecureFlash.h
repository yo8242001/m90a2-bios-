//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2009, American Megatrends, Inc.         **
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
// $Header:\Lenovo\OEMEM\LDtEcSecureFlash\IteEcSecureFlash.h   2012/9/11 16:05:49 
//
// $Revision:x $
//
//**********************************************************************
// Revision History
// ----------------
// 
//
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  IteEcSecureFlash.h
//
// Description:	Specific Definition for ITE EC
//		
//<AMI_FHDR_END>
//**********************************************************************
#ifndef  _ITE_EC_SECURE_FLASH_H_
#define  _ITE_EC_SECURE_FLASH_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

#include <AmiLib.h>

#define DedicatedIO_Port 0xB00

#define memcpy MemCpy

#define EC_STATUS_CMD_PORT      0x66
#define EC_DATA_PORT            0x62

#define KB_STATUS_CMD_PORT      0x64
#define KB_DATA_PORT            0x60

#define SPICmd_WRSR             0x01    // Write Status Register
#define SPICmd_BYTEProgram      0x02    // To Program One Data Byte
#define SPICmd_WRDI             0x04    // Write diaable
#define SPICmd_ReadStatus       0x05    // Read Status Register
#define SPICmd_WREN             0x06    // Write Enable
#define SPICmd_HighSpeedRead    0x0B    // High-Speed Read
#define SPICmd_EWSR             0x50    // Enable Write Status Register
#define SPICmd_RDID             0xAB    // Read ID
#define SPICmd_DeviceID         0x9F    // Manufacture ID command
#define SPICmd_AAIWordProgram   0xAD    // Auto Address Increment Programming (word)
#define SPICmd_AAIProgram       0xAF    // Auto Address Increment Programming (byte)
#define SPICmd_64KByteBE        0xD8    // Erase 64 KByte block of memory array
#define SPICmd_04KByteBE            0x20    // Erase  4 KByte block of memory array
#define SPICmd_01KByteBE            0xD7    // Erase  1 KByte block of memory array
#define SPICmd_ChipEraseITE     0x60    // Chip Erase
#define SPICmd_04KByteSE        0x20    // Erase  4 KByte sector of memory array

#define SSTID                   0xBF
#define WinbondID               0xEF
#define AtmelID                 0x9F
#define STID                        0x20
#define SpansionID              0x01
#define MXICID                  0xC2
#define AMICID                  0x37
#define EONID                   0x1C
#define ESMTID                  0x8C
#define PMCID                   0x7F

#define MAIN_CODE_BASE      0x2000
#define CHKSUM_CACULATING_LENGTH        0xE000

EFI_STATUS UpdateEcFw(UINT8 *EcFwBin, CHAR8 **ErrorMessage);

//-------------------------- >>
//Routing in IFU.C
extern unsigned char SPIFlashBuf[256];

void vSPI_Flash_Read(unsigned char BA,unsigned char A1);
void send_KB_cmd (unsigned char KBCmd);
unsigned char  Read_EC_data(void);
void send_EC_cmd (UINT8 EcCmd);
void vWaitSPIFree(void);
void vEnterFollowMode(void);
void vSendSPICommand(UINT8 cmd);
UINT8 BReadByteFromSPI(void);
void vWaitSPIFree(void);
void vExitFollowMode(void);
void vSendSPIByte(UINT8 index);
void vSPIWriteDisable(void);
//------------- <<

//-------------------------- >>
void decode(unsigned int baddr,unsigned char val);
void Embedded_Controller_Set_Ram_Byte(int addr, int data);
int Embedded_Controller_Get_Ram_Byte(int addr);
//------------- <<

EFI_STATUS
CountTime(
    IN  UINTN   DelayTime,
    IN  UINT16  BaseAddr                  // only needs to be 16 bit for I/O address
);

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2009, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
