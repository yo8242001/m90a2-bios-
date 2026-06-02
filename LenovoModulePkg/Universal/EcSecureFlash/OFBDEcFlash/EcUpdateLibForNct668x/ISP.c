#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include "EcUpdateLibForNct668x.h"
#include <Library/TimerLib.h>


//-----------------------------------------
// defined for Registers exported by 8051

const UINT16 Addr_TaskA_Offset_Config = 0x0EEC;
const UINT16 Addr_TaskB_Offset_Config = 0x0EF4;
	const UINT16 Addr_Offset_TaskNegoSTS = 0;
		const UINT8 Nego_Msk_Error = 0x10;
		const UINT8 Nego_Msk_Idle = 0x08;
		const UINT8 Nego_Msk_Busy = 0x04;
		const UINT8 Nego_Msk_Done = 0x02;
		const UINT8 Nego_Msk_ConfigFinish = 0x01;
	const UINT16 Addr_Offset_TaskCfg = 1;
	const UINT16 Addr_Offset_ByteCountH = 2;
	const UINT16 Addr_Offset_ByteCountL = 3;
	const UINT16 Addr_Offset_Instruction = 4;
	const UINT16 Addr_Offset_AddressH = 5;
	const UINT16 Addr_Offset_AddressM = 6;
	const UINT16 Addr_Offset_AddressL = 7;
const UINT16 Addr_Isp_Config = 0x0EFC;
const UINT16 Addr_Isp_Status = 0x0EFD;
	const UINT8 Status_Msk_IspFwReady = 0x01;
	const UINT8 Status_Msk_IspActive = 0x02;
const UINT16 Addr_MagicPattern = 0x0EFE;
	const UINT8 MagicPattern[] = {0x37, 0x34, 0x35, 0x34, 0x37, 0x30, 0x35, 0x33};
	const UINT16 MagicPatternLen = sizeof(MagicPattern) / sizeof(UINT8);

const UINT16 Addr_6681_TaskA_Data = 0x1600;
const UINT16 Addr_6681_TaskB_Data = 0x1700;

const UINT16 Addr_6683_TaskA_Data = 0x1E00;
const UINT16 Addr_6683_TaskB_Data = 0x1F00;

const UINT16 Addr_6685_TaskA_Data = 0x1E00;
const UINT16 Addr_6685_TaskB_Data = 0x1F00;
//-----------------------------------------


//-----------------------------------------
// for Task Management
UINT16 nAddr_TaskNegoSTS = 0;
UINT16 nAddr_TaskCfg = 0;
UINT16 nAddr_ByteCountH = 0, nAddr_ByteCountL = 0;
UINT16 nAddr_Instruction = 0;
UINT16 nAddr_AddressH = 0, nAddr_AddressM = 0, nAddr_AddressL = 0;
UINT16 nAddr_Data = 0;

UINT8 bTaskConfig = 0x00;
UINT8 bByteCountH = 0x00, bByteCountL = 0x00;
UINT8 bInstruction = 0x00;
UINT8 bAddressH = 0x00, bAddressM = 0x00, bAddressL = 0x00;

//const UINT32 nWaitDataCnt = 1000;	//more delay
//const UINT16 nWaitDataUnit = 10;
const UINT32 nWaitDataCnt = 5000;	//more delay
const UINT16 nWaitDataUnit = 1;

//-----------------------------------------


//-----------------------------------------
BOOLEAN 	bOdd;

BOOLEAN WaitData(UINT16 uiAddr, UINT8 ucMask, UINT8 ucValue)
{
	UINT8 ucData, ucRet;
	UINT32 uiCnt;

	uiCnt = nWaitDataCnt; 	
	ucData = 0x00;

	while (uiCnt)
	{
		ucRet = LPC_ReadByte(uiAddr, &ucData);

		if (ucRet == FALSE)					return FALSE;
		if ((ucData & ucMask) == ucValue)	return TRUE;
		uiCnt--;
		MicroSecondDelay (1000*nWaitDataUnit);
	}

	return FALSE;
}



BOOLEAN InitISP(void)
{
	bOdd = FALSE;
	return TRUE;
}

