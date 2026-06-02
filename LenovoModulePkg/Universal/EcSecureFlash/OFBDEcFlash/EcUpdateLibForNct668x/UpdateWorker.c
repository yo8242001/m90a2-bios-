#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include "AmiCspLib.h"
#include "EcUpdateLibForNct668x.h"


EFI_STATUS CountTime (
    IN UINTN        DelayTime,
    IN UINT16       BaseAddr );

//
//	Read Length size buffer from pSrc[Offset] to pDst
//
VOID ReadBuf(UINT8 *pSrc, UINT32 Offset, UINT8 *pDst, UINT16 Length)
{
	CopyMem (pDst, pSrc + Offset, Length);
}

VOID ReadUSERSig(
	IN	UINT8 *EcBinBuffer,
	OUT	UINT8 *USERSig)
{
	CopyMem(USERSig, EcBinBuffer + 0x0FF00, 256);
	//USERSig[255] = 0xFF;
}

VOID ReadBACKUPSig(
	IN	UINT8 *EcBinBuffer,
	OUT UINT8 *BACKUPSig)
{
	CopyMem(BACKUPSig, EcBinBuffer + 0x2EF00, 256);
	//BACKUPSig[255] = 0xFF;
}

BOOLEAN EraseSig(UINT8 ucType)
{
	BOOLEAN 		bRet = TRUE;
	UINT8 			RdBuf[256];

	ZeroMem(RdBuf, sizeof(RdBuf));

	if (ucType == 0)
	{
		// USER
		bRet = WriteBlock(0x0FF00, RdBuf, 256);
		if (bRet == FALSE)
			NCT_DEBUG ((DEBUG_ERROR, "Clear USER Signature Fail !\n"));
	}
	else
	{
		// BACKUP
		bRet = WriteBlock(0x2EF00, RdBuf, 256);
		if (bRet == FALSE)
			NCT_DEBUG ((DEBUG_ERROR, "Clear BACKUP Signature Fail !\n"));
	}

	return bRet;
}

BOOLEAN UpdateSig(UINT8 ucType, UINT8 *Buffer)
{
	BOOLEAN 	bRet;

	if (ucType == 0x00)
	{
		bRet = WriteBlock(0x0FF00, Buffer, 256);
		if (bRet == FALSE)
		{
			NCT_DEBUG ((DEBUG_ERROR, "Update USER Signature Fail !\n"));
			return FALSE;
		}
	}
	else
	{
		bRet = WriteBlock(0x2EF00, Buffer, 256);
		if (bRet == FALSE)
		{
			NCT_DEBUG ((DEBUG_ERROR, "Update BACKUP Signature Fail !\n"));
			return FALSE;
		}
	}

	return TRUE;
}

