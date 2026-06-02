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

/** @file   Tpm20CommandLib.h
**/

#ifndef _TPM_FWUPD_TPM20_COMMON_LIB__H
#define _TPM_FWUPD_TPM20_COMMON_LIB__H
// ---

#pragma pack(1)

typedef struct _TPM2_GET_RANDOM_COMMAND
{
    TPM2_COMMAND_HEADER     Header;
    UINT16                  bytesRequested;
} TPM2_GET_RANDOM_COMMAND;

typedef struct _TPM2_GET_RANDOM_RESPONSE
{
    TPM2_RESPONSE_HEADER      Header;
    TPM2B_DIGEST              randomBytes;
} TPM2_GET_RANDOM_RESPONSE;

typedef struct _TPM2_STARTUP_COMMAND{
  TPM2_COMMAND_HEADER  Header;
  TPM_SU               StartupType;
} TPM2_STARTUP_COMMAND;

typedef struct _TPM2_STARTUP_RESPONSE{
  TPM2_RESPONSE_HEADER Header;
} TPM2_STARTUP_RESPONSE;

typedef struct
{
    TPM2_COMMAND_HEADER Header;
    TPML_PCR_SELECTION  pcrSelection;
}TPM2_PCR_Read;

typedef struct _TPM2_PCR_READ_RES
{
    TPM2_RESPONSE_HEADER    ResHead;
    UINT32                  pcrUpdateCounter;
    TPML_PCR_SELECTION      pcrSelectionOut;
//    TPML_DIGEST             pcrValues;
}TPM2_PCR_READ_RES;

typedef struct _TPM2_STRATAUTHSESSION_COMMAND
{
    TPM2_COMMAND_HEADER         Header;
    TPMI_DH_OBJECT              tpmKey;
    TPMI_DH_ENTITY              bind;
    TPM2B_NONCE                 nonceCaller;
    TPM2B_ENCRYPTED_SECRET      salt;
    TPM_SE                      sessionType;
    TPMT_SYM_DEF                symmetric;
    TPMI_ALG_HASH               authHash;
} TPM2_STRATAUTHSESSION_COMMAND;

typedef struct _TPM2_STRATAUTHSESSION_RESPONSE
{
  TPM2_RESPONSE_HEADER          Header;
  TPMI_SH_AUTH_SESSION          sessionHandle;
  TPM2B_NONCE                   nonceTPM;
} TPM2_STRATAUTHSESSION_RESPONSE;

typedef struct _TPM2_POLICY_SECRET_COMMAND
{
  TPM2_COMMAND_HEADER       Header;
  TPMI_DH_ENTITY            authHandle;
  TPMI_SH_POLICY            policySession;
  UINT32                    AuthSessionSize;
  TPMS_AUTH_COMMAND         AuthSession;
  TPM2B_NONCE               nonceTPM;
  TPM2B_DIGEST              cpHashA;
  TPM2B_NONCE               policyRef;
  INT32                     expiration;
} TPM2_POLICY_SECRET_COMMAND;

typedef struct _TPM2_POLICY_SECRET_RESPONSE
{
  TPM2_RESPONSE_HEADER      Header;
  UINT32                    ParameterSize;
  TPMS_AUTH_RESPONSE        AuthSession;
  TPM2B_TIMEOUT             timeout;
  TPMT_TK_AUTH              policyTicket;
} TPM2_POLICY_SECRET_RESPONSE;

typedef struct _TPM2_POLICY_GET_DIGEST_COMMAND
{
  TPM2_COMMAND_HEADER       Header;
  TPMI_SH_POLICY            policySession;
} TPM2_POLICY_GET_DIGEST_COMMAND;

typedef struct _TPM2_POLICY_GET_DIGEST_RESPONSE
{
  TPM2_RESPONSE_HEADER      Header;
  TPM2B_DIGEST              policyDigest;
}TPM2_POLICY_GET_DIGEST_RESPONSE;

typedef struct _TPM2_SET_PRIMARY_POLICY_COMMAND
{
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_HIERARCHY_AUTH    authHandle;
  UINT32                    AuthorizationSize;
  TPMS_AUTH_COMMAND         AuthSession;
  TPM2B_DIGEST              authPolicy;
  TPMI_ALG_HASH             hashAlg;
}TPM2_SET_PRIMARY_POLICY_COMMAND;