//--------------------------------------------------
// ISP Related Function
// 1. BOOLEAN WaitData(UINT16 uiAddr, UINT8 ucMask, UINT8 ucValue)
// 2. BOOLEAN EnterIsp(void)
// 3. BOOLEAN EndIsp(IspEndTypeEnum ispEndType)
//--------------------------------------------------
BOOLEAN EnterIsp(void)
{
	BOOLEAN 		bRet;
	UINT16 			i;

	// Wait FW Ready
	bRet = WaitData(Addr_Isp_Status, Status_Msk_IspFwReady, Status_Msk_IspFwReady);
	NCT_DEBUG((DEBUG_INFO, "Wait FW Ready...%X\n", bRet));
	if (bRet == FALSE) goto lab_err;

	// Write MagicPattern
	for (i = 0; i < MagicPatternLen; i++)
	{
		bRet = LPC_WriteByte(Addr_MagicPattern, MagicPattern[i]);
		NCT_DEBUG((DEBUG_INFO, "Write MagicPattern...%X, %X\n", MagicPattern[i], bRet));
		if (bRet == FALSE) goto lab_err;

		bRet = WaitData(Addr_MagicPattern, 0xFF, 0x00);
		NCT_DEBUG((DEBUG_INFO, "Wait Data...%X\n", bRet));
		if (bRet == FALSE) goto lab_err;
	}

	// Wait Isp Active
	bRet = WaitData(Addr_Isp_Status, Status_Msk_IspActive, Status_Msk_IspActive);
	NCT_DEBUG((DEBUG_INFO, "Wait Isp Active..%X\n", bRet));
	if (bRet == FALSE) goto lab_err;
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "Enter Isp failed !\n"));
	return FALSE;
}


BOOLEAN EndIsp(UINT8 ispEndType)
{
	BOOLEAN bRet;

	bRet = LPC_WriteByte(Addr_Isp_Config, (UINT8)ispEndType);
	if (bRet == FALSE) goto lab_err;
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "EndIsp failed !\n"));
	return FALSE;
}

//--------------------------------------------------
// SPI Related (Low Level) Function
// 1. BOOLEAN Command_Exec(void)
// 2. BOOLEAN Command_Tx(BOOLEAN bWriteConfigFinish)
// 3. BOOLEAN Command_Rx(void)
// 4. void SetConfigAddress(BOOLEAN nOdd)
// 5. BOOLEAN UpdateData(UINT16 uiAddr, UINT8 ucMask, UINT8 ucValue)
//--------------------------------------------------
BOOLEAN Command_Exec(void)
{
	if (Command_Tx(TRUE) == FALSE) return FALSE;
	return Command_Rx();
}

BOOLEAN Command_Tx(BOOLEAN bWriteConfigFinish)
{
	BOOLEAN bRet;

	// Informs Fw that a New SPI Transaction is coming
	// Assign (A or B) channel to communicate
	bOdd = !bOdd;

// AsciiPrint (" -> SetConfigAddress");
	SetConfigAddress(bOdd);

	// Check Idle
// AsciiPrint (" -> WaitData");
	bRet = WaitData(nAddr_TaskNegoSTS, Nego_Msk_Idle, Nego_Msk_Idle);
	if (bRet == FALSE) goto lab_err;

	// Set Task
	LPC_WriteByte(nAddr_TaskCfg, bTaskConfig);
	LPC_WriteByte(nAddr_ByteCountH, bByteCountH);
	LPC_WriteByte(nAddr_ByteCountL, bByteCountL);
	LPC_WriteByte(nAddr_Instruction, bInstruction);
	LPC_WriteByte(nAddr_AddressH, bAddressH);
	LPC_WriteByte(nAddr_AddressM, bAddressM);
	LPC_WriteByte(nAddr_AddressL, bAddressL);

	if (bWriteConfigFinish)
	{
// NCT_DEBUG((DEBUG_INFO, " -> UpdateData\n"));
		bRet = UpdateData(nAddr_TaskNegoSTS, Nego_Msk_ConfigFinish, Nego_Msk_ConfigFinish);
		if (bRet == FALSE) goto lab_err;
	}
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "Command_Tx failed !"));
	return FALSE;
}

