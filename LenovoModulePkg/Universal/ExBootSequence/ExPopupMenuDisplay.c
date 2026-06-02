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
// $Header:\LenovoPkg\Universal\ExBootSequence\ExPopupMenuDisplay.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExPopupMenuDisplay.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExPopupMenuDisplay.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <Setup.h>
#include "minisetup.h"
#include <setupdata.h>
#include <build\autoid.h>
#include <GenericVar.h>
#include <minisetupext.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include "ExPopupBox.h"
#include "ExBootSequenceCommon.h"
#include "ExBootSequenceGuid.h"
#include "ExBootItemDispatcher.h"
#include "ExPopupMenuDisplay.h"
#if defined POST_TIME_TUNING_SUPPORT && POST_TIME_TUNING_SUPPORT
#include <FastBoot2.h>
#endif
#include <Protocol\LoadSecureWipeAppProtocol.h>
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EX_BOOT_ITEM_DISPATCHER_PROTOCOL *gExBootItemDispatcherProtocol;
extern EFI_GUID gExBootItemDispatcherProtocolGuid;

extern BOOLEAN gDeploymentMode; 
extern BOOLEAN gMaintenanceMode; 
extern BOOLEAN gDisplayAgain;

CHAR16* GetItemTypeString(EX_BOOT_SEQUENCE_ITEM *OrderedList);

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static SETUP_DATA         SetupData;
static EFI_GUID           SetupGuid = SETUP_GUID;
static UINTN              Size;
VOID                      ExPopupMenuDisplayHook(VOID);
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:   SetFastBootVarBbsPopupCalled
    Description:  
    
    @param  
    
    @retval 
**/
VOID
SetFastBootVarBbsPopupCalled()
{
#if defined POST_TIME_TUNING_SUPPORT && POST_TIME_TUNING_SUPPORT
    EFI_STATUS                  Status;
    static EFI_GUID FastBootVariableGuid = FAST_BOOT_VARIABLE_GUID;
    UINT32     BbsPopupCalled = BBS_POPUP_BOOT;
    
    Status = pRS->SetVariable(L"BbsPopupCalled", 
                              &FastBootVariableGuid, 
                              EFI_VARIABLE_BOOTSERVICE_ACCESS,
                              sizeof(BbsPopupCalled),
                              &BbsPopupCalled);
    LEM_DEBUG (( DEBUG_VERBOSE,"[Lenovo Fast Boot] DrawOEMPopupMenu.c SetFastBootVarBbsPopupCalled Set BbsPopupCalled %r \n ",Status));
#endif
}

HandlePopupMenuEnterSecureWipeAction()
{
    EFI_STATUS Status;
    LOAD_SECURE_WIPE_APP_PROTOCOL    *LoadSecureWipeAppProtocol = NULL;
    EFI_GUID LoadSecureWipeAppProtocolGuid = LOAD_SECURE_WIPE_APP_PROTOCOL_GUID;
	
	MouseDestroy(); //EIP602584 EIP604406 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0330. +
    Status = pBS->LocateProtocol(&LoadSecureWipeAppProtocolGuid,NULL, &LoadSecureWipeAppProtocol);
    Status = LoadSecureWipeAppProtocol->LoadSecureWipeApp();
}

/**
    Procedure:   SetDeploymentModeVar
    Description:  
    
    @param  
    
    @retval 
**/
VOID
SetDeploymentModeVar()
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN Size;
    
    Size = sizeof(UINT8);
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT    
    if(gDeploymentMode) {
        Status = pRS->SetVariable(L"DeploymentMode",
                              &gLenovoGlobalVariableGuid, 
                              VARATTRIBUTES_BS_RS,
                              Size,
                              &gDeploymentMode);
    }
#endif

#if defined MAINTENANCE_BOOT_MODE_SUPPORT && MAINTENANCE_BOOT_MODE_SUPPORT    
    if(gMaintenanceMode) {
        Status = pRS->SetVariable(L"MaintenanceMode",
                              &gLenovoGlobalVariableGuid, 
                              VARATTRIBUTES_BS_RS,
                              Size,
                              &gMaintenanceMode);
    }
#endif
}


