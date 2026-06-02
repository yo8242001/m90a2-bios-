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

/** @file OemEfiAdpInfo.h
**/

#ifndef __OEM_TPM20_PH_AUTH_ADAPT_INFO_H
#define __OEM_TPM20_PH_AUTH_ADAPT_INFO_H

// {AA40B6F5-0187-4e36-BE59-0504EFEBC417}
#define EFI_OEM_TPM20_PHAUTH_VALUE_GUID \
    { 0xaa40b6f5, 0x187, 0x4e36, { 0xbe, 0x59, 0x5, 0x4, 0xef, 0xeb, 0xc4, 0x17 } }

// {57FE61AC-DD65-4052-B539-C7B42A868668}
#define EFI_OEM_TPM20_PHPOLICY_VALUE_GUID \
    { 0x57fe61ac, 0xdd65, 0x4052, { 0xb5, 0x39, 0xc7, 0xb4, 0x2a, 0x86, 0x86, 0x68 } }

typedef struct _EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR;

typedef struct _EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR{
    EFI_GUID        Identify;
    UINT16          AuthSize;
    UINT8           AuthValue[64];
}EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR;

typedef struct {
    EFI_GUID        Identify;
    UINT32          PolicyCommandCode;
    UINT16          AuthSize;
    UINT8           AuthValue[64];
}EFI_OEM_TPM20_PHPOLICY_VALUE_DESCRIPTOR;

/**
  Function implement sample code for easy get TPM 2.0 PlatformAuth AdaptInfo context

  @param   u16AuthSize         Buffer size for pAuthVal
  @param   pAuthVal            Buffer for TPM 2.0 PlatformAuth.

  @retval  EFI_STATUS
  @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol() }
 */
EFI_STATUS EFIAPI GetAdapterPhAuthInfo(
    UINT16      *u16AuthSize,
    UINT8       *pAuthVal
);

/**
  Function implement sample code for easy get TPM 2.0 PlatformAuth Policy AdaptInfo context
 
  @param   PolicyCommandCode   Identify for current policy command code
  @param   AuthSize            Buffer size for AuthVal
  @param   AuthVal             Buffer for TPM 2.0 PlatformAuth.
 
  @retval  EFI_STATUS
  @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol(), GetInformation() }
 */
EFI_STATUS EFIAPI GetAdapterPolicyAuthInfo(
    UINT32      *PolicyCommandCode,
    UINT16      *AuthSize,
    UINT8       *AuthVal
);

/**
  Function implement sample code for easy set TPM 2.0 PlatformAuth AdaptInfo context

  @param   u16AuthSize         Buffer size for TPM 2.0 PlatformAuth pAuthVal
  @param   pAuthVal            Buffer for TPM 2.0 PlatformAuth.

  @retval  EFI_STATUS
  @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol(), SetInformation() }

 */
EFI_STATUS EFIAPI FillAdapterPhAuth(
    UINT16      u16AuthSize,
    UINT8       *pAuthVal
);

/**
  Function implement sample code for easy set TPM 2.0 PlatformAuth Policy AdaptInfo context

  @param   PolicyCommandCode   Record for current policy command code.
  @param   u16AuthSize         Buffer size for TPM 2.0 PlatformAuth Policy pAuthVal
  @param   pAuthVal            Buffer for TPM 2.0 PlatformAuth policy.

  @retval  EFI_STATUS
  @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol(), SetInformation() }
 */
EFI_STATUS EFIAPI FillAdapterPolicyAuth(
    UINT32      PolicyCommandCode,
    UINT16      AuthSize,
    UINT8       *AuthVal
);

/**
  Function implement for Install TPM 2.0 AdaptInfo Protocol

  @return  EFI_STATUS
  @retval  others          Status of Function { ChkAdapterProtocolInstall(), EfiCreateEventReadyToBootEx() }
 */
EFI_STATUS EFIAPI InstallOemPhAuthPolicyAdpProtocol(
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
