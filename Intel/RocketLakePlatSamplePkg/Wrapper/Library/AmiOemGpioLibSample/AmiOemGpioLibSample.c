//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiOemGpioLibSample.c
    This file contains PEI stage board component code for
    Ami GetOemGpioTable function

**/


// Module specific Includes
#include <Efi.h>
#include <Pei.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiGpioTable.h>
#include <PlatformBoardId.h>
#include <Library/PreSiliconEnvDetectLib.h>

// Produced PPIs

// GUID Definitions

// Portable Constants

// Function Prototypes

// PPI interface definition

// Function Definition

/**************************************/
/** GPIO Elink Sample code --- START **/
/**************************************/
EFI_STATUS GetOemGpioTable (
    IN  UINT16                   BoardId,
    OUT GPIO_INIT_CONFIG         **GpioTable,
    OUT UINTN                    *TableSize
)
{
  switch (BoardId)
  {
  //
  // GPIO Table Init.
  //       
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSSodimmRvp:
        *GpioTable = mGpioTableRklSUdimmDdr4;        
        *TableSize = sizeof(mGpioTableRklSUdimmDdr4) / sizeof(GPIO_INIT_CONFIG);
        break;       
    case BoardIdRklSOcUdimmRvp:
        *GpioTable = mGpioTableRklSUdimmOcFab3;        
        *TableSize = sizeof(mGpioTableRklSUdimmOcFab3) / sizeof(GPIO_INIT_CONFIG);
        break;
    default:
        DEBUG ((EFI_D_ERROR, "AmiBoardInitPeiLib: Please fill in the existing value of CRB_BOARD in SDL file.\n"));
        ASSERT_EFI_ERROR (EFI_NOT_FOUND);
        return EFI_NOT_FOUND;
  }

  return EFI_SUCCESS;
}
/**************************************/
/** GPIO Elink Sample code ---   END **/
/**************************************/