typedef struct _TPM2_SET_PRIMARY_POLICY_RESPONSE
{
  TPM2_RESPONSE_HEADER      Header;
  UINT32                    ParameterSize;
  TPMS_AUTH_RESPONSE        AuthSession;
}TPM2_SET_PRIMARY_POLICY_RESPONSE;

typedef struct _TPM2_POLICY_COMMAND_CODE_COMMAND
{
  TPM2_COMMAND_HEADER       Header;
  TPMI_SH_POLICY            policySession;
  TPM_CC                    code;
}TPM2_POLICY_COMMAND_CODE_COMMAND;

typedef struct _TPM2_POLICY_COMMAND_CODE_RESPONSE
{
  TPM2_RESPONSE_HEADER      Header;
  UINT32                    ParameterSize;
  TPMS_AUTH_RESPONSE        AuthSession;
}TPM2_POLICY_COMMAND_CODE_RESPONSE;

typedef struct _TPM2_HIERARCHY_CHANGE_AUTH_COMMAND
{
  TPM2_COMMAND_HEADER       Header;
  TPMI_RH_HIERARCHY_AUTH    AuthHandle;
  UINT32                    AuthorizationSize;
  TPMS_AUTH_COMMAND         AuthSession;
  TPM2B_AUTH                NewAuth;
} TPM2_HIERARCHY_CHANGE_AUTH_COMMAND;

typedef struct _TPM2_HIERARCHY_CHANGE_AUTH_RESPONSE
{
  TPM2_RESPONSE_HEADER       Header;
  UINT32                     ParameterSize;
  TPMS_AUTH_RESPONSE         AuthSession;
} TPM2_HIERARCHY_CHANGE_AUTH_RESPONSE;

typedef struct {
  TPM2_COMMAND_HEADER  Header;
  TPM_SU               ShutdownType;
} TPM2_SHUTDOWN_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER Header;
} TPM2_SHUTDOWN_RESPONSE;

typedef struct _TPM2_FLUSH_CONTEXT_COMMAND
{
    TPM2_COMMAND_HEADER     Header;
    TPMI_DH_CONTEXT         FlushHandle;
} TPM2_FLUSH_CONTEXT_COMMAND;

typedef struct _TPM2_FLUSH_CONTEXT_RESPONSE
{
    TPM2_RESPONSE_HEADER    Header;
} TPM2_FLUSH_CONTEXT_RESPONSE;

typedef struct _TPM2_POLICY_RESTART_COMMAND
{
    TPM2_COMMAND_HEADER     Header;
    TPMI_DH_CONTEXT         SessionHandle;
} TPM2_POLICY_RESTART_COMMAND;

typedef struct _TPM2_POLICY_RESTART_RESPONSE
{
    TPM2_RESPONSE_HEADER    Header;
} TPM2_POLICY_RESTART_RESPONSE;

typedef struct {
  TPM2_COMMAND_HEADER       Header;
  TPM_CAP                   Capability;
  UINT32                    Property;
  UINT32                    PropertyCount;
} TPM2_GET_CAPABILITY_COMMAND;

typedef struct {
  TPM2_RESPONSE_HEADER      Header;
  TPMI_YES_NO               MoreData;
  TPMS_CAPABILITY_DATA      CapabilityData;
} TPM2_GET_CAPABILITY_RESPONSE;

#pragma pack()

/**
  Function for Execute TPM 1.2/2.0 command protocol

  @param   CmdSize,            The Input command buffer size
  @param   InCmdBuf,           The Input command buffer
  @param   ResBuf,             The out command buffer size
  @param   OutResBuf,          The out command buffer

  @retval  EFI_SUCCESS
  @retval  RETURN_DEVICE_ERROR Did not get any BIOS install TPM communication protocol
  @retval  others              Status of function TPM communication protocol on (TPM 1.2 or TPM 2.0).
 */
EFI_STATUS EFIAPI TpmTisSubmitCommand(
    UINT32      CmdSize,
    UINT8*      InCmdBuf,
    UINT32*     ResBuf,
    UINT8*      OutResBuf
);

