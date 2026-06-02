//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
 * @file AmiTxtAuxLib.c
 * AMI TXT TPM Aux Library
 */
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/IoLib.h>
#include <Token.h>
#include "Tpm20.h"
#include "AmiTxtTpmLib.h"

#pragma pack (push)
#pragma pack (1)
//
// TPM_TRANSMIT_BUFFER used by TCG services
//
typedef struct TPM_TRANSMIT_BUFFER
{
    VOID  *Buffer;
    UINTN Size;
} TPM_TRANSMIT_BUFFER;

#pragma pack (pop)

// Global Function Declaration
EFI_STATUS
EFIAPI
Tpm20TpmLibPassThrough (
    VOID                    *TpmRegBase,
    UINTN                   NoInputBuffers,
    TPM_TRANSMIT_BUFFER     *InputBuffers,
    UINTN                   NoOutputBuffers,
    TPM_TRANSMIT_BUFFER     *OutputBuffers
);

EFI_STATUS
EFIAPI
Tpm20TisReleaseLocality (
    VOID                    *TpmReg
);

EFI_STATUS
EFIAPI
Tpm20TisRequestLocality (
    VOID                    *TpmReg
);

EFI_STATUS
EFIAPI
CrbSubmitCmd(
    UINT8       *InputBuffer,
    UINT32      InputBufferSize,
    UINT8       *OutputBuffer,
    UINT32      *OutputBufferSize
);

/**
 * Debug Use, Print the internal buffer message.
 *
 * @param   BufSize     Buffer size
 * @param   Buffer      Buffer
 *
 */
VOID PrintBuf(
    UINTN           BufSize,
    CONST UINT8*    Buffer
)
{
    UINTN   Index;
    for( Index = 0; Index<BufSize; ++Index )
    {
        if( Index % 0x10 == 0 )
            DEBUG(( DEBUG_INFO, "\n" ));

        DEBUG(( DEBUG_INFO, " %02x", Buffer[Index] ));
    }


    DEBUG(( DEBUG_INFO, "\n" ));
}

/**
 * Function for Execute TPM 1.2/2.0 command protocol
 *
 * @param   None
 *
 * @retval  EFI_SUCCESS         Tpm Present
 * @retval  RETURN_DEVICE_ERROR Tpm not present
 */
