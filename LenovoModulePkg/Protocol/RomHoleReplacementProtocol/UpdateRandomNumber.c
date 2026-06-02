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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <OA2RomHoleData.h>
#include <GenericVar.h>
#include "RomHoleReplacement.h"
#include <Protocol/Rng.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

/**
  Read CMOS to generate the random number.

  @param[in] Index Specify the offset of CMOS bank.

  @return  UINT8 Return the register value of CMOS bank.
**/
UINT8
ReadCmosIndex(IN UINT8 Index)
{
    UINT8                       NMI = IoRead8(RTC_INDEX_REG) & RTC_NMI_MASK;   //Read bit 7 (NMI setting).
    UINT8                       volatile Value;
//------------------
    //Check if Data and Time is valid
    //if(Index <= RTC_YEAR_REG) CheckUpdateCmplete();

    IoWrite8(RTC_INDEX_REG, Index | NMI);
    Value = IoRead8(RTC_DATA_REG);               //Read register.

//    if (Index <= RTC_YEAR_REG || Index == ACPI_CENTURY_CMOS) Value = BCDToDec(Value);

    return (UINT8)Value;
}

/**
  Use Random Number Generator protocol to generate the random number.
  If the RNG protocol can not work, it will keep the buffer and do nothing.

  @param[in, out] Buffer Point to the buffer which store the random number.
  @param[in]      Length The length of the buffer.

**/
VOID
GenNewRandomNumber (
    IN OUT  VOID    *Buffer ,
    IN      UINT16  Length
)
{
    EFI_STATUS          Status ;
    UINTN               AlgorithmSize = 0 ;
    EFI_RNG_ALGORITHM   *Algorithm = NULL ;
    EFI_RNG_PROTOCOL    *Rng ;
    UINT16              Index ;

    Status = pBS->LocateProtocol ( &gEfiRngProtocolGuid , NULL , (VOID**)&Rng ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR ,
                "Error: Get the random number protocol fail with %r, %a return with no changes\n" ,
                Status , __FUNCTION__ )) ;
        return ;
    }

    Status = Rng->GetInfo ( Rng , &AlgorithmSize , NULL ) ;
    if ( Status = EFI_BUFFER_TOO_SMALL )
    {
        Status = pBS->AllocatePool ( EfiBootServicesData , AlgorithmSize ,
                            &Algorithm ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR ,
                         "Error: Allocate pool fail with %r, %a return with no changes\n" ,
                         Status , __FUNCTION__ )) ;
            return ;
        }
        Status = Rng->GetInfo ( Rng , &AlgorithmSize , Algorithm ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR ,
                         "Error: Get random number generator information fail with %r, %a return with no changes\n" ,
                         Status , __FUNCTION__ )) ;
            return ;
        }

        Status = pBS->FreePool ( Algorithm ) ;
        LEM_DEBUG (( DEBUG_VERBOSE ,
                    "Free the Random Number Generator pool with %r\n" ,
                    Status )) ;
    }
    Status = Rng->GetRNG ( Rng , NULL , Length , Buffer ) ;
    LEM_DEBUG (( DEBUG_VERBOSE ,
                "Get Random Number return %r\nRandom Number is " ,
                Status )) ;
    for ( Index=0 ; Index < Length ; Index++ )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "%02X " , *((UINT8*)Buffer+Index) )) ;
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "\n" )) ;
}

/**
  Initialize the random number, it only run when first power on.
  Use CMOS to generate random number as default, it will be overwritten
  when RNG protocol is present.

  @param[in]  Slp20Data  Point the the OA2 data.

  @return EFI_STATUS     Same as SetVariable function return.

**/
EFI_STATUS
InitRandomNumber(
  IN LE_SLP20_ROMHOLE_DATA *Slp20Data
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    UINT8                       IndexI ;
    UINTN                       DataSize = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] InitRandomNumber entry \n"));
    
    DataSize = sizeof(LEM_RANDOM_NUMBER);
    Status = pRS->GetVariable ( RandomNumberVarName ,
            &gLenovoGlobalSmiFlashSaveVarGuid ,
            NULL,
            &DataSize,
            &Slp20Data->Random_Number[0]
        ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable LmRandomNumber %r \n",Status));
    //check random number present or not.
    if(!EFI_ERROR(Status)) return Status;
    
    // Use CMOS to generate random number as default, but it will be
    // overwritten when RNG protocol is present.
    for ( IndexI=0 ; IndexI<RANDOM_NUMBER_LEN ; IndexI++ )
        Slp20Data->Random_Number[IndexI] = ReadCmosIndex(IndexI/8) ;
    GenNewRandomNumber ( &Slp20Data->Random_Number[0] , RANDOM_NUMBER_LEN ) ;

    Status = pRS->SetVariable ( RandomNumberVarName ,
                        &gLenovoGlobalSmiFlashSaveVarGuid ,
                        EFI_VARIABLE_NON_VOLATILE |
                        EFI_VARIABLE_BOOTSERVICE_ACCESS |
                        EFI_VARIABLE_RUNTIME_ACCESS ,
                        sizeof(LEM_RANDOM_NUMBER) ,
                        &Slp20Data->Random_Number[0]
                    ) ;

    return EFI_SUCCESS ;
}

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
