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

/** @file
  TPM 1.2 Common Library for EzFmp
**/

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Token.h>
#include "Tpm12.h"
#include "TpmUpdFwUpdInfo.h"
#include "Tpm12CommandLib.h"

/**
 * Function for Get TPM Owner Status
 *
 * @param   TPM_Ownership       Return the Tpm Owner status
 *
 * @retval  EFI_STATUS
 * @retval  Status of Mix ( MAX_BIT | TPM_ERROR_CODE ).
 */
EFI_STATUS EFIAPI CheckTpmOwnership(
    OUT BOOLEAN    *TPM_Ownership
)
{
    EFI_STATUS                  Status;
    TPM_GET_CAPABILITIES_INPUT  CmdGetCap;
    UINT8                       Ownership_Result[0x200];
    UINT32                      Size;
    TPM_RESPONSE_HEADER         *RetCmd;

    CmdGetCap.Tag         = SwapBytes16( TPM_TAG_RQU_COMMAND );
    CmdGetCap.ParamSize   = SwapBytes32( sizeof (CmdGetCap));

    CmdGetCap.CommandCode = SwapBytes32( TPM_ORD_GetCapability );

    Size = sizeof(Ownership_Result);

    CmdGetCap.caparea     = SwapBytes32( TPM_CAP_PROPERTY );
    CmdGetCap.subCapSize  = SwapBytes32( 4 ); // subCap is always 32bit long
    CmdGetCap.subCap      = SwapBytes32( TPM_CAP_PROP_OWNER );
    Status                = TpmTisSubmitCommand(
                                                sizeof (CmdGetCap),
                                                (UINT8*)&CmdGetCap,
                                                &Size,
                                                Ownership_Result );

    RetCmd = (TPM_RESPONSE_HEADER*)Ownership_Result;
    if ( EFI_ERROR(Status) || (RetCmd->returnCode != 0)){

        DEBUG(( DEBUG_INFO, "(TPM Error) Status: %r; RetCode: %x.\n",
                                    Status,
                                    SwapBytes32(RetCmd->returnCode)));
        Status |= (RETURN_STATUS)MAX_BIT;
        Status |= SwapBytes32(RetCmd->returnCode);
    }
    else
    {
        *TPM_Ownership = (UINT8)Ownership_Result[0x0E] ? TRUE : FALSE ;
    }

    return Status;
}

