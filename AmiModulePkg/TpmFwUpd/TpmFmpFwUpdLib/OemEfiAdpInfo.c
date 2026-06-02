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

/** @file OemEfiAdpInfo.c
    Main implementation of AdapterInfo protocol for TPM 2.0 PlatformAuth and PlatformPolicyAuth
**/

#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Token.h>
#include <Protocol/AdapterInformation.h>
#include "OemEfiAdpInfo.h"

EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR       gOemTpm20PhAuthDesc;
EFI_OEM_TPM20_PHPOLICY_VALUE_DESCRIPTOR     gOemTpm20PhPolicyDesc;
EFI_GUID                                    gGuidOemTpm20PhAuth = EFI_OEM_TPM20_PHAUTH_VALUE_GUID;
EFI_GUID                                    gGuidOemTpm20PhPolicy = EFI_OEM_TPM20_PHPOLICY_VALUE_GUID;
static BOOLEAN                              gOemEfiAdpInfoProtocolInit = FALSE;
EFI_HANDLE                                  gControllerHandle = NULL;
BOOLEAN                                     gPhAuthInit = FALSE;
BOOLEAN                                     gPhPolicyInit = FALSE;

/**
 * Implement the TPM 2.0 AdaptionInfoProtocol for GetInfo function.
 *
 * @param   This                    This pointer of EFI_ADAPTER_INFORMATION_PROTOCOL
 * @param   InformationType         The identify GUID.
 * @param   InformationBlock        Output buffer
 * @param   InformationBlockSize    Input Buffer size and Output Buffer Size
 *
 * @retval  EFI_STATUS
 * @retval  EFI_OUT_OF_RESOURCES    Out of Resource.
 * @retval  EFI_UNSUPPORTED         The warn of InformationType GUID
 */
EFI_STATUS EFIAPI OemAdpGetInfo (
    IN  EFI_ADAPTER_INFORMATION_PROTOCOL  *This,
    IN  EFI_GUID                          *InformationType,
    IN OUT VOID                           **InformationBlock,
    IN OUT UINTN                          *InformationBlockSize
)
{
    EFI_STATUS      Status;

    DEBUG(( DEBUG_INFO, "[%d]: Enter OemAdpGetInfo(...)\n", __LINE__));

    if ((This == NULL) || (InformationBlock == NULL) || (InformationBlockSize == NULL)) {
        DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
        return EFI_INVALID_PARAMETER;
    }
    do
    {
        if( 0 == CompareMem (InformationType, &gGuidOemTpm20PhAuth, sizeof(EFI_GUID)) )
        {
            if (FALSE == gPhAuthInit)
            {
                Status = EFI_NOT_READY;
                break;
            }

            Status = gBS->AllocatePool(
                                        EfiBootServicesData,
                                        sizeof(gOemTpm20PhAuthDesc),
                                        InformationBlock);
            if (*InformationBlock == NULL)
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
                Status =  EFI_OUT_OF_RESOURCES;
                break;
            }

            CopyMem( *InformationBlock, &gOemTpm20PhAuthDesc, sizeof(gOemTpm20PhAuthDesc) );

            *InformationBlockSize = sizeof(gOemTpm20PhAuthDesc);

            break;
        }

        if( 0 == CompareMem (InformationType, &gGuidOemTpm20PhPolicy, sizeof(EFI_GUID)) )
        {
            if (FALSE == gPhPolicyInit)
            {
                Status = EFI_NOT_READY;
                break;
            }

            Status = gBS->AllocatePool(
                                        EfiBootServicesData,
                                        sizeof(gOemTpm20PhPolicyDesc),
                                        InformationBlock);
            if (*InformationBlock == NULL)
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
                Status =  EFI_OUT_OF_RESOURCES;
                break;
            }

            CopyMem( *InformationBlock, &gOemTpm20PhPolicyDesc, sizeof(gOemTpm20PhPolicyDesc) );

            *InformationBlockSize = sizeof(gOemTpm20PhPolicyDesc);

            break;
        }

        Status =  EFI_UNSUPPORTED;
    }while( 0 );

    return Status;
}