BOOLEAN EraseBlock(UINT32 dwStartAddr, UINT32 dwLen, BOOLEAN bCheck)
{
	BOOLEAN 	bRet;
	UINT8 		RdBuf[256];
	UINT16 		i;
	UINT32 		dwRWLen, dwLen2, dwStartAddr2;
	UINT32 		dwTotalLen, dwPercent;

	NCT_DEBUG ((DEBUG_INFO, "Erase: Start %X, Len %X\n", dwStartAddr, dwLen));
	
	dwTotalLen = dwLen;
	if (dwLen == 0) return TRUE;

	ZeroMem(RdBuf, sizeof(RdBuf));

	dwRWLen = NUVOTON_EC_PARAMS_ERASE_UNIT_SIZE;

	while (dwLen)
	{
		bRet = Erase(dwRWLen, dwStartAddr);
		NCT_DEBUG ((DEBUG_ERROR, " Erase %X from %X..%X\n", dwRWLen, dwStartAddr, bRet));
		if (bRet == FALSE)
		{
			NCT_DEBUG ((DEBUG_ERROR, " Erase: Fail, Erase Flash\n"));
			return FALSE;
		}

		// do blank check
		if (bCheck)
		{
			NCT_DEBUG ((DEBUG_INFO, "do blank check...n"));
			dwLen2 = dwRWLen;
			dwStartAddr2 = dwStartAddr;
			while (dwLen2)
			{
				bRet = ReadBlock(dwStartAddr2, RdBuf, 256);
				if (bRet == FALSE)
				{
					NCT_DEBUG ((DEBUG_ERROR, " Erase: Fail, Read Flash\n"));
					return FALSE;
				}

				for (i = 0; i < 256; i++)
				{
					if (RdBuf[i] != 0xFF)
					{
						NCT_DEBUG ((DEBUG_ERROR, " Erase: Fail, Blank Check, Addr[%0.8Xh] = %0.2X", dwStartAddr2+i, RdBuf[i]));

						// Dump Flash Data
						NCT_DEBUG ((DEBUG_ERROR, "\n-----------------------------------------\n"));
						for (i = 0; i < 256; i++)
						{
							NCT_DEBUG ((DEBUG_ERROR, "%0.2X ", RdBuf[i]));
							if ((i % 16) == 15) {
								NCT_DEBUG ((DEBUG_ERROR, "\n"));
							}
						}

						NCT_DEBUG ((DEBUG_ERROR, "-----------------------------------------\n"));
						NCT_DEBUG ((DEBUG_ERROR, "Flash Might be locked !\n"));
						return FALSE;
					}
				}

				dwLen2 = dwLen2 - 256;
				dwStartAddr2 = dwStartAddr2 + 256;
			}
		}

		dwStartAddr = dwStartAddr + dwRWLen;
		dwLen = dwLen - dwRWLen;
		dwPercent = (UINT32)(((UINT64)(dwTotalLen - dwLen) * 10000) / dwTotalLen);
		NCT_DEBUG ((DEBUG_INFO, " Erase: %02d.%02d%% \n", dwPercent / 100, dwPercent % 100));
	}

	NCT_DEBUG ((DEBUG_INFO, "                         \n"));

	NCT_DEBUG ((DEBUG_INFO, " Erase: Done\n"));
	
	return TRUE;
}

BOOLEAN Program(IN UINT8 *pEcBinBuffer, IN UINT32 dwStartAddr, IN UINT32 dwLen)
{
	BOOLEAN 		bRet = TRUE;
	UINT8 			WrBuf[256];
	UINT16 			uiRWLen/*, uiReadLen*/;
	UINT32 			dwTotalLen, dwPercent;

	NCT_DEBUG ((DEBUG_INFO, " Program:\n"));
	dwTotalLen = dwLen;
	while (dwLen)
	{
		if (dwLen > 256)	uiRWLen = 256;
		else				uiRWLen = (UINT16)dwLen;

		ReadBuf(pEcBinBuffer, dwStartAddr, WrBuf, uiRWLen);

		if (dwStartAddr == 0x0FF00)
		{
			//CopyMem (USERBuf, WrBuf, 256);
			WrBuf[255] = 0xFF;
		}
		else if (dwStartAddr == 0x2EF00)
		{
			//CopyMem (BACKBuf, WrBuf, 256);
			WrBuf[255] = 0xFF;
		}

		// Write data to Flash
		bRet = WriteBlock(dwStartAddr, WrBuf, uiRWLen);
		if (bRet == FALSE)
		{
			NCT_DEBUG ((DEBUG_ERROR, "Write Block Fail\n"));
			goto FileEnd;
		}

		dwStartAddr += uiRWLen;
		dwLen = dwLen - (UINT32)uiRWLen;

		dwPercent = (UINT32)(((UINT64)(dwTotalLen - dwLen) * 10000) / dwTotalLen);

		NCT_DEBUG ((DEBUG_INFO, " Program: %02d.%02d%%\n", dwPercent / 100, dwPercent % 100));
	}

FileEnd:

	if (bRet) {
		NCT_DEBUG ((DEBUG_INFO, " Program: Done\n"));
	}
	else {
		NCT_DEBUG ((DEBUG_INFO, " Program: FAIL\n"));
	}

	return bRet;
}