/**
 * Function to execute TPM 1.2 startup
 *
 * @param   StartType       The TPM Command Parameter
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM_Startup(
    IN UINT16   StartType
)
{
    EFI_STATUS                  Status;
    TPM_STARTUP_CMD             Cmd;
    TPM_RESPONSE_HEADER         RetCmd;
    UINT32                      Size;

    Cmd.tag         = SwapBytes16( TPM_TAG_RQU_COMMAND );
    Cmd.paramSize   = SwapBytes32( sizeof (Cmd) );
    Cmd.ordinal     = SwapBytes32( TPM_ORD_Startup );

    Cmd.startupType    = SwapBytes16( StartType );

    Size = sizeof(RetCmd);
    Status = TpmTisSubmitCommand(
                                sizeof (Cmd),
                                (UINT8*)&Cmd,
                                &Size,
                                (UINT8*)&RetCmd );

    if ( EFI_ERROR(Status) || (RetCmd.returnCode != 0)){

        DEBUG(( DEBUG_INFO, "(TPM Error) Status: %r; RetCode: %x.\n",
                                    Status,
                                    SwapBytes32(RetCmd.returnCode)));
        Status |= (RETURN_STATUS)MAX_BIT;
        Status |= SwapBytes32( RetCmd.returnCode );
//        ASSERT_EFI_ERROR(Status);
    }

    return Status;
}


/**
 * Function to execute TPM 1.2 S3 SaveState
 *
 * @param   None
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS  EFIAPI Tpm12SaveState()
{
    EFI_STATUS                  Status;
    TPM_CMD_HEADER              Cmd;
    TPM_RESPONSE_HEADER         Ret;
    UINT32                      ResultBufSize;

    Cmd.tag         = SwapBytes16( TPM_TAG_RQU_COMMAND );
    Cmd.paramSize   = SwapBytes32( sizeof (TPM_RQU_COMMAND_HDR));
    Cmd.ordinal     = SwapBytes32( TPM_ORD_SaveState );

    ResultBufSize = sizeof(Ret);
    Status = TpmTisSubmitCommand(
                                sizeof (Cmd),
                                (UINT8*)&Cmd,
                                &ResultBufSize,
                                (UINT8*)&Ret );
    if( EFI_ERROR(Status) )
    {
        return Status;
    }

    if (SwapBytes32 (Ret.returnCode) != TPM_SUCCESS)
    {

        DEBUG((DEBUG_INFO, "(TPM Error) Status: %r; RetCode: %x.\n",
                                    Status,
                                    SwapBytes32(Ret.returnCode)));
        Status |= (SwapBytes32 (Ret.returnCode) | MAX_BIT);
    }

    return Status;
}

/**
 * Function to execute TPM 1.2 PCR Read
 *
 * @param   PCRIndex        PCR Index
 * @param   Digest          buffer indicate the PCR digest buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm12PCRRead(
    IN  UINT32      PCRIndex,
    OUT UINT8       *Digest
)
{
    TPM12_PCRREAD_CMD   Cmd;
    TPM12_PCRREAD_RET   Ret;
    EFI_STATUS          Status;
    UINT32              RetSize;

    Cmd.tag         = SwapBytes16( TPM_TAG_RQU_COMMAND );
    Cmd.paramSize   = SwapBytes32( sizeof (Cmd) );

    Cmd.ordinal     = SwapBytes32( TPM_ORD_PcrRead );
    Cmd.pcrIndex    = SwapBytes32( PCRIndex );

    RetSize = sizeof(Ret);
    Status = TpmTisSubmitCommand(
                                sizeof(Cmd),
                                (UINT8*)&Cmd,
                                &RetSize,
                                (UINT8*)&Ret
                                );
    if( !EFI_ERROR(Status) )
    {
        if( Ret.returnCode )
        {
            Status = EFI_NOT_READY;
        }
        else
        {
            CopyMem( Digest, Ret.outDigest, sizeof(Ret.outDigest) );
        }
    }

    return Status;
}

/**
 * Function to execute TPM 1.2 Force Clear
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm_ForceClear(
)
{
    EFI_STATUS              Status;
    TPM_CMD_HEADER          CmdClear;
    TPM_RESPONSE_HEADER     Header;
    UINT32                  RetSize;

    CmdClear.tag       = SwapBytes16( TPM_TAG_RQU_COMMAND );
    CmdClear.paramSize = SwapBytes32( sizeof (TPM_CMD_HEADER));
    CmdClear.ordinal   = SwapBytes32( TPM_ORD_ForceClear );

    SetMem(&Header, sizeof(TPM_RESPONSE_HEADER), 0);

    RetSize = sizeof(Header);
    Status = TpmTisSubmitCommand(
                                sizeof(CmdClear),
                                (UINT8*)&CmdClear,
                                &RetSize,
                                (UINT8*)&Header
                                );
    if( !EFI_ERROR(Status) )
    {
        if( Header.returnCode )
        {
            Status = EFI_DEVICE_ERROR;
        }
    }

    return Status;

}

/**
 * Function to execute TPM 1.2 Set Deffered Physical Presence
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI SetDefferedPP(
)
{
    EFI_STATUS                      Status;

    TPM_SET_CAPABILITY_FWUPGRADE    SetCapFwUpgrade;
    TPM_RESPONSE_HEADER*            Header;
    UINT8                           HdrBuffer[0x100];
    UINT32                          HdrSize = sizeof(HdrBuffer);

    SetCapFwUpgrade.tag             = SwapBytes16( TPM_TAG_RQU_COMMAND );
    SetCapFwUpgrade.paramSize       = SwapBytes32( sizeof(SetCapFwUpgrade) );
    SetCapFwUpgrade.ordinal         = SwapBytes32( TPM_ORD_SetCapability );
    SetCapFwUpgrade.capArea         = SwapBytes32( TPM_SET_STCLEAR_DATA );
    SetCapFwUpgrade.subCapSize      = SwapBytes32( 4 );
    SetCapFwUpgrade.subCap          = SwapBytes32( TPM_SD_DEFERREDPHYSICALPRESENCE );
    SetCapFwUpgrade.setValueSize    = SwapBytes32( 4 );
    SetCapFwUpgrade.setValue        = SwapBytes32( 0x01 );

    Header = (TPM_RESPONSE_HEADER*)&HdrBuffer[0];
    Status = TpmTisSubmitCommand(
                        sizeof(SetCapFwUpgrade),
                        (UINT8*)&SetCapFwUpgrade,
                        &HdrSize,
                        (UINT8*)Header
                        );

    if( !EFI_ERROR(Status) )
    {
        if( Header->returnCode )
        {
            Status = EFI_DEVICE_ERROR;
        }
    }

    return Status;
}

/**
 * Function to execute TPM 1.2 Set Physical Presence
 *
 * @param   physicalPresence    Enable/Disable the TPM Physical Presence Command
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM_SetPhysicalPresence(
    IN UINT16  PhysicalPresence
)
{
    EFI_STATUS                      Status;
    TPM_PHYSICAL_PRESENCE_CMD       Cmd;
    TPM_RESPONSE_HEADER             RetCmd;
    UINT32                          Size;

    Cmd.tag         = SwapBytes16( TPM_TAG_RQU_COMMAND );
    Cmd.paramSize   = SwapBytes32( sizeof (Cmd));
    Cmd.ordinal     = SwapBytes32( TSC_ORD_PhysicalPresence );

    Cmd.physicalPresence    = SwapBytes16( PhysicalPresence );

    Size = sizeof(RetCmd);
    Status = TpmTisSubmitCommand(
                                sizeof (Cmd),
                                (UINT8*)&Cmd,
                                &Size,
                                (UINT8*)&RetCmd );

    if ( EFI_ERROR(Status) || (RetCmd.returnCode != 0)){

        DEBUG(( DEBUG_INFO, "(TPM Error) Status: %r; RetCode: %x.\n",
                                    Status,
                                    SwapBytes32(RetCmd.returnCode)));
        Status |= (RETURN_STATUS)MAX_BIT;
        Status |= SwapBytes32(RetCmd.returnCode);
    }

    return Status;
}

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


