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
// $Header:\LenovoPkg\Universal\LEMCollectBootFlowInfo\LEMCollectBootFlowInfo.c   2015/11/18 10:08:16   IvanHu $
//
// $Revision: 1 $
//
// $Date: 2015/11/18 10:08:16   
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMCollectBootFlowInfo\LEMCollectBootFlowInfo.c  $
//
// 1. 2015/11/18 10:08:16   IvanHu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LEMCollectBootFlowInfo.c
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
#include <LEMCommonDef.h>
#include <BootOptions.h>
#include <Protocol/CollectBootInfoProtocol.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include <Protocol/LEMPostFlagProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol = NULL;
LEM_SATA_PORT_OVERRIDE_PROTOCOL *LemHddPortOverrideProtocol = NULL;
LEM_SATA_PORT_OVERRIDE2_PROTOCOL *sLEMSataPortOverride2Protocol = NULL;
LEM_POST_FLAG_PROTOCOL          *gLEMPostFlagProtocol = NULL;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
extern VOID CollectInfoinitialize();
extern EFI_STATUS CollectOptionInfo();
extern EFI_STATUS CollectDriverNameInfo();
extern EFI_STATUS CollectPostInfo();
extern VOID SetRelatedVariables();
extern VOID NetworkTypeMerge();

DLIST gLEMPcieSlotConfigList;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:   LEMCollectBootFlowInfoEntry
    Description:   Collect All Info About LENOVO Boot Flow
    
    @param  
    
    @retval  
**/
VOID
LEMCollectBootFlowInfoEntry()
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "********LEMCollectBootFlowInfoEntry entry******** \n"));
    
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return ;
    
    DListInit(&gLEMPcieSlotConfigList);
    
    PERF_START (NULL,"LEMCollectBootFlowInfo", NULL, 0);
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid, NULL, &LemHddPortOverrideProtocol);
    if(EFI_ERROR(Status)) LemHddPortOverrideProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &gLEMPostFlagProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
    if(EFI_ERROR(Status)) return;
    
    CollectInfoinitialize();
    
    //Collect Option
    Status = CollectOptionInfo();
    
    //sort network list
    gCollectBootInfoProtocol->SortNetworkList();
    
    //Collect some device driver name
    Status = CollectDriverNameInfo();
    
    //Collect some post related infomation
    Status = CollectPostInfo();
    
    //Merge LEM_OnBoardNetwork & LEM_OffBoardNetwork To LEM_Network
    NetworkTypeMerge();
    
    //SetRelatedVariables();
    
    PERF_END (NULL,"LEMCollectBootFlowInfo", NULL, 0);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "********LEMCollectBootFlowInfoEntry End******** \n"));
    return ;
}
 
/**
    Procedure:   ActiveBootOptionList
    Description: Set LOAD_OPTION_ACTIVE in BootOptionList->Attributes
                 OemExBootOrder will set L"Boot####"->Active in ProcessProceedToBootHook
                 use ResetBootOrderBeforeBootLaunch function
    
    @param  
    
    @retval  
**/
VOID
ActiveBootOptionList()
{
    DLINK *Link;
    BOOT_OPTION *Option;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ActiveBootOptionList entry \n"));
    
    FOR_EACH_BOOT_OPTION(BootOptionList, Link, Option){
        Option->Attributes |= LOAD_OPTION_ACTIVE;
    }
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
