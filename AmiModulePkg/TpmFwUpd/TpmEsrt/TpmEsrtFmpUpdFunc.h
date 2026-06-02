//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

#ifndef _TPM_ESRT_FMP_UPD_FUNC_H__
#define _TPM_ESRT_FMP_UPD_FUNC_H__

/**
  Function for load UEFI driver from exist Image Buffer
  The function is special for

  @param   ImageBuf        Point to the Image buffer
  @param   ImageSize       Indicate the Image buffer size.

  @retval  EFI_SUCCESS
  @retval  others          Status of function { LoadImage(), StartImage() }
 */
EFI_STATUS  LoadTrustUefiFmpDrv(
    UINT8*      ImageBuf,
    UINTN       ImageSize
);

/**
  Function for load UEFI driver by GUID

  @param   DrvGuid     The UEFI driver GUID

  @retval  EFI_SUCCESS
  @retval  Status      Status of function { gBS of function return }
 */
EFI_STATUS  LoadUefiDriverByGuid
(
    EFI_GUID    *DrvGuid
);

/**
 * Debug Print Buffer
 *
 * @param   unBufSize   Input Buffer Size
 * @param   _buf        Input Buffer
 *
 */
VOID PrintBuf(
    UINTN           BufSize,
    CONST UINT8*    Buf
);

/**
 * Function for Execute TPM 1.2/2.0 command protocol
 *
 * @param   CmdSize             The Input command buffer size
 * @param   InCmdBuf            The Input command buffer
 * @param   ResBuf              The out command buffer size
 * @param   OutResBuf           The out command buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  RETURN_DEVICE_ERROR Did not get any BIOS install TPM communication protocol
 * @retval  others              Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
 */
EFI_STATUS EFIAPI TpmSubmitCommand(
    IN      UINT32      CmdSize,
    IN      UINT8*      InCmdBuf,
    IN OUT  UINT32*     ResBuf,
    IN OUT  UINT8*      OutResBuf
);

/**
  Send Shutdown command to TPM2.

  @param   ShutdownType        TPM_SU_CLEAR(0) or TPM_SU_STATE(1).

  @retval  EFI_SUCCESS         Operation completed successfully.
  @retval  EFI_DEVICE_ERROR    Unexpected device behavior.
**/
EFI_STATUS EFIAPI Tpm2Shutdown (
    UINT16      ShutdownType
);

/**
 * Function for show message for Tse Setup progress bar or Console print progress bar
 *
 * @param   Percent     1..100 for the percent
 *
 * @retval  EFI_SUCCESS
 * @retval  others      Status of function { EzFmpSyncDataProtocol.ShowProgressStatus(), PString() }
 *
 */
EFI_STATUS EFIAPI ShowProgressStatus(
    UINTN       Percent
);

/**
 * The function that process TPM Device Update Process
 *
 * @param   ImageBuf                Pointer of Setup file browser choose file data buffer
 * @param   ImageSize               File data buffer size
 *
 * @retval  EFI_SUCCESS             Function Success.
 * @retval  others                  Status of function {  }
 */
EFI_STATUS EFIAPI TpmFwUpdProc(
    UINT8*      ImageBuf,
    UINTN       ImageSize
);


//
// Define for Windows display capsule payload
//
#pragma pack(push, 1)

typedef struct {
    EFI_CAPSULE_HEADER      Header;
    UINT8                   Version;        // This field will be set to 1.
    UINT8                   Checksum;       // The sum of the entire capsule (header and payload),
                                            //  including the display image. must equal zero.
    UINT8                   ImageType;      // 0: Bitmap, 1~255: Reserved for future use.
    UINT8                   Reserved;
    UINT32                  Mode;
    UINT32                  ImageOffsetX;
    UINT32                  ImageOffsetY;
    UINT8                   Image[1];
} W8_IMAGE_CAPSULE;

#pragma pack(pop)

extern EFI_GUID             gTpmFmpEsrtClassGuid;
extern EFI_GUID             gWinOsScreenImageCapsuleGuid;

#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