/**
     Procedure:   ResetDeploymentMode
     Description: 
     
     @param  
     
     @retval  
**/
VOID 
ResetDeploymentMode(VOID)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN VariableSize = 0;
    UINT8 DeploymentMode = 0;
    UINT8 MaintenanceMode = 0;
	
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT       
    LEM_DEBUG (( DEBUG_ERROR, "[Lenovo Boot Sequence] ResetDeploymentBootMode \n"));
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"DeploymentMode",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VariableSize,
                               &DeploymentMode);
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable DeploymentBootMode %x \n",DeploymentMode));
    if(Status == EFI_SUCCESS && DeploymentMode) {
        
        DeploymentMode = 0;
        
        Status = pRS->SetVariable(L"DeploymentMode",
                                  &gLenovoGlobalVariableGuid, 
                                  VARATTRIBUTES_BS_RS,
                                  VariableSize,
                                  &DeploymentMode);
    }
#endif

#if defined MAINTENANCE_BOOT_MODE_SUPPORT && MAINTENANCE_BOOT_MODE_SUPPORT       
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable (L"MaintenanceMode",
                               &gLenovoGlobalVariableGuid,
                               NULL,
                               &VariableSize,
                               &MaintenanceMode);
    LEM_DEBUG (( DEBUG_ERROR, "  GetVariable MaintenanceBootMode %x \n",MaintenanceMode));
    if(Status == EFI_SUCCESS && MaintenanceMode) {
        
        MaintenanceMode = 0;
        
        Status = pRS->SetVariable(L"MaintenanceMode",
                                  &gLenovoGlobalVariableGuid, 
                                  VARATTRIBUTES_BS_RS,
                                  VariableSize,
                                  &MaintenanceMode);
    }
#endif
	
}

/**
    _ExPopupBoxCallback

    @param EXPOPUPBOX_DATA *Container
    @param EXPOPUPBOX_DATA *PopupBoxCtrl
    @param VOID            *Cookie
    
    @retval 
    
**/
VOID
_ExPopupBoxCallback(EXPOPUPBOX_DATA *Container, EXPOPUPBOX_DATA *PopupBoxCtrl, VOID *Cookie)
{
    EFI_STATUS Status;
    UINT16 i = 0;
    INT16 Index = 0;
    LEM_POST_FLAG_PROTOCOL *PostFlagProtocol = NULL;


    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(!EFI_ERROR(Status)) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag

    if(Cookie == NULL) return;
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] Cookie %x ",*((UINT16*)Cookie)));
//
#if POPUP_MENU_ENTER_SETUP
    if(PopupBoxCtrl->PtrItems[*((UINT16*)Cookie)].ItemToken == STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP)) {
        gEnterSetup = TRUE;
        PopupBoxCtrl->QuitPopupLoop = 1;
        return;
    }
#endif

#if POPUP_MENU_SECURE_WIPE 
     if(PopupBoxCtrl->PtrItems[*((UINT16*)Cookie)].ItemToken == STRING_TOKEN(STR_POPUP_MENU_SECURE_WIPE))
     {
         HandlePopupMenuEnterSecureWipeAction();
         PopupBoxCtrl->QuitPopupLoop = 1;
         return;                  
     }  
#endif
    MouseDestroy();
    DoRealFlushLines();
    
    SetDesiredTextMode();
    ClearScreen(EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY);
    
#if defined LENOVO_TSE_BUILD
    StyleInit();
#endif

    Index = PopupBoxCtrl->PtrItems[*((UINT16*)Cookie)].Index;

    if(Cookie != NULL) {
		SetDeploymentModeVar();
        SetFastBootVarBbsPopupCalled();
        
        Status = BootLaunchBootNow(Index, POPUP_MENU_SHOW_ALL_BBS_DEVICES);
    }
    PopupBoxCtrl->QuitPopupLoop = 1;
    return;
}

