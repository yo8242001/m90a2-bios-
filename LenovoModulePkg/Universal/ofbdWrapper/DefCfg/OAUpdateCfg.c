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
// $Header:\Universal\LEMOFBD\DefCfg\OAUpdateCfg.c   2013/11/5 15:13:56  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/11/5 15:14:14 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMOFBD\DefCfg\OAUpdateCfg.c $
//
// 1. 2013/11/5 15:14:17	DerekLun
//    Initial Version.
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OAUpdateCfg.c
//
// Description: 
//    Support Lenovo style OA update.
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "DefCfg.h"
#include "../Ofbd.h"
#include "GenericVar.h"
#include "OA2RomHoleData.h"
#include "Library\OEMEMLib.h"
#include <Protocol\RomHoleReplacementProtocol.h>
#include <Library\SHA1Lib.h>
#include <OfbdFuncInc.h>
#include <Library\ManufactureLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
 
/**
    Procedure:   LenovoStyleOAUpdateConfig
    Description: This routine will config the lenovo style OA update progresss.
    
    @param[in]  UINT8 * pOFBDTblEnd, 
    @param[in]  OFBD_TC_51_DC_STRUCT * DCStructPtr
    @param[in][out]OFBD_HDR *pOFBDHdr
    
    @retval   EFI_STATUS

**/
EFI_STATUS
LenovoStyleOAUpdateConfig(
    IN  UINT8 * pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT * DCStructPtr,
    IN OUT OFBD_HDR *pOFBDHdr
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    //if mfg done set , MUST forbidden to update BB under runtime,   
    //if (DCStructPtr->ddRetSts & OFBD_TC_CFG_B){
    //    if(CheckMfgDone()){
    //        DCStructPtr->ddRetSts &=~OFBD_TC_CFG_B; // Clear input /b command 
    //        DCStructPtr->ddExtCfg |= OFBD_TC_CFG_B; // Comment the output command
    //    }
    //}
    
    return Status;
}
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