BOOLEAN Command_Tx_WriteConfigFinish()
{
	BOOLEAN bRet;

	bRet = UpdateData(nAddr_TaskNegoSTS, Nego_Msk_ConfigFinish, Nego_Msk_ConfigFinish);
	if (bRet == FALSE) goto lab_err;
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "Command_Tx_WriteConfigFinish failed !\n"));
	return FALSE;
}

BOOLEAN Command_Rx(void)
{
	BOOLEAN bRet;

// AsciiPrint (" -> SetConfigAddress");
	SetConfigAddress(bOdd);

	// Check Done and NoError
// AsciiPrint (" -> WaitData");
	bRet = WaitData(nAddr_TaskNegoSTS, Nego_Msk_Error | Nego_Msk_Done, Nego_Msk_Done);
	if (bRet == FALSE) 
	{
//		AsciiPrint ("\nCommand_Rx failed, WaitData timeout !");
		goto lab_err;
	}
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "Command_Rx failed !\n"));
	return FALSE;
}

void SetConfigAddress(BOOLEAN nOdd)
{
	UINT16 nOffset;

	if (nOdd == TRUE)
	{
		nOffset = Addr_TaskA_Offset_Config;
		if (CHIP == NCT6681)
			nAddr_Data = Addr_6681_TaskA_Data;
		else if (CHIP == NCT6683)
			nAddr_Data = Addr_6683_TaskA_Data;
		else if (CHIP == NCT6685)
			nAddr_Data = Addr_6685_TaskA_Data;
	}
	else
	{
		nOffset = Addr_TaskB_Offset_Config;
		if (CHIP == NCT6681)
			nAddr_Data = Addr_6681_TaskB_Data;
		else if (CHIP == NCT6683)
			nAddr_Data = Addr_6683_TaskB_Data;
		else if (CHIP == NCT6685)
			nAddr_Data = Addr_6685_TaskB_Data;
	}

	nAddr_TaskNegoSTS = (UINT16)(Addr_Offset_TaskNegoSTS + nOffset);
	nAddr_TaskCfg = (UINT16)(Addr_Offset_TaskCfg + nOffset);
	nAddr_ByteCountH = (UINT16)(Addr_Offset_ByteCountH + nOffset);
	nAddr_ByteCountL = (UINT16)(Addr_Offset_ByteCountL + nOffset);
	nAddr_Instruction = (UINT16)(Addr_Offset_Instruction + nOffset);
	nAddr_AddressH = (UINT16)(Addr_Offset_AddressH + nOffset);
	nAddr_AddressM = (UINT16)(Addr_Offset_AddressM + nOffset);
	nAddr_AddressL = (UINT16)(Addr_Offset_AddressL + nOffset);
}

BOOLEAN UpdateData(UINT16 uiAddr, UINT8 ucMask, UINT8 ucValue)
{
	BOOLEAN bRet;
	UINT8 ucData;

	bRet = LPC_ReadByte(uiAddr, &ucData);
	if (bRet == FALSE)
	{
		NCT_DEBUG ((DEBUG_ERROR, "Read Byte Fail\n"));
		return FALSE;
	}

	ucData = ucData & ~ucMask;
	ucData = ucData | (ucValue & ucMask);
	bRet = LPC_WriteByte(uiAddr, ucData);
	if (bRet == FALSE)
	{
		NCT_DEBUG ((DEBUG_ERROR, "Write Byte Fail\n"));
		return FALSE;
	}
	return TRUE;
}