/**
 * Internal check function for validation the AdaptInfo input parameter.
 *
 * @param   InformationBlock        Input adaptInfo buffer
 * @param   InformationBlockSize    Input Buffer size
 *
 * @retval  FALSE
 * @retval  TRUE
 */
BOOLEAN EFIAPI ChkIsValidTable(
    IN  VOID                              *InformationBlock,
    IN  UINTN                             InformationBlockSize
)
{
    // Oem Porting ...
    BOOLEAN                                 ChkValue = FALSE;
    EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR   *Tpm20PhAuthDesc = NULL;
    EFI_OEM_TPM20_PHPOLICY_VALUE_DESCRIPTOR *Tpm20PhPolicyAuthDesc = NULL;

    do
    {

        Tpm20PhAuthDesc = (EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR*)InformationBlock;

        // Here, we did not check the InformationBlockSize is due to consider the structure extend.

        if( 0 == CompareMem (&Tpm20PhAuthDesc->Identify, &gGuidOemTpm20PhAuth, sizeof(EFI_GUID)) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Find gGuidOemTpm20PhAuth\n", __LINE__));
            if( Tpm20PhAuthDesc->AuthSize > sizeof(Tpm20PhAuthDesc->AuthValue) )
            {
                break;
            }

            ChkValue = TRUE;
        }

        Tpm20PhPolicyAuthDesc = (EFI_OEM_TPM20_PHPOLICY_VALUE_DESCRIPTOR*)InformationBlock;

        if( 0 == CompareMem (&Tpm20PhPolicyAuthDesc->Identify, &gGuidOemTpm20PhPolicy, sizeof(EFI_GUID)) )
        {
            DEBUG(( DEBUG_INFO, "[%d]: Find gGuidOemTpm20PhPolicy\n", __LINE__));
            if( Tpm20PhPolicyAuthDesc->AuthSize > sizeof(Tpm20PhPolicyAuthDesc->AuthValue) )
            {
                break;
            }

            ChkValue = TRUE;
        }

    }while(0);

    return ChkValue;
}

/**
 * Implement the TPM 2.0 AdaptionInfoProtocol for SeInfo function.
 *
 * @param   This                    This pointer of EFI_ADAPTER_INFORMATION_PROTOCOL
 * @param   InformationType         The identify GUID.
 * @param   InformationBlock        Input buffer
 * @param   InformationBlockSize    Input Buffer size
 *
 * @retval  EFI_STATUS
 * @retval  EFI_INVALID_PARAMETER   Invalid Parameter.
 * @retval  EFI_UNSUPPORTED         Invalid InformationType Guid
 *
 */
EFI_STATUS EFIAPI OemAdpSetInfo (
  IN  EFI_ADAPTER_INFORMATION_PROTOCOL  *This,
  IN  EFI_GUID                          *InformationType,
  IN  VOID                              *InformationBlock,
  IN  UINTN                             InformationBlockSize
  )
{
    EFI_STATUS              Status = EFI_SUCCESS;

    DEBUG(( DEBUG_INFO, "[%d]: Enter OemAdpSetInfo(...)\n", __LINE__));

    if ((This == NULL) || (InformationBlock == NULL))
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
        return EFI_INVALID_PARAMETER;
    }

    if ( !ChkIsValidTable (InformationBlock, InformationBlockSize) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
        return EFI_INVALID_PARAMETER;
    }

    Status = EFI_SUCCESS;
    do
    {
        if( 0 == CompareMem (InformationType, &gGuidOemTpm20PhAuth, sizeof(EFI_GUID)) )
        {
            CopyMem(  &gOemTpm20PhAuthDesc, InformationBlock, sizeof(gOemTpm20PhAuthDesc) );
            gPhAuthInit = TRUE;

            break;
        }

        if( 0 == CompareMem (InformationType, &gGuidOemTpm20PhPolicy, sizeof(EFI_GUID)) )
        {
            CopyMem( &gOemTpm20PhPolicyDesc, InformationBlock, sizeof(gOemTpm20PhPolicyDesc) );
            gPhPolicyInit = TRUE;

            break;
        }

        DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
        Status =  EFI_UNSUPPORTED;
    }while( 0 );

    return Status;
}

