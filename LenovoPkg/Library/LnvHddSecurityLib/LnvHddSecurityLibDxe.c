//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file LnvHddSecurityLibDxe.c
    This file contains implementation of LEM HddSecurity Library

*/

//======================================================================
// Module specific Includes
#include <Token.h>
#include <Uefi.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/PasswordEncodeProtocol.h>


/**
  Hard Disk Password Encryptioin
  It is instance used during POST phase.

  @param[in] Hard Disk Password CHAR16 Buffer
  @param[in] Hard Disk Password CHAR16 Buffer size in byte
  @param[in] Hard Disk Password CHAR8 Buffer
  @param[in] Hard Disk Password CHAR8 Buffer size in byte
  @param[in][out][OPTIONAL] Hard Disk Password Encode Buffer
  @param[in][out][OPTIONAL] Hard Disk Password Encode Buffer size in byte
  @param[in] Hard Disk Serial Number [20]

  @return EFI_STATUS
**/
EFI_STATUS
LnvHardDiskPasswordEncryptioin (
    IN     CHAR16              *HdpUnicodeCHAR16Buffer OPTIONAL,    //HdpUnicodeCHAR16Buffer, HdpCHAR16SizeInByte in pair
    IN     UINTN                HdpCHAR16SizeInByte OPTIONAL,
    IN     CHAR8               *HdpUnicodeCHAR8Buffer OPTIONAL, //HdpUnicodeCHAR8Buffer, HdpCHAR8SizeInByte in pair
    IN     UINTN                HdpCHAR8SizeInByte OPTIONAL,
    IN OUT CHAR8              **HdpEncodeBuffer,    //PLEASE input NULL pointer HdpEncodeBuffer, caller PLEASE free the pool
    IN OUT UINTN               *HdpEncodeBufferSizeInByte,
    IN     UINT8               *Serial_Number_10    //[20]  //Serial Number, size in byte == 20
)
{
    EFI_STATUS                              Status = EFI_SUCCESS;
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL    *lPasswordEncodeProtocol = NULL;
    //if input from HdpUnicodeCHAR8Buffer, transfer HdpUnicodeCHAR8Buffer to TempInputCHAR16Buffer
    CHAR16                                 *TempHdpCHAR16Buffer = NULL;
    UINTN                                   i, TempHdpCHAR16InByte = sizeof(CHAR16) * (HDD_SETUP_PASSWORD_LENGTH + 1);
    UINT8                                  *TempHdpEncodeBuffer = NULL;
    UINT8                                   HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8                                   HddPassword[LEM_PASSWORD_LENGTH];
    
    
    LEM_DEBUG (( DEBUG_INFO ,"[LEM] LnvHardDiskPasswordEncryptioin start, TempHdpCHAR16InByte %x \n",TempHdpCHAR16InByte )) ;
    
    //check parameter
    if( (HdpUnicodeCHAR16Buffer == NULL) && (HdpUnicodeCHAR8Buffer == NULL) )
    {
        LEM_DEBUG (( DEBUG_INFO ,"  HdpUnicodeCHAR16Buffer HdpUnicodeCHAR8Buffer both NULL \n" )) ;
        return EFI_INVALID_PARAMETER;
    }
    
    if( (HdpCHAR16SizeInByte == 0) && (HdpCHAR8SizeInByte == 0) )
    {
        LEM_DEBUG (( DEBUG_INFO ,"  HdpCHAR16SizeInByte HdpCHAR8SizeInByte both 0 \n" )) ;
        return EFI_INVALID_PARAMETER;
    }
    
    if( Serial_Number_10 == NULL )
    {
        LEM_DEBUG (( DEBUG_INFO ,"  Serial_Number_10 is NULL \n" )) ;
        return EFI_INVALID_PARAMETER;
    }
    
    //copy to TempInputCHAR16Buffer
    
    //if input HdpUnicodeCHAR8Buffer, transfer to HdpUnicodeCHAR16Buffer
    if( HdpUnicodeCHAR8Buffer && HdpCHAR8SizeInByte )
    {
        //TempHdpCHAR16InByte = HdpCHAR8SizeInByte * sizeof(CHAR16);
        Status = gBS->AllocatePool(EfiBootServicesData, TempHdpCHAR16InByte, &TempHdpCHAR16Buffer);
        LEM_DEBUG (( DEBUG_INFO ,"  AllocatePool %r \n",Status )) ;
        if(EFI_ERROR(Status)) return Status;
        gBS->SetMem((VOID *)TempHdpCHAR16Buffer, TempHdpCHAR16InByte, 0x00);    //init
        
        for( i = 0; i < HdpCHAR8SizeInByte; i++)
        {
            TempHdpCHAR16Buffer[i] = HdpUnicodeCHAR8Buffer[i];
        }
    }
    
    if( HdpUnicodeCHAR16Buffer && HdpCHAR16SizeInByte )
    {
        //TempHdpCHAR16InByte = HdpCHAR16SizeInByte;
        Status = gBS->AllocatePool(EfiBootServicesData, TempHdpCHAR16InByte, &TempHdpCHAR16Buffer);
        LEM_DEBUG (( DEBUG_INFO ,"  AllocatePool TempHdpCHAR16Buffer %r \n",Status )) ;
        if(EFI_ERROR(Status)) return Status;
        gBS->SetMem((VOID *)TempHdpCHAR16Buffer, TempHdpCHAR16InByte, 0x00);    //init
        
        for( i = 0; i < HdpCHAR16SizeInByte; i++)
        {
            TempHdpCHAR16Buffer[i] = HdpUnicodeCHAR16Buffer[i];
        }
    }
    
    if( TempHdpCHAR16Buffer == NULL )
    {
        LEM_DEBUG (( DEBUG_INFO ,"  TempHdpCHAR16Buffer is NULL \n" )) ;
        return EFI_INVALID_PARAMETER;
    }
    
    Status = gBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&lPasswordEncodeProtocol); 
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_INFO ,"  Locate gEfiLenovoPasswordEncodeProtocolGuid %r \n",Status )) ;
        return Status;
    }
    
    //buffer init
    gBS->SetMem((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    gBS->SetMem((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    
    Status = lPasswordEncodeProtocol->EfiLenovoPasswordEncode(
                                          (CHAR16*)TempHdpCHAR16Buffer,
                                          TempHdpCHAR16InByte,
                                          HashedBuffer,
                                          VALID_HASH_RESULT_LENGTH );
    if(EFI_ERROR(Status)) return Status;
    
    // Secondly use (hashed buffer + HddSerialNumber) and hash again
    Status = lPasswordEncodeProtocol->EfiLenovoHdpEncode(
                                          HashedBuffer,
                                          VALID_HASH_RESULT_LENGTH,
                                          Serial_Number_10,
                                          HddPassword,
                                          LEM_PASSWORD_LENGTH );
    if(EFI_ERROR(Status)) return Status;
    
    *HdpEncodeBufferSizeInByte = LEM_PASSWORD_LENGTH;
    Status = gBS->AllocatePool(EfiBootServicesData, LEM_PASSWORD_LENGTH, HdpEncodeBuffer);
    LEM_DEBUG (( DEBUG_INFO ,"  AllocatePool HdpEncodeBuffer %r \n",Status )) ;
    if(EFI_ERROR(Status)) return Status;
    gBS->CopyMem(*HdpEncodeBuffer, (VOID*)HddPassword, LEM_PASSWORD_LENGTH);
    
    LEM_DEBUG (( DEBUG_INFO ,"  LnvHardDiskPasswordEncryptioin SUCCESS end \n" )) ;
    
    return Status;
}
