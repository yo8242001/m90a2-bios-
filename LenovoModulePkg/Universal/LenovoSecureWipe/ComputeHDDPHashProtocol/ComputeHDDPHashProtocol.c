//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include "ComputeHDDPHashProtocol.h"

EFI_GUID   	EfiHdpSecWipeEncodeProtocolGuid = EFI_HDP_SEC_WIPE_ENCODE_PROTOCOL_GUID;
EFI_HANDLE  Handle = NULL;

EFI_STATUS 
ComputeHDDPasswordHash(
    IN OUT CHAR8 *HDPSecWipeCommBuffer, 
    IN UINTN HDPSecWipeCommBufferSize
)
{
    EFI_STATUS Status  = EFI_SUCCESS;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL     *PasswordEncodeProtocol = NULL;
    UINTN                                   PasswordSizeInByte = 0;   
    UINT8                                   HddPassword[LEM_PASSWORD_LENGTH];
    UINT8                                   HashedBuffer[VALID_HASH_RESULT_LENGTH];
    HDP_SEC_WIPE_COMM_BUFFER                *InputBuf;
    CHAR16                                  HDPInputBuffer[128];
    UINTN                                   HashedLength = 0;
    UINT8                                   AtaPwdEncode =0 ,OpalPwdEncode = 0;
   
    InputBuf = (HDP_SEC_WIPE_COMM_BUFFER*)HDPSecWipeCommBuffer;
    
    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    MemSet((UINT8*)HDPInputBuffer, sizeof(HDPInputBuffer), 0x00);

    //convert char8 to char16 
    while(InputBuf->HDPInput[PasswordSizeInByte] != 0)
    {
        HDPInputBuffer[PasswordSizeInByte] = InputBuf->HDPInput[PasswordSizeInByte];
        PasswordSizeInByte++;
    }
    
    Status = pBS->LocateProtocol(
                        &gEfiLenovoPasswordEncodeProtocolGuid, 
                        NULL, 
                        (VOID **)&PasswordEncodeProtocol); 
    if(EFI_ERROR(Status)) return Status; 
    
    // Firstly hash the input string
    PasswordSizeInByte = Wcslen(HDPInputBuffer)* sizeof(CHAR16);

    Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                        (CHAR16*)HDPInputBuffer,
                        PasswordSizeInByte,
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH
                        );
    if(EFI_ERROR(Status)) return Status; 
    
    // Secondly use (hashed buffer + HddSerialNumber) and hash again
    Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH,
                        (UINT8*)InputBuf->HDDSerialNum,
                        HddPassword,
                        LEM_PASSWORD_LENGTH
                        );
    if(EFI_ERROR(Status)) return Status;    
    

    AtaPwdEncode = InputBuf ->PasswordType & BIT0 ;
    OpalPwdEncode = InputBuf ->PasswordType & BIT1 ;
    LEM_DEBUG (( DEBUG_VERBOSE, "AtaPwdEncode : %x , OpalPwdEncode : %x \n",AtaPwdEncode,OpalPwdEncode));
    if ( AtaPwdEncode && OpalPwdEncode ) 
        return EFI_INVALID_PARAMETER ;

    if (AtaPwdEncode)
    {
        while(HashedLength < LEM_PASSWORD_LENGTH)
        {
            InputBuf->HashedBuffer[HashedLength] = HddPassword[HashedLength];
            HashedLength++;
        }
    }
    if (OpalPwdEncode)
    {
        while(HashedLength < LEM_PASSWORD_LENGTH)
        {
            InputBuf->HashedBuffer[HashedLength] = HddPassword[LEM_PASSWORD_LENGTH - HashedLength - 1];
            HashedLength++;
        }
    }
    
    return EFI_SUCCESS;
}
 
EFI_HDP_SEC_WIPE_ENCODE_PROTOCOL EfiHdpSecWipeEncodeProtocol = {
        ComputeHDDPasswordHash
};

VOID UninstallSecWipeEncodeEvent(
        IN EFI_EVENT Event, 
        IN VOID *Context
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    Status = pBS->UninstallProtocolInterface (
            Handle, 
            &EfiHdpSecWipeEncodeProtocolGuid, 
            &EfiHdpSecWipeEncodeProtocol
        );
    
    return;
}

EFI_STATUS ComputeHDDPHashEntryPoint(
	IN EFI_HANDLE ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS Status  = EFI_SUCCESS;
    EFI_EVENT   ReadyToBootEvent;
    
	InitAmiLib(ImageHandle,SystemTable);
	
    Status = pBS->InstallProtocolInterface (
                    &Handle,
                    &EfiHdpSecWipeEncodeProtocolGuid,
                    EFI_NATIVE_INTERFACE,
                    &EfiHdpSecWipeEncodeProtocol
                    );
    
    if(!EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_VERBOSE, "InstallProtocolInterface Succ\n"));} 
    
    Status = CreateReadyToBootEvent(
                TPL_CALLBACK,
                UninstallSecWipeEncodeEvent,
                NULL,
                &ReadyToBootEvent
            );
    
    if(!EFI_ERROR(Status)) {
            LEM_DEBUG (( DEBUG_VERBOSE, "CreateReadyToBootEvent Succ\n"));} 
    
	return EFI_SUCCESS;
}