/**
 * Implement the TPM 2.0 AdaptionInfoProtocol for GetSupportedType function.
 *
 * @param   This                    This pointer of EFI_ADAPTER_INFORMATION_PROTOCOL
 * @param   InfoTypesBuffer         Output buffer for Support AdaptInfo.
 * @param   InfoTypesBufferCount    Output buffer size
 *
 * @retval  EFI_STATUS
 * @retval  EFI_INVALID_PARAMETER   Invalid Parameter.
 * @retval  EFI_UNSUPPORTED         Invalid InformationType Guid
 */
EFI_STATUS EFIAPI OemAdpGetSupportedTypes (
    IN  EFI_ADAPTER_INFORMATION_PROTOCOL    *This,
    IN OUT EFI_GUID                         **InfoTypesBuffer,
    IN OUT UINTN                            *InfoTypesBufferCount
)
{
    EFI_STATUS          Status;
    UINT8               *OutBuffer;

    DEBUG(( DEBUG_INFO, "[%d]: Enter OemAdpGetSupportedTypes(...)\n", __LINE__));

    if ((This == NULL) || (InfoTypesBuffer == NULL) || (InfoTypesBufferCount == NULL)) {
        DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
        return EFI_INVALID_PARAMETER;
    }

    Status = gBS->AllocatePool(
                                EfiBootServicesData,
                                sizeof(EFI_GUID)*2,
                                (VOID**)InfoTypesBuffer);
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Err Code\n", __LINE__));
        return EFI_OUT_OF_RESOURCES;
    }

    OutBuffer = *(UINT8**)InfoTypesBuffer;

    CopyMem( OutBuffer, &gGuidOemTpm20PhAuth, sizeof(EFI_GUID) );

    OutBuffer += sizeof(EFI_GUID);
    CopyMem( OutBuffer, &gGuidOemTpm20PhPolicy, sizeof(EFI_GUID) );

    *InfoTypesBufferCount = 2;

    return EFI_SUCCESS;
}

//
//  The AdapterInfoProtocol entity
//
EFI_ADAPTER_INFORMATION_PROTOCOL AdapterInformationProtocol = {
    OemAdpGetInfo,
    OemAdpSetInfo,
    OemAdpGetSupportedTypes,
};

/**
 * Ready to boot callback event.
 * Implement for un-install the AdaptInfo Protocol to avoid the TPM 2.0 platformAuth Secret Leak
 *
 * @param   Event                   Event Input.
 * @param   Context                 Point to a callback Input Context
 *
 * @retval  EFI_STATUS
 * @retval  others                  Status of function gBS->UninstallMultipleProtocolInterfaces()
 *
 */
VOID EFIAPI OemEfiAdpInfoOnReadyToBoot (
    IN      EFI_EVENT                 Event,
    IN      VOID                      *Context
)
{
    EFI_STATUS          Status;

    DEBUG(( DEBUG_INFO, "[%d]: OemEfiAdpInfoOnReadyToBoot(...)\n", __LINE__ ));

    if( FALSE == gOemEfiAdpInfoProtocolInit )
        return;

    gBS->SetMem( &gOemTpm20PhAuthDesc, sizeof(gOemTpm20PhAuthDesc), 0);
    gBS->SetMem( &gOemTpm20PhPolicyDesc, sizeof(gOemTpm20PhPolicyDesc), 0);

    gOemTpm20PhAuthDesc.Identify = gGuidOemTpm20PhAuth;
    gOemTpm20PhPolicyDesc.Identify = gGuidOemTpm20PhPolicy;

    gOemEfiAdpInfoProtocolInit = FALSE;

    Status = gBS->UninstallMultipleProtocolInterfaces(
            gControllerHandle,
            &gEfiAdapterInformationProtocolGuid,
            &AdapterInformationProtocol,
            NULL
            );
    if (EFI_ERROR (Status))
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Failed UnistallProtocol[EfiAdapterInformationProtocolGuid] -%r\n", __LINE__, Status ));
    }
}

/**
 * Function implement sample code for easy get TPM 2.0 PlatformAuth AdaptInfo context
 *
 * @param   AuthSize            Buffer size for AuthVal
 * @param   AuthVal             Buffer for TPM 2.0 PlatformAuth.
 *
 * @retval  EFI_STATUS
 * @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol() }
 */