/**
    DrawPopupMenu

    @param VOID   *PreMenuBuffer
    @param UINT16  MenuCount
    @param BOOLEAN IsGuiMode
    
    @retval 
    
**/
EFI_STATUS 
DrawPopupMenu(VOID *PreMenuBuffer, UINT16 MenuCount, BOOLEAN IsGuiMode)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EXPOPUPBOX_TEMPLATE *MenuData = PreMenuBuffer;
    CONTROL_INFO *NewControlInfo = NULL;
    EXPOPUPBOX_SUMMARY_DATA *PopupBoxSummaryInfo = NULL;
    EXPOPUPBOX_DATA *PopupBoxCtrl = NULL;
    ACTION_DATA *Action = NULL;
    UINT16 Index= 0, j = 0, i = 0;
    UINT16 EXIT_KEY_PRESENT = 0;
// EIP604406 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0330. >> *
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT
    UINT16 pSelection = 6;
#else
    UINT16 pSelection = 1;
#endif
// EIP604406 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0330. << *
    POSTMENU_TEMPLATE *GuiPtrItems = NULL;
    UINT32 gBootFlow = BOOT_FLOW_CONDITION_NORMAL;
    
    gDisplayAgain = FALSE;
    
    NewControlInfo = EfiLibAllocateZeroPool(sizeof(CONTROL_INFO));
    NewControlInfo->ControlHandle = gHiiHandle;
    NewControlInfo->ControlFlags.ControlVisible = TRUE;

    PopupBoxSummaryInfo = EfiLibAllocateZeroPool(sizeof(EXPOPUPBOX_SUMMARY_DATA));
    
    if(PopupBoxSummaryInfo == NULL) {
        MemFreePointer((VOID**)&NewControlInfo);
        return EFI_OUT_OF_RESOURCES;
    }

    if(gDeploymentMode && (IsGuiMode != TRUE ))
    {
        PopupBoxSummaryInfo->TitleToken = STRING_TOKEN(STR_BBS_POPUP_TITLE2_STRING);
        PopupBoxSummaryInfo->Help1Token = STRING_TOKEN(STR_BBS_POPUP_HELP1_STRING);
    }
    else if(gMaintenanceMode)
    {
        PopupBoxSummaryInfo->TitleToken = STRING_TOKEN(STR_MBM_POPUP_TITLE_STRING);
    }
    else
    {
        PopupBoxSummaryInfo->TitleToken = STRING_TOKEN(STR_BBS_POPUP_TITLE_STRING);
// EIP604406 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0330. >> *
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT
        PopupBoxSummaryInfo->Help1Token = STRING_TOKEN(STR_DBM_POPUP_HELP1_STRING);
#else
        PopupBoxSummaryInfo->Help1Token = STRING_TOKEN(STR_BBS_POPUP_HELP1_STRING);
#endif
// EIP604406 [USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0330. << *
    }
    
    PopupBoxSummaryInfo->pControlData = NewControlInfo;

    if( IsGuiMode == FALSE )
    {
#if defined LENOVO_TSE_BUILD
        Status = gAction.Create(&Action);
        if(EFI_ERROR(Status)) {
            MemFreePointer((VOID**)&NewControlInfo);
            MemFreePointer((VOID**)&PopupBoxSummaryInfo);
            return Status;
        }
#endif
    }
    
    PopupBoxSummaryInfo->ItemCount = MenuCount;
    PopupBoxSummaryInfo->PtrItems = EfiLibAllocateZeroPool(sizeof(EXPOPUPBOX_TEMPLATE) * PopupBoxSummaryInfo->ItemCount);
    GuiPtrItems = EfiLibAllocateZeroPool(sizeof(POSTMENU_TEMPLATE) * PopupBoxSummaryInfo->ItemCount);
    
    if(PopupBoxSummaryInfo->PtrItems == NULL) {
        MemFreePointer((VOID**)&NewControlInfo);
        MemFreePointer((VOID**)&PopupBoxSummaryInfo);
        return EFI_OUT_OF_RESOURCES;
    }
    
    // MOVE the Hidden items to the end, we have any Hidden items now, .
    // First copy the printable list
    for(Index = 0, i = 0; Index < PopupBoxSummaryInfo->ItemCount; Index++) {
        
        if((MenuData[Index].Attribute != AMI_POSTMENU_ATTRIB_HIDDEN) && (MenuData[Index].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY)) {
            
            //Depending on the value of the token hide of the disabled boot options is done
            PopupBoxSummaryInfo->PtrItems[i] = MenuData[Index] ;
            i++;
        }
    }
    PopupBoxSummaryInfo->HiddenItemCount = Index - i;
    
    
    // Then copy the hidden list
    for(Index = 0; Index < PopupBoxSummaryInfo->ItemCount; Index++) {               
        if((MenuData[Index].Attribute == AMI_POSTMENU_ATTRIB_HIDDEN) || (MenuData[Index].Attribute == AMI_POSTMENU_ATTRIB_EXIT_KEY)) {
            PopupBoxSummaryInfo->PtrItems[i] = MenuData[Index] ;
            i++;
        }
    }
    
    for(Index = 0; Index < PopupBoxSummaryInfo->ItemCount; Index++)
    {
        pBS->CopyMem(&GuiPtrItems[Index], &(PopupBoxSummaryInfo->PtrItems[Index]), sizeof(POSTMENU_TEMPLATE));
    }
    
    if( IsGuiMode == TRUE )
    {
        if(gDeploymentMode) pSelection = 7;
        Status = gEsaInterfaceForTSE->DisplayPostMenu (
                    gHiiHandle,     
                    PopupBoxSummaryInfo->TitleToken, 
                    PopupBoxSummaryInfo->Help1Token,      
                    GuiPtrItems,
                    PopupBoxSummaryInfo->ItemCount ,
                    &pSelection
                );
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] DisplayPostMenu = %r, pSelection = %x \n", Status, pSelection));
        
        if(PopupBoxSummaryInfo->PtrItems[pSelection].ItemToken == STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP))
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  enter Setup \n"));
            
            gEnterSetup = TRUE;
