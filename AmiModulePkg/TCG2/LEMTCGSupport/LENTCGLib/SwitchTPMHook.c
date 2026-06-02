//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\AmiModulePkg\TCG2\LEMTCGSupport\LENTCGLib\SwitchTPMHook.c   2012/8/31 10:00:15    Updator $
//
// $Revision: X $
//
// $Date:2012/8/31 10:03:37  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\AmiModulePkg\TCG2\LEMTCGSupport\LENTCGLib\SwitchTPMHook.c $
// 
// 1. 2012/8/31 10:04:58    Creator
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SwitchTPMHook.c
//
// Description: 
//      simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <Setup.h>
#include "token.h"
#include <FFS.h>
#include <Library/UefiBootServicesTableLib.h>
#include<Library/BaseLib.h>
#include <Library/DebugLib.h>
#include "GenericVar.h"

#include <Library/PttHeciLib.h>		//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security +
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
EFI_STATUS
dTPMSwitchTofTPM(){
    EFI_STATUS                  Status = EFI_SUCCESS;
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
    DebugPrint ( (UINTN)-1, "dTPMSwitchTofTPM()\n" );
    return PttHeciSetState(TRUE);
    //return EFI_UNSUPPORTED;
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
}

EFI_STATUS
fTPMSwitchTodTPM(){
    EFI_STATUS                  Status = EFI_SUCCESS;
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security >>++
    DebugPrint ( (UINTN)-1, "fTPMSwitchTodTPM()\n" );
	return PttHeciSetState(FALSE);
    //return EFI_UNSUPPORTED;
//EIP570586 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Security <<++
}

/**
  Report the status about the TCM card.

  Some motherboard have the header reserved for TCM card, when the TCM card is
  connected to the header, the TPM should disable firmware TPM(include but not
  limit INTEL PTT, AMD PSP).

  The routine return the status about if the TCM card is connected. the caller
  should do the actual work for disable TPM.

  @todo The project owner must porting this routine, because the different
        platform have different design for TCM detection.

  @retval TRUE Detect that the TCM card is connected into the TCM header.
  @retval FALSE Haven't detect that the TCM card is connected into the TCM
                header.
**/
BOOLEAN
HwDetectTcmCard (
    VOID
)
{
    LEM_DEBUG (( DEBUG_VERBOSE , "[NEED OEM ODM Porting] Haven't porting TCM detect method, when you done it, please remove this message\n" )) ;
    return FALSE ;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