//--------------------------------------------------
// SPI Related (High Level) Function
// 1. BOOLEAN DisplayChipID(void)
// 2. BOOLEAN CheckStatus(void)
//
//--------------------------------------------------
BOOLEAN DisplayChipID(UINT8 *bpVID, UINT8 *bpDID1, UINT8 *bpDID2)
{
	BOOLEAN 	bRet;
	UINT16 		uiAddr;

	bTaskConfig = 0x08;
	bByteCountH = 0x00;
	bByteCountL = 0x03;
	bInstruction = 0x9F;
	bAddressH = 0x00;
	bAddressM = 0x00;
	bAddressL = 0x00;
	
	if (Command_Exec() == FALSE) return FALSE;

	uiAddr = nAddr_Data;
	bRet = LPC_ReadByte(uiAddr, bpVID);
	if (bRet == FALSE) goto lab_err;

	uiAddr++;
	bRet = LPC_ReadByte(uiAddr, bpDID1);
	if (bRet == FALSE) goto lab_err;

	uiAddr++;
	bRet = LPC_ReadByte(uiAddr, bpDID2);
	if (bRet == FALSE) goto lab_err;

	NCT_DEBUG ((DEBUG_INFO, "Flash Info\n"));

	if (*bpVID == 0x1C)
		NCT_DEBUG ((DEBUG_INFO, "\tManufacturerID: %0.2X (EON)\n", *bpVID));
	else if (*bpVID == 0xC2)
		NCT_DEBUG ((DEBUG_INFO, "\tManufacturerID: %0.2X (MXIC)\n", *bpVID));
	else if (*bpVID == 0xEF)
		NCT_DEBUG ((DEBUG_INFO, "\tManufacturerID: %0.2X (WINBOND)\n", *bpVID));
	else if (*bpVID == 0x20)
		NCT_DEBUG ((DEBUG_INFO, "\tManufacturerID: %0.2X (ST)\n", *bpVID));
	else
		NCT_DEBUG ((DEBUG_INFO, "\tManufacturerID: %0.2X\n", *bpVID));

	NCT_DEBUG ((DEBUG_INFO, "\tDevice ID1: %0.2X", *bpDID1));
	NCT_DEBUG ((DEBUG_INFO, "\tDevice ID2: %0.2X", *bpDID2));
	NCT_DEBUG ((DEBUG_INFO, "---------------------------------------\n"));
	
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "Get Chip ID failed !\n"));
	return FALSE;
}

