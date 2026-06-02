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
// $Header:\Library\OEMCSPLib\OemCspLibFiles\OEMCspCommon.C  2013/10/15 15:06:59  DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/10/15 15:07:08  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Library\OEMCSPLib\OemCspLibFiles\OEMCspCommon.C $
//
// 2. 2014/5/20 16:40:10   DerekLun
//    Fix some PEIM compile issue.
//  
// 1. 2013/10/15 15:07:20    DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OEMCspCommon.c
//
// Description: 
//      This file will include some common routines which related with chipset.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#if defined(BUILD_LEMCSP_DXE_LIB) || defined(BUILD_LEMCSP_PEI_LIB)
//--------------------------------------------------------------->>
#include <EFI.h>
#include <token.h>
#include <AmiLib.h>
#include <Library\AmiShadowLib.h>
#include <Library\AmiSbMiscLib.h>
#include <Library\LEMBSPLib.h>
#include <Library\LEMCSPLib.h>


//---------------------------------------------------------------<<
#endif //#if defined(BUILD_OEMCSP_DXE_LIB) || defined(BUILD_OEMCSP_PEI_LIB)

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
#if defined(BUILD_LEMCSP_DXE_LIB)
//------------------------------------------------------------------------------

VOID
EnableDisableAllShadowWriteRoutine(
    UINT8       Enableflag
)
{
  LemEnableDisableAllShadowWriteRoutine(Enableflag);	

  return;
}

VOID
EnableDisablePhaseShadowWriteRoutine(
    UINT8       Enableflag,
    IN UINT32   StartAddress,
    IN UINT32   Length

)
{
  //Just unlocl all the region ,as not all the chipset porting provide shadow control routine.
    LemEnableDisableAllShadowWriteRoutine(Enableflag);	

    return;
}
//------------------------------------------------------------------------------
#endif //#if defined(BUILD_OEMCSP_DXE_LIB)

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