EFI_STATUS IsTxtTpmPresent ()
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   u8TmpVal = 0;

    // Check if TPM is present.
    u8TmpVal = MmioRead8 (PORT_TPM_IOMEMBASE);
    if (0x00 == u8TmpVal || 0xFF == u8TmpVal )
    {
        Status = EFI_DEVICE_ERROR;
    }

    return Status;
}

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
EFI_STATUS EFIAPI Tpm2SubmitCommand(
    IN      UINT32      CmdSize,
    IN      UINT8*      InCmdBuf,
    IN OUT  UINT32*     ResBufSize,
    IN OUT  UINT8*      OutResBuf
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    TPM_COMM_CMD_HEADER     *pTpmCommonHdr = NULL;
    TPM_COMM_RET_HEADER     *pTpmRetHdr = NULL;
    UINT8                   u8TmpVal = 0;
    UINT32                  u32TmpVal = 0;
    BOOLEAN                 IsTpmTis = FALSE;

    do
    {
        // Check if TPM is present.
        u8TmpVal = MmioRead8 (PORT_TPM_IOMEMBASE);
        if (0x00 == u8TmpVal || 0xFF == u8TmpVal )
        {
            Status = EFI_DEVICE_ERROR;
            break;
        }

        // Check TPM device type is PTP(CRB) or TIS
        // Check Does the TPM Implement the Interface ID;
        u32TmpVal = MmioRead32 (PORT_TPM_IOMEMBASE + 0x30);
        if (0xFFFFFFFF == u32TmpVal || 0 == u32TmpVal)
        {
            // It is old TIS chip.
            IsTpmTis = TRUE;
        }
        // Detail re-check is TIS or CRB by Spec
        else if (0 == (u32TmpVal & 0x0F) )
        {
            IsTpmTis = TRUE;
        }

        pTpmCommonHdr = (TPM_COMM_CMD_HEADER*)InCmdBuf;
        DEBUG(( DEBUG_INFO, "TPM Command Buffer:" ));
        PrintBuf( SwapBytes32(pTpmCommonHdr->ParamSize), InCmdBuf );

        if (TRUE == IsTpmTis)
        {
            TPM_TRANSMIT_BUFFER     TpmTisCmdTransBuf[1];
            TPM_TRANSMIT_BUFFER     TpmTisRspTransBuf[1];

            TpmTisCmdTransBuf[0].Size   = (UINTN)CmdSize;
            TpmTisCmdTransBuf[0].Buffer = InCmdBuf;

            TpmTisRspTransBuf[0].Size   = (UINTN)(*ResBufSize);
            TpmTisRspTransBuf[0].Buffer = OutResBuf;

            Status = Tpm20TisRequestLocality ((VOID*)(UINT8*)PORT_TPM_IOMEMBASE);

            Status = Tpm20TpmLibPassThrough (
                        (VOID*)(UINT8*)PORT_TPM_IOMEMBASE,
                        1,
                        TpmTisCmdTransBuf,
                        1,
                        TpmTisRspTransBuf
                    );

            if (EFI_ERROR (Status))
            {
                DEBUG(( DEBUG_INFO, "TPM TIS communication Failed - %r\n", Status ));
                break;
            }

            Status = Tpm20TisReleaseLocality ((VOID*)(UINT8*)PORT_TPM_IOMEMBASE);

        }
        // PTP CRB HW Protocol
        else
        {
            Status = CrbSubmitCmd (
                            InCmdBuf,
                            CmdSize,
                            OutResBuf,
                            ResBufSize
                            );
            if (EFI_ERROR (Status))
            {
                DEBUG(( DEBUG_INFO, "TPM PTP(CRB) communication Failed - %r\n", Status ));
                break;
            }
        }

        pTpmRetHdr = (TPM_COMM_RET_HEADER*)OutResBuf;
        DEBUG ((DEBUG_INFO, "TPM Response Buffer:" ));
        PrintBuf (SwapBytes32(pTpmRetHdr->ParamSize), OutResBuf);

        u32TmpVal = SwapBytes32(pTpmRetHdr->ParamSize);
        *ResBufSize = u32TmpVal;
    } while (FALSE);

    return Status;
}

/**
  Function for Execute TPM 1.2/2.0 command protocol

  @param   TpmExprCmd           TPM 1.2/2.0 command expression.

  @retval  EFI_SUCCESS
  @retval  others               Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
                                Or TPM return error code mix  EFI_ERROR_BIT
 */
EFI_STATUS
EFIAPI
TpmExpressCmd (
    UINT8   *TpmExprCmd
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   RetBuf[0x400];
    UINT32                  u32TmpVal = 0;
    TPM_COMM_RET_HEADER     *pRetHdr = NULL;
    TPM_COMM_CMD_HEADER     *pCmdHdr = NULL;

    do
    {
        pCmdHdr = (TPM_COMM_CMD_HEADER*)TpmExprCmd;
        pRetHdr = (TPM_COMM_RET_HEADER*)&RetBuf[0];
        u32TmpVal = sizeof (RetBuf);
        Status = Tpm2SubmitCommand (
                        SwapBytes32 (pCmdHdr->ParamSize),
                        TpmExprCmd, &u32TmpVal, (UINT8*)pRetHdr);
        if (EFI_ERROR (Status))
        {
            break;
        }

        if (TPM_SUCCESS != pRetHdr->RetCode)
        {
            Status = EFI_ERROR_BIT | SwapBytes32 (pRetHdr->RetCode);
            break;
        }
    } while (FALSE);

    return Status;
}