BOOLEAN	GetFwInfo(WBCHIP Chip, struct FWINFO_T	*FwInfo)
{
	BOOLEAN		bRet = FALSE;
	UINT8		ucTemp;
	
	if (Chip == NCT6681)
	{
		bRet = HM_ReadByte(0, 0x03, 0x00, &FwInfo->CHIP_ID0);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x01, &FwInfo->CHIP_ID1);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x02, &FwInfo->CUSTOMER_ID0);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x03, &FwInfo->CUSTOMER_ID1);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x04, &FwInfo->FW_BUILD_YEAR);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x05, &FwInfo->FW_BUILD_MONTH);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x06, &FwInfo->FW_BUILD_DAY);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x07, &FwInfo->FW_BUILD_SERIALNUM);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x08, &FwInfo->FW_VER0);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x09, &FwInfo->FW_VER1);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x0A, &FwInfo->ISP_VER0);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x0B, &FwInfo->ISP_VER1);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x03, 0x0C, &FwInfo->PROFILE_VER);
		if (bRet == FALSE) return FALSE;;

		for (ucTemp = 0; ucTemp < 8; ucTemp++)
		{
			bRet = HM_ReadByte(0, 0x0A, 0x00 + ucTemp, &FwInfo->OEM_VER[ucTemp]);
			if (bRet == FALSE) return FALSE;;
		}

		NCT_DEBUG ((DEBUG_INFO, "\nISP Version: %02X%02X",\
			FwInfo->ISP_VER0, FwInfo->ISP_VER1));

		NCT_DEBUG ((DEBUG_INFO, "\nHWID: %02X%02X  CustomerID: %02X%02X  Build: 20%02X/%02d/%02d.%02d  Version: %02X%02X  Profile: %02X",\
			FwInfo->CHIP_ID0, FwInfo->CHIP_ID1, \
			FwInfo->CUSTOMER_ID0, FwInfo->CUSTOMER_ID1, \
			FwInfo->FW_BUILD_YEAR, FwInfo->FW_BUILD_MONTH, FwInfo->FW_BUILD_DAY, FwInfo->FW_BUILD_SERIALNUM, \
			FwInfo->FW_VER0, FwInfo->FW_VER1, \
			FwInfo->PROFILE_VER));

		NCT_DEBUG ((DEBUG_INFO, "\nOEM Version: %02X-%02X-%02X-%02X-%02X-%02X-%02X-%02X %c%c%c%c%c%c%c%c",\
			FwInfo->OEM_VER[0], FwInfo->OEM_VER[1], FwInfo->OEM_VER[2], FwInfo->OEM_VER[3],\
			FwInfo->OEM_VER[4], FwInfo->OEM_VER[5], FwInfo->OEM_VER[6], FwInfo->OEM_VER[7],\
			FwInfo->OEM_VER[0], FwInfo->OEM_VER[1], FwInfo->OEM_VER[2], FwInfo->OEM_VER[3],\
			FwInfo->OEM_VER[4], FwInfo->OEM_VER[5], FwInfo->OEM_VER[6], FwInfo->OEM_VER[7]));
		NCT_DEBUG ((DEBUG_INFO, "\n---------------------------------------\n"));
	}

	if ((Chip == NCT6683) || (Chip == NCT6685))
	{
		bRet = HM_ReadByte(0, 0x06, 0x00, &FwInfo->CHIP_ID0);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x01, &FwInfo->CHIP_ID1);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x02, &FwInfo->CUSTOMER_ID0);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x03, &FwInfo->CUSTOMER_ID1);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x04, &FwInfo->FW_BUILD_YEAR);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x05, &FwInfo->FW_BUILD_MONTH);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x06, &FwInfo->FW_BUILD_DAY);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x07, &FwInfo->FW_BUILD_SERIALNUM);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x08, &FwInfo->FW_VER0);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x09, &FwInfo->FW_VER1);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x0A, &FwInfo->PROFILE_VER);
		if (bRet == FALSE) return FALSE;;

		for (ucTemp = 0; ucTemp < 4; ucTemp++)
		{
			bRet = HM_ReadByte(0, 0x06, 0x0C + ucTemp, &FwInfo->ROM_VER[ucTemp]);
			if (bRet == FALSE) return FALSE;;
		}

		bRet = HM_ReadByte(0, 0x06, 0x14, &FwInfo->ISP_BUILD_YEAR);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x15, &FwInfo->ISP_BUILD_MONTH);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x16, &FwInfo->ISP_BUILD_DAY);
		if (bRet == FALSE) return FALSE;;

		bRet = HM_ReadByte(0, 0x06, 0x17, &FwInfo->ISP_BUILD_SERIALNUM);
		if (bRet == FALSE) return FALSE;;

		for (ucTemp = 0; ucTemp < 8; ucTemp++)
		{
			bRet = HM_ReadByte(0, 0x06, 0x18 + ucTemp, &FwInfo->OEM_VER[ucTemp]);
			if (bRet == FALSE) return FALSE;;
		}

		NCT_DEBUG ((DEBUG_INFO, "\nROM Version: %02X-%02X-%02X-%02X",\
				FwInfo->ROM_VER[0], FwInfo->ROM_VER[1], FwInfo->ROM_VER[2], FwInfo->ROM_VER[3]));

		NCT_DEBUG ((DEBUG_INFO, "\nISP Build: 20%02d/%02d/%02d.%03d Version: %02X%02X",\
				FwInfo->ISP_BUILD_YEAR, FwInfo->ISP_BUILD_MONTH, FwInfo->ISP_BUILD_DAY, \
				FwInfo->ISP_BUILD_SERIALNUM, FwInfo->ISP_VER0, FwInfo->ISP_VER1));

		NCT_DEBUG ((DEBUG_INFO, "\nChipID: %02X%02X  \nCustomerID: %02X%02X  \nBuild: 20%02d/%02d/%02d.%03d  Version: %02X%02X  Profile: %02X",\
				FwInfo->CHIP_ID0, FwInfo->CHIP_ID1, \
				FwInfo->CUSTOMER_ID0, FwInfo->CUSTOMER_ID1, \
				FwInfo->FW_BUILD_YEAR, FwInfo->FW_BUILD_MONTH, FwInfo->FW_BUILD_DAY, FwInfo->FW_BUILD_SERIALNUM, \
				FwInfo->FW_VER0, FwInfo->FW_VER1, \
				FwInfo->PROFILE_VER));

		NCT_DEBUG ((DEBUG_INFO, "\nOEM Version: %02X-%02X-%02X-%02X-%02X-%02X-%02X-%02X %c%c%c%c%c%c%c%c",\
			FwInfo->OEM_VER[0], FwInfo->OEM_VER[1], FwInfo->OEM_VER[2], FwInfo->OEM_VER[3],\
			FwInfo->OEM_VER[4], FwInfo->OEM_VER[5], FwInfo->OEM_VER[6], FwInfo->OEM_VER[7],\
			FwInfo->OEM_VER[0], FwInfo->OEM_VER[1], FwInfo->OEM_VER[2], FwInfo->OEM_VER[3],\
			FwInfo->OEM_VER[4], FwInfo->OEM_VER[5], FwInfo->OEM_VER[6], FwInfo->OEM_VER[7]));
		NCT_DEBUG ((DEBUG_INFO, "\n---------------------------------------\n"));
	}
	
	return TRUE;
}