//            PopupBoxCtrl->QuitPopupLoop = 1;
        }
        else if(PopupBoxSummaryInfo->PtrItems[pSelection].Key.Key.ScanCode == SCAN_ESC)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  ESC to boot using defaults \n"));
//            PopupBoxCtrl->QuitPopupLoop = 1;
            
            Status = pRS->SetVariable (L"BootFlow", 
                            &_gBootFlowGuid, 
                            EFI_VARIABLE_BOOTSERVICE_ACCESS,
                            sizeof (gBootFlow),
                            &gBootFlow);
        }
        else if(PopupBoxSummaryInfo->PtrItems[pSelection].Key.Key.ScanCode == SCAN_DELETE)
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "  DELETE to enter deployment mode \n"));
            
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT
            gDeploymentMode = !gDeploymentMode;
#endif
#if defined MAINTENANCE_BOOT_MODE_SUPPORT && MAINTENANCE_BOOT_MODE_SUPPORT
            gMaintenanceMode = !gMaintenanceMode;
#endif
#if DEPLOYMENT_BOOT_MODE_SUPPORT || MAINTENANCE_BOOT_MODE_SUPPORT
            gDisplayAgain = !gDisplayAgain;
#endif

            SetDeploymentModeVar();
            if(!gDeploymentMode) ResetDeploymentMode();
        }
        else
        {
            SetFastBootVarBbsPopupCalled();
            
            LEM_DEBUG (( DEBUG_VERBOSE , "  BootLaunchBootNow %04x \n", PopupBoxSummaryInfo->PtrItems[pSelection].Index));
            Status = BootLaunchBootNow( PopupBoxSummaryInfo->PtrItems[pSelection].Index ,POPUP_MENU_SHOW_ALL_BBS_DEVICES);
        }
        
        MemFreePointer((VOID**)&NewControlInfo);
        MemFreePointer((VOID**)&PopupBoxSummaryInfo->PtrItems);
        MemFreePointer((VOID**)&PopupBoxSummaryInfo);
    }
    else
    {
        if(gExPopupBox.Create((void**)&PopupBoxCtrl) == EFI_SUCCESS) {
            
            Status = gExPopupBox.Initialize(PopupBoxCtrl, PopupBoxSummaryInfo);
            
            // Free allocated init data
            MemFreePointer((VOID**)&NewControlInfo);
            MemFreePointer((VOID**)&PopupBoxSummaryInfo->PtrItems);
            MemFreePointer((VOID**)&PopupBoxSummaryInfo);
    
            if(Status == EFI_SUCCESS ) {
                
                //Set default selection, make sure it is not hidden or non-focused
                if((PopupBoxCtrl->PtrItems[pSelection].Attribute != AMI_POSTMENU_ATTRIB_HIDDEN) &&
                (PopupBoxCtrl->PtrItems[pSelection].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY) &&
                (PopupBoxCtrl->PtrItems[pSelection].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS)) {
                    PopupBoxCtrl->Sel = pSelection; 
                }
                else {
                    //Find the next selectable item...
                    for(Index = 0; Index < PopupBoxCtrl->ItemCount; Index++) {
                        if((PopupBoxCtrl->PtrItems[Index].Attribute != AMI_POSTMENU_ATTRIB_HIDDEN) &&
                        (PopupBoxCtrl->PtrItems[Index].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY) &&
                        (PopupBoxCtrl->PtrItems[Index].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS)) {
                            PopupBoxCtrl->Sel = Index;
                            break;
                        }   
                    }
                }
    
                //Display everything to the internal screen buffer
                PopupBoxCtrl->QuitPopupLoop = 0 ;    
                Status = gExPopupBox.SetCallback(PopupBoxCtrl, NULL, (OBJECT_CALLBACK)_ExPopupBoxCallback, NULL);
                //Status = gExPopupBox.Draw(PopupBoxCtrl);
                
                //MouseStop();
                //DoRealFlushLines();
                //MouseRefresh();
                
                while(!PopupBoxCtrl->QuitPopupLoop) {
#if defined LENOVO_TSE_BUILD
                    if(Action->Input.Type != ACTION_TYPE_NULL)
                        gAction.ClearAction(Action);
#endif
                    MouseStop();    
                    DoRealFlushLines();
                    MouseRefresh();
                    gExPopupBox.Draw(PopupBoxCtrl);
                    
#if defined LENOVO_TSE_BUILD
                    if(gAction.GetAction(Action) != EFI_SUCCESS )
                        continue;
#endif
                    
                    Status = gExPopupBox.HandleAction(PopupBoxCtrl, Action);
                    
                    if(ControlActionAbort == MapControlKeysHook(Action->Input.Data.AmiKey))
                    {
                        LEM_DEBUG (( DEBUG_VERBOSE , "  ESC to boot using defaults \n"));
                        
                        if(gDeploymentMode || gMaintenanceMode)
                            pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
                        else
                            PopupBoxCtrl->QuitPopupLoop = 1;
                        
                        Status = pRS->SetVariable (L"BootFlow", 
                                        &_gBootFlowGuid, 
                                        EFI_VARIABLE_BOOTSERVICE_ACCESS,
                                        sizeof (gBootFlow),
                                        &gBootFlow);
                    }
                    
                    if(gDisplayAgain) break;
                    
                }
            }
        }
        
        //Enable the following cleanup code if it going to come out this loop.
        gExPopupBox.Destroy(PopupBoxCtrl, TRUE);
        PopupBoxCtrl = NULL;
#if defined LENOVO_TSE_BUILD
        gAction.Destroy(Action, TRUE );
#endif
        MouseStop(); 
        FlushLines(0, gMaxRows - 1);
        DoRealFlushLines(); 
        MouseRefresh(); 
    }
	
    if(gDisplayAgain)
    {
        MemFreePointer((VOID**)&PreMenuBuffer);
        ExPopupMenuDisplayHook(); 
    }

    return EFI_SUCCESS;
}

