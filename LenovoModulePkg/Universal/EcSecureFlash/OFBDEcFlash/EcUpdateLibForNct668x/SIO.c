#include <Uefi.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
#include "EcUpdateLibForNct668x.h"


UINT16 PAGE0_HM, INDEX0_HM, DATA0_HM;
UINT16 PAGE1_HM, INDEX1_HM, DATA1_HM;

BOOLEAN CheckSIO(
	OUT	WBCHIP *pChip, 
	OUT	UINTN *pIndexReg, 
	OUT UINTN *pDataReg)
{
	UINT8		ucHi, ucLo;
	UINT8 		ucIdx;
	UINTN		ConfigIndexReg, ConfigDataReg;

	for (ucIdx = 0; ucIdx < 2; ucIdx++)
	{
		if (ucIdx == 0)	ConfigIndexReg = 0x4E;
		else			ConfigIndexReg = 0x2E;

		ConfigDataReg = ConfigIndexReg + 1;
		
		// unlock sequence
		IoWrite8(ConfigIndexReg, 0xAA);
		IoWrite8(ConfigIndexReg, 0x87);
		IoWrite8(ConfigIndexReg, 0x87);
		
		IoWrite8(ConfigIndexReg, 0x20);
		ucHi = IoRead8(ConfigDataReg);
		if (ucHi == 0xFF) continue;

		IoWrite8(ConfigIndexReg, 0x21);
		ucLo = IoRead8(ConfigDataReg);
		if (ucLo == 0xFF) continue;

		if ((ucHi == 0x55) && ((ucLo & 0xF0) == 0x30)) *pChip = NCT6681;
		else if ((ucHi == 0xB2) && ((ucLo & 0xF0) == 0x70)) *pChip = NCT6681;
		else if ((ucHi == 0xB7) && ((ucLo & 0xF0) == 0x30)) *pChip = NCT6683;
		else if ((ucHi == 0xC7) && ((ucLo & 0xF0) == 0x30)) *pChip = NCT6685;
		else if ((ucHi == 0x68) && ((ucLo & 0xF0) == 0x60)) *pChip = NCT6685;//AMI_EcsecureFlash_Mod
		else if ((ucHi == 0xD4) && ((ucLo & 0xF0) == 0x40)) *pChip = NCT6685;//AMI_ECD441_CustomerRequest
		else continue;

		IoWrite8(ConfigIndexReg, 0x07);
		IoWrite8(ConfigDataReg, 0x0B);
		
		IoWrite8(ConfigIndexReg, 0x60);
		ucHi = IoRead8(ConfigDataReg);
		
		IoWrite8(ConfigIndexReg, 0x61);
		ucLo = IoRead8(ConfigDataReg);
		
		//IoWrite8(ConfigIndexReg, 0xAA);

		PAGE0_HM = ((UINT16)ucHi << 8) | (UINT16)ucLo;
		INDEX0_HM = PAGE0_HM + 1;
		DATA0_HM = PAGE0_HM + 2;

		PAGE1_HM = PAGE0_HM + 4;
		INDEX1_HM = PAGE0_HM + 5;
		DATA1_HM = PAGE0_HM + 6;

		*pIndexReg = ConfigIndexReg;
		*pDataReg = ConfigDataReg;
		
		return TRUE;
	}

	return FALSE;
}


BOOLEAN HM_ReadByte(UINT8 Channel, UINT8 Page, UINT8 Index, UINT8 *Data)
{
	UINT8 	ucTemp;
	UINT8 	ucTryCnt;

	ucTryCnt = 0;
	while (1)
	{
		if (Channel == 0)
		{
			IoWrite8(PAGE0_HM, Page);
			ucTemp = IoRead8(PAGE0_HM);
		}
		else
		{
			IoWrite8(PAGE1_HM, Page);
			ucTemp = IoRead8(PAGE1_HM);
		}

		if (ucTemp == Page) break;
		if (ucTryCnt == 0xFF)
		{
			return FALSE;
		}
		ucTryCnt = ucTryCnt + 1;
	}

	while (1)
	{
		if (Channel == 0)
		{
			IoWrite8(INDEX0_HM, Index);
			ucTemp = IoRead8(INDEX0_HM);
		}
		else
		{
			IoWrite8(INDEX1_HM, Index);
			ucTemp = IoRead8(INDEX1_HM);
		}

		if (ucTemp == Index) break;
		if (ucTryCnt == 0xFF)
		{
			return FALSE;
		}
		ucTryCnt = ucTryCnt + 1;
	}

	if (Channel == 0) ucTemp = IoRead8(DATA0_HM);
	else              ucTemp = IoRead8(DATA1_HM);
	*Data = ucTemp;

	if (Channel == 0) IoWrite8(PAGE0_HM, 0xFF);
	else              IoWrite8(PAGE1_HM, 0xFF);
	
	return TRUE;
}

BOOLEAN HM_WriteByte(UINT8 Channel, UINT8 Page, UINT8 Index, UINT8 Data)
{
	UINT8 ucTemp;
	UINT8 ucTryCnt;

	ucTryCnt = 0;
	while (1)
	{
		if (Channel == 0)
		{
			IoWrite8(PAGE0_HM, Page);
			ucTemp = IoRead8(PAGE0_HM);
		}
		else
		{
			IoWrite8(PAGE1_HM, Page);
			ucTemp = IoRead8(PAGE1_HM);
		}

		if (ucTemp == Page) break;
		if (ucTryCnt == 0xFF)
		{
			return FALSE;
		}
		ucTryCnt = ucTryCnt + 1;
	}

	while (1)
	{
		if (Channel == 0)
		{
			IoWrite8(INDEX0_HM, Index);
			ucTemp = IoRead8(INDEX0_HM);
		}
		else
		{
			IoWrite8(INDEX1_HM, Index);
			ucTemp = IoRead8(INDEX1_HM);
		}

		if (ucTemp == Index) break;
		if (ucTryCnt == 0xFF)
		{
			return FALSE;
		}
		ucTryCnt = ucTryCnt + 1;
	}

	if (Channel == 0) IoWrite8(DATA0_HM, Data);
	else              IoWrite8(DATA1_HM, Data);

	if (Channel == 0) IoWrite8(PAGE0_HM, 0xFF);
	else              IoWrite8(PAGE1_HM, 0xFF);
	
	return TRUE;
}

BOOLEAN LPC_ReadByte(UINT16 uiAddr, UINT8 *Data)
{
	BOOLEAN bRet;
	UINT8 ucPage, ucIndex;
	UINT16 uiOffset;

	uiOffset = uiAddr - 0x0B00;
	ucPage = (UINT8)(uiOffset >> 8);
	ucIndex = (UINT8)uiOffset;

	bRet = HM_ReadByte(0, ucPage, ucIndex, Data);
	//NCT_DEBUG((DEBUG_INFO, "[SL]Read (Sts=%X): Page=%X, Index=%X, Data=%X\n", bRet, ucPage, ucIndex, *Data));
	return bRet;
}

BOOLEAN LPC_WriteByte(UINT16 uiAddr, UINT8 Data)
{
	BOOLEAN bRet;
	UINT8 ucPage, ucIndex;
	UINT16 uiOffset;

	uiOffset = uiAddr - 0x0B00;
	ucPage = (UINT8)(uiOffset >> 8);
	ucIndex = (UINT8)uiOffset;

	bRet = HM_WriteByte(0, ucPage, ucIndex, Data);
//	printf("\nWrite (Sts=%0.2X): Page=%0.2X, Index=%0.2X, Data=%0.2X", bRet, ucPage, ucIndex, Data);
	return bRet;
}

