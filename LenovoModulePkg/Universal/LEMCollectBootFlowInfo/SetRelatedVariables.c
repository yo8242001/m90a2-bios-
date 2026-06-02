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
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\SetRelatedVariables.c   2015/11/18 10:08:16    $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16   
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMCollectBootFlowInfo\SetRelatedVariables.c  $
//
// 1. 2016/03/02 10:08:16   
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SetRelatedVariables.c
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
#include <CollectBootInfo.h>
#include <Protocol/CollectBootInfoProtocol.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>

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
    Procedure:    SetRelatedVariables
    Description:  Set Related Variables
    
    @param  
    
    @retval   
**/
VOID
SetRelatedVariables()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_BOOT_DEVICE_INFO_STRUCT     *pNode = NULL;
    UINT16                          TypeIndex ,IndexOffset,PcieSlotMaxIndex;
    UINT8                           TotalPcieNvmeNum = 0;
    LEM_PCIE_NVME_DEV               LemPcieNvmeDev;
    UINTN                           VarSize = 0;
    
    if(gCollectBootInfoProtocol == NULL) return;
    
    for(TypeIndex = LEM_PCIESlot0; TypeIndex < (LEM_PCIESlot0 + MAX_PCIE_SOLT_NUMBER); TypeIndex++)
    {
        Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(TypeIndex, &PcieSlotMaxIndex);
        if(EFI_ERROR(Status)) continue;
        
        for(IndexOffset = 0 ; IndexOffset < PcieSlotMaxIndex; IndexOffset++)
        {
            Status = gCollectBootInfoProtocol->GetBootInfoByType(TypeIndex, IndexOffset, &pNode);
            if(EFI_ERROR(Status)) continue;
            
            if(!pNode->BootOptionAttribute.LEM_NVME) continue;  //Only count Nvme Device
            
            if(pNode->DeviceName){  //Skip If no Driver Name String
                TotalPcieNvmeNum ++;
            }
        }
    }
    
    VarSize = sizeof(LEM_PCIE_NVME_DEV);
    LemPcieNvmeDev.Num = TotalPcieNvmeNum;
    Status = pRS->SetVariable(
            LemPcieNvmeDevVarName,
            &gLenovoGlobalVariableGuid,
            EFI_VARIABLE_BOOTSERVICE_ACCESS,
            VarSize,
            &LemPcieNvmeDev
          );
    
    return;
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
