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
// $Header:\LenovoPkg\Universal\ofbdWrapper\DefCfg\OemDataRegionCfg.c   2013/11/5 15:13:56  $
//
// $Revision: 1 $
//
// $Date: 2013/11/5 15:14:14 $
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OemDataRegionCfg.c
//
// Description: 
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
#include "OA2RomHoleData.h"
#include <Protocol\RomHoleReplacementProtocol.h>
#include <OfbdFuncInc.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//And /VE OFBD bit is:
#ifndef OFBD_TC_CFG_SLASHVE
#define OFBD_TC_CFG_SLASHVE BIT12
#endif
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
 
/**
    Procedure:   OemDataRegionConfig
    Description: This routine will config the Oem Data Region update progresss.
    
    @param[in]  UINT8 * pOFBDTblEnd, 
    @param[in]  OFBD_TC_51_DC_STRUCT * DCStructPtr
    @param[in][out]OFBD_HDR *pOFBDHdr
    
    @retval   EFI_STATUS

**/
EFI_STATUS
OemDataRegionConfig(
    IN  UINT8 *pOFBDTblEnd,
    IN  OFBD_TC_51_DC_STRUCT *DCStructPtr,
    IN OUT OFBD_HDR *pOFBDHdr
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplaceProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSettingAddr;
    
    
    if (DCStructPtr->ddRetSts & OFBD_TC_CFG_SLASHVE){
        Status = pSmst->SmmLocateProtocol(&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplaceProtocol);
        if(EFI_ERROR(Status)) gRomHoleReplaceProtocol = NULL;
        
        if(gRomHoleReplaceProtocol){
            Status = gRomHoleReplaceProtocol->GetSysManuSetting(&SysManuSettingAddr);
            LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] GetSysManuSetting %r \n",Status));
            if(!EFI_ERROR(Status)){
                LEM_DEBUG (( DEBUG_VERBOSE , "[OFBD] MFGDone = %x \n",SysManuSettingAddr.MFGDone));
                //if MFGDone is set, /VE parameter will be invalid or take no effect.
                if(SysManuSettingAddr.MFGDone){
                    DCStructPtr->ddRetSts &=~OFBD_TC_CFG_SLASHVE;
                    DCStructPtr->ddExtCfg |= OFBD_TC_CFG_SLASHVE;
                }
            }
        }
    }
    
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