EFI_STATUS EFIAPI GetAdapterPhAuthInfo(
    IN OUT UINT16       *AuthSize,
    IN OUT UINT8        *AuthVal
)
{
    EFI_ADAPTER_INFORMATION_PROTOCOL        *AdapterInfo = NULL;
    EFI_GUID                                Guid =EFI_OEM_TPM20_PHAUTH_VALUE_GUID;
    EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR   *Descriptor = NULL;
    UINTN                                   Tmp;
    UINTN                                   HandleNum;
    UINTN                                   Index;
    EFI_STATUS                              Status;
    EFI_HANDLE                              *AdapterInfoHandle = NULL;
    EFI_GUID                                EfiAdapterInformationProtocolGuid = EFI_ADAPTER_INFORMATION_PROTOCOL_GUID;

    do
    {

        Descriptor = NULL;

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &EfiAdapterInformationProtocolGuid,
                                NULL,
                                &HandleNum,
                                &AdapterInfoHandle  );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not LocateHandleBuffer by EfiAdapterInformationProtocolGuid - %r\n", __LINE__, Status));
            break;
        }

        for( Index=0; Index<HandleNum; ++Index)
        {
            Status = gBS->HandleProtocol (
                            AdapterInfoHandle[Index],
                            &EfiAdapterInformationProtocolGuid,
                            (VOID*)&AdapterInfo );

            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not locate the AdapterInfo Protocol - %r\n", __LINE__, Status));
                break;
            }

            Tmp = 0;
            Descriptor = NULL;
            Status = AdapterInfo->GetInformation(AdapterInfo, &Guid, (VOID**)&Descriptor, &Tmp);
            if( EFI_ERROR(Status) )
            {
            }
            else
            {
                // Success.
                if( 0 != Descriptor->AuthSize )
                {
                    if( *AuthSize < Descriptor->AuthSize )
                    {
                        DEBUG(( DEBUG_INFO, "[%d]: EFI_BUFFER_TOO_SMALL, Input AuthSize[%x], exist AuthSize[%x] \n", __LINE__, Status, *AuthSize, Descriptor->AuthSize));
                        Status = EFI_BUFFER_TOO_SMALL;
                        gBS->FreePool( Descriptor );
                        break;
                    }
                    CopyMem( AuthVal, Descriptor->AuthValue, (UINTN)Descriptor->AuthSize );
                }

                *AuthSize = Descriptor->AuthSize;
                gBS->FreePool( Descriptor );

                break;
            }
        }

        if( Index == HandleNum )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not Find Oem PHAuth AdapterInfo Protocol - %r\n", __LINE__, Status));
            Status = EFI_NOT_FOUND;
        }

    } while( 0 );

    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: GetAdapterPhAuthInfo(...) - %r\n", __LINE__, Status ));
    }

    return Status;
}

/**
 * Function implement sample code for easy get TPM 2.0 PlatformAuth Policy AdaptInfo context
 *
 * @param   PolicyCommandCode   Identify for current policy command code
 * @param   AuthSize            Buffer size for AuthVal
 * @param   AuthVal             Buffer for TPM 2.0 PlatformAuth.
 *
 * @retval  EFI_STATUS
 * @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol(), GetInformation() }
 */