/**
  Function to execute TPM 2.0 change PlatformAuth

  @param   OrigAuthSize        Original Auth Buffer size
  @param   OrigAuthVal         Original Auth Buffer
  @param   NewAuthSize         New Auth Buffer size
  @param   NewAuthVal          New Auth Buffer

  @retval  EFI_SUCCESS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2PhChangeAuthByPWS (
    UINT16       OrigAuthSize,
    UINT8        *OrigAuthVal,
    UINT16      NewAuthSize,
    UINT8       *NewAuthVal

);

/**
  Function to execute TPM 2.0 Reset PlatformAuth Empty

  @param   AuthSize,       See TPM 2.0 Spec structure
  @param   AuthVal,        See TPM 2.0 Spec structure

  @retval  EFI_STATUS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS
EFIAPI
TPM2ResetPhAuthEmpty (
    IN  UINT16          AuthSize,
    IN UINT8            *AuthVal
);

/**
 * Function to Change Platform Auth by Policy Handle
 *
 * @param   PolicyHandle    Input Policy Handle
 * @param   NewAuthSize     New Platform Auth size
 * @param   NewAuthVal      New Platform Auth buffer
 *
 * @retval  EFI_STATUS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS  TPM2ChangePhAuthByPolicyHndl
(
    TPMI_SH_POLICY              PolicyHandle,
    UINT16                      NewAuthSize,
    UINT8                       *NewAuthVal
);

/**
 * Function to execute TPM 2.0 Set Primary Policy
 *
 * @param   AuthPolicy      See TPM 2.0 Spec structure
 *
 * @retval  EFI_EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS
EFIAPI
TPM2SetPrimaryPolicyWithPHAuthNull
(
    TPM2B_DIGEST    *AuthPolicy
);

/**
  Function to execute TPM 2.0 Policy Get Digest

  @param   policySession,  See TPM 2.0 Spec structure
  @param   policyDigest,   See TPM 2.0 Spec structure

  @retval  EFI_STATUS
  @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS
EFIAPI
TPM2PolicyGetDigest(
    IN  TPMI_SH_POLICY          policySession,
    OUT TPM2B_DIGEST            *policyDigest
);

/**
 * Function to execute TPM 2.0 Start AuthSession command
 *
 * @param   SessionType     See TPM 2.0 Spec structure
 * @param   NonceCaller     See TPM 2.0 Spec structure
 * @param   SessionHandle   See TPM 2.0 Spec structure
 * @param   NonceTPM        See TPM 2.0 Spec structure
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm2StartAuthSession (
    IN  TPM_SE                  SessionType,        // TPM Format, Input
    IN  TPM2B_NONCE             *NonceCaller,       // TPM Format, Output
    OUT TPMI_SH_AUTH_SESSION    *SessionHandle,     // TPM Format, Output
    OUT TPM2B_NONCE             *NonceTPM           // TPM Format, Output
);

/**
 * Function to execute TPM 2.0 Policy Command Code
 *
 * @param   PolicySession   See TPM 2.0 Spec structure
 * @param   commandCode     See TPM 2.0 Spec structure
 *
 * @retval  EFI_STATUS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI TPM2PolicyCommandCode(
    IN  TPMI_SH_POLICY          PolicySession,
    IN  TPM_CC                  commandCode
);

/**
  This command causes all context associated with a loaded object or session to be removed from TPM memory.

  @param    FlushHandle             The handle of the item to flush.

  @retval   EFI_SUCCESS             Operation completed successfully.
  @retval   EFI_DEVICE_ERROR        The command was unsuccessful.
**/
EFI_STATUS
EFIAPI
Tpm2FlushContext (
    TPMI_DH_CONTEXT           FlushHandle
);

/**
  This command reads a value from an area in NV memory previously defined by TPM2_NV_DefineSpace().

  @param[in]     AuthHandle         the handle indicating the source of the authorization value.
  @param[in]     NvIndex            The index to be read.
  @param[in]     AuthSession        Auth Session context
  @param[in]     Size               Number of bytes to read.
  @param[in]     Offset             Byte offset into the area.
  @param[in,out] OutData            The data read.

  @retval EFI_SUCCESS            Operation completed successfully.
  @retval EFI_DEVICE_ERROR       The command was unsuccessful.
  @retval EFI_NOT_FOUND          The command was returned successfully, but NvIndex is not found.
**/
EFI_STATUS
EFIAPI
Tpm2GetCapability (
    TPM_CAP                 Capability,
    UINT32                  Property,
    UINT32                  PropertyCount,
    TPMI_YES_NO             *MoreData,
    TPMS_CAPABILITY_DATA    *CapabilityData
);

