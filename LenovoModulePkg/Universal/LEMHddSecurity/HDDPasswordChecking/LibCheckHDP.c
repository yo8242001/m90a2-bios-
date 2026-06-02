//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\LEMHddSecurity\HDDPasswordChecking\LibCheckHDP.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\HDDPasswordChecking\LibCheckHDP.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LibCheckHDP.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <Protocol\LEMHddPasswordStringProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include "HDDPasswordChecking.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------        

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *PasswordEncodeProtocol;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  UnlockHddPasswordByType
    Description:  do real unlock hdd password  with non-hashed password 
        
    @param[in]         LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
    @param[in]         IDENTIFY_DATA       *IdentifyData,
    @param[in]         UINT8               HddPasswordType, 
    @param[in]         UINTN               PasswordSizeInByte,
    @param[in]         CHAR8               *Password,
    @param[in][out]    UINT32              *pFirstEncodedBufferSize,
    @param[in][out]    UINT8               **pFirstEncodedBuffer 
    
    @retval    TRUE:  HDD is unlocked.
               OTHER :  unlock fail.
    
**/
BOOLEAN
UnlockHddPasswordByType(
  IN     LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
  IN     IDENTIFY_DATA       *IdentifyData,
  IN     UINT8               HddPasswordType, 
  IN     UINTN               PasswordSizeInByte,
  IN     CHAR8               *Password,
  IN OUT UINT32              *pFirstEncodedBufferSize,   //Optional, NULL if no need
  IN OUT UINT8               **pFirstEncodedBuffer       //Optional, NULL if no need, user's responsibility to free the buffer
)
{
    EFI_STATUS   Status  = EFI_SUCCESS;
    UINT16       Control = 0x0000;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        Buffer[32];   
    UINT8        *OutBuffer = NULL;   
    
    LEM_DEBUG (( DEBUG_VERBOSE, "UnlockHddPasswordByType\n"));
    
    if(!PasswordEncodeProtocol) return FALSE;
    if(!IDEPasswordSecurity) return FALSE;
    if(!IdentifyData) return FALSE;
    if(PasswordSizeInByte==0) return FALSE;
    if(!Password) return FALSE;
    
    if(HddPasswordType == USER_HDP) {
        Control = 0x0000;
    } else if(HddPasswordType == MASTER_HDP) {
        Control = 0x0001;
    } else {
        return FALSE;
    }
    
    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    // Firstly hash the input string
    Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                        (CHAR16*)Password,
                        PasswordSizeInByte,
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH
                        );
    if(EFI_ERROR(Status)) return FALSE;

    // Secondly use (hashed buffer + HddSerialNumber) and hash again
    Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH,
                        IdentifyData->Serial_Number_10,
                        HddPassword,
                        LEM_PASSWORD_LENGTH
                        );
    if(EFI_ERROR(Status)) return FALSE;

    MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
    MemCpy(Buffer,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
    
    Status = IDEPasswordSecurity->SecurityUnlockPassword(
                        (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                        Control,
                        Buffer
                        );
    
    // if unlock success, Out the first hashed buffer for future usage.
    if(!EFI_ERROR(Status)){
        if(pFirstEncodedBufferSize!=NULL && pFirstEncodedBuffer!=NULL){
            Status = pBS->AllocatePool(EfiBootServicesData, VALID_HASH_RESULT_LENGTH , &OutBuffer); 
            if(!EFI_ERROR(Status)){
                MemSet(OutBuffer, VALID_HASH_RESULT_LENGTH ,0x00);
                MemCpy(OutBuffer,(VOID*)HashedBuffer,  VALID_HASH_RESULT_LENGTH); 
                
                *pFirstEncodedBufferSize = VALID_HASH_RESULT_LENGTH; 
                *pFirstEncodedBuffer = OutBuffer;
            }
        } else {
            MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        }
    }
    
    MemSet((UINT8*)Buffer, sizeof(Buffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    
    if(!EFI_ERROR(Status)){
        return TRUE;
    }
    
    return FALSE;
}
 
/**
    Procedure:  UnlockSingleHashedHddPasswordByType
    Description:  do real unlock hdd password with a single hashed password
        
    @param[in]         LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
    @param[in]         IDENTIFY_DATA       *IdentifyData,
    @param[in]         UINT8               HddPasswordType, 
    @param[in]         UINTN               PasswordSizeInByte,
    @param[in]         CHAR8               *Password,
    
    @retval    TRUE:  HDD is unlocked.
               OTHER :  unlock fail.
    
**/
BOOLEAN
UnlockSingleHashedHddPasswordByType(
  IN     LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
  IN     IDENTIFY_DATA       *IdentifyData,
  IN     UINT8               HddPasswordType, 
  IN     UINTN               PasswordSizeInByte,
  IN     CHAR8               *Password
)
{
    EFI_STATUS   Status  = EFI_SUCCESS;
    UINT16       Control = 0x0000;
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        Buffer[32];   
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]UnlockSingleHashedHddPasswordByType start\n"));
    
    if(!PasswordEncodeProtocol) return FALSE;
    if(!IDEPasswordSecurity) return FALSE;
    if(!IdentifyData) return FALSE;
    if(PasswordSizeInByte==0) return FALSE;
    if(!Password) return FALSE;
    
    if(HddPasswordType == USER_HDP) {
        Control = 0x0000;
    } else if(HddPasswordType == MASTER_HDP) {
        Control = 0x0001;
    } else if(HddPasswordType == USER_OR_MASTER){
        Control = 0x0000;
    } else {
        return FALSE;
    }

    // Derectly use (hashed buffer + HddSerialNumber) and hash again
    Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                        Password,
                        PasswordSizeInByte,
                        IdentifyData->Serial_Number_10,
                        HddPassword,
                        LEM_PASSWORD_LENGTH
                        );
    if(EFI_ERROR(Status)) return FALSE;

    MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
    MemCpy(Buffer,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
    
    Status = IDEPasswordSecurity->SecurityUnlockPassword(
                        (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                        Control,
                        Buffer
                        );
    
    // if USER_OR_MASTER, also try MASTER if unlock user fail
    if( (HddPasswordType == USER_OR_MASTER) && EFI_ERROR(Status)){
        Control = 0x0001;
        MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(Buffer,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
        Status = IDEPasswordSecurity->SecurityUnlockPassword(
                            (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                            Control,
                            Buffer
                            );
    }
    
    MemSet((UINT8*)Buffer, sizeof(Buffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    
    if(!EFI_ERROR(Status)){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Unlock Success! Control=%x\n",Control));
        return TRUE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Unlock FAIL! Control=%x\n",Control));
    return FALSE;
}
 
/**
    Procedure:  UnlockDoubleHashedHddPasswordByType
    Description: do real unlock hdd password with a double hashed password
        
    @param[in]         LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
    @param[in]         IDENTIFY_DATA       *IdentifyData,
    @param[in]         UINT8               HddPasswordType, 
    @param[in]         UINTN               PasswordSizeInByte,
    @param[in]         CHAR8               *Password,
    
    @retval    TRUE:  HDD is unlocked.
               OTHER :  unlock fail.
    
**/
BOOLEAN
UnlockDoubleHashedHddPasswordByType(
  IN     LEM_HDD_SECURITY_PROTOCOL   *IDEPasswordSecurity,
  IN     IDENTIFY_DATA       *IdentifyData,
  IN     UINT8               HddPasswordType, 
  IN     UINTN               PasswordSizeInByte,
  IN     CHAR8               *Password
)
{
    EFI_STATUS   Status  = EFI_SUCCESS;
    UINT16       Control = 0x0000;
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        Buffer[32];   
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]UnlockDoubleHashedHddPasswordByType start\n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Password =%x\n", (UINTN)Password));
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]PasswordSizeInByte =%x\n", PasswordSizeInByte));
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HddPasswordType =%x\n", HddPasswordType));
    
    if(!PasswordEncodeProtocol) return FALSE;
    if(!IDEPasswordSecurity) return FALSE;
    if(!IdentifyData) return FALSE;
    if(PasswordSizeInByte==0) return FALSE;
    if(!Password) return FALSE;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Control start\n"));
    
    if(HddPasswordType == USER_HDP) {
        Control = 0x0000;
    } else if(HddPasswordType == MASTER_HDP) {
        Control = 0x0001;
    } else if(HddPasswordType == USER_OR_MASTER){
        Control = 0x0000;
    } else {
        return FALSE;
    }

    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Control =%x\n", Control ));
    
    if(PasswordSizeInByte >32 ) {
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ERROR: PasswordSizeInByte MAX is 32!\n"));
    	return FALSE;
    }

    MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
    MemCpy(Buffer,(VOID*)Password,PasswordSizeInByte); 
    
    Status = IDEPasswordSecurity->SecurityUnlockPassword(
                        (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                        Control,
                        Buffer
                        );
    
    // if USER_OR_MASTER, also try MASTER if unlock user fail
    if( (HddPasswordType == USER_OR_MASTER) && EFI_ERROR(Status)){
        Control = 0x0001;
        MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(Buffer,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
        Status = IDEPasswordSecurity->SecurityUnlockPassword(
                            (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                            Control,
                            Buffer
                            );
    }
    
    MemSet((UINT8*)Buffer, sizeof(Buffer), 0x00);
    
    if(!EFI_ERROR(Status)){
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Unlock Success! Control=%x\n",Control));
        return TRUE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Unlock FAIL! Control=%x\n",Control));
    return FALSE;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