/**
    GetCurrentExBootSequence

    @param EX_BOOT_SEQUENCE_ITEM **Buffer
    @param UINT16                 *Count
    
    @retval 
    
**/
EFI_STATUS 
GetCurrentExBootSequence(EX_BOOT_SEQUENCE_ITEM **Buffer, UINT16 *Count)
{
    EFI_STATUS Status = EFI_SUCCESS;
    UINTN Size = 0;

    *Buffer = VarGetNvramName(ExPrimaryBootSequenceVarName, &gExBootManagerGuid, NULL, &Size);
    
    *Count = (UINT16)(Size/sizeof(EX_BOOT_SEQUENCE_ITEM));

    return Status; 
}

/**
    SetScreenStatus

    @param NULL
    
    @retval 
    
**/
EFI_STATUS 
SetScreenStatus()
{
    EFI_STATUS Status = EFI_SUCCESS;

    SetDesiredTextMode();
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
    
#if defined LENOVO_TSE_BUILD
    StyleInit();
#endif

    return Status; 
}

/**
    BootDataIndex

    @param UINT16 BootNumber
    
    @retval 
    
**/
UINT16 
BootDataIndex(UINT16 BootNumber)
{
    UINT8 i = 0, NotFind = 0xff;
    BOOT_DATA *BootData = NULL;

    for(i = 0; i < gBootOptionCount; i++) {
        BootData = &gBootData[i];
        if(BootData->Option == BootNumber)
            return i;
    }

    return NotFind; 
}