EFI_STATUS EFIAPI GetAdapterPolicyAuthInfo(
    UINT32      *PolicyCommandCode,
    UINT16      *AuthSize,
    UINT8       *AuthVal
)
{
    EFI_ADAPTER_INFORMATION_PROTOCOL        *AdapterInfo = NULL;
    EFI_GUID                                Guid =EFI_OEM_TPM20_PHPOLICY_VALUE_GUID;
    EFI_OEM_TPM20_PHPOLICY_VALUE_DESCRIPTOR *Descriptor = NULL;
    UINTN                                   Tmp;
    UINTN                                   HandleNum;
    UINTN                                   Index;
    EFI_STATUS                              Status;
    EFI_HANDLE                              *AdapterInfoHandle = NULL;
    EFI_GUID                                EfiAdapterInformationProtocolGuid = EFI_ADAPTER_INFORMATION_PROTOCOL_GUID;

    do
    {

        Descriptor = NULL;

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &EfiAdapterInformationProtocolGuid,
                                NULL,
                                &HandleNum,
                                &AdapterInfoHandle  );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not LocateHandleBuffer by EfiAdapterInformationProtocolGuid - %r\n", __LINE__, Status));
            break;
        }

        for( Index=0; Index<HandleNum; ++Index)
        {
            Status = gBS->HandleProtocol (
                            AdapterInfoHandle[Index],
                            &EfiAdapterInformationProtocolGuid,
                            (VOID*)&AdapterInfo );

            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not locate the AdapterInfo Protocol - %r\n", __LINE__, Status));
                break;
            }

            Tmp = 0;
            Descriptor = NULL;
            Status = AdapterInfo->GetInformation(AdapterInfo, &Guid, (VOID**)&Descriptor, &Tmp);
            if( EFI_ERROR(Status) )
            {
            }
            else
            {
                // Success.
                if( 0 != Descriptor->AuthSize )
                {
                    if( *AuthSize < Descriptor->AuthSize )
                    {
                        Status = EFI_BUFFER_TOO_SMALL;
                        gBS->FreePool( Descriptor );
                        break;
                    }
                    CopyMem( AuthVal, Descriptor->AuthValue, (UINTN)Descriptor->AuthSize );
                }

                *AuthSize = Descriptor->AuthSize;
                *PolicyCommandCode = Descriptor->PolicyCommandCode;
                gBS->FreePool( Descriptor );

                break;
            }
        }

        if( Index == HandleNum )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not Find Oem PolicyAuth AdapterInfo Protocol - %r\n", __LINE__, Status));
            Status = EFI_NOT_FOUND;
        }

    } while( 0 );

    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: GetAdapterPolicyAuthInfo(...) - %r\n", __LINE__, Status ));
    }

    return Status;
}

/**
 * Function implement sample code for easy set TPM 2.0 PlatformAuth AdaptInfo context
 *
 * @param   AuthSize            Buffer size for TPM 2.0 PlatformAuth AuthVal
 * @param   AuthVal             Buffer for TPM 2.0 PlatformAuth.
 *
 * @retval  EFI_STATUS
 * @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol(), SetInformation() }
 *
 */
EFI_STATUS EFIAPI FillAdapterPhAuth(
    UINT16      AuthSize,
    UINT8       *AuthVal
)
{
    EFI_ADAPTER_INFORMATION_PROTOCOL        *AdapterInfo = NULL;
    EFI_GUID                                Guid =EFI_OEM_TPM20_PHAUTH_VALUE_GUID;
    EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR   Descriptor;
    UINTN                                   HandleNum;
    UINTN                                   Index;
    EFI_STATUS                              Status;
    EFI_HANDLE                              *AdapterInfoHandle = NULL;
    EFI_GUID                                EfiAdapterInformationProtocolGuid = EFI_ADAPTER_INFORMATION_PROTOCOL_GUID;

    do
    {
        EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR   *PtrDescriptor;

        PtrDescriptor = &Descriptor;

        CopyMem( &Descriptor.Identify, &Guid, sizeof(EFI_GUID) );

        if (AuthSize > sizeof (Descriptor.AuthValue))
        {
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        Descriptor.AuthSize = AuthSize;
        CopyMem( Descriptor.AuthValue, AuthVal, (UINTN)AuthSize );

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &EfiAdapterInformationProtocolGuid,
                                NULL,
                                &HandleNum,
                                &AdapterInfoHandle  );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not LocateHandleBuffer by EfiAdapterInformationProtocolGuid - %r\n", __LINE__, Status));
            break;
        }

        for( Index=0; Index<HandleNum; ++Index)
        {
            Status = gBS->HandleProtocol (
                            AdapterInfoHandle[Index],
                            &EfiAdapterInformationProtocolGuid,
                            (VOID*)&AdapterInfo );

            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not locate the AdapterInfo Protocol - %r\n", __LINE__, Status));
                break;
            }

            Status = AdapterInfo->SetInformation(AdapterInfo, &Guid, PtrDescriptor, sizeof(Descriptor));
            if( EFI_ERROR(Status) )
            {
            }
            else
            {
                // Success.
                break;
            }
        }

        if( Index == HandleNum )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not Find Oem PHAuth AdapterInfo Protocol - %r\n", __LINE__, Status));
            Status = EFI_NOT_FOUND;
        }

    } while( 0 );

    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: FillAdapterPhAuth(...) - %r\n", __LINE__, Status ));
    }

    return Status;
}

