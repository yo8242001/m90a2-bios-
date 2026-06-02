#include <Token.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include  <Library/IoLib.h>
#include <Library/BaseMemoryLib.h>
#include "EcUpdateLibForNct668x.h"


struct FWINFO_T FWINFO;
WBCHIP CHIP;
CHAR8   *ErrorMessages[] = {
        "Error: NCT668x Is Not Found !",
        "Error: Firmware Update Is Presently Disabled !",
        "Error: Enter Isp Failed !",
        "Error: The File Provided Has A Wrong Version !",
        "Error: The File Provided Has A Same Version As EC, There's No Need For Refreshing.",
        "Error: Unlock Flash Failed !",
        "Error: Lock Flash Failed !",
        "Error: Clear USER Signature Failed !",
        "Error: Update USER Signature Failed !",
        "Error: An Error Happened During Erasing !",
        "Error: An Error Happened During Programming !",
        "Error: An Error Happened During Verifying !",
};
//
//	Public Update Interface For OFBD.
//		-- Invoked in StdEc.c
//
EFI_STATUS UpdateEcFw(UINT8 *EcFwBin, CHAR8 **ErrorMessage)
{
	EFI_STATUS		Status = EFI_SUCCESS;
	BOOLEAN			bRet = FALSE;
	UINTN			IndexReg = 0, DataReg = 0;
	UINT32 			ISPSize = NUVOTON_EC_PARAMS_ISP_SIZE;	
	UINT32			USERSize = NUVOTON_EC_PARAMS_USER_SIZE;
#if NUVOTON_EC_UPDATE_INTERNAL_DEBUG_SWITCH
	UINT8 			ManufacturerID, DeviceId1, DeviceId2;
#endif
	BOOLEAN			bISPStart = FALSE;
	UINT8			Data8 = 0;
	UINT8			USER_Buffer[256], BACKUP_Buffer[256];
	
	ZeroMem(USER_Buffer, 256);
	ZeroMem(BACKUP_Buffer, 256);
	
	NCT_DEBUG((DEBUG_INFO, "\n[SL]========= UpdateEcFw Start =========\n"));
	
    //TODO:: Update routine ------>
	//      Step of F/W program.
	//      1. Set enter ISP signature.
	//      2. Check enter ISP ready.
	//      3. Check EC version
	//      4. Unlock Flash
	//      5. Write "FLASH_WRINSTR" to 06h.
	//      6. Start F/W program.
	//      7. F/W Program finish.
	//      8. Write "FLASH_WRINSTR" to 00h.
	//      9. Lock Flash
	//      10.Set F/W exit ISP.
	//-----------------------------------------------------------------------------

	bRet = CheckSIO(&CHIP, &IndexReg, &DataReg);
	NCT_DEBUG((DEBUG_INFO, "[SL]CheckSIO()...%x, CHIP=%X, Index=%X, Data=%X\n", bRet, CHIP, IndexReg, DataReg));
	if (bRet == FALSE)
	{
		NCT_DEBUG((DEBUG_ERROR, "NCT668x is not found !\n"));
		*ErrorMessage = ErrorMessages[0];
		goto lab_ret;
	}
	
	//      1. Set enter ISP signature.
	//      2. Check enter ISP ready.
	InitISP();
	bISPStart = EnterIsp();
	NCT_DEBUG((DEBUG_INFO, "[SL]EnterIsp()..%X\n", bISPStart));
	if (bISPStart == FALSE)
	{
	    bRet = FALSE;
		if ((CHIP == NCT6683) || (CHIP == NCT6685))
		{
			// NCT6683 and NCT6685 support F/W update protect bit
			bRet = HM_ReadByte(0, 0x07, 0x30, &Data8);
			if (bRet == FALSE) 
			{
			    *ErrorMessage = ErrorMessages[1];
			    goto lab_ret;
			}

			if (Data8 & 0x80)
			{
				NCT_DEBUG ((DEBUG_ERROR, "Firmware update is presently disable !\n"));
				*ErrorMessage = ErrorMessages[1];
				goto lab_ret;
			}
			else
			{
				NCT_DEBUG ((DEBUG_ERROR, "Enter Isp failed !\n"));
			}
		}
		else
			NCT_DEBUG ((DEBUG_ERROR, "Enter Isp failed !\n"));

		*ErrorMessage = ErrorMessages[2];
		goto lab_ret;
	}

#if NUVOTON_EC_UPDATE_INTERNAL_DEBUG_SWITCH
	bRet = DisplayChipID(&ManufacturerID, &DeviceId1, &DeviceId2);
#endif
	
	
#if VERIFY_NCT_EC_VERSION
    bRet = GetFwInfo(CHIP, &FWINFO);
    if (bRet != TRUE) goto lab_ret;
    
	bRet = VerifyEcVersion(CHIP, EcFwBin);
	if (bRet != TRUE)
	{
	    *ErrorMessage = ErrorMessages[3];
	    goto lab_ret;
	}
	NCT_DEBUG ((DEBUG_INFO, "VerifyEcVersion...%X\n", bRet));
	
	bRet = IsNeccessaryToUpdate(CHIP, EcFwBin);
	if (bRet != TRUE)
	{
	    *ErrorMessage = ErrorMessages[4];
	    bRet = TRUE;
	    goto lab_ret;
	}
#endif
	
	// TO DO..
	// 3. If current EC version is equal to FW version, just skip updating and return.
	//
	
	//
	// 4. Unlock EC flash first.
	//
	bRet = Unlock(CHIP);
    NCT_DEBUG ((DEBUG_INFO, "Unlock Flash...%X\n", bRet));
    if (bRet != TRUE)
    {
        *ErrorMessage = ErrorMessages[5];
        goto lab_ret;
    }
	
	//
	//5. Write "FLASH_WRINSTR" to 06h.
	//	EC register: FLASH_WRINSTR.
	//      Address: Page:6, Index:47h.
	//
	if ((CHIP == NCT6683) || (CHIP == NCT6685)) // && (bWriteEn == true)
	{
		bRet = HM_WriteByte(0, 6, 0x47, 0x06);
		NCT_DEBUG ((DEBUG_INFO, "Write FLASH_WRINSTR to 06h...%X\n", bRet));
	    if (bRet != TRUE)
	    {
	        goto lab_ret;
	    }
	}
	
	//
	//6. Start F/W program.
	//	6.1. Clear USER Signature
	if ((ISPSize + USERSize) >= 0xFF00)
	{
		bRet = EraseSig(0);
		NCT_DEBUG ((DEBUG_INFO, "EraseSig(0)...%X\n", bRet));
	    if (bRet != TRUE)
	    {
	        *ErrorMessage = ErrorMessages[7];
	        goto lab_ret;
	    }
	}

	// only NCT6681 with Backup Image
	if ((ISPSize + USERSize) >= 0x2EF00)
	{
		bRet = EraseSig(1);
		NCT_DEBUG ((DEBUG_INFO, "EraseSig(1)...%X\n", bRet));
	    if (bRet != TRUE)
	    {
	        *ErrorMessage = ErrorMessages[7];
	        goto lab_ret;
	    }
	}

	//	6.2. Erase
	bRet = EraseBlock(0, ISPSize + USERSize, TRUE);
	NCT_DEBUG ((DEBUG_INFO, "EraseBlock...%X\n", bRet));
    if (bRet != TRUE)
    {
        *ErrorMessage = ErrorMessages[9];
        goto lab_ret;
    }

	//	6.3. Update
	bRet = Program(EcFwBin, 0, ISPSize + USERSize);
	NCT_DEBUG ((DEBUG_INFO, "Program...%X\n", bRet));
    if (bRet != TRUE)
    {
        *ErrorMessage = ErrorMessages[10];
        goto lab_ret;
    }

	//	6.4. Verify
	bRet = Verify(EcFwBin, 0, ISPSize + USERSize);
	NCT_DEBUG ((DEBUG_INFO, "Verify...%X\n", bRet));
    if (bRet != TRUE)
    {
        *ErrorMessage = ErrorMessages[11];
        goto lab_ret;
    }

	//	6.5. Update Signature
	if ((ISPSize + USERSize) >= 0xFF00)
	{
		ReadUSERSig(EcFwBin, USER_Buffer);
		bRet = UpdateSig(0, USER_Buffer);
	    if (bRet != TRUE)
	    {
	        *ErrorMessage = ErrorMessages[8];
	        goto lab_ret;
	    }
	}

	if ((ISPSize + USERSize) >= 0x2EF00)
	{
		ReadBACKUPSig(EcFwBin, BACKUP_Buffer);
		bRet = UpdateSig(1, BACKUP_Buffer);
	    if (bRet != TRUE)
	    {
	        *ErrorMessage = ErrorMessages[8];
	        goto lab_ret;
	    }
	}
	
	//
    //7. F/W Program finish.
    //8. Clear "FLASH_WRINSTR" to 00h.
    //  EC register: FLASH_WRINSTR.
    //      Address: Page:6, Index:47h.
    //
    if ((CHIP == NCT6683) || (CHIP == NCT6685))
    {
        bRet = HM_WriteByte(0, 6, 0x47, 0x00);
        if (bRet == FALSE) goto lab_ret;
    }
    
    //
    //9. Lock Flash
    //
    bRet = Lock(CHIP);
    if (bRet != TRUE)
    {
        *ErrorMessage = ErrorMessages[6];
        goto lab_ret;
    }
	NCT_DEBUG((DEBUG_INFO, "[SL]========= UpdateEcFw End =========\n"));
	
lab_ret:

    //
    //10. Set F/W exit ISP.
    //
	if (bISPStart) EndIsp(JumpUserModeCode);
	
	if(*ErrorMessage == NULL) *ErrorMessage = "Error: Unknown";
    return bRet ? EFI_SUCCESS : EFI_DEVICE_ERROR;
}