/**
    ExPopupMenuDisplayHook

    @param NULL
    
    @retval 
    
**/
VOID 
ExPopupMenuDisplayHook(VOID)
{
    EFI_STATUS Status = EFI_SUCCESS;
    EX_BOOT_SEQUENCE_ITEM *ExBootSequenceItem = NULL;
    UINTN ExBootSequenceSize = 0;
    UINT16 BootSequenceItemCout = 0;
    EXPOPUPBOX_TEMPLATE *PreMenuBuffer = NULL; 
    UINT16 Index = 0;
    UINT16 BufferIndex = 0;
    CHAR16 *TypeString = NULL;
    CHAR16 String[100] = {0};
    EX_BOOT_ITEM_STRUCT *ItemBuffer = NULL;
    UINT16 i = 0, j = 0;
    UINT16 Selection = 1;//0xFF;
    BOOLEAN IsGuiMode =FALSE ;
    UINT16  wBlankLine = 2;   //Blank one line above "Legacy Boot Options:"
                              //Blank one line above "Enter Setup"
    
    
    //TODO 
    //deployment boot mode 
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] ExPopupMenuDisplayHook entry "));
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  >>+  
    do{
        UINT16              PcdLnvRequirePswAtReadyToBoot = 0;
        UINT32              gBootFlow = BOOT_FLOW_CONDITION_NORMAL;
        ESCKEYPRESS_FLAG    StoreEscKeyFlag;
        UINTN               VarSize = sizeof(ESCKEYPRESS_FLAG);
        Status = pRS->GetVariable( SetupPwdEscKeyPressedVarName, &gLenovoGlobalVariableGuid, NULL, &VarSize, &StoreEscKeyFlag);
        if(EFI_ERROR(Status)) StoreEscKeyFlag.ESCKeyPressFlag = 0 ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]ESCKeyPressFlag = %x ,Status = %r \n",StoreEscKeyFlag.ESCKeyPressFlag , Status )) ;
        PcdLnvRequirePswAtReadyToBoot = PcdGet16(LnvRequirePswAtReadyToBootEnterMebx);
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] PcdLnvRequirePswAtReadyToBoot = %x ",PcdLnvRequirePswAtReadyToBoot));
        if ( PcdLnvRequirePswAtReadyToBoot & BIT3 || (StoreEscKeyFlag.ESCKeyPressFlag == 1) )
        {
            Status = pRS->SetVariable (L"BootFlow", 
                            &_gBootFlowGuid, 
                            EFI_VARIABLE_BOOTSERVICE_ACCESS,
                            sizeof (gBootFlow),
                            &gBootFlow);
            PcdLnvRequirePswAtReadyToBoot &= ~BIT3 ;
            PcdSet16(LnvRequirePswAtReadyToBootEnterMebx, PcdLnvRequirePswAtReadyToBoot);
            LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] PcdLnvRequirePswAtReadyToBoot = %x ",PcdLnvRequirePswAtReadyToBoot));
            return ;
        }
    }while(FALSE);
