//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:	EcSecureFlashPei.c
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include <token.h>
#include <Efi.h>
#include <Pei.h>
#include <AmiPeiLib.h>
#include <Protocol\EcSecureFlashProtocol.h>
#include <Guid/Rtc.h>
#include <Ppi/ReadOnlyVariable2.h>


VOID EcPeiPreInit();

//CPU not support rdrand, and BIOS Generate Authorization value fail ,
//use default Authorization value
#define DefaultAuthorizationValue 0x12345678

BOOLEAN AuthorValueSendOnce = FALSE;    //MAKE SURE AuthoValue only send ONCE!!!

EFI_STATUS
EcSecureFlashPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
);


static EFI_PEI_NOTIFY_DESCRIPTOR EcSecureFlashPeiNotify[] =
{
    {
        EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
        &gEfiEndOfPeiSignalPpiGuid,
        EcSecureFlashPeiFunction
    }
};
 
/**
    Procedure:   RandomNumber
    Description: Get Random Number by CPU rdrand instruction

    @param  
    
    @retval  
    
**/
UINT32
GetRandomNumber(
    void
)
{
    UINT32 Random = 0xFFFFFFFF;

  ///
  /// Assembly instruction to read CPU's random number generator
  /// Instruction is only available 100k cycles after reset
  ///
    _asm {
tryAgain:
    ///    rdrand eax
    ///    db 0Fh, 0C7h, 0F0h

        _emit 0x0F
        _emit 0xC7
        _emit 0xF0

        mov Random, eax
        jnc tryAgain/// CF will be set is valid number was generated
    }
    
    return Random;
}

/**
    Procedure:   ReadCmosIndex
    Description: Read Value from Cmos Area

    @param  Index	: Read CMOS Offset
    
    @retval  CMOS Offset Value
    
**/
UINT8
ReadCmosIndex(
    IN UINT8 Index
)
{
    UINT8         NMI = IoRead8(RTC_INDEX_REG) & RTC_NMI_MASK;   //Read bit 7 (NMI setting).
    UINT8         volatile Value;
    
    
//------------------
    //Check if Data and Time is valid
    //if(Index <= RTC_YEAR_REG) CheckUpdateCmplete();
    
    IoWrite8(RTC_INDEX_REG, Index | NMI);
    Value = IoRead8(RTC_DATA_REG);               //Read register.
    
//    if (Index <= RTC_YEAR_REG || Index == ACPI_CENTURY_CMOS) Value = BCDToDec(Value);
    
    return (UINT8)Value;
}
 
/**
    Procedure:   EcSecureFlashPeiFunction
    Description: PPI Notify

    @param IN EFI_PEI_SERVICES  **PeiServices,
           IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
           IN VOID                         *Ppi
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
EcSecureFlashPeiFunction(
    IN EFI_PEI_SERVICES  **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDescriptor,
    IN VOID                         *Ppi
){
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT8                           i = 0;
    EFI_BOOT_MODE                   BootMode;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadOnlyVariable = NULL;
    UINTN                           VariableSize = 0;
    UINT8                           AuthoValueData[EcAuthoValueSize];
    
    
    Status = (*PeiServices)->GetBootMode(PeiServices, &BootMode);
    if (EFI_ERROR(Status)) return Status;
    
    if(BootMode != BOOT_ON_S3_RESUME) return EFI_SUCCESS;
    
    Status = (*PeiServices)->LocatePpi(
                  PeiServices,
                  &gEfiPeiReadOnlyVariable2PpiGuid,
                  0, NULL,
                  &ReadOnlyVariable);
    
    if (EFI_ERROR(Status)) return EFI_SUCCESS;
    
    VariableSize = sizeof(AuthoValueData);
    
    Status = ReadOnlyVariable->GetVariable(ReadOnlyVariable, L"EcSecFlashAuthoValue",
                                  &gLenovoGlobalVariableGuid,
                                  NULL,
                                  &VariableSize,
                                  AuthoValueData);

    if (EFI_ERROR(Status)) return EFI_SUCCESS;
    
    if(!AuthorValueSendOnce){
#if defined ECCMD_SetEphemeralAuthorizationValue
        EcSecureWriteCommand(ECCMD_SetEphemeralAuthorizationValue);
#endif
        
        for(i = 0; i < EcAuthoValueSize; i++){
            EcSecureWriteData(AuthoValueData[i]);
        }
        AuthorValueSendOnce = TRUE;
    }
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:   EcSecureFlashPeiEntry
    Description: PEI Entry Point for Lenovo Desktop EC Secure Flash
                    Create Random by CPU "rdrand"

    @param   IN EFI_FFS_FILE_HEADER       *FfsHeader,
             IN EFI_PEI_SERVICES          **PeiServices
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
EcSecureFlashPeiEntry (
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    UINTN                           i = 0;
    //UINT32                        Data32 =0;
    UINT8                           AuthoValue[EcAuthoValueSize];
    EC_SECURE_AUTHOVALUE_HOB        *pEcSecureAuthoValueHob;
    EFI_GUID                        guidEcSecureAuthoValue = LENOVO_EC_SECURE_AUTHOVALUE_HOB_GUID;	
    
    
    //2.generates ephemeral authorization value
    //Data32 = GetRandomNumber();
    //Data32 = GetRandomNumber32();
    for(i=0; i<EcAuthoValueSize; i++){
        AuthoValue[i] = ReadCmosIndex(i);
    }
    
    if(((*(UINT32 *)&AuthoValue[0]) & 0xFFFF0000) == 0xFFFF0000) *(UINT32 *)&AuthoValue[0] = DefaultAuthorizationValue;
    LEM_DEBUG (( DEBUG_VERBOSE, "[FL] EcSecureFlashPeiEntry \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "RandomNumber32: \n"));
    for(i=0;i<EcAuthoValueSize;i++){ LEM_DEBUG (( DEBUG_VERBOSE, " %x",AuthoValue[i]));}
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    
    //create HOB for DXE
    Status = (*PeiServices)->CreateHob(PeiServices, EFI_HOB_TYPE_GUID_EXTENSION, sizeof(EC_SECURE_AUTHOVALUE_HOB), &pEcSecureAuthoValueHob);
    if (!EFI_ERROR(Status))
    {
        pEcSecureAuthoValueHob->Header.Name = guidEcSecureAuthoValue;
        //copy AuthoValue
        //- MemCpy(&pEcSecureAuthoValueHob->AuthoValue, AuthoValue, sizeof(EC_SECURE_AUTHOVALUE_HOB));
        MemCpy(&pEcSecureAuthoValueHob->AuthoValue, AuthoValue, EcAuthoValueSize * sizeof(UINT8));
    }
    
    EcPeiPreInit();
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, EcSecureFlashPeiNotify);
    
    return Status;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
