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
// $Header:\Universal\LEMOFBD\DefCfg\LogoHoleUpdateCfg.c   2013/11/20 16:10:10  DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/11/20 16:10:17 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\LEMOFBD\DefCfg\LogoHoleUpdateCfg.c $
//
// 1. 2013/11/20 16:10:21	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LogoHoleUpdateCfg.c
//
// Description: 
//		Support lenvo style OA hole update.
//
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
#include <OfbdFuncInc.h>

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
 
/**
    Procedure:   RecordLogoRomHoleUpdateFlag
    Description: This routine will set a flag when update logo rom hole.
    
    @param[in]  UINT8 * pOFBDTblEnd, 
    @param[in]  OFBD_TC_51_DC_STRUCT * DCStructPtr
    @param[in][out]OFBD_HDR *pOFBDHdr
    
    @retval   EFI_STATUS

**/
EFI_STATUS
RecordLogoRomHoleUpdateFlag(
    IN  UINT8 * pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT * DCStructPtr,
    IN  OUT OFBD_HDR *pOFBDHdr
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8  RomHoleFlag = 0x55;
    UINTN   DataSize;
    
    //check if is /hole command , now we just support logo hole.
    if(DCStructPtr->ddRetSts & OFBD_TC_CFG_ROMHOLE ) {

        DataSize = sizeof(UINT8);
        Status = pRS->SetVariable(LogoUpdateSuccessfullyVarName,
                              &gLenovoGlobalVariableGuid,
                              VARATTRIBUTES_NV_BS_RS,
                              DataSize,
                              &RomHoleFlag
                            );
    }

    return  Status;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