//EIP612571 [Lenovo][USI][M90a-2] Add "Issue Related to BIOS Password At Boot Device List" patch  <<+	
    Status =    InitEsaTseInterfaces ();
    if (!EFI_ERROR (Status))
    {
        IsGuiMode = TRUE;
    }
    
    //ESA F12 POPUP MENU
    if(IsGuiMode == FALSE )
    {
        Status = SetScreenStatus();
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  IsGuiMode = %x \n",IsGuiMode));
    Status = GetCurrentExBootSequence(&ExBootSequenceItem, &BootSequenceItemCout);

    Status = pBS->LocateProtocol(&gExBootItemDispatcherProtocolGuid, NULL, &gExBootItemDispatcherProtocol);
    if(EFI_ERROR(Status)) return;

#if POPUP_MENU_ENTER_SETUP
    //Allocate buffer
    PreMenuBuffer = EfiLibAllocateZeroPool(sizeof(EXPOPUPBOX_TEMPLATE) * (BootSequenceItemCout+1 + wBlankLine));
#else
    //Allocate buffer
    PreMenuBuffer = EfiLibAllocateZeroPool(sizeof(EXPOPUPBOX_TEMPLATE) * BootSequenceItemCout + wBlankLine);
#endif    
    
    for(i = 0; i < BootSequenceItemCout; i++) {
        
        TypeString = GetItemTypeString(&ExBootSequenceItem[Index]);
        
        pBS->SetMem(String, 100, 0);
        if((&ExBootSequenceItem[Index])->ItemType == EX_EXCLUDE_SUBTITLE) break;
        
        if((&ExBootSequenceItem[Index])->Status != EX_INVISABLE_TITLE || \
           ((&ExBootSequenceItem[Index])->ItemType == EX_UEFI_SUBTITLE && ((&ExBootSequenceItem[(&ExBootSequenceItem[Index])->PostIndex])->ItemType != EX_BLANK_SUBTITLE)) || \
           ((&ExBootSequenceItem[Index])->ItemType == EX_LEGACY_SUBTITLE && ((&ExBootSequenceItem[(&ExBootSequenceItem[Index])->PostIndex])->ItemType != EX_BLANK_SUBTITLE))) {
            
            if((&ExBootSequenceItem[Index])->Status == EX_VISABLE_TITLE) {
                SPrint(String, 100, L"%s",TypeString);
            }else {
                Status = gExBootItemDispatcherProtocol->GetExBootItem((&ExBootSequenceItem[Index])->OptionNum, &ItemBuffer);
                if(!EFI_ERROR(Status)) {
                    if((&ExBootSequenceItem[Index])->ItemType == EX_PCIE_SLOT_DEVICE && ItemBuffer->TypeString != NULL){
                        SPrint(String, 100, L"%s-[%s]", ItemBuffer->TypeString, ItemBuffer->String);
                    }else{
                        SPrint(String, 100, L"%s %d-[%s]",TypeString, ItemBuffer->Index, ItemBuffer->String);
                    }
                }else {
                    SPrint(String, 100, L"%s",TypeString);
                }
            }
            
            //Blank one line above "Legacy Boot Options:"
            if((&ExBootSequenceItem[Index])->Status == EX_VISABLE_TITLE && (&ExBootSequenceItem[Index])->ItemType == EX_LEGACY_SUBTITLE)
            {
                PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
                PreMenuBuffer[BufferIndex].Index = 0xff;
                PreMenuBuffer[BufferIndex].ItemToken = STRING_TOKEN(STR_LEM_TSE_EMPTY);
                PreMenuBuffer[BufferIndex].Callback = (VOID*)NULL;
                PreMenuBuffer[BufferIndex].CallbackContext = (VOID*)NULL;
                BufferIndex++;
            }
            
            if(!gDeploymentMode || \
                    ((&ExBootSequenceItem[Index])->ItemType != EX_SATA_DEVICE && \
                     (&ExBootSequenceItem[Index])->ItemType != EX_PCIE_SLOT_DEVICE && \
                     (&ExBootSequenceItem[Index])->ItemType != EX_VMD_DEVICE ) )
            {
            
            if((&ExBootSequenceItem[Index])->Status == EX_VISABLE_TITLE) {
                PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
                PreMenuBuffer[BufferIndex].Index = 0xff;
            }else {
                PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;
                PreMenuBuffer[BufferIndex].Index = BootDataIndex((&ExBootSequenceItem[Index])->OptionNum);
            }
            PreMenuBuffer[BufferIndex].ItemToken = HiiAddString(gHiiHandle, String);
            PreMenuBuffer[BufferIndex].Callback = (VOID*)NULL;
            PreMenuBuffer[BufferIndex].CallbackContext = (VOID*)NULL;
            BufferIndex++;
            }          
        }
        
        if((&ExBootSequenceItem[Index])->ItemType == EX_BLANK_SUBTITLE) {
            
            if((&ExBootSequenceItem[Index])->ItemLinked.Junction == 0xff) {
                break;
            }
            Index = (&ExBootSequenceItem[Index])->ItemLinked.Junction;
        }else {
            Index = (&ExBootSequenceItem[Index])->PostIndex;
        }
    }
    
    //Blank one line above "Enter Setup"
    PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
    PreMenuBuffer[BufferIndex].Index = 0xff;
    PreMenuBuffer[BufferIndex].ItemToken = STRING_TOKEN(STR_LEM_TSE_EMPTY);
    PreMenuBuffer[BufferIndex].Callback = (VOID*)NULL;
    PreMenuBuffer[BufferIndex].CallbackContext = (VOID*)NULL;
    BufferIndex++;
    
#if defined POPUP_MENU_SECURE_WIPE && POPUP_MENU_SECURE_WIPE ==1
    if(IsGuiMode == FALSE ){
		Size = sizeof(SetupData);
    	Status = pRS->GetVariable(L"Setup", &SetupGuid, NULL, &Size, &SetupData);
       
    	if(SetupData.SecureWipeEnable==1){
        	PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;
        	PreMenuBuffer[BufferIndex].Index = 0xff;
        	PreMenuBuffer[BufferIndex].ItemToken = STRING_TOKEN(STR_POPUP_MENU_SECURE_WIPE);
        	PreMenuBuffer[BufferIndex].Callback = (VOID*)NULL;
        	PreMenuBuffer[BufferIndex].CallbackContext = (VOID*)NULL;
        	BufferIndex++;
		}
    }
#endif  
#if POPUP_MENU_ENTER_SETUP
    PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;
    PreMenuBuffer[BufferIndex].Index = 0xff;
    PreMenuBuffer[BufferIndex].ItemToken = STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP);
    PreMenuBuffer[BufferIndex].Callback = (VOID*)NULL;
    PreMenuBuffer[BufferIndex].CallbackContext = (VOID*)NULL;
    BufferIndex++;