/**
 * Function implement sample code for easy set TPM 2.0 PlatformAuth Policy AdaptInfo context
 *
 * @param   PolicyCommandCode   Record for current policy command code.
 * @param   AuthSize            Buffer size for TPM 2.0 PlatformAuth Policy AuthVal
 * @param   AuthVal             Buffer for TPM 2.0 PlatformAuth policy.
 *
 * @retval  EFI_STATUS
 * @retval  others              Status of function { LocateHandleBuffer(), HandleProtocol(), SetInformation() }
 */
EFI_STATUS EFIAPI FillAdapterPolicyAuth(
    UINT32      PolicyCommandCode,
    UINT16      AuthSize,
    UINT8       *AuthVal
)
{
    EFI_ADAPTER_INFORMATION_PROTOCOL        *AdapterInfo = NULL;
    EFI_GUID                                Guid =EFI_OEM_TPM20_PHPOLICY_VALUE_GUID;
    EFI_OEM_TPM20_PHPOLICY_VALUE_DESCRIPTOR Descriptor;
    UINTN                                   HandleNum;
    UINTN                                   Index;
    EFI_STATUS                              Status;
    EFI_HANDLE                              *AdapterInfoHandle = NULL;
    EFI_GUID                                EfiAdapterInformationProtocolGuid = EFI_ADAPTER_INFORMATION_PROTOCOL_GUID;

    do
    {
        EFI_OEM_TPM20_PHPOLICY_VALUE_DESCRIPTOR *PtrDescriptor;

        PtrDescriptor = &Descriptor;

        CopyMem( &Descriptor.Identify, &Guid, sizeof(EFI_GUID) );

        if (AuthSize > sizeof (Descriptor.AuthValue))
        {
            Status = EFI_INVALID_PARAMETER;
            break;
        }

        Descriptor.PolicyCommandCode = PolicyCommandCode;
        Descriptor.AuthSize = AuthSize;
        CopyMem( Descriptor.AuthValue, AuthVal, (UINTN)AuthSize );

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &EfiAdapterInformationProtocolGuid,
                                NULL,
                                &HandleNum,
                                &AdapterInfoHandle  );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not LocateHandleBuffer by EfiAdapterInformationProtocolGuid - %r\n", __LINE__, Status));
            break;
        }

        for( Index=0; Index<HandleNum; ++Index)
        {
            Status = gBS->HandleProtocol (
                            AdapterInfoHandle[Index],
                            &EfiAdapterInformationProtocolGuid,
                            (VOID*)&AdapterInfo );

            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not locate the AdapterInfo Protocol - %r\n", __LINE__, Status));
                break;
            }

            Status = AdapterInfo->SetInformation(AdapterInfo, &Guid, PtrDescriptor, sizeof(Descriptor));
            if( EFI_ERROR(Status) )
            {
            }
            else
            {
                // Success.
                break;
            }
        }

        if( Index == HandleNum )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not Find Oem PolicyAuth AdapterInfo Protocol - %r\n", __LINE__, Status));
            Status = EFI_NOT_FOUND;
        }

    } while( 0 );

    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: FillAdapterpolicyAuth(...) - %r\n", __LINE__, Status ));
    }

    return Status;
}

/**
 * Function implement for check TPM 2.0 ApaptInfo Protocol installed or not.
 *
 * @retval  EFI_STATUS
 * @retval  others          Status of Function { LocateHandleBuffer(), HandleProtocol(), GetInformation() }
 *
 */
