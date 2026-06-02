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

/** @file TpmEsrtFmpUpd.h
    Main Header file definition
**/
#ifndef __TPM_ESRT_FMP_UPD_H__
#define __TPM_ESRT_FMP_UPD_H__

#include "TpmEsrtFmpUpdFunc.h"
#include "../TpmFmpDrv/FmpAuthenticationLib.h"
#include "../TpmFmpDrv/FmpPayloadHeaderLib.h"

#define TPM_INNER_FMP_DRV_GUID \
    { 0x366df820, 0x5d6d, 0x4884, { 0x96, 0x11, 0xe3, 0xe5, 0x95, 0x9, 0xd, 0x9e } }


/**
  function for Re-construct and Re-publish TPM Esrt Table.

  @param   None

  @retval  EFI_SUCCESS         Function Success.
  @retval  others              Status of function { LocateProtocol(), GetIfxTpmVersion(), GetNtcTpmVersion(), GetStTpmVersion(), UpdateEsrtTbl }.
 */
EFI_STATUS
ChkAndReportEsrt(
);

/**
  Check/Identify and process Capsule Data 1 (framework)

  @param   None

  @retval  EFI_SUCCESS
  @retval  EFI_NOT_FOUND       Did not find Pei Hob List.
  @retval  others              Status of function { ProcTpmCapsule() }
 */
EFI_STATUS
ChkAndProcCapsule(
);

/**
  The module TPM ESRT main entry point

  @param   ImageHandle
  @param   SystemTable

  @retval  EFI_SUCCESS

 */
EFI_STATUS EFIAPI TpmEsrtFmpUpdEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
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