#endif
    
    if( IsGuiMode == TRUE )
    {
        //ESC
        PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreMenuBuffer[BufferIndex].Index = 0xff;
        PreMenuBuffer[BufferIndex].ItemToken = STRING_TOKEN(STR_EMPTY_STRING);
        PreMenuBuffer[BufferIndex].Callback = (VOID*)NULL;
        PreMenuBuffer[BufferIndex].CallbackContext = (VOID*)NULL;
        PreMenuBuffer[BufferIndex].Key.Key.ScanCode = SCAN_ESC;
        PreMenuBuffer[BufferIndex].Key.Key.UnicodeChar = 0;
        PreMenuBuffer[BufferIndex].Key.KeyShiftState = 0;
        BufferIndex ++;
        
        //DEL
        PreMenuBuffer[BufferIndex].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreMenuBuffer[BufferIndex].Index = 0xff;
        PreMenuBuffer[BufferIndex].ItemToken = STRING_TOKEN(STR_EMPTY_STRING);
        PreMenuBuffer[BufferIndex].Callback = (VOID*)NULL;
        PreMenuBuffer[BufferIndex].CallbackContext = (VOID*)NULL;
        PreMenuBuffer[BufferIndex].Key.Key.ScanCode = SCAN_DELETE;
        PreMenuBuffer[BufferIndex].Key.Key.UnicodeChar = 0;
        PreMenuBuffer[BufferIndex].Key.KeyShiftState = 0;
        BufferIndex ++;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  BufferIndex = %d ",BufferIndex));
    Status = DrawPopupMenu(PreMenuBuffer, BufferIndex, IsGuiMode);
    
    return;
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
