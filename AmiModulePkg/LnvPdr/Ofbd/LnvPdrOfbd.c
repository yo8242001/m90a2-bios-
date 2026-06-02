#include "LnvPdrOfbdInc.h"

VOID
LnvPdrOfbdEntry(
    IN      VOID    *Buffer,
    IN  OUT UINT8   *OfbdDataHandled
)
{
	OFBD_HDR                    *OfbdHdr;
	OFBD_EXT_HDR                *OfbdExtHdr;
	VOID                        *OfbdTblEnd;
	OFBD_TC_60_FLASH_PDR_STRUCT *FlashPdrPtr;
    EFI_STATUS                  Status;
    UINT32                      Sum32;

	if( *OfbdDataHandled == 0 )
	{
		OfbdHdr = (OFBD_HDR*)Buffer;
		OfbdTblEnd = (VOID *)((UINT8 *)Buffer + gOFBD_Size);

		if( OfbdHdr->OFBD_FS & OFBD_FS_FLASH_PDR )
		{
            OfbdExtHdr = (OFBD_EXT_HDR*)((UINT8*)Buffer + sizeof(OFBD_HDR));
			//Check Type Code ID
			if( OfbdExtHdr->TypeCodeID == OFBD_EXT_TC_FLASH_PDR )
			{
                FlashPdrPtr = (OFBD_TC_60_FLASH_PDR_STRUCT*)((UINT8*)OfbdExtHdr + sizeof(OFBD_EXT_HDR));
                if( FlashPdrPtr->UpdateMode == LnvPdrUpdateRuntime )
                {
                    Status = AmiValidateMemoryBuffer(
                                (UINT8*)FlashPdrPtr->BufAddr,
                                (UINTN)FlashPdrPtr->BlockSize );
                    if( EFI_ERROR(Status) )
                    {
                        FlashPdrPtr->ErrorCode = LnvPdrUpdateFail;
                        *OfbdDataHandled = 0xFF;
                        return;
                    }

                    Sum32 = CalculateSum32( (UINT32*)FlashPdrPtr->BufAddr, (UINTN)FlashPdrPtr->BlockSize);
                    if( Sum32 != FlashPdrPtr->Checksum )
                    {
                        FlashPdrPtr->ErrorCode = LnvPdrUpdateFail;
                        *OfbdDataHandled = 0xFF;
                        return;
                    }

                    //Call update PDR routine
                    Status = LnvPdrUpdateRoutine(
                                FlashPdrPtr->BlockAddr,
                                FlashPdrPtr->BufAddr,
                                FlashPdrPtr->BlockSize );
                    if( !EFI_ERROR(Status) )
                        FlashPdrPtr->ErrorCode = LnvPdrUpdateSuccess;
                    else
                        FlashPdrPtr->ErrorCode = LnvPdrUpdateFail;

                    *OfbdDataHandled = 0xFF;
                    return;
                }
                else if( (FlashPdrPtr->UpdateMode == LnvPdrUpdateCapsule) ||
                         (FlashPdrPtr->UpdateMode == LnvPdrUpdateRecovery) )
                {
                    //Set flag for ReFlash module
                    Status = LnvPdrFlagRoutine( FlashPdrPtr->UpdateMode );
                    if( !EFI_ERROR(Status) )
                        FlashPdrPtr->ErrorCode = LnvPdrUpdateSuccess;
                    else
                        FlashPdrPtr->ErrorCode = LnvPdrUpdateFail;

                    *OfbdDataHandled = 0xFF;
                    return;
                }
			}

			//Error occured
			*OfbdDataHandled = 0xFE;
			return;
		}
	}

    return;
}