EFI_STATUS  ChkAdapterProtocolInstall()
{
    EFI_ADAPTER_INFORMATION_PROTOCOL        *AdapterInfo = NULL;
    EFI_GUID                                Guid =EFI_OEM_TPM20_PHAUTH_VALUE_GUID;
    EFI_OEM_TPM20_PHAUTH_VALUE_DESCRIPTOR   *PtrDescriptor;
    UINTN                                   Tmp;
    UINTN                                   HandleNum;
    UINTN                                   Index;
    EFI_STATUS                              Status;
    EFI_HANDLE                              *AdapterInfoHandle = NULL;
    EFI_GUID                                EfiAdapterInformationProtocolGuid = EFI_ADAPTER_INFORMATION_PROTOCOL_GUID;

    do
    {

        PtrDescriptor = NULL;

        Status = gBS->LocateHandleBuffer(
                                ByProtocol,
                                &EfiAdapterInformationProtocolGuid,
                                NULL,
                                &HandleNum,
                                &AdapterInfoHandle  );
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Can not LocateHandleBuffer by EfiAdapterInformationProtocolGuid - %r\n", __LINE__, Status));
            break;
        }

        for( Index=0; Index<HandleNum; ++Index)
        {
            Status = gBS->HandleProtocol (
                            AdapterInfoHandle[Index],
                            &EfiAdapterInformationProtocolGuid,
                            (VOID*)&AdapterInfo );

            if( EFI_ERROR(Status) )
            {
                DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not locate the AdapterInfo Protocol - %r\n", __LINE__, Status));
                break;
            }

            Tmp = 0;
            PtrDescriptor = NULL;
            Status = AdapterInfo->GetInformation(AdapterInfo, &Guid, (VOID**)&PtrDescriptor, &Tmp);
            if( EFI_ERROR(Status) )
            {
            }
            else
            {
                // Success.
                gBS->FreePool (PtrDescriptor);
                break;
            }
        }

        if( Index == HandleNum )
        {
            DEBUG(( DEBUG_ERROR, "[%d]: Err. Can not Find Oem PHAuth AdapterInfo Protocol - %r\n", __LINE__, Status));
            Status = EFI_NOT_FOUND;
        }

    } while( 0 );

    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: ChkAdapterProtocolInstall(...) - %r\n", __LINE__, Status ));
    }

    return Status;
}

/**
 * Function implement for Install TPM 2.0 AdaptInfo Protocol
 *
 * @return  EFI_STATUS
 * @retval  others          Status of Function { ChkAdapterProtocolInstall(), EfiCreateEventReadyToBootEx() }
 */
EFI_STATUS EFIAPI InstallOemPhAuthPolicyAdpProtocol(
)
{

    EFI_STATUS          Status;
    static EFI_EVENT    ReadyToBootEvent;

    Status = ChkAdapterProtocolInstall();
    if( !EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: OemEfiAdaptInfo Protocol have already installed\n", __LINE__));
        return Status;
    }

    gControllerHandle = NULL;
    Status = gBS->InstallMultipleProtocolInterfaces (
                    &gControllerHandle,
                    &gEfiAdapterInformationProtocolGuid,
                    &AdapterInformationProtocol,
                    NULL
                    );

    DEBUG(( DEBUG_INFO, "[%d]: InstallMultipleProtocolInterfaces[EfiAdapterInformationProtocolGuid] - %r\n", __LINE__, Status));

    gBS->SetMem( &gOemTpm20PhAuthDesc, sizeof(gOemTpm20PhAuthDesc), 0);
    gBS->SetMem( &gOemTpm20PhPolicyDesc, sizeof(gOemTpm20PhPolicyDesc), 0);

    gOemTpm20PhAuthDesc.Identify = gGuidOemTpm20PhAuth;
    gOemTpm20PhPolicyDesc.Identify = gGuidOemTpm20PhPolicy;

    gOemEfiAdpInfoProtocolInit = TRUE;

    Status = EfiCreateEventReadyToBootEx(
                    TPL_CALLBACK,
                    OemEfiAdpInfoOnReadyToBoot,
                    NULL,
                    &ReadyToBootEvent );
    if( EFI_ERROR(Status) )
    {
        DEBUG(( DEBUG_ERROR, "[%d]: Err. EfiCreateEventReadyToBootEx(OemEfiAdpInfoOnReadyToBoot) - %r\n", __LINE__, Status ));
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
