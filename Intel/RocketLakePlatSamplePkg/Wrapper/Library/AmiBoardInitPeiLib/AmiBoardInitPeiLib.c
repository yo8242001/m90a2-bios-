//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiBoardInitPeiLib.c
    This file contains code for Board initialization library function
    in the PEI stage

**/

//-------------------------------------------------------------------------
// Include(s)
//-------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>

#include <Register/MeRegs.h>
#include <IndustryStandard/Pci22.h>
#include <AmiBoardConfigLib.h>
#include <AmiGpioPinsVer1H.h>
#include <AmiGpioPinsVer1Lp.h>
#include <AmiGpioPinsVer1N.h>
#include <AmiGpioPinsVer2H.h>
#include <AmiGpioPinsVer2Lp.h>
#include "AmiBoardInitPeiLibInternal.h"

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)
static GPIO_INIT_CONFIG      AmiOemAdjustGpioList[] = { SB_OEM_ADJUST_GPIO_LIST {0xFFFFFFFF, {0, 0, 0, 0, 0, 0}} };
static GPIO_GROUP            GpioGroupToGpeDw[3][3] = { GPE_DWx_LP_LIST, GPE_DWx_H_LIST, GPE_DWx_N_LIST};

//----------------------------------------------------------------------------
// Notified PPI Definition(s)
//----------------------------------------------------------------------------
static EFI_PEI_NOTIFY_DESCRIPTOR mNotifyList[] = {
  {
    EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gAmiPeiEndOfMemDetectGuid,
    AmiBoardInitEndOfMemDetectPhase
  }
};

/**
    This function Get Ami Gpio Program Style
    @param VOID
    @retval AMI_GPIO_PROGRAM_STYLE
**/
AMI_GPIO_PROGRAM_STYLE
AmiGetGpioProgramStyle (
    VOID
)
{
  AMI_GPIO_PROGRAM_STYLE GpioProgramStyle = PROGRAM_GPIO_STYLE;
  switch (GpioProgramStyle)
  {
    case STYLE_1: return STYLE_1;
    case STYLE_2: return STYLE_2;
    default:
      DEBUG ((EFI_D_ERROR, "Get Gpio Program Style Failed, PROGRAM_GPIO_STYLE: 0x%X \n", GpioProgramStyle));
      ASSERT_EFI_ERROR (EFI_INVALID_PARAMETER);
      return STYLE_UNKNOWN;
  }
}

/**
    This function Adjust the GPIO config before update the bootmode

    @param VOID

    @retval VOID
**/
EFI_STATUS
AmiAdjustOemGpioConfig (
    VOID
)
{
  GPIO_INIT_CONFIG    *GpioData;
  UINTN               AdjustGpioItems;
  UINTN               Index;
//  UINT32              Group, PadNumber;

  DEBUG ((EFI_D_INFO, "AmiBoardInitPeiLib: AmiAdjustOemGpioConfig Entry\n"));

  AdjustGpioItems = sizeof(AmiOemAdjustGpioList) / sizeof(GPIO_INIT_CONFIG) - 1;
  DEBUG ((EFI_D_INFO, "AmiBoardInitPeiLib: AdjustGpioItems: %x\n", AdjustGpioItems));

  for (Index = 0; Index < AdjustGpioItems; Index++) {
      GpioData = &AmiOemAdjustGpioList[Index];

//     Group = GpioData->GpioPad >> 16;
//     PadNumber = GpioData->GpioPad & 0x0000FFFF;

      GpioSetPadConfig(GpioData->GpioPad, (GPIO_CONFIG *)&GpioData->GpioConfig);
  } // end for loop

  DEBUG ((EFI_D_INFO, "AmiBoardInitPeiLib: AmiAdjustOemGpioConfig Exit\n"));

  return EFI_SUCCESS;
}


/**
  Set GPIO Group To GPE Pcd

  @param VOID

  @retval     none.
**/
VOID
AmiSetGpioGroupToGpePcd (
    VOID
)
{
  PCH_SERIES          mPchSeries = PchSeries ();

  DEBUG ((EFI_D_INFO, "AmiBoardInitPeiLib: AmiSetGpioGroupToGpePcd Entry\n"));

  //
  // GPIO Group Tier
  //
  if(mPchSeries == PCH_LP) {
    if (GpioGroupToGpeDw[0][0] != 0) {
      PcdSet32S (PcdGpioGroupToGpeDw0, GpioGroupToGpeDw[0][0]);
      PcdSet32S (PcdGpioGroupToGpeDw1, GpioGroupToGpeDw[0][1]);
      PcdSet32S (PcdGpioGroupToGpeDw2, GpioGroupToGpeDw[0][2]);
    }
  } else if(mPchSeries == PCH_H) {
    if (GpioGroupToGpeDw[1][0] != 0) {
      PcdSet32S (PcdGpioGroupToGpeDw0, GpioGroupToGpeDw[1][0]);
      PcdSet32S (PcdGpioGroupToGpeDw1, GpioGroupToGpeDw[1][1]);
      PcdSet32S (PcdGpioGroupToGpeDw2, GpioGroupToGpeDw[1][2]);
    }
  } else {
    if (GpioGroupToGpeDw[2][0] != 0) {
      PcdSet32S (PcdGpioGroupToGpeDw0, GpioGroupToGpeDw[2][0]);
      PcdSet32S (PcdGpioGroupToGpeDw1, GpioGroupToGpeDw[2][1]);
      PcdSet32S (PcdGpioGroupToGpeDw2, GpioGroupToGpeDw[2][2]);
    }
  }

  DEBUG ((EFI_D_INFO, "AmiBoardInitPeiLib: AmiSetGpioGroupToGpePcd Exit\n"));
}

