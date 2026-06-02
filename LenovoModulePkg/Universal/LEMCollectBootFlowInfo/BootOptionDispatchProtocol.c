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
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\BootOptionDispatchProtocol.c   2016/08/23 10:08:16  $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16   
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: BootOptionDispatchProtocol.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <GenericVar.h>
#include <BootOptions.h>
#include <CollectBootInfo.h>
#include <Protocol/CollectBootInfoProtocol.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include <Protocol/LEMBootOptionDispatchProtocol.h>
#include "LEMCollectBootFlowInfo.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern COLLECT_BOOT_INFO_PROTOCOL       *gCollectBootInfoProtocol;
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
    Procedure:    ClassifyByBootOptionDispatchProtocol
    Description:   
    
    @param  BOOT_OPTION *BootOption
    @param  LEM_BOOT_OPTION_ATTRIBUTE *Temp
    @param  UINT16 *Type,
    @param  UINT16 *Index
    
    @retval   
**/
EFI_STATUS 
ClassifyByBootOptionDispatchProtocol(
    BOOT_OPTION *BootOption, LEM_BOOT_OPTION_ATTRIBUTE *Temp, UINT16 *Type, UINT16 *Index
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_BOOT_OPTION_DISPATCH_PROTOCOL    *gLEMBootOptionDispatchProtocol = NULL;
    UINTN                           Count = 0, m = 0;
    EFI_HANDLE                      *Handle;
    
    
    Status = pBS->LocateHandleBuffer(ByProtocol, &gLEMBootOptionDispatchProtocolGuid, NULL, &Count, &Handle);
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    for(m=0; m < Count; m++){
        Status = pBS->HandleProtocol(Handle[m], &gLEMBootOptionDispatchProtocolGuid, &gLEMBootOptionDispatchProtocol);
        if(EFI_ERROR(Status)) continue;
        
        Status = gLEMBootOptionDispatchProtocol->BootOptionDispatch(gLEMBootOptionDispatchProtocol, BootOption, Type, Index, Temp);
        if(!EFI_ERROR(Status)) goto exit;
    }
    
    Status = EFI_NOT_FOUND;
exit:
    pBS->FreePool(Handle);
    
    return Status;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