BOOLEAN	VerifyEcVersion(
    IN WBCHIP ChipType, 
    IN UINT8 *pEcBinBuffer)
{
	BOOLEAN		bRet = FALSE;
	UINT8       BinVersion[8] = {0};
	UINT8       EcVersion[8] = {0};
	UINT8		ucTemp;
	
//--------------------------------------------------------------
// Read Binary version:
	ReadBuf(pEcBinBuffer, 0x7300, BinVersion, 2);
	
	if (((BinVersion[0] == 0x55) && ((BinVersion[1] & 0xF0) == 0x30)) ||
		((BinVersion[0] == 0xB2) && ((BinVersion[1] & 0xF0) == 0x70)))
	{
		// for NCT6681 only, Page 10
		ReadBuf(pEcBinBuffer, 0x7A18, BinVersion, 8);
	}
	else
	{
		// Verify CHIP ID for NCT6683 / NCT6685, Page 6
		ReadBuf(pEcBinBuffer, 0x7100, BinVersion, 2);
        
		if (((BinVersion[0] == 0xB7) || (BinVersion[0] == 0xC7)) && ((BinVersion[1] & 0xF0) == 0x30))
		{
			// for NCT6683, Page 6
			ReadBuf(pEcBinBuffer, 0x7118, BinVersion, 8);
		}
		else
		{
			NCT_DEBUG((DEBUG_ERROR, "ERROR: File is not a valid image !\n"));
			return FALSE;
		}
	}
	
	NCT_DEBUG((DEBUG_INFO, "File Ver: %c%c%c%c%c%c%c%c",\
	        BinVersion[0], BinVersion[1], BinVersion[2], BinVersion[3],\
	        BinVersion[4], BinVersion[5], BinVersion[6], BinVersion[7]));
	
	// To Upper Case
	for (ucTemp = 0; ucTemp < 8; ucTemp++)
	{
	    if (BinVersion[ucTemp] > (UINT8)'a' && BinVersion[ucTemp] < (UINT8)'z')
	    {
	        BinVersion[ucTemp] &= (UINT8)(~BIT5);
	    }
	}
	
//--------------------------------------------------------------
// Read current EC version:
    if (ChipType == NCT6681)
    {
        for (ucTemp = 0; ucTemp < 8; ucTemp++)
        {
            bRet = HM_ReadByte(0, 0x0A, 0x00 + ucTemp, &EcVersion[ucTemp]);
            if (bRet == FALSE) return bRet;
        }
    }

    if ((CHIP == NCT6683) || (CHIP == NCT6685))
    {
        for (ucTemp = 0; ucTemp < 8; ucTemp++)
        {
            bRet = HM_ReadByte(0, 0x06, 0x18 + ucTemp, &EcVersion[ucTemp]);
            if (bRet == FALSE) return bRet;
        }
    }

    // To Upper Case
    for (ucTemp = 0; ucTemp < 8; ucTemp++)
    {
        if (EcVersion[ucTemp] > (UINT8)'a' && EcVersion[ucTemp] < (UINT8)'z')
        {
            EcVersion[ucTemp] &= (UINT8)(~BIT5);
        }
    }
    
    NCT_DEBUG((DEBUG_INFO, "EC Ver: %c%c%c%c%c%c%c%c",\
            EcVersion[0], EcVersion[1], EcVersion[2], EcVersion[3],\
            EcVersion[4], EcVersion[5], EcVersion[6], EcVersion[7]));
    
	if (('C' == EcVersion[2]) && ('T' == EcVersion[3]))
	{
		if ((BinVersion[0] != EcVersion[0]) ||
			(BinVersion[1] != EcVersion[1]))
		{
			NCT_DEBUG((DEBUG_ERROR, "Invalid project code, %c%c\n", BinVersion[0], BinVersion[1]));
			return FALSE;
		}
	}
	else if (('C' == EcVersion[3]) && ('T' == EcVersion[4]))
	{
		if ((BinVersion[0] != EcVersion[0]) ||
			(BinVersion[1] != EcVersion[1]) ||
			(BinVersion[2] != EcVersion[2]))
		{
			NCT_DEBUG((DEBUG_ERROR, "Invalid project code, %c%c%c\n", BinVersion[0], BinVersion[1], BinVersion[2]));
			return FALSE;
		}
	}
	else
	{
		NCT_DEBUG((DEBUG_ERROR, "Invalid f/w code"));
		return FALSE;
	}
	
	return TRUE;
}

