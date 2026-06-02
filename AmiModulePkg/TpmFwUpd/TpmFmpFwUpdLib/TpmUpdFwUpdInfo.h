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

/** @file TpmUpdFwUpdInfo.h
    Implement for EZFMP Library
**/

#ifndef __TPM_UPD_FW_INFO_H__
#define __TPM_UPD_FW_INFO_H__

#include "IfxTpmUpdPort/IfxTpmUpdFw.h"
#include "NtcTpmUpdPort/NtcTpmUpdFw.h"
#include "StTpmUpdPort/StTpmUpdFw.h"
#include "StTpmUpdPort/StTpmUpdFw.h"
#include "NtzTpmPort/NtzTpmUpdFw.h"


//
//  The follow function declaration is using for EZFMP Internal funciont call
//


BOOLEAN AuxChkIsTpmPresent();
BOOLEAN AuxChkIsTpmPTPCRB();
BOOLEAN AuxChkIsTpmTis();

void sha1_vector(UINTN num_elem, const UINT8 *addr[], const UINTN *len,
         UINT8 *mac);

/**
  Set the Finish Flag after Update TPM FW


  @retval  EFI_SUCCESS
  @retval  others              return from gRT->SetVariable().
 */
EFI_STATUS EFIAPI FinishTpmFwUpdMode (
);

/**
  Set the Fw Upd Current Status

  @param   StartTpmFwUpd       Boolean for Indicate the Start Firmware Update
  @param   FmpBinGuid          Auxiliary for Indicate the current Internal binding binary GUID

  @retval  EFI_SUCCESS
  @retval  others              return from function Set { gRT->SetVariable(), gRT->GetVariable() }
 */
EFI_STATUS EFIAPI SetTpmFwUpdMode (
    BOOLEAN         StartTpmFwUpd,
    EFI_GUID        *FmpBinGuid
);

/**
  Get the Fw Upd Current Status

  @param   PreLoad             Retrieval the before loading binding binary GUID

  @retval  EFI_SUCCESS
  @retval  EFI_NOT_FOUND       Did not get the before update status.
  @retval  others              return from function Set { gRT->GetVariable() }
 */
EFI_STATUS EFIAPI IsTpmFwUpdMode(
    EFI_GUID* PreLoad
);

/**
  Function for set the TPM20 PlatformAuth be empty buffer

  @retval  EFI_SUCCESS
  @retval  other           Status of function { GetAdapterPhAuthInfo(), TPM2ResetPhAuthEmpty(), FillAdapterPhAuth() }
 */
EFI_STATUS
Tpm20ResetEmptyPlatformAuth(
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
 * Function get the internal string buffer
 *
 * @retval CHAR16*      return the internal string buffer
 */
CHAR16* GetMsgStrBuf(
);

/*
 * Function get the internal string buffer size
 *
 * @retval  UINTN       return the buffer size
 * */
UINTN GetMsgStrBufSize(
);

/**
 * Debug Use, Print the internal buffer message.
 *
 * @param   BufSize     Buffer size
 * @param   Buffer      Buffer
 *
 */
VOID PrintBufMixChar(
    UINTN           BufSize,
    CONST UINT8*    Buffer
);

/**
 * Function for ResetSystem after FMP Update success
 *
 * @param   ResetType
 *
 * @retval  EFI_NO_RESPONSE         Fail on gRT->ResetSystem(...)
 */
EFI_STATUS
EFIAPI
FmpResetSystem(
    EFI_RESET_TYPE  ResetType
);


/**
 * Function for Physical Presence to confirm Yes/No Message
 *
 * @param   Msg         the string point to the msg buffer
 * @param   YesNoSel    if NULL, it means did not retrieval the confirm message
 *                      Output for Yes or No. 0:Yes, 1:No
 *
 * @retval  EFI_SUCCESS
 * @retval  others      Meaning that there will have the error, I will stopping TPM update library procedure.
 *
 */
EFI_STATUS
EFIAPI
ShowSetupMsgBox(
    CHAR16      *Msg,
    UINT8       *YesNoSel
);

/**
  Function for FMP FW update callback progress function

  @retval  others      Status of function { ShowProgressStatus() }
 */
EFI_STATUS
EFIAPI
ShowUpdateProgressCallBack(
    UINTN   Completion
);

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