/**
    This function Set GPIO Table and GPIO Expander Table PCDs

    @param pGpioTable             - Pointer to GPIO_INIT_CONFIG
    @param GpioTableSize          - GpioTableSize

    @retval VOID
**/

VOID
AmiSetGpioTablePcd (
    IN GPIO_INIT_CONFIG            *pGpioTable
)
{
  DEBUG ((EFI_D_INFO, "AmiBoardInitPeiLib: AmiSetGpioTablePcd Entry\n"));

  ConfigureGpioTabletoPCD(pGpioTable, PRE_MEM);

  DEBUG ((EFI_D_INFO, "AmiBoardInitPeiLib: AmiSetGpioTablePcd Exit\n"));
}


EFI_STATUS
EFIAPI
AmiBoardInitEndOfMemDetectPhase (
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
    )
{
  DEBUG ((DEBUG_INFO, "AmiBoardInitPeiLib: EndOfMemDetect - START.\n"));

  DEBUG ((DEBUG_INFO, "AmiBoardInitPeiLib: EndOfMemDetect - END.\n"));

  return EFI_SUCCESS;
}

#ifndef AMI_CRB_EC_SUPPORT_FLAG
/**
    This function initializes BoardInit GPIOs and Ssid.

    @param VOID

    @retval VOID
**/

EFI_STATUS
AmiBoardInitPreMem (
    VOID
)
{
  EFI_STATUS                      Status = EFI_NOT_FOUND;
  GPIO_INIT_CONFIG                *pGpioTable = NULL;
  UINTN                           GpioTableSize = 0;

  AMI_PEI_SB_CUSTOM_PPI           *SBPeiOemPpi = NULL;
  AMI_GPIO_PROGRAM_STYLE          GpioProgramStyle;
  UINT16                          BoardId;


  DEBUG ((DEBUG_INFO, "AmiBoardInitPeiLib: AmiBoardInitPreMem Entry\n"));

  //
  // Get Board Id.
  //
  AmiGetBoardInfo (&BoardId);
  DEBUG ((DEBUG_INFO, "AmiGetBoardInfo Get Board ID in AmiBoardInit , BoardId= %x \n", BoardId));

  //
  // Check GPIO program style and implement them.
  //
  GpioProgramStyle = AmiGetGpioProgramStyle();
  if ( GpioProgramStyle != STYLE_UNKNOWN ) {
    DEBUG ((DEBUG_INFO, "*** Using GPIO Program Style %d ***\n", GpioProgramStyle));
  } else {
    DEBUG ((DEBUG_WARN, "*** Using GPIO Program Style Unknown ***\n"));
  }

  if ( GpioProgramStyle == STYLE_1 ) {

    //
    // STYLE 1 : Program Gpio by using OEM Library (AmiOemGpioLib) function
    //
    DEBUG ((DEBUG_INFO, "AmiBoardInitPeiLib: Program Gpio by using OEM Library function...\n"));

    /*******************************************************************/
    /** Customers can override this function to pass their Gpio Table **/
    /*******************************************************************/
    Status = GetOemGpioTable (BoardId, &pGpioTable, &GpioTableSize);

    if ( EFI_ERROR(Status) ) {
      DEBUG ((DEBUG_WARN, "AmiBoardInitPeiLib: Skip Programming Gpio because cannot get GPIO table from OEM Elink...\n"));
    } else if ( GpioTableSize == 0 ) {
      DEBUG ((DEBUG_WARN, "AmiBoardInitPeiLib: Skip Programming Gpio because Table size is zero...\n"));
    }

  } else if ( GpioProgramStyle == STYLE_2 ) {

    //
    // STYLE 2 : Program Gpio by using SbCustomPpi.
    //
    DEBUG ((DEBUG_INFO, "AmiBoardInitPeiLib: Program Gpio by using SbCustomPpi...\n"));

    // Program the OEM GPIO Setting for board.
    Status = PeiServicesLocatePpi (&gAmiPeiSbCustomPpiGuid, 0, NULL, (VOID **) &SBPeiOemPpi);
    if( EFI_ERROR(Status) ) {

      //
      // Can not get SB customer Ppi, Assert function called and show error message.
      //
      DEBUG ((EFI_D_ERROR, "Locate SB customer Ppi failed!! Status:  %r\n", Status));
      ASSERT_EFI_ERROR (Status);

    } else {

      //
      // Check SBPeiOemPpi data
      //
      if (SBPeiOemPpi->GpioInit != NULL) {
        pGpioTable = SBPeiOemPpi->GpioInit->GpioTable;
        GpioTableSize = SBPeiOemPpi->GpioInit->TableSize;
      } else DEBUG ((DEBUG_WARN, "Warning !!! Cannot find OEM GPIO table !!!\n"));

    }
  }

  //
  // Set GPIO Table PCD
  //
  DEBUG ((DEBUG_INFO, "AmiBoardInitPeiLib: GPIO Table Point: %x, GPIO Table Size: 0x%x\n", pGpioTable, GpioTableSize));
  AmiSetGpioTablePcd (pGpioTable);

  //
  // Set GpioGroupToGpe PCD
  //
  AmiSetGpioGroupToGpePcd ();

  //
  // Prepare AmiBoardInit End Of Memory Detect Phase.
  //
  Status = PeiServicesNotifyPpi(mNotifyList);
  ASSERT_EFI_ERROR (Status);

  DEBUG ((DEBUG_INFO, "AmiBoardInitPeiLib: AmiBoardInitPreMem Exit\n"));

  return EFI_SUCCESS;
}
#endif