BOOLEAN CheckStatus(void)
{
	BOOLEAN bRet;
	UINT8 ucData;
	UINT16 uiAddr, uiCnt;

	bTaskConfig = 0x08;
	bByteCountH = 0x00;
	bByteCountL = 0x01;
	bInstruction = 0x05;
	bAddressH = 0x00;
	bAddressM = 0x00;
	bAddressL = 0x00;

	uiCnt = 0;
	while (1)
	{
// AsciiPrint (" -> Command_Exec");
		if (Command_Exec() == FALSE) return FALSE;

		uiAddr = nAddr_Data;
		bRet = LPC_ReadByte(uiAddr, &ucData);
		if (bRet == FALSE) return FALSE;

		if ((ucData & 0x01) == 0x00) break;
		if (uiCnt > nWaitDataCnt) return FALSE;
		MicroSecondDelay (nWaitDataUnit*1000);
		uiCnt++;
	}
	return TRUE;
}

BOOLEAN ReadStatusRegister(UINT8 *ucVal)
{
	BOOLEAN bRet;
	UINT8 ucData;
	UINT16 uiAddr;

	bTaskConfig = 0x08;
	bByteCountH = 0x00;
	bByteCountL = 0x01;
	bInstruction = 0x05;
	bAddressH = 0x00;
	bAddressM = 0x00;
	bAddressL = 0x00;

	if (Command_Exec() == FALSE) return FALSE;

	uiAddr = nAddr_Data;
	bRet = LPC_ReadByte(uiAddr, &ucData);
	if (bRet == FALSE) return FALSE;
	*ucVal = ucData;
	return TRUE;
}

BOOLEAN WriteStatusRegister(UINT8 bStatus)
{
	BOOLEAN bRet;
//	UINT8 ucData;
	UINT16 uiAddr;

	bTaskConfig = 0x0C;
	bByteCountH = 0x00;
	bByteCountL = 0x01;
	bInstruction = 0x01;
	bAddressH = 0x00;
	bAddressM = 0x00;
	bAddressL = 0x00;

	if (Command_Tx(FALSE) == FALSE) return FALSE;

	uiAddr = nAddr_Data;
	bRet = LPC_WriteByte(uiAddr, bStatus);
	if (bRet == FALSE) return FALSE;
	if (Command_Tx_WriteConfigFinish() == FALSE) return FALSE;
	if (Command_Rx() == FALSE) return FALSE;
	return CheckStatus();
}

// SHSu, 2013/01/10
// Update data type for eraseUnit
BOOLEAN Erase(UINT32 eraseUnit, UINT32 dwStartAddr)
{
	BOOLEAN bRet;

// AsciiPrint ("\nErase");

	bTaskConfig = 0x04;
	bByteCountH = 0x00;
	bByteCountL = 0x00;

	//const UINT16 EraseUnit_64K = 1024 * 64;
	if (eraseUnit == 1024*4)	bInstruction = 0x20;
	else				bInstruction = 0xD8;

	bAddressH = (UINT8)(dwStartAddr >> 16);
	bAddressM = (UINT8)(dwStartAddr >> 8);
	bAddressL = (UINT8)dwStartAddr;

 NCT_DEBUG ((DEBUG_INFO, "\nErase F/W Code from %0.8lXh to %0.8lXh", dwStartAddr, eraseUnit));
 NCT_DEBUG ((DEBUG_INFO, "\nInstruction: %02X", bInstruction));
 NCT_DEBUG ((DEBUG_INFO, "\nAddress: %02X %02X %02X", bAddressH, bAddressM, bAddressL));
 NCT_DEBUG ((DEBUG_INFO, "\nCount: %02X %02X", bByteCountH, bByteCountL));
 NCT_DEBUG ((DEBUG_INFO, "\nTask: %02X", bTaskConfig));

 NCT_DEBUG ((DEBUG_INFO, " ==> Command_Exec"));
	bRet = Command_Exec();
	if (bRet == FALSE) return FALSE;

	MicroSecondDelay (50*1000);

	NCT_DEBUG ((DEBUG_INFO, " ==> CheckStatus"));
	bRet = CheckStatus();
	return bRet;
}