BOOLEAN Verify(
	IN UINT8 *pEcBinBuffer, 
	IN UINT32 dwStartAddr, 
	IN UINT32 dwLen)
{
	BOOLEAN 		bRet = TRUE;
	UINT8 			RdBuf[256], WrBuf[256];
	UINT16 			uiRWLen/*, uiReadLen*/;
	UINT32 			dwTotalLen, dwPercent;

	NCT_DEBUG ((DEBUG_INFO, "Verify:\n"));
	
	dwTotalLen = dwLen;

	while (dwLen)
	{
		if (dwLen > 256)	uiRWLen = 256;
		else				uiRWLen = (UINT16)dwLen;

		// Read data from File
		ReadBuf(pEcBinBuffer, dwStartAddr, WrBuf, uiRWLen);

		bRet = ReadBlock(dwStartAddr, RdBuf, uiRWLen);
		if (bRet == FALSE) goto FileEnd;

		if (dwStartAddr == 0x0FF00)
		{
			//CopyMem (USERBuf, WrBuf, 256);
			WrBuf[255] = 0xFF;
		}
		else if (dwStartAddr == 0x2EF00)
		{
			//CopyMem (BACKBuf, WrBuf, 256);
			WrBuf[255] = 0xFF;
		}

		if (CompareMem(RdBuf, WrBuf, uiRWLen))
		{
			NCT_DEBUG ((DEBUG_INFO, " Verify: Fail, compare !\n"));
			bRet = FALSE;
			goto FileEnd;
		}

		dwStartAddr = dwStartAddr + uiRWLen;
		dwLen = dwLen - (UINT16)uiRWLen;
		dwPercent = (UINT32)(((UINT64)(dwTotalLen - dwLen) * 10000) / dwTotalLen);

		NCT_DEBUG ((DEBUG_INFO, " Verify: %02d.%02d%%\n", dwPercent / 100, dwPercent % 100));
	}

FileEnd:
	NCT_DEBUG ((DEBUG_INFO, "                         \n"));

	if (bRet) {
		NCT_DEBUG ((DEBUG_INFO, " Verify: OK\n"));
	}
	else {
		NCT_DEBUG ((DEBUG_INFO, " Verify: FAIL\n"));
	}
	
	return bRet;
}

BOOLEAN Unlock(WBCHIP ChipId)
{
    BOOLEAN bRet = FALSE;
    
    // Un-Lock
    if ((ChipId == NCT6683) || (ChipId == NCT6685))
    {
        bRet = HM_WriteByte(0, 6, 0x47, 0x06);
        if (bRet == FALSE) return bRet;
    }
    
    bRet = WriteStatusRegister(0x00);
    if (bRet == FALSE) return bRet;

    if ((ChipId == NCT6683) || (ChipId == NCT6685))
    {
        bRet = HM_WriteByte(0, 6, 0x47, 0x00);
        if (bRet == FALSE) return bRet;
    }
    
    return TRUE;
}

BOOLEAN Lock(WBCHIP ChipId)
{
    BOOLEAN bRet = FALSE;
    
    // Lock All Region
    if ((ChipId == NCT6683) || (ChipId == NCT6685))
    {
        bRet = HM_WriteByte(0, 6, 0x47, 0x06);
        if (bRet == FALSE) return bRet;
    }

    bRet = WriteStatusRegister(0x1C);
    if (bRet == FALSE) return bRet;

    if ((ChipId == NCT6683) || (ChipId == NCT6685))
    {
        bRet = HM_WriteByte(0, 6, 0x47, 0x00);
        if (bRet == FALSE) return bRet;
    }
    
    return TRUE;
}