/*
 * Get TPM Support Algorithm
 * @param       AlgList         List of algorithm.
 *
 * @retval  EFI_SUCCESS     Operation completed successfully.
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 * */
EFI_STATUS
EFIAPI
Tpm2GetCapabilitySupportedAlg (
    TPML_ALG_PROPERTY       *AlgList
);

/**
 * Function to execute TPM 2.0 Get Random number
 *
 * @param   Request     The number of random number, max is 32 for current TPM design
 * @param   OutBuf      Out buffer
 *
 * @retval  EFI_SUCCESS
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 */
EFI_STATUS EFIAPI Tpm2GetRandom(
    IN  UINTN               Request,
    OUT UINT8*              OutBuf
);

/*
 * Get TPM20 Platform Auth
 * @param       AuthHandle  TPM_RH_LOCKOUT, TPM_RH_ENDORSEMENT, TPM_RH_OWNER or TPM_RH_PLATFORM+{PP}
 * @param       AuthSession OPTIONAL for authorization
 * @param       NewAuth     New authorization secret
 *
 * @retval  EFI_SUCCESS     Operation completed successfully.
 * @retval  others          Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 * */
EFI_STATUS
EFIAPI
Tpm2HierarchyChangeAuth (
    TPMI_RH_HIERARCHY_AUTH      AuthHandle,
    TPMS_AUTH_COMMAND           *AuthSession,
    TPM2B_AUTH                  *NewAuth
);



/*
  Perform TPM20 NV define command.
  @param   Auth                The authorization data.
  @param   NvPublic            The public area of the index.

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 **/
EFI_STATUS
EFIAPI
Tpm20NvDefineSpaceWithPhNull (
    TPM2B_AUTH              *Auth,
    TPM2B_NV_PUBLIC         *NvPublic
);

/*
  Perform TPM20 NV Undefine command.
  @param   Auth                The authorization data.
  @param   NvPublic            The public area of the index.

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status
 **/
EFI_STATUS
EFIAPI
Tpm20NvUndefineSpaceWithPhNull (
    TPMI_RH_NV_INDEX        NvIndex
);

/*
  Read the TPM NVIndex Public space

  @param   NvIndex             Nv Index
  @param   NvPublic            Nv Public Space
  @param   NvName              Nv Name

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of function { SetIfxTpmFwUpdProc(), SetNtcTpmFwUpdProc(), SetStTpmFwUpdProc() }

 **/
EFI_STATUS
EFIAPI
Tpm20NvReadPublic (
    TPMI_RH_NV_INDEX        NvIndex,
    TPM2B_NV_PUBLIC         *NvPublic,
    TPM2B_NAME              *NvName
);

/*
  Get the TPM NVIndex List

  @param   NVList              Output NvList

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of Function { TpmTisSubmitCommand() } or Mix ( MAX_BIT | TPM_ERROR_CODE ) Status

 **/
EFI_STATUS
EFIAPI
Tpm2GetCapabilityNVList(
    TPML_HANDLE   *NVList
);

#if defined(SMDBG_SUPPORT_LIB) && SMDBG_SUPPORT_LIB
#undef TRACE
#undef DEBUG
    #define DEBUG(Args) SMDbgTrace Args
    #define TRACE(Arguments) SMDbgTrace Arguments
    #undef  ASSERT_EFI_ERROR
    #undef  ASSERT
    #define ASSERT(Condition) if(!(Condition)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: %s\n",__FILE__, __LINE__, #Condition);\
        SMDbgStepBreak("");\
        }
    #define ASSERT_EFI_ERROR(Status) if(EFI_ERROR(Status)) { \
        SMDbgTrace((UINTN)-1,(CHAR8*)"ASSERT in %s on %i: -%r\n",__FILE__, __LINE__, Status);\
        SMDbgStepBreak("");\
        }
#endif


// ---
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