BOOLEAN IsNeccessaryToUpdate(
    IN WBCHIP ChipType, 
    IN UINT8 *pEcBinBuffer)
{
    BOOLEAN     bRet = FALSE;
    UINT8       BinVersion[8] = {0};
    UINT8       EcVersion[8] = {0};
    UINT8       ucTemp;
    
    //--------------------------------------------------------------
    // Read Binary version:
    ReadBuf(pEcBinBuffer, 0x7300, BinVersion, 2);
    
    if (((BinVersion[0] == 0x55) && ((BinVersion[1] & 0xF0) == 0x30)) ||
        ((BinVersion[0] == 0xB2) && ((BinVersion[1] & 0xF0) == 0x70)))
    {
        // for NCT6681 only, Page 10
        ReadBuf(pEcBinBuffer, 0x7A18, BinVersion, 8);
    }
    else
    {
        // Verify CHIP ID for NCT6683 / NCT6685, Page 6
        ReadBuf(pEcBinBuffer, 0x7100, BinVersion, 2);

        if (((BinVersion[0] == 0xB7) || (BinVersion[0] == 0xC7)|| (BinVersion[0] == 0x31)|| (BinVersion[0] == 0xD4)) && (((BinVersion[1] & 0xF0) == 0x30)|| ((BinVersion[1]& 0xFF) == 0x02)||((BinVersion[1] & 0xF0) == 0x40)))//AMI_ECD441_CustomerRequest
       // if (((BinVersion[0] == 0xB7) || (BinVersion[0] == 0xC7)|| (BinVersion[0] == 0x31)) && (((BinVersion[1] & 0xF0) == 0x30)|| ((BinVersion[1]& 0xFF) == 0x02))) //AMI_EcsecureFlash_Mod
        {
            // for NCT6683, Page 6
            ReadBuf(pEcBinBuffer, 0x7118, BinVersion, 8);
        }
        else
        {
            NCT_DEBUG((DEBUG_ERROR, "ERROR: File is not a valid image !\n"));
            return FALSE;
        }
    }
    
    // To Upper Case
    for (ucTemp = 0; ucTemp < 8; ucTemp++)
    {
        if (BinVersion[ucTemp] > (UINT8)'a' && BinVersion[ucTemp] < (UINT8)'z')
        {
            BinVersion[ucTemp] &= (UINT8)(~BIT5);
        }
    }
    
//--------------------------------------------------------------
// Read current EC version:
    if (ChipType == NCT6681)
    {
        for (ucTemp = 0; ucTemp < 8; ucTemp++)
        {
            bRet = HM_ReadByte(0, 0x0A, 0x00 + ucTemp, &EcVersion[ucTemp]);
            if (bRet == FALSE) return bRet;
        }
    }

    if ((CHIP == NCT6683) || (CHIP == NCT6685))
    {
        for (ucTemp = 0; ucTemp < 8; ucTemp++)
        {
            bRet = HM_ReadByte(0, 0x06, 0x18 + ucTemp, &EcVersion[ucTemp]);
            if (bRet == FALSE) return bRet;
        }
    }

    // To Upper Case
    for (ucTemp = 0; ucTemp < 8; ucTemp++)
    {
        if (EcVersion[ucTemp] > (UINT8)'a' && EcVersion[ucTemp] < (UINT8)'z')
        {
            EcVersion[ucTemp] &= (UINT8)(~BIT5);
        }
    }
    
    return CompareMem(EcVersion, BinVersion, 8) == 0 ? FALSE : TRUE;

}