// eSIO support at most 256 bytes transfer one time
BOOLEAN ReadBlock(UINT32 dwStartAddr, UINT8 *RdBuf, UINT16 uiRWLen)
{
	BOOLEAN bRet;
	UINT16 i, uiAddr;

	bTaskConfig = 0x00;
	bByteCountH = (UINT8)(uiRWLen >> 8);
	bByteCountL = (UINT8)uiRWLen;

	// Normal Read
	bInstruction = 0x03;
	bAddressH = (UINT8)(dwStartAddr >> 16);
	bAddressM = (UINT8)(dwStartAddr >> 8);
	bAddressL = (UINT8)dwStartAddr;

	if (Command_Tx(TRUE) == FALSE) goto lab_err;
	if (Command_Rx() == FALSE) goto lab_err;

	uiAddr = nAddr_Data;
	for (i = 0; i < uiRWLen; i++)
	{
		bRet = LPC_ReadByte(uiAddr, &RdBuf[i]);
		if (bRet == FALSE) goto lab_err;
		uiAddr++;
	}

	//	AsciiPrint ("\nRead F/W Code from %0.8lXh to %0.8lXh\n", dwStartAddr, (DWORD)(dwStartAddr + uiRWLen));
	/*
	for (i = 0; i < uiRWLen; i++)
	{
		AsciiPrint("%02X ", RdBuf[i]);
		if ((i % 16) == 15) AsciiPrint("\n");
	}
	*/
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "\nRead Block failed"));
	return FALSE;
}

BOOLEAN WriteBlock(UINT32 dwStartAddr, UINT8 *WrBuf, UINT16 uiRWLen)
{
	BOOLEAN bRet;
	UINT16 uiAddr, i;

	bTaskConfig = 0x04;
	bByteCountH = (UINT8)(uiRWLen >> 8);
	bByteCountL = (UINT8)uiRWLen;

	bInstruction = 0x02;	// Page Program
	bAddressH = (UINT8)(dwStartAddr >> 16);
	bAddressM = (UINT8)(dwStartAddr >> 8);
	bAddressL = (UINT8)dwStartAddr;


	//if (bOdd == TRUE)
	//	printf("\nWr Flash(A): %02X%02X%02X", bAddressH, bAddressM, bAddressL);
	//else
	//	printf("\nWr Flash(B): %02X%02X%02X", bAddressH, bAddressM, bAddressL);

	bRet = Command_Tx(FALSE);
	if (bRet == FALSE)
	{
		NCT_DEBUG ((DEBUG_ERROR, "Cmd TX Fail\n"));
		goto lab_err;
	}

	// Prepare Data, Padding to 256 bytes
	uiAddr = nAddr_Data;
	for (i = 0; i < uiRWLen; i++)
	{
		bRet = LPC_WriteByte(uiAddr, WrBuf[i]);
		if (bRet == FALSE)
		{
			NCT_DEBUG ((DEBUG_ERROR, "Write Byte Fail, Addr:%0.4bXh,Data:%0.2X\n", uiAddr, WrBuf[i]));
			goto lab_err;
		}
		uiAddr++;
	}

	bRet = UpdateData(nAddr_TaskNegoSTS, Nego_Msk_ConfigFinish, Nego_Msk_ConfigFinish);
	if (bRet == FALSE) goto lab_err;

	if (Command_Rx() == FALSE) goto lab_err;
	return TRUE;

lab_err:
	NCT_DEBUG ((DEBUG_ERROR, "Write Block failed !\n"));
	return FALSE;
}
