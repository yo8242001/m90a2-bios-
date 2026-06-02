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
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\NetworkTypeMerge.c   2016/08/23 10:08:16  $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16   
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMCollectBootFlowInfo\NetworkTypeMerge.c  $
//
// 1. 2016/08/23 10:08:16  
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
extern COLLECT_BOOT_INFO_PROTOCOL *gCollectBootInfoProtocol;
extern UINT32 QueryNetworkPciAddress();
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
    Procedure:    NetworkTypeMerge
    Description:  Merge LEM_OnBoardNetwork & LEM_OffBoardNetwork to LEM_Network
    
    @param  
    
    @retval   
**/
VOID
NetworkTypeMerge()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT16                      i = 0, j = 0;
    UINT16                      LEM_NetworkIndex = 0;
    LEM_BOOT_INFO_STRUCT        *BootInfo = NULL;
    UINT16 MaxOnBoardNum = MaxOnBoardLanNumber;
    LEM_BOOT_DEVICE_INFO_STRUCT *BootDeviceData = NULL;
    UINT32 PciAddress = 0;
    MERGE_NETWORK_INFO *Buffer = NULL;
    MERGE_NETWORK_INFO SwapBuffer[1];
    UINT16 MaxIndex = 0;
    UINT16 Index = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] NetworkTypeMerge entry \n"));
    
    if(gCollectBootInfoProtocol == NULL) return;
    
    //LEM_OnBoardNetwork
    for(i=0;;i++)
    {
        Status = gCollectBootInfoProtocol->GetBootInfo(LEM_OnBoardNetwork,i,&BootInfo);
        LEM_DEBUG (( DEBUG_VERBOSE, "  GetBootInfo LEM_OnBoardNetwork i = %r \n", i, Status));
        if(EFI_ERROR(Status)) break;
        
        BootInfo->Type = LEM_Network;
        BootInfo->Index = LEM_NetworkIndex;
        LEM_NetworkIndex ++;
    }
    
    if(LEM_NetworkIndex < MaxOnBoardNum) {
        LEM_NetworkIndex = MaxOnBoardNum;
    }
    
    
    //LEM_OffBoardNetwork
    Status = gCollectBootInfoProtocol->GetMaxIndexNumByType(LEM_OffBoardNetwork, &MaxIndex);
    if(!EFI_ERROR(Status))
    {
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(MERGE_NETWORK_INFO) * MaxIndex, &Buffer);
        pBS->SetMem(Buffer, sizeof(MERGE_NETWORK_INFO) * MaxIndex, 0xff);
    
        for(i = 0; i < MaxIndex; i++) {
    
            Status = gCollectBootInfoProtocol->GetBootInfo(LEM_OffBoardNetwork, i, &BootInfo);
            if(EFI_ERROR(Status)) break;
            
            BootDeviceData = (LEM_BOOT_DEVICE_INFO_STRUCT*)BootInfo->Data;
            
            PciAddress = QueryNetworkPciAddress(BootDeviceData->BootOptionNumber);
            Buffer[Index].PciAdderss = PciAddress;
            Buffer[Index].i = i;
            Index++;
        }
    
        for(j = 0; j < MaxIndex-1; j++) {
            for(i = 0; i < MaxIndex-1-j; i++) {
                if(Buffer[i].PciAdderss > Buffer[i+1].PciAdderss) {
                    SwapBuffer[0].PciAdderss = Buffer[i+1].PciAdderss;
                    SwapBuffer[0].i = Buffer[i+1].i;
                    Buffer[i+1].PciAdderss = Buffer[i].PciAdderss;
                    Buffer[i+1].i = Buffer[i].i;
                    Buffer[i].PciAdderss = SwapBuffer[0].PciAdderss;
                    Buffer[i].i = SwapBuffer[0].i;
                }
            }
        }
        
        for(i = 0; i < MaxIndex; i++) {
     
            Status = gCollectBootInfoProtocol->GetBootInfo(LEM_OffBoardNetwork, Buffer[i].i, &BootInfo);
            if(EFI_ERROR(Status)) break;
                    
            BootInfo->Type = LEM_Network;
            BootInfo->Index = LEM_NetworkIndex;
            LEM_NetworkIndex++;
        }
    }
    
    //LEM_USBNetwork
    for(i=0; ; i++)
    {
        BootInfo = NULL;    //init
        Status = gCollectBootInfoProtocol->GetBootInfo(LEM_USBNetwork, i, &BootInfo);
        LEM_DEBUG (( DEBUG_VERBOSE, "  GetBootInfo LEM_USBNetwork %x = %r \n", i, Status));
        if(EFI_ERROR(Status) || (BootInfo == NULL)) break;
        
        BootInfo->Type = LEM_Network;
        BootInfo->Index = LEM_NetworkIndex;
        LEM_NetworkIndex ++;
    }
    
    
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
