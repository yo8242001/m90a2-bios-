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

#ifndef __AMI_TPM_FMP_UEFI_DRIVER_H
#define __AMI_TPM_FMP_UEFI_DRIVER_H

#include "TpmFmpUefiDrvFunc.h"
#include "FmpAuthenticationLib.h"
#include "FmpPayloadHeaderLib.h"

#define DEFAULT_VERSION                 0x1
#define DEFAULT_LOWESTSUPPORTEDVERSION  0x0
#define DEFAULT_LASTATTEMPT             0x0

#define TPM_FMP_VERSION_NAME                    L"TpmFmpVersion"
#define TPM_FMP_VERSION_NAME_ATTRIBUTE          (EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE)

#define TPM_FMP_LAST_ATTEMPT_VERSION_NAME       L"TpmFmpLastUpdVersion"
#define TPM_FMP_LAST_ATTEMPT_VERSION_ATTRIBUTE  TPM_FMP_VERSION_NAME_ATTRIBUTE

#define TPM_FMP_LAST_ATTEMPT_STATUS_NAME        L"TpmFmpLastUpdState"
#define TPM_FMP_LAST_ATTEMPT_STATUS_ATTRIBUTE   TPM_FMP_VERSION_NAME_ATTRIBUTE

#define TPM_FMP_LOWEST_SUPPORTED_VERSION_NAME       L"TpmFmpLowestSupportVersion"
#define TPM_FMP_LOWEST_SUPPORTED_VERSION_ATTRIBUTE  TPM_FMP_VERSION_NAME_ATTRIBUTE

#define TPM_FMP_LAST_INST_HANDLE_NAME           L"TpmFmpLastInstallHandle"
#define TPM_FMP_LAST_INST_HANDLE_ATTRIBUTE      (EFI_VARIABLE_BOOTSERVICE_ACCESS)

#define VERSION_STRING_NAME                     L"XX.XX.XX.XX"          // Vendor string format
#define VERSION_STRING_FORMAT                   L"%02x.%02x.%02x.%02x"

#define TPM_FMP_IMAGE_CHECK_FAILED              L"Tpm FMP CheckImage() failed"
#define TPM_FMP_PAYLOAD_IMAGE_PARSING_FAILED    L"Update Image analysis failed"

extern EFI_GUID     ImageTypeIdGuid;

#endif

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
