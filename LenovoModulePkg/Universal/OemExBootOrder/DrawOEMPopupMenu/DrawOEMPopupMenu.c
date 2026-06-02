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
// $Archive: \LenovoPkg\Universal\OemExBootOrder\DrawOEMPopupMenu\DrawOEMPopupMenu.c $
//
// $Author:  $
//
// $Revision:  $
//
// $Date:  $
//
//******************************************************************************
//******************************************************************************
// Revision History
// ----------------
// $Log: \LenovoPkg\Universal\OemExBootOrder\DrawOEMPopupMenu\DrawOEMPopupMenu.c $
// 1. 2016/3/26 17:49:00 IvanHu $
//   Improve.
// 
//******************************************************************************

/** 
  Name: DrawOEMPopupMenu.c
  
  Description: 
         
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include "minisetup.h"
#include "Library\OEMEMLib.h"
#include "ListBox.h"
#include <Setup.h>
#include "DrawOEMPopupMenu.h"
#include <Library\OEMEMLib.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <OemExBootOrderCommon.h>
#include <CollectBootInfo.h>
#include <LEMCommonDef.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include <..\OemExBootOrder.h>
#include <Library\MemoryAllocationLib.h>
#include <OemExBootOrderElink.h>
#include <GenericVar.h>
#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT == 1
#include <AmiModulePkg\Ofbd\Ofbd.h>
#endif
#if defined POST_TIME_TUNING_SUPPORT && POST_TIME_TUNING_SUPPORT
#include <FastBoot2.h>
#endif
#include <LEMTseEsa.h>
//tinglu>>
#include <Protocol\LoadSecureWipeAppProtocol.h>
//tinglu<<
#include EFI_PROTOCOL_DEFINITION(BlockIo)
#include EFI_PROTOCOL_DEFINITION(DiskIo)

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gExBootManagerGuid;
extern BOOT_TABLE_STRUCT gBootTable[];
extern UINTN gBootTableCount;
extern VOID ClearGrphxScreen(void);
extern BOOLEAN  LEMIsCsmOff();
extern VOID ResetBootOrderBeforeBootLaunch();
extern UINT8 GetBootOrderItemType(BOOT_ORDER_ITEM *BootOrderItem, UINT16 *BootOrderCount, UINT16 GroupIndex);
extern UINT32  gBootFlow;

#if ESA_BUILD_AS_SEPARATE_DRIVER
#else
extern BOOLEAN ScrollBarMoveAction;
#endif

#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static BOOLEAN            gStartUpMenuESCKey  = FALSE;
static UINTN              Size;
static SETUP_DATA         SetupData;
static EFI_GUID           SetupGuid = SETUP_GUID;
static EFI_EVENT          YesNoMsgBoxTimer = NULL;
static UINT8  		      YesNoMsgBoxTimerCount;
static BOOLEAN            FlashYesNoMsgBoxScreen = FALSE;
static BOOLEAN            gEnterCapsuleUpdateMenu = FALSE;   //DO NOT MODIFY !!!
static UINT16             gCapsuleUpdateListBoxSel = 0;
static BOOLEAN            gDisplayAgain = FALSE;  
static BOOLEAN            gClearOneTimes = FALSE;
static BOOLEAN            gDeploymentBootMode = FALSE; 
static BOOLEAN            gMaintenanceBootMode = FALSE; 
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define YES_SELECTION   0
#define NO_SELECTION    0xff

#define SELECTED_ATTRIB         EFI_BACKGROUND_LIGHTGRAY | EFI_BLUE
#define NOT_SELECTED_ATTRIB     EFI_BACKGROUND_BLUE | EFI_WHITE

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
typedef struct _POPUP_MENU_CAPSULE_UPDATE_STR{
    EFI_HANDLE          Handle;
    UINTN               PopupMenuCapsuleUpdateDirIndex;
}POPUP_MENU_CAPSULE_UPDATE_STR;

CHAR16* PopupMenuCapsuleUpdateDirList[] = {
        POPUP_MENU_CAPSULE_UPDATE_DIR
        NULL
};

POPUP_MENU_CAPSULE_UPDATE_STR PopupMenuCapsuleUpdateStr[OEM_DEVICE_DEFAULT_COUNT] = {0};

EFI_STATUS DrawPopupCapsuleUpdateMenu( VOID );
EFI_STATUS DrawOEMBootSequPopupMenu( VOID );
static VOID DrawMiddleLine(UINTN Col, UINTN Row, UINTN Length, UINT8 Attrib );

#if defined POST_TIME_TUNING_SUPPORT && POST_TIME_TUNING_SUPPORT
VOID 
EFIAPI 
FastBootBbsBootHook(VOID);
#endif
 
/**
    Procedure:   SetDeploymentBootModeVar
    Description:  
    
    @param  
    
    @retval 
**/
VOID
SetDeploymentBootModeVar()
{
    EFI_STATUS Status = EFI_SUCCESS;
//    UINTN Size;
    
    Size = sizeof(UINT8);
    
    if(gDeploymentBootMode) {
        Status = pRS->SetVariable(L"DeploymentMode",
                              &gLenovoGlobalVariableGuid, 
                              VARATTRIBUTES_BS_RS,
                              Size,
                              &gDeploymentBootMode);
    }
    
    if(gMaintenanceBootMode) {
        Status = pRS->SetVariable(L"MaintenanceMode",
                              &gLenovoGlobalVariableGuid, 
                              VARATTRIBUTES_BS_RS,
                              Size,
                              &gMaintenanceBootMode);
    }
}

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

/**
    Procedure:   GetFileLength
    Description: Function to Get EFI_FILE Length.
    
    @param  UINT16 index
    
    @retval 
**/
static
UINTN
GetFileLength (
  IN EFI_FILE_HANDLE              FHand
  )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_FILE_INFO               *Buffer = NULL;
    UINTN                       BufferSize;

    ///
    /// Initialize for GrowBuffer loop
    ///
    BufferSize  = SIZE_OF_EFI_FILE_INFO + 200;
    
    ///
    /// Call the real function
    ///
    do {
        Buffer = EfiLibAllocateZeroPool(BufferSize);
        Status = FHand->GetInfo (
                        FHand,
                        &gEfiFileInfoGuid,
                        &BufferSize,
                        Buffer
                        );
        if (!EFI_ERROR (Status)) {
            break;
        }
        if (Status != EFI_BUFFER_TOO_SMALL) {
            MemFreePointer((VOID**)&Buffer);
            break;
        }
        MemFreePointer((VOID**)&Buffer);
    } while (TRUE);

    if (Buffer) {
        BufferSize = Buffer->FileSize;
        MemFreePointer((VOID**)&Buffer);
    }  else {
        BufferSize = 0;
    }
    
    return BufferSize;
}
 
/**
    Procedure:   ShowInvalidCapsuleImageMsgBox
    Description:  
    
    @param  
    
    @retval 
**/
static
VOID
ShowInvalidCapsuleImageMsgBox()
{
    UINT8                       ColorAttrib = 0;
    CHAR16                      *WarningStr = HiiGetString( gHiiHandle, STRING_TOKEN(STR_POPUPMENU_CAPSULE_UPDATE) );
    CHAR16                      *CheckFUImageFailStr = HiiGetString( gHiiHandle, STRING_TOKEN(STR_INVALID_POPUPMENU_UPGRADE_IMAGE) );
    CHAR16                      *ContinueStr = L"Press Any Key to Continue";
    UINTN                       MaxStrlen;
    UINTN                       X,Y;
    UINTN                       gMaxX, gMaxY;
    UINTN                       WindowXMaxLen = 50;
    UINTN                       WindowYMaxLen = 8;
    
    ColorAttrib = EFI_BACKGROUND_RED | EFI_WHITE;
    MaxStrlen = MAX( Wcslen(WarningStr), Wcslen(CheckFUImageFailStr) );
    MaxStrlen = MAX( MaxStrlen, Wcslen(ContinueStr) );
    
    if(MaxStrlen%2 != 0) MaxStrlen += 1;
    
    // Query the screen resolution
    gST->ConOut->QueryMode(gST->ConOut,gST->ConOut->Mode->Mode, &gMaxX, &gMaxY);
    
    X = (gMaxX-WindowXMaxLen)/2;
    Y = (gMaxY-WindowYMaxLen)/2;
    
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
    
    DrawWindow( X, Y, WindowXMaxLen,WindowYMaxLen, ColorAttrib, TRUE, TRUE );
    DrawMiddleLine( X, Y+2, WindowXMaxLen, ColorAttrib);
    
    ColorAttrib = EFI_BACKGROUND_RED | EFI_WHITE;
    DrawStringWithAttribute( X+(WindowXMaxLen-Wcslen(WarningStr))/2, Y + 1, WarningStr, ColorAttrib );
    DrawStringWithAttribute( X+(WindowXMaxLen-MaxStrlen)/2, Y + 3, CheckFUImageFailStr, ColorAttrib );
    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_WHITE;
    DrawStringWithAttribute( X+(WindowXMaxLen-Wcslen(ContinueStr))/2, Y + 5, ContinueStr, ColorAttrib );
    
    FlushLines(0, gMaxY-1);
    DoRealFlushLines();
    
    return;
}
 
/**
    Procedure:   UpdateTimerCount
    Description:  Timer Event CallBack Function To Update Timer Count
    
    @param  IN EFI_EVENT Event, 
    @param  IN VOID *Context
    
    @retval 
**/
static 
VOID
UpdateTimerCount(
    IN EFI_EVENT Event, 
    IN VOID *Context
)
{
    YesNoMsgBoxTimerCount--;
    FlashYesNoMsgBoxScreen = TRUE;
    
    return;
}
 
/**
    Procedure:   DrawMiddleLine
    Description: Draw a line.
    
    @param   UINTN Col, 
    @param   UINTN Length, 
    @param   UINT8 Attrib 
    
    @retval 
**/
static
VOID
DrawMiddleLine(UINTN Col, UINTN Row, UINTN Length, UINT8 Attrib )
{
    DrawLineWithAttribute( Col, Row, 1, BOXDRAW_VERTICAL_RIGHT, Attrib);
    DrawLineWithAttribute( Col+1, Row, Length-2, BOXDRAW_HORIZONTAL, Attrib);
    DrawLineWithAttribute( Col+Length-1, Row, 1, BOXDRAW_VERTICAL_LEFT, Attrib);
    
    return;
}
 
/**
    Procedure:   WaitForOneKey
    Description: Wait for pressing key.
    
    @param AMI_EFI_KEY_DATA *AmiKey
    
    @retval 
**/
static
VOID
WaitForOneKey(AMI_EFI_KEY_DATA *AmiKey)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    AMI_EFIKEYCODE_PROTOCOL     *pKeyCodeProtocol = NULL;
    EFI_GUID gAmiEfiKeycodeProtocolGuid = AMI_EFIKEYCODE_PROTOCOL_GUID;
    UINT8    TimeCount;

    if(!pKeyCodeProtocol){
        while(1){
            Status = gBS->HandleProtocol(gST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
            if(!EFI_ERROR(Status)) break;
        }
    }

    if ( pKeyCodeProtocol != NULL )
    {
        TimeCount = YesNoMsgBoxTimerCount;
        while(TRUE)
        {
            Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, AmiKey );
            if(! EFI_ERROR( Status )){
                break;
            }
            if(TimeCount != YesNoMsgBoxTimerCount){
                break;
            }
        }
    }
    
    return;
}
 
/**
    Procedure:   StopTimer
    Description: Function To stop Timer Count
    
    @param  
    
    @retval 
**/
static 
VOID
StopTimer()
{
    TimerStopTimer(&YesNoMsgBoxTimer);
    YesNoMsgBoxTimerCount = 0;
    
    return;
}

/**
    Procedure:   ShowYesNoMsgBox
    Description:  Dispaly a YES/NO message box with a TimeOut(second), if timeOut=0
                 means no timeout, will always wait user's selection
                 
    @param  IN  CHAR16 *title,
    @param  IN  CHAR16 *text,
    @param  IN  UINT8  timeOut
    
    @retval 
**/
static
UINT8
ShowYesNoMsgBox(
    IN  CHAR16 *title,
    IN  CHAR16 *text,
    IN  UINT8  timeOut //second
){
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       gMaxX, gMaxY;
    UINTN                       CurrentX,CurrentY;
    UINTN                       WindowXMaxLen = 50;
    UINTN                       WindowYMaxLen = 8;
    VOID                        *ScreenBuffer = NULL;
    UINTN                       YesXPosition = 0;
    UINTN                       NoXPosition = 0;
    UINTN                       TextLen = 0;
    CHAR16                      *YesStr = L"[Yes]";
    CHAR16                      *NoStr = L"[No]";
    CHAR16                      *TimeCountString = L" 99 ";
    UINT8                       ColorAttrib = 0;
    UINT8                       YesColorAttrib ;
    UINT8                       NoColorAttrib ;
    UINT8                       Selection = NO_SELECTION ; // 0: YES , other : NO
    AMI_EFI_KEY_DATA            AmiKey;
    EFI_TPL                     CurrentTpl = 0;
    
    CurrentTpl = gBS->RaiseTPL( TPL_HIGH_LEVEL ); //we store the current TPL
    gBS->RestoreTPL( TPL_APPLICATION); //setting the TPL level as application Level TPL
    
    // Query the screen resolution
    gST->ConOut->QueryMode(gST->ConOut,gST->ConOut->Mode->Mode, &gMaxX, &gMaxY);
    
    // Set the position of box
    CurrentX = (gMaxX-WindowXMaxLen)/2;
    CurrentY = (gMaxY-WindowYMaxLen)/2;
    
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
    
    TextLen = Wcslen(text);
    YesXPosition = CurrentX+(WindowXMaxLen/2) -5;
    NoXPosition = CurrentX+(WindowXMaxLen/2)  +5 ;
    
    // Default selection is NO 
    YesColorAttrib = NOT_SELECTED_ATTRIB;
    NoColorAttrib = SELECTED_ATTRIB; 
    
    // Draw Msgbox
    ColorAttrib = EFI_BACKGROUND_BLUE | EFI_WHITE;
    DrawWindow( CurrentX, CurrentY, WindowXMaxLen,WindowYMaxLen, EFI_BACKGROUND_BLUE | EFI_WHITE, TRUE, FALSE ); 
    DrawStringWithAttribute( CurrentX+(WindowXMaxLen-Wcslen(title))/2, CurrentY + 1, title, ColorAttrib ); //title
    DrawMiddleLine(CurrentX, CurrentY+2, WindowXMaxLen, ColorAttrib);
    
    DrawStringWithAttribute(CurrentX+(WindowXMaxLen-TextLen)/2, CurrentY + 4, text, ColorAttrib ); //text
    
    DrawStringWithAttribute(YesXPosition, CurrentY + 6, YesStr , YesColorAttrib); //Yes string
    DrawStringWithAttribute(NoXPosition, CurrentY + 6, NoStr , NoColorAttrib); //No string ,default is no
    
    if(timeOut)
        Swprintf(TimeCountString, L" %02d ", timeOut);
    DrawStringWithAttribute(CurrentX+(WindowXMaxLen-Wcslen(TimeCountString))/2, CurrentY + 7, TimeCountString , ColorAttrib); // timer count
    
    FlushLines(0, gMaxY-1);
    DoRealFlushLines();
    
    // Create a timeout count
    if(timeOut){
        YesNoMsgBoxTimerCount = timeOut;
        Status = TimerCreateTimer( &YesNoMsgBoxTimer, UpdateTimerCount, NULL, TimerPeriodic, TIMER_ONE_SECOND, EFI_TPL_CALLBACK );
        if(EFI_ERROR(Status)) goto Exit;
    }
    
    while(TRUE)
    {
        WaitForOneKey(&AmiKey);
        if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN){
            break;
        }
        
        if(AmiKey.Key.ScanCode == SCAN_LEFT){ //left yes
            if(Selection!=YES_SELECTION){
                Selection = YES_SELECTION;
                YesColorAttrib = SELECTED_ATTRIB;
                NoColorAttrib = NOT_SELECTED_ATTRIB;
                FlashYesNoMsgBoxScreen = TRUE;
            }
        }
        
        if(AmiKey.Key.ScanCode == SCAN_RIGHT){ //right no
            if(Selection != NO_SELECTION){
                Selection = NO_SELECTION;
                YesColorAttrib = NOT_SELECTED_ATTRIB;
                NoColorAttrib = SELECTED_ATTRIB;
                FlashYesNoMsgBoxScreen = TRUE;
            }
        }
        
        if(FlashYesNoMsgBoxScreen){
            Swprintf(TimeCountString, L" %02d ", YesNoMsgBoxTimerCount);
            DrawStringWithAttribute(YesXPosition, CurrentY + 6, YesStr , YesColorAttrib); //Yes string
            DrawStringWithAttribute(NoXPosition, CurrentY + 6, NoStr , NoColorAttrib); //No string ,default is no
            DrawStringWithAttribute(CurrentX+(WindowXMaxLen-Wcslen(TimeCountString))/2, CurrentY + 7, TimeCountString , ColorAttrib); // timer count
            
            FlushLines(0, gMaxY-1); 
            DoRealFlushLines();
            FlashYesNoMsgBoxScreen = FALSE;
        }
        
        if( timeOut>0 && YesNoMsgBoxTimerCount == 0) {
            // TimeOut
            Selection = NO_SELECTION;
            break;
        }
    }
    
    StopTimer();
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
    
Exit:
    gBS->RaiseTPL( TPL_HIGH_LEVEL ); // Raising the TPL before reverting back as TPL may be changes in between
    gBS->RestoreTPL( CurrentTpl );  //reverting back the original TPL
    
    return Selection;
}
 
/**
    Procedure:   PopupMenuCapsuleUpdateAfuCmd
    Description: Function to handle Popup Capsule Update Afu CMD
    
    @param  
    
    @retval 
**/
void
PopupMenuCapsuleUpdateAfuCmd()
{
#if defined OFBDWrapper_SUPPORT && OFBDWrapper_SUPPORT    
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT32                      PopupCapsuleCmd = OFBD_TC_CFG_N | OFBD_TC_CFG_R | OFBD_TC_CFG_SETUPRESERVE; //Afu Cmd /r /sp
    UINTN                       AfudosCommandSize = 0;
    

    AfudosCommandSize = sizeof(UINT32);
    Status = pRS->SetVariable(LemAfudosCommandVarName,
            &gLenovoGlobalVariableGuid, 
            VARATTRIBUTES_NV_BS_RS,
            AfudosCommandSize,
            &PopupCapsuleCmd );
#endif
    
    return;
}
//Tinglu porting>>
#if defined POPUP_MENU_SECURE_WIPE && POPUP_MENU_SECURE_WIPE ==1
HandlePopupMenuEnterSecureWipeAction()
{
    EFI_STATUS Status;
    LOAD_SECURE_WIPE_APP_PROTOCOL    *LoadSecureWipeAppProtocol = NULL;
    EFI_GUID LoadSecureWipeAppProtocolGuid = LOAD_SECURE_WIPE_APP_PROTOCOL_GUID;
    Status = pBS->LocateProtocol(&LoadSecureWipeAppProtocolGuid,NULL, &LoadSecureWipeAppProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE,"[Secure Wipe] Locate LoadSecureWipeAppProtocol = %r \n ",Status));
    Status = LoadSecureWipeAppProtocol->LoadSecureWipeApp();
    LEM_DEBUG (( DEBUG_VERBOSE,"[Secure Wipe]LoadSecureWipeApp status %r \n ",Status));
}
#endif
//Tinglu porting<<
 
/**
    Procedure:   HandlePopupMenuCapsuleUpdateAction
    Description: Function to handle Popup Capsule Update actions.

    @param  UINT16 index
    
    @retval 
**/
EFI_STATUS
HandlePopupMenuCapsuleUpdateAction(
    UINT16 index
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_HANDLE                  Handle;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL;
    EFI_GUID                    gSimpleFileSystemGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_FILE_PROTOCOL           *pRootFile = NULL;
    EFI_FILE_PROTOCOL           *pFile = NULL;
    UINTN                       BufferSize;
    VOID                        *Buffer = NULL;
    EFI_CAPSULE_HEADER          *CapsuleHeaderArray[2];
    UINT64                      MaxCapsuleSize;
    EFI_RESET_TYPE              ResetType;
    UINT8                       Selection = 0xff;
    AMI_EFI_KEY_DATA            AmiKey;
    EFI_TPL                     CurrentTpl = 0;
    
    EFI_CAPSULE_BLOCK_DESCRIPTOR        *BlockDescriptors;
    
    Selection = ShowYesNoMsgBox(HiiGetString( gHiiHandle, STRING_TOKEN(STR_POPUPMENU_CAPSULE_UPDATE) ),
            HiiGetString( gHiiHandle, STRING_TOKEN(STR_CONFIRM_POPUPMENU_UPGRADE_CAPSULE) ), 10);
    if(Selection == NO_SELECTION) goto Exit;
    
    LEM_DEBUG (( DEBUG_VERBOSE,"[Lenovo Boot Sequence] HandlePopupMenuCapsuleUpdateAction \n "));
    Handle = PopupMenuCapsuleUpdateStr[index].Handle;
    
    Status = gBS->HandleProtocol (Handle, &gSimpleFileSystemGuid, (VOID **)&FileSystem);
    if (EFI_ERROR (Status)) goto Error;
    
    Status = FileSystem->OpenVolume (FileSystem, &pRootFile);
    if (EFI_ERROR (Status)) goto Error;
    
    pFile = NULL;
    Status = pRootFile->Open (pRootFile, &pFile, PopupMenuCapsuleUpdateDirList[PopupMenuCapsuleUpdateStr[index].PopupMenuCapsuleUpdateDirIndex], EFI_FILE_MODE_READ, 0);
    if (EFI_ERROR (Status)) {
        pRootFile->Close (pRootFile);
        goto Error;
    }
    
    BufferSize = GetFileLength (pFile);
    if (BufferSize == 0) {
        pFile->Close (pFile);
        pRootFile->Close (pRootFile);
        goto Error;
    }
    
    Buffer = AllocateRuntimeZeroPool(BufferSize);
    if (Buffer == NULL) {
        pFile->Close (pFile);
        pRootFile->Close (pRootFile);
        goto Error;
    }
    Status = pFile->Read (pFile, &BufferSize, Buffer);
    pFile->Delete (pFile);
    pRootFile->Close (pRootFile);
    
    CapsuleHeaderArray[0] = (EFI_CAPSULE_HEADER *) Buffer;
    CapsuleHeaderArray[1] = NULL;
    Status = gRT->QueryCapsuleCapabilities(CapsuleHeaderArray, 1, &MaxCapsuleSize, &ResetType);
    if (EFI_ERROR (Status) || (BufferSize > MaxCapsuleSize)) goto Error;
    
    ECSPressRunIntoSetupFlag = TRUE;    //Exit Popup Menu
    
    BlockDescriptors = AllocateRuntimeZeroPool (2 * sizeof (EFI_CAPSULE_BLOCK_DESCRIPTOR));
    if (BlockDescriptors == NULL) goto Error;
    
    BlockDescriptors->Union.DataBlock = (UINTN)Buffer;
    BlockDescriptors->Length  = BufferSize;
    
    if ((CapsuleHeaderArray[0]->Flags & CAPSULE_FLAGS_PERSIST_ACROSS_RESET) != 0) {
        Status = gRT->UpdateCapsule(CapsuleHeaderArray, 1, (UINTN) BlockDescriptors);
        if (EFI_ERROR(Status)) goto Error;
        
        PopupMenuCapsuleUpdateAfuCmd();
        gRT->ResetSystem (ResetType, EFI_SUCCESS, 0, NULL);
        while(1);   //DEAD LOOP
    }else{
        Status = gRT->UpdateCapsule(CapsuleHeaderArray, 1, (UINTN) BlockDescriptors);
        if (EFI_ERROR(Status)) goto Error;
        
        PopupMenuCapsuleUpdateAfuCmd();
    }
    
Exit:
    if(Buffer) MemFreePointer((VOID**)&Buffer);
    return EFI_SUCCESS;
    
Error:
    if(Buffer) MemFreePointer((VOID**)&Buffer);
    
    CurrentTpl = pBS->RaiseTPL( TPL_HIGH_LEVEL ); //we store the current TPL
    gBS->RestoreTPL( TPL_APPLICATION); //setting the TPL level as application Level TPL
    
    ShowInvalidCapsuleImageMsgBox();
    //Any Key Pressed
    WaitForOneKey(&AmiKey);
    
    gBS->RaiseTPL( TPL_HIGH_LEVEL ); // Raising the TPL before reverting back as TPL may be changes in between
    gBS->RestoreTPL( CurrentTpl );  //reverting back the original TPL
    
    return EFI_SUCCESS;
}

#if ESA_BUILD_AS_SEPARATE_DRIVER
#else
#if defined(LENOVO_TSE_BUILD) 
/**
    Procedure:   _OEMUEFIPopupBBSCallback
    Description: 
    
    @param 
    
    @retval 
**/
VOID _OEMUEFIPopupBBSCallback( LISTBOX_DATA *container, LISTBOX_DATA *popupSel, VOID *cookie )
{
	EFI_STATUS 				Status;
	UINT8					UEFIPopupIndex;
    EFI_GUID                guidOEMPopupBootIndex = OEM_POPUP_BOOT_INDEX_VARIABLE_GUID;
 	OEM_POPUP_BOOT_INDEX    *pOEMPopupBootIndex;
	UINTN                   VariableSize;
	LEM_POST_FLAG_PROTOCOL    *PostFlagProtocol = NULL;


	Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
	if(!EFI_ERROR(Status)) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag

    if(cookie == NULL){
        //Press esc key.
		gStartUpMenuESCKey = TRUE;
		return;
	}
    else
    	UEFIPopupIndex = *((UINT8*)cookie);

	gStartUpMenuESCKey = FALSE;

#if POPUP_MENU_ENTER_SETUP
    if(popupSel->PtrItems[*((UINT16*)cookie)].ItemToken == STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP))
    {
        gEnterSetup = TRUE;
		popupSel->QuitPopupLoop = 1;
        return;
    }
#endif
    
    if(POPUP_MENU_CAPSULE_UPDATE)
    {
        if(popupSel->PtrItems[*((UINT16*)cookie)].ItemToken == STRING_TOKEN(STR_POPUPMENU_CAPSULE_UPDATE))
        {
            gEnterCapsuleUpdateMenu = TRUE;
            gCapsuleUpdateListBoxSel = 0;
            popupSel->QuitPopupLoop = 1;
            return;
        }
        
        if(popupSel->PtrItems[*((UINT16*)cookie)].ItemToken == STRING_TOKEN(STR_ENTER_POPUPMENU))
        {
            gEnterCapsuleUpdateMenu = FALSE;
            popupSel->QuitPopupLoop = 1;
            return;
        }
        
        if(gEnterCapsuleUpdateMenu)
        {
            gCapsuleUpdateListBoxSel = *((UINT16*)cookie);
            HandlePopupMenuCapsuleUpdateAction(*((UINT16*)cookie));
            popupSel->QuitPopupLoop = 1;
            return;
        }
    }
//tinglu porting>>   
#if defined POPUP_MENU_SECURE_WIPE && POPUP_MENU_SECURE_WIPE == 1
    if(popupSel->PtrItems[*((UINT16*)cookie)].ItemToken == STRING_TOKEN(STR_POPUP_MENU_SECURE_WIPE))
    {
        HandlePopupMenuEnterSecureWipeAction();
        popupSel->QuitPopupLoop = 1;
        return;
              
    }  
#endif
//tinglu porting<<   
	VariableSize = sizeof(OEM_POPUP_BOOT_INDEX);

	pOEMPopupBootIndex = EfiLibAllocateZeroPool(VariableSize);

	Status = gRT->GetVariable (
         			L"OEMPopupBootIndex",
          			&guidOEMPopupBootIndex,
           			NULL,
           			&VariableSize,
           			pOEMPopupBootIndex
           			);

	if (!EFI_ERROR(Status))
	{				
	    *((UINT16*)cookie) = pOEMPopupBootIndex->BootOrderIndex[UEFIPopupIndex];
	}
	
//LEM_D201500714_FL_EIP225843 Start
	MouseDestroy();
	DoRealFlushLines();
//LEM_D201500714_FL_EIP225843 End
	
	SetDesiredTextMode();
	ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
	StyleInit();


  	if ( cookie != NULL )
	{
  	    SetDeploymentBootModeVar();
        SetFastBootVarBbsPopupCalled();
  	  
		Status = BootLaunchBootNow(*((UINT16*)cookie),POPUP_MENU_SHOW_ALL_BBS_DEVICES);
	}

  	//Press ECS Key from Shell.
	gStartUpMenuESCKey = TRUE;
	popupSel->QuitPopupLoop = 1;

}
 
/**
    Procedure:   POPUPHandleAction
    Description: Function to handle the List Box actions.
    
    @param LISTBOX_DATA *listbox, ACTION_DATA *Data
    
    @retval 
**/
EFI_STATUS POPUPHandleAction( LISTBOX_DATA *listbox, ACTION_DATA *Data)
{
    EFI_STATUS              Status=EFI_SUCCESS; 
    ACTION_DATA             TempData;
    UINT16                  i, start, end ;
    VOID                    *ScreenBuf = NULL;
    EFI_GUID                guidOEMPopupBootIndex = OEM_POPUP_BOOT_INDEX_VARIABLE_GUID;
    OEM_POPUP_BOOT_INDEX    *pOEMPopupBootIndex;
    UINTN                   VariableSize;
 //   UINTN                   Size;
 //   SETUP_DATA              SetupData;
 //   EFI_GUID                SetupGuid = SETUP_GUID;
    
    
    VariableSize = sizeof(OEM_POPUP_BOOT_INDEX);
    pOEMPopupBootIndex = EfiLibAllocateZeroPool(VariableSize);
    Status = gRT->GetVariable (
                    L"OEMPopupBootIndex",
                    &guidOEMPopupBootIndex,
                    NULL,
                    &VariableSize,
                    pOEMPopupBootIndex
                    );
    
   // Size = sizeof(SetupData);
   // Status = pRS->GetVariable(L"Setup", &SetupGuid, NULL, &Size, &SetupData);
    if (EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    
    if(Data->Input.Type == ACTION_TYPE_TIMER)
        Status = EFI_UNSUPPORTED;

    if(Data->Input.Type == ACTION_TYPE_MOUSE)
    {
        Status = MouseListBoxHandleAction( listbox, Data);
    }
    
    if(Data->Input.Type == ACTION_TYPE_KEY && Data->Input.Data.AmiKey.Key.ScanCode == SCAN_DELETE) {
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT
        gDeploymentBootMode = !gDeploymentBootMode;
#endif
#if defined MAINTENANCE_BOOT_MODE_SUPPORT && MAINTENANCE_BOOT_MODE_SUPPORT
        gMaintenanceBootMode = !gMaintenanceBootMode;
#endif
#if DEPLOYMENT_BOOT_MODE_SUPPORT || MAINTENANCE_BOOT_MODE_SUPPORT
        gDisplayAgain = !gDisplayAgain;
#endif
        LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Boot Sequence] POPUPHandleAction gDeploymentBootMode %x gMaintenanceBootMode %x \n",gDeploymentBootMode,gMaintenanceBootMode)) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "  POPUPHandleAction gDisplayAgain %x \n",gDisplayAgain)) ;
        LEM_DEBUG (( DEBUG_VERBOSE, "  POPUPHandleAction gDeploymentBootMode %x \n",gDeploymentBootMode));
        LEM_DEBUG (( DEBUG_VERBOSE, "  POPUPHandleAction gDisplayAgain %x \n",gDisplayAgain));
        return EFI_SUCCESS;
    }
    
    if(Data->Input.Type == ACTION_TYPE_KEY)
    {
        CONTROL_ACTION Action;

        ScrollBarMoveAction = FALSE; 
        
        //Get mapping
        Action = MapControlKeysHook(Data->Input.Data.AmiKey);

        switch(Action)
        {
            //EIP-42124: Add Page up and Page down key in List box
            case ControlActionPageUp:
                if(listbox->Style == POPUP_STYLE_NORMAL)
                {
                    if (listbox->Sel < (listbox->Height-3))
                        listbox->Sel = 0;
                    else
                        listbox->Sel= listbox->Sel - (listbox->Height-3);
                }
                break;
            case ControlActionPageDown:
                if(listbox->Style == POPUP_STYLE_NORMAL)
                {
                    if ((listbox->Sel+(listbox->Height-3)) > (listbox->ItemCount-1))
                        listbox->Sel = (listbox->ItemCount-1);
                    else
                        listbox->Sel= listbox->Sel + (listbox->Height-3);
                }
                break;
            case ControlActionNextUp:
                if ( listbox->Sel > 0 )
                {
                    listbox->Sel--;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    if(SetupData.BootOptionFilter == 2 /* UEFI */)
                    {

                        while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                            if(listbox->Sel == 0){
                                listbox->Sel = listbox->ItemCount-1;
                                break;
                            }
                            listbox->Sel--;
                        }
                    } 
                    else if(SetupData.BootOptionFilter == 1 /* LEGACY */)
                    {
                        while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x01 || pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                            if(listbox->Sel == 0){
                                listbox->Sel = listbox->ItemCount-1;
                                break;
                            }
                            listbox->Sel--;
                        }
                    } 
                    else if(SetupData.BootOptionFilter == 0) //Auto
                    {
                        while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                            if(listbox->Sel == 0){
                                listbox->Sel = listbox->ItemCount-1;
                                break;
                            }
                            listbox->Sel--;
                        }
                    }          
#else
                    // UEFI only
                    while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                        if(listbox->Sel == 0){
                            listbox->Sel = listbox->ItemCount-1;
                            break;
                        }
                        listbox->Sel--;
                    }
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    if(listbox->Style == POPUP_STYLE_BBS)       
                    {                
                        if ( (listbox->PtrItems[listbox->Sel].ItemToken==0) || (listbox->PtrItems[listbox->Sel].Attribute == AMI_POSTMENU_ATTRIB_NON_FOCUS))
                        {   
                            //Send Fake Action...
                            MemCopy(&TempData,Data,sizeof(ACTION_DATA));
                            TempData.Input.Data.AmiKey.Key.ScanCode = SCAN_UP;
                            TempData.Input.Data.AmiKey.Key.UnicodeChar = CHAR_NULL ;
                            gListBox.HandleAction(listbox, &TempData);
                        }
                    }
                }
                else
                {    
                    listbox->Sel = listbox->ItemCount-1;
                }
            break;

            case ControlActionNextDown:
                if ( (INTN)(listbox->Sel) < listbox->ItemCount-listbox->HiddenItemCount - 1 )
                {
                    listbox->Sel++;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    if(SetupData.BootOptionFilter ==  2 /* UEFI */)
                    {
                        while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                            listbox->Sel++;
                        }
                    } 
                    else if(SetupData.BootOptionFilter ==  1 /* LEGACY */)
                    {
                        while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x01 || pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                            listbox->Sel++;
                        }
                    }
                    else if(SetupData.BootOptionFilter == 0) 
                    {
                        while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                            listbox->Sel++;
                        }
                    }
#else
                    // UEFI only
                    while(pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[listbox->Sel] == 0x02){
                        listbox->Sel++;
                    }
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                    if(listbox->Style == POPUP_STYLE_BBS)    
                    {             
                        if ( (listbox->PtrItems[listbox->Sel].ItemToken==0) || (listbox->PtrItems[listbox->Sel].Attribute == AMI_POSTMENU_ATTRIB_NON_FOCUS))
                        {
                            //Send Fake Action...
                            MemCopy(&TempData,Data,sizeof(ACTION_DATA));
                            TempData.Input.Data.AmiKey.Key.ScanCode = SCAN_DOWN;
                            TempData.Input.Data.AmiKey.Key.UnicodeChar = CHAR_NULL ;
                            gListBox.HandleAction(listbox, &TempData);
                        }
                    }
                }
                else
                {   //Rollover, find the first focusable item
                    listbox->Sel=0;
                    if(listbox->Style == POPUP_STYLE_BBS)   
                    {
                        for ( i = 0; i < listbox->ItemCount; i++ )
                        {   
                            if((listbox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS)&&
                            (listbox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY)&&
                            (listbox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_HIDDEN)) 
                            {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                                if(SetupData.BootOptionFilter == 2 /* UEFI */)
                                {
                                    if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
                                }
                                else if (SetupData.BootOptionFilter == 1 /* LEGACY */)
                                {
                                    if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x01 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
                                }
                                else if (SetupData.BootOptionFilter == 0) //Auto
                                {
                                    if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
                                }
#else
                                // UEFI only
                                if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                                listbox->Sel=i;
                                break;    
                            }
                        }
                    }
                }
            break;

            case ControlActionAbort:
                listbox->Callback( listbox->Container, listbox, NULL ); 
            break;

            case ControlActionSelect:         
                listbox->Callback( listbox->Container, listbox, &(listbox->Sel) );
            break;

            default:
            if(listbox->Style == POPUP_STYLE_BBS)    
            {       
                //Start from current selection
                start = listbox->Sel ;
                end = listbox->ItemCount ;
                
                Search:
                for ( i = start; i < end; i++ )
                {
                    if( (listbox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_NON_FOCUS)&&
                        (listbox->PtrItems[i].Attribute != AMI_POSTMENU_ATTRIB_EXIT_KEY))
                    { 
                        if( (listbox->PtrItems[i].Key.Key.ScanCode != 0)    ||
                            (listbox->PtrItems[i].Key.Key.UnicodeChar != 0) ||
                            (listbox->PtrItems[i].Key.KeyShiftState != 0) )
                        {                       
                            if( (listbox->PtrItems[i].Key.Key.ScanCode == Data->Input.Data.AmiKey.Key.ScanCode) &&
                                 (listbox->PtrItems[i].Key.Key.UnicodeChar == Data->Input.Data.AmiKey.Key.UnicodeChar) &&
                                 TseCheckShiftState((Data->Input.Data.AmiKey), listbox->PtrItems[i].Key.KeyShiftState) )
                            {
                                                            
                                if(listbox->PtrItems[i].Attribute == AMI_POSTMENU_ATTRIB_HIDDEN)
                                {
                                    listbox->Callback( listbox->Container, listbox, &i );
                                }
                                else
                                {
                                    listbox->Sel = i ;
                                    listbox->Callback( listbox->Container, listbox, &(listbox->Sel) );
                                }   
                                break;
                            }
                        }
                    }
                }
                
                //Wrap and Search remaining items for match
                if(i==listbox->ItemCount && (start != 0))
                {
                    start = 0 ;
                    end = listbox->Sel ;
                    goto Search ;   
                }
            }
        }
    }

    return Status;
}
#endif
/**
    Procedure:   DrawPopupCapsuleUpdateMenu
    Description: Function to handle Popup Firmware Update.
    
    @param 
    
    @retval 
**/
EFI_STATUS
DrawPopupCapsuleUpdateMenu( VOID )
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CONTROL_INFO                *newControlInfo=NULL;
    LISTBOX_DATA                *ListBoxCtrl=NULL;
    LISTBOX_BSS_POPUP_DATA      *listboxBBSPopupData;
    ACTION_DATA                 *action = NULL;
    UINTN                       VariableSize;
    OEM_POPUP_BOOT_INDEX        *pOEMPopupBootIndex;
    EFI_GUID                    guidOEMPopupBootIndex = OEM_POPUP_BOOT_INDEX_VARIABLE_GUID;
    UINT16                      i;
    UINT8                       Index;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL;
    EFI_GUID                    gSimpleFileSystemGuid = EFI_SIMPLE_FILE_SYSTEM_PROTOCOL_GUID;
    EFI_FILE_PROTOCOL           *pRootFile = NULL;
    EFI_FILE_PROTOCOL           *pFile = NULL;
    UINTN                       Count, m, n;
    EFI_HANDLE                  *Handle;
    UINTN                       PopupMenuFirmwareUpdateFileCount = 0;
    CHAR16                      TempStr[80];
    
    if(gEnterSetup) return EFI_SUCCESS;
    if(ECSPressRunIntoSetupFlag)  return  EFI_SUCCESS;
    
    //Change resolution accroding to EDID and fix the text screen resoltuion to 800x600(100x31)
    gMaxRows = LEM_POST_TEXT_RESOLUTION_Y;
    gMaxCols = LEM_POST_TEXT_RESOLUTION_X;
    SetDesiredTextMode();
    
    //Clear "Enter boot menu..." string, when boot in BIOS popup. >>>
    ClearGrphxScreen();
    
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
    
    gST->ConOut->EnableCursor( gST->ConOut, FALSE);
#if defined(LENOVO_TSE_BUILD)    
    StyleInit();
#endif
    newControlInfo = EfiLibAllocateZeroPool( sizeof( CONTROL_INFO ) );
    newControlInfo->ControlHandle = gHiiHandle;
    newControlInfo->ControlFlags.ControlVisible = TRUE;
    
    listboxBBSPopupData = EfiLibAllocateZeroPool( sizeof( LISTBOX_BSS_POPUP_DATA ) );
    
    listboxBBSPopupData->TitleToken = STRING_TOKEN(STR_POPUPMENU_CAPSULE_UPDATE);
    listboxBBSPopupData->Help1Token = STRING_TOKEN(STR_BBS_POPUP_HELP1_STRING);
    listboxBBSPopupData->Help2Token = STRING_TOKEN(STR_BBS_POPUP_HELP2_STRING);
    listboxBBSPopupData->Help3Token = STRING_TOKEN(STR_BBS_POPUP_HELP3_STRING);
    listboxBBSPopupData->pControlData = newControlInfo;
#if defined(LENOVO_TSE_BUILD)
    Status = gAction.Create( &action );
    if ( EFI_ERROR( Status ) )
        return Status;
#endif
    listboxBBSPopupData->ItemCount = 1;
    
//#if POPUP_MENU_ENTER_SETUP
//    listboxBBSPopupData->ItemCount++;
//#endif //POPUP_MENU_ENTER_SETUP
    
    listboxBBSPopupData->PtrItems = EfiLibAllocateZeroPool( sizeof( POSTMENU_TEMPLATE ) * listboxBBSPopupData->ItemCount);
    
    //set PopupBootIndex.
    VariableSize = sizeof(OEM_POPUP_BOOT_INDEX);
    pOEMPopupBootIndex = EfiLibAllocateZeroPool(VariableSize);
    
    for (i=0; i<OEM_DEVICE_DEFAULT_COUNT; i++){
        pOEMPopupBootIndex->SelectIndex[i] = 0xff;
        pOEMPopupBootIndex->OEMIndexHandle[i] = NULL;
        pOEMPopupBootIndex->UEFIDeviceFlag[i] = 0xff;
        pOEMPopupBootIndex->BootOrderIndex[i] = 0xff;
    }
    
    Status = gRT->SetVariable(
                    L"OEMPopupBootIndex",
                    &guidOEMPopupBootIndex,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VariableSize,
                    pOEMPopupBootIndex
                    );
    Index = 0;
    
//#if POPUP_MENU_ENTER_SETUP
//    listboxBBSPopupData->PtrItems[Index].ItemToken = STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP);
//    listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
//    listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
//    Index++;
//#endif
    
    PopupMenuFirmwareUpdateFileCount = 0;
    do{
        if ( PopupMenuCapsuleUpdateDirList[PopupMenuFirmwareUpdateFileCount] == NULL ) break;
        PopupMenuFirmwareUpdateFileCount++;
    } while (1);
    
    Status = pBS->LocateHandleBuffer(ByProtocol, &gSimpleFileSystemGuid, NULL, &Count, &Handle);
    for(n=0; n<Count; n++){
        Status = pBS->HandleProtocol(Handle[n], &gSimpleFileSystemGuid, &FileSystem);
        if(EFI_ERROR(Status)) continue;
        
        Status = FileSystem->OpenVolume(FileSystem, &pRootFile);
        if(EFI_ERROR (Status)) continue;
        
        for(m=0; m<PopupMenuFirmwareUpdateFileCount; m++)
        {
            Status = pRootFile->Open(pRootFile, &pFile, PopupMenuCapsuleUpdateDirList[m], EFI_FILE_MODE_READ, 0);
            if(!EFI_ERROR(Status)){
                SPrint(&TempStr[0], 80, L"Binary %d: %s", Index + 1, PopupMenuCapsuleUpdateDirList[m]);
                listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
                listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
                listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
                
                PopupMenuCapsuleUpdateStr[Index].Handle = Handle[n];
                PopupMenuCapsuleUpdateStr[Index].PopupMenuCapsuleUpdateDirIndex = m;
                
                Index++;
                
                if(pFile){
                    pFile->Close(pFile); pFile = NULL;
                }
            }else{
                continue;
            }
        }
    }
    
    //Back to F12 Boot Menu
    listboxBBSPopupData->PtrItems[Index].ItemToken = STRING_TOKEN(STR_ENTER_POPUPMENU);
    listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
    listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
    Index++;
    
    listboxBBSPopupData->ItemCount = Index;
#if defined(LENOVO_TSE_BUILD)
    if ( gListBox.Create( &ListBoxCtrl ) == EFI_SUCCESS )
    {
        Status = gListBox.InitializeBBSPopup( ListBoxCtrl, listboxBBSPopupData );
        // Free allocated init data
        MemFreePointer((VOID**)&newControlInfo);
        MemFreePointer((VOID**)&listboxBBSPopupData->PtrItems);
        MemFreePointer((VOID**)&listboxBBSPopupData);
        MemFreePointer((VOID**)&pOEMPopupBootIndex);
        
        if(Status == EFI_SUCCESS )
        {
            ListBoxCtrl->Sel = gCapsuleUpdateListBoxSel/*0*/;   //Start Index
            ListBoxCtrl->QuitPopupLoop = 0 ;

            gListBox.SetCallback(ListBoxCtrl, NULL,  _OEMUEFIPopupBBSCallback, NULL);

            gListBox.Draw( ListBoxCtrl );
            
            MouseStop();    //LEM_D201500714_FL_EIP225843
            DoRealFlushLines();
            MouseRefresh(); //LEM_D201500714_FL_EIP225843
            
            while(!ListBoxCtrl->QuitPopupLoop)
            {
                if ( action->Input.Type != ACTION_TYPE_NULL )
                    gAction.ClearAction( action );

                gListBox.Draw( ListBoxCtrl );
                
                MouseStop();    //LEM_D201500714_FL_EIP225843
                DoRealFlushLines();
                MouseRefresh(); //LEM_D201500714_FL_EIP225843

                if ( gAction.GetAction( action ) != EFI_SUCCESS )
                    continue;

                Status = POPUPHandleAction( ListBoxCtrl, action );
                
                if( ( Status == EFI_UNSUPPORTED) &&
                    ( action->Input.Type == ACTION_TYPE_KEY ) )
                {
                        //InvalidActionHookHook();
                }
        
                if(ControlActionAbort == MapControlKeysHook(action->Input.Data.AmiKey))
                    ListBoxCtrl->QuitPopupLoop = 1;
                if(gDisplayAgain) break;
            }
        }
    }
    
    //  enable the following cleanup code if it going to come out this loop.
    gListBox.Destroy( ListBoxCtrl,TRUE );
    ListBoxCtrl = NULL;

    FlushLines( 0, gMaxRows - 1 );
    
    MouseStop();    //LEM_D201500714_FL_EIP225843
    DoRealFlushLines();    
    MouseRefresh(); //LEM_D201500714_FL_EIP225843
#endif
    if(gEnterSetup) return EFI_SUCCESS;
    if(ECSPressRunIntoSetupFlag)  return  EFI_SUCCESS;
    
    if(gEnterCapsuleUpdateMenu) DrawPopupCapsuleUpdateMenu();
    if(!gEnterCapsuleUpdateMenu) DrawOEMBootSequPopupMenu();
    
    // This will never Happen
    return Status;
}
#endif
 
/**
    Procedure:   RemoveUefiFromDevBootName
    Description: function to remove the uefi: from device name
    
    @param CHAR16 *String - point to the device name
    
    @retval 
**/
void RemoveUefiFromDevBootName(CHAR16 *String)
{
    UINT16   i, StrIndex =0;

    for (i=0 ; i<60 ; i++)
    {
        if (StrIndex != 0)
        {
            String[StrIndex] = String[i];
            StrIndex++;
        }
            
        if ((String[i] == L':') && (StrIndex == 0))
        {
            i=i+2;
            String[StrIndex] = String[i];
            StrIndex++;
        }
        if (String[i] == L'\0') break;
    }

}
 
/**
    Procedure:   AddHorizontalLine
    Description: function to ade |_ to front of string
    
    @param CHAR16  *TempStr - point to the device name
           CHAR16 *String - point to the string
           BOOLEAN  LegacyFalg - legacy flag
    
    @retval 
**/
VOID AddHorizontalLine(CHAR16  *TempStr, CHAR16 *String, BOOLEAN  LegacyFalg)
{
    CHAR16        LEGACYSTR[10] = L"Legacy:";

    SPrint(TempStr, 80 , L"  ");
    TempStr[2] = BOXDRAW_UP_RIGHT;
    TempStr[3] = BOXDRAW_HORIZONTAL;

    if(LegacyFalg)
        SPrint(&TempStr[4], 80 , L" %s %s", LEGACYSTR, String);
    else
        SPrint(&TempStr[4], 80 , L" %s", String);

}


VOID AddUefiString(CHAR16  *TempStr, CHAR16 *String)
{
    SPrint(TempStr, 80 , L"  ");  
    if (StrnCmp (L"UEFI:", String, 5) != 0)
    {  
      SPrint(&TempStr[0], 80 , L"UEFI: %s", String); 
    }
    else
    {
      SPrint(&TempStr[0], 80 , L"%s", String); 
    }
}
 
/**
    Procedure:   AddTypeNameToDevNameStr
    Description: function to add device type to the device name string
    
    @param CHAR16 *TempStr - point to the string that add the type
           CHAR16 *String - point to the string that not has the type
           UINT16  Type - device type
    
    @retval 
**/
VOID GetTypeNameByDevType(CHAR16 *TempStr,UINT16  Type)
{
    UINT16  i;
    CHAR16  *PromptStr = NULL;

    for(i=0; i<gBootTableCount; i++)
    {
        if(Type == gBootTable[i].Type)
        {
        	PromptStr = HiiGetString( gHiiHandle, gBootTable[i].StrName );
        
        	SPrint (TempStr, 80, L"%s", PromptStr);
        	return;
        }
    }

    return;

}

/**
    Procedure:   GetgBootDataIndex
    Description: function to get boot option name
    
    @param UINT16 Option - device boot option
           CHAR16 *String - point to the string 
           UINT8  *Index - point to the index of boot option
    
    @retval 
**/
UINT8 GetgBootDataIndex(UINT16 Option)
{
    UINT8     i, def =0xff;
    BOOT_DATA  *BootData = NULL;


    for(i=0; i<gBootOptionCount; i++)
    {
        BootData = &gBootData[i];
        if(BootData->Option == Option)
        	return i;
    }
    
    return def;
}
 
/**
    Procedure:   DrawOEMBootSequPopupMenu
    Description:  
    
    @param  
    
    @retval 
**/
EFI_STATUS DrawOEMBootSequPopupMenu( VOID )
{
    EFI_STATUS               Status;
    CONTROL_INFO             *newControlInfo=NULL;
    LISTBOX_DATA             *ListBoxCtrl=NULL;
    LISTBOX_BSS_POPUP_DATA   *listboxBBSPopupData;
    ACTION_DATA              *action=NULL;
    UINT16                   *pOrder = NULL;
    UINTN                    BootOrdersize,VariableSize,BootOrderItemSize=0;
    UINT16                   BootOrderItemCount = 0;
    UINT8                    CurrentBootSequence = 0;
    BOOT_ORDER_ITEM          *BootOrderItem = NULL;
    OEM_POPUP_BOOT_INDEX     *pOEMPopupBootIndex;
    EFI_GUID                 guidOEMPopupBootIndex = OEM_POPUP_BOOT_INDEX_VARIABLE_GUID;
    UINT16                   i;   
    UINT16                   DevType;
    UINT8                    Index,TempIndex;
    LEM_POST_FLAG_PROTOCOL   *PostFlagProtocol = NULL;
    COLLECT_BOOT_INFO_PROTOCOL       *gCollectBootInfoProtocol =NULL;
    LEM_BOOT_DEVICE_INFO_STRUCT      *pNode = NULL, *pNext = NULL, *pTemp = NULL, *pTemp2 = NULL;
	CHAR16                           String[60];
	CHAR16                           TempStr[80],TempUefiStr[80],TempStr2[80];
	UINT8                            BootMode = 0;//0 Legacy&EFI,2 Legacy only,1 EFI Only 
	UINT8                            BootOrderItemType = TYPE_BOOT_ORDER_INVALID_ITEM;
// [ASP_MOD] +>>>	
    UINT16 Selection = 1;//0xFF;
    BOOLEAN IsGuiMode =FALSE ;
// [ASP_MOD] <<<+
    
    gDisplayAgain = FALSE;
    
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return Status;
     
    if(gEnterSetup) return EFI_SUCCESS;
    if(ECSPressRunIntoSetupFlag)  return  EFI_SUCCESS;
// [ASP_MOD] +>>>
	Status =	InitEsaTseInterfaces ();
	
	if (!EFI_ERROR (Status))
		IsGuiMode = TRUE;
// [ASP_MOD] <<<+
    //Change resolution accroding to EDID and fix the text screen resoltuion to 800x600(100x31)
// [ASP_MOD] +>>>	
	if(IsGuiMode == FALSE )
	{
//Lenovo_eModule_Files_Override Start
#if defined(LENOVO_TSE_BUILD)
//Lenovo_eModule_Files_Override End	    
// [ASP_MOD] <<<+
	    if(!gClearOneTimes) {
	        gMaxRows = LEM_POST_TEXT_RESOLUTION_Y;
	        gMaxCols = LEM_POST_TEXT_RESOLUTION_X;
	        SetDesiredTextMode();

	        //Clear "Enter boot menu..." string, when boot in BIOS popup. >>>
	        ClearGrphxScreen();

	        ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
	        
	        gClearOneTimes = !gClearOneTimes;
	    }    
        gST->ConOut->EnableCursor( gST->ConOut, FALSE);

	    StyleInit();
// [ASP_MOD] +>>>	
		Status = gAction.Create( &action );
	    if ( EFI_ERROR( Status ) )
	        return Status;
#endif
	}
// [ASP_MOD] <<<+
    newControlInfo = EfiLibAllocateZeroPool( sizeof( CONTROL_INFO ) );
    newControlInfo->ControlHandle = gHiiHandle;
    newControlInfo->ControlFlags.ControlVisible = TRUE;

    listboxBBSPopupData = EfiLibAllocateZeroPool(sizeof( LISTBOX_BSS_POPUP_DATA));
    
    if(gDeploymentBootMode)
    {
        listboxBBSPopupData->TitleToken = STRING_TOKEN(STR_BBS_POPUP_TITLE2_STRING);
        listboxBBSPopupData->Help1Token = STRING_TOKEN(STR_BBS_POPUP_HELP1_STRING);
    }
    else if(gMaintenanceBootMode)
    {
        listboxBBSPopupData->TitleToken = STRING_TOKEN(STR_MBM_POPUP_TITLE_STRING);
    }
    else
    {
        listboxBBSPopupData->TitleToken = STRING_TOKEN(STR_BBS_POPUP_TITLE_STRING);
        listboxBBSPopupData->Help1Token = STRING_TOKEN(STR_DBM_POPUP_HELP1_STRING);
    }
    
//    listboxBBSPopupData->Help1Token = STRING_TOKEN(STR_BBS_POPUP_HELP1_STRING);
    listboxBBSPopupData->Help2Token = STRING_TOKEN(STR_BBS_POPUP_HELP2_STRING);
    listboxBBSPopupData->Help3Token = STRING_TOKEN(STR_BBS_POPUP_HELP3_STRING);
    listboxBBSPopupData->pControlData = newControlInfo;

// [ASP_MOD]-    Status = gAction.Create( &action );
// [ASP_MOD]-    if ( EFI_ERROR( Status ) )
// [ASP_MOD]-        return Status;
//LEM_D20150520_FL_EIP217743 Start
    //OemExBootOrderBeforeEfiBootLaunch();
//LEM_D20150520_FL_EIP217743 End
    ResetBootOrderBeforeBootLaunch();
    
    if( pOrder==NULL ){
        BootOrdersize =0 ;
        pOrder = (UINT16*)VarGetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, NULL, &BootOrdersize );
    }

    listboxBBSPopupData->ItemCount = (UINT16)BootOrdersize/sizeof(UINT16);
  
    listboxBBSPopupData->ItemCount *= 3;
    
    if(POPUP_MENU_CAPSULE_UPDATE)
        listboxBBSPopupData->ItemCount++;
    if(IsGuiMode)
        listboxBBSPopupData->ItemCount++;
//tinglu porting >>    
#if defined POPUP_MENU_SECURE_WIPE && POPUP_MENU_SECURE_WIPE ==1
       listboxBBSPopupData->ItemCount++;
#endif
//tinglu porting <<    
#if POPUP_MENU_ENTER_SETUP
    listboxBBSPopupData->ItemCount++;
#endif //POPUP_MENU_ENTER_SETUP
    
    listboxBBSPopupData->PtrItems = EfiLibAllocateZeroPool( sizeof( POSTMENU_TEMPLATE ) * listboxBBSPopupData->ItemCount);
    
    //Get current boot sequence.
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status))   PostFlagProtocol = NULL;
            
    //Read the boot sequence order...
    POST_FLAG_READ_MARCO(PostFlagProtocol,CurrentBootSequence, sizeof(UINT8),&CurrentBootSequence); 

    if(EFI_ERROR(Status)) CurrentBootSequence = 0;
    switch (CurrentBootSequence)
    {
        case 0://Primary
            BootOrderItem = VarGetNvramName( ExPrimaryBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize );
            break;
        case 1://Auto
            BootOrderItem = VarGetNvramName( ExAutoMaticBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize ); //LEM_D20140918_PopupMenuErrorbootSequence
            break;   
        case 2://Error
            BootOrderItem = VarGetNvramName( ExErrorBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize ); //LEM_D20140918_PopupMenuErrorbootSequence
            break;  
        case 3://Manu
            BootOrderItem = VarGetNvramName( ExManufactureBootOrderVarName, &gExBootManagerGuid, NULL, &BootOrderItemSize );
            break;
    }
    //set PopupBootIndex.
    VariableSize = sizeof(OEM_POPUP_BOOT_INDEX);
    pOEMPopupBootIndex = EfiLibAllocateZeroPool(VariableSize);

    for (i=0; i<OEM_DEVICE_DEFAULT_COUNT; i++) {
        pOEMPopupBootIndex->SelectIndex[i] = 0xff;
        pOEMPopupBootIndex->OEMIndexHandle[i] = NULL;
        pOEMPopupBootIndex->UEFIDeviceFlag[i] = 0xff;
        pOEMPopupBootIndex->BootOrderIndex[i] = 0xff;
    }

    Status = gRT->SetVariable(
                    L"OEMPopupBootIndex",
                    &guidOEMPopupBootIndex,
                    EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    VariableSize,
                    pOEMPopupBootIndex
                    );
    
    if(!LEMIsCsmOff())
    {       
        Size = sizeof(SetupData);
        Status = pRS->GetVariable(L"Setup", &SetupGuid, NULL, &Size, &SetupData);
        if (EFI_ERROR(Status)) return EFI_NOT_FOUND;
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            if(SetupData.BootOptionFilter == 0) {
                BootMode = 0;
            }else if(SetupData.BootOptionFilter == 1){
                BootMode = 2;
            }else if(SetupData.BootOptionFilter == 2){
                BootMode = 1;
            }                    
#else
            // UEFI only
            BootMode = 1;
            
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
    }else{
    	BootMode = 1;
    }
    
    BootOrderItemCount = (UINT16)(BootOrderItemSize / sizeof(BOOT_ORDER_ITEM));
    //Show boot option by gLemBootInfoList    
    Index = 0;
    for (i=0; i<BootOrderItemCount; i++) 
    {
        if (BootOrderItem[i].Enable == FALSE) 
        	continue;
        if (BootOrderItem[i].Option == 0xffff) 
            continue;
        if (BootOrderItem[i].Option == 0xfffe) 
            continue;
        
        if(gDeploymentBootMode) {
            if (BootOrderItem[i].Type <= OEM_SATA_PORT15 &&  BootOrderItem[i].Type >= OEM_SATA_PORT0)
                continue;
            if (BootOrderItem[i].Type <= PCIE_SLOT_31 &&  BootOrderItem[i].Type >= PCIE_SLOT_00)
                continue;   
        }
        
        MemSet(String, 60*sizeof(UINT16), 0x00);
        DevType = BootOrderItem[i].Type;
        LEM_DEBUG (( DEBUG_VERBOSE, "[Lenovo Boot Sequence] OEM Popupx Draw Start BootOrderItem[i].Option = %x \n",BootOrderItem[i].Option));
        Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOrderItem[i].Option,&pNode); 
        if(EFI_ERROR(Status)) continue;       
        
        if(pNode->BootOptionNumber != 0xffff)
        {
        	pTemp = pNode;
        	while(1){            	
               	if(BootMode == 0){              		
                	GetTypeNameByDevType(TempStr,DevType);
                	if(BootOrderItem[i].Type <= NETWORK_16 &&  BootOrderItem[i].Type >= NETWORK_01){
                	    Status = EFI_NOT_FOUND;
                	}else
                	    Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BootOrderItem[i].Option,&pTemp2);
               	    if(!EFI_ERROR(Status)){
               	        if(pTemp2->DriverName != NULL){
               	            GetTypeNameByDevType(TempStr2,DevType);
                            SPrint (TempStr, 80, L"%s %s", TempStr2, pTemp2->DriverName);
               	        }
               	    }
                	pOEMPopupBootIndex->SelectIndex[Index] = Index;
                    pOEMPopupBootIndex->OEMIndexHandle[Index] = NULL;
                    pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0x02;
                    pOEMPopupBootIndex->BootOrderIndex[Index] = 0xff;
                    listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
                    listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
                    listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
                    listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
                    Index++;  
                    break;          	
               	}

            	if(BootMode == 1 && (pTemp->BbsIndex == 0xffff)){
                	GetTypeNameByDevType(TempStr,DevType);
                	if(BootOrderItem[i].Type <= NETWORK_16 &&  BootOrderItem[i].Type >= NETWORK_01){
                	    Status = EFI_NOT_FOUND;
                	}else
                	    Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BootOrderItem[i].Option,&pTemp2);
               	    if(!EFI_ERROR(Status)){
               	        if(pTemp2->DriverName != NULL){
               	            GetTypeNameByDevType(TempStr2,DevType);
                            SPrint (TempStr, 80, L"%s %s", TempStr2, pTemp2->DriverName);
               	        }
               	    }
                	pOEMPopupBootIndex->SelectIndex[Index] = Index;
                    pOEMPopupBootIndex->OEMIndexHandle[Index] = NULL;
                    pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0x02;
                    pOEMPopupBootIndex->BootOrderIndex[Index] = 0xff;
                    listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
                    listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
                    listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
                    listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
                    Index++;  
                    break;
            	}
            	
            	if(BootMode == 2 && (pTemp->BbsIndex != 0xffff)){
                	GetTypeNameByDevType(TempStr,DevType);
                	if(BootOrderItem[i].Type <= NETWORK_16 &&  BootOrderItem[i].Type >= NETWORK_01){
                	    Status = EFI_NOT_FOUND;
                	}else
                	    Status = gCollectBootInfoProtocol->GetBootInfoHeadByBootOption(BootOrderItem[i].Option,&pTemp2);
               	    if(!EFI_ERROR(Status)){
               	        if(pTemp2->DriverName != NULL){
               	            GetTypeNameByDevType(TempStr2,DevType);
                            SPrint (TempStr, 80, L"%s %s", TempStr2, pTemp2->DriverName);
               	        }
               	    }
                	pOEMPopupBootIndex->SelectIndex[Index] = Index;
                    pOEMPopupBootIndex->OEMIndexHandle[Index] = NULL;
                    pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0x02;
                    pOEMPopupBootIndex->BootOrderIndex[Index] = 0xff;
                    listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
                    listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
                    listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
                    listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
                    Index++;  
                    break;
            	}
                if(pTemp->Next == NULL)
                	break;
                pTemp = pTemp->Next;          	         	        	         	
        	}
        	
            while(1)
            {
            	if(BootMode == 0){
            		if(pNode->BbsIndex != 0xffff){            			
            		    LEM_DEBUG (( DEBUG_VERBOSE,"  LEGACY pNode: %S %x \n",pNode->Description,pNode->BootOptionNumber));
                	
            			TempIndex = GetgBootDataIndex(pNode->BootOptionNumber);
                	
            			AddHorizontalLine(TempStr, pNode->Description, TRUE);
                	
            			pOEMPopupBootIndex->SelectIndex[Index] = Index;
            			pOEMPopupBootIndex->OEMIndexHandle[Index] = pNode->PhysicalHandle;
            			pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0x00;
            			pOEMPopupBootIndex->BootOrderIndex[Index] = TempIndex;
            			listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
            			listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
            			listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
            			listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
            			Index++;              		
            		}else{
            		    LEM_DEBUG (( DEBUG_VERBOSE, "  UEFI pNode: %S %x \n",pNode->Description,pNode->BootOptionNumber));
                    	
                    	TempIndex = GetgBootDataIndex(pNode->BootOptionNumber);
                    	
                    	AddUefiString(TempUefiStr, pNode->Description);
                    	
                    	AddHorizontalLine(TempStr, TempUefiStr, FALSE);
                    	
                    	pOEMPopupBootIndex->SelectIndex[Index] = Index;
                    	pOEMPopupBootIndex->OEMIndexHandle[Index] = pNode->PhysicalHandle;
                    	pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0x01;
                    	pOEMPopupBootIndex->BootOrderIndex[Index] = TempIndex;
                    	listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
                    	listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
                    	listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
                    	listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
                    	Index++;       
            		}              	
            	}
            	
            	if(BootMode == 1 && (pNode->BbsIndex == 0xffff)){
            		
            	    LEM_DEBUG (( DEBUG_VERBOSE,"  UEFI pNode: %S %x \n",pNode->Description,pNode->BootOptionNumber));
                	
                	TempIndex = GetgBootDataIndex(pNode->BootOptionNumber);
                	
                	AddUefiString(TempUefiStr, pNode->Description);
                	
                	AddHorizontalLine(TempStr, TempUefiStr, FALSE);
                	
                	pOEMPopupBootIndex->SelectIndex[Index] = Index;
                	pOEMPopupBootIndex->OEMIndexHandle[Index] = pNode->PhysicalHandle;
                	pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0x01;
                	pOEMPopupBootIndex->BootOrderIndex[Index] = TempIndex;
                	listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
                	listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
                	listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
                	 listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
                	Index++;           		
            	}
            	
            	if(BootMode == 2 && (pNode->BbsIndex != 0xffff)){
            		TempIndex = GetgBootDataIndex(pNode->BootOptionNumber);
                	
                	AddHorizontalLine(TempStr, pNode->Description, TRUE);
                	
                	pOEMPopupBootIndex->SelectIndex[Index] = Index;
                	pOEMPopupBootIndex->OEMIndexHandle[Index] = pNode->PhysicalHandle;
                	pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0x00;
                	pOEMPopupBootIndex->BootOrderIndex[Index] = TempIndex;
                	listboxBBSPopupData->PtrItems[Index].ItemToken = HiiAddString( newControlInfo->ControlHandle, TempStr);
                	listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
                	listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
                	 listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
                	Index++;   
            	}
                
            	BootOrderItemType = GetBootOrderItemType(BootOrderItem, &BootOrderItemCount, i);
            	if(BootOrderItemType == TYPE_DEVICE_ITEM){
            	    i = i + 1;
            	    if(i == BootOrderItemCount) break;
            	    if(BootOrderItem[i].Catalog) break;
            	    if(BootOrderItem[i].Option == 0xffff) 
            	        break;
                    if(BootOrderItem[i].Option == 0xfffe) 
                        break;
                    
            	    Status = gCollectBootInfoProtocol->GetBootInfoByBootOption(BootOrderItem[i].Option,&pNode); 
                    if(!EFI_ERROR(Status)) continue;
                    else break;
            	}
            	
                if(pNode->Next == NULL)
                	break;
                pNode = pNode->Next;                
            }
        }   
    } 
//>>tinglu porting secure Wipe 
#if defined POPUP_MENU_SECURE_WIPE && POPUP_MENU_SECURE_WIPE ==1
    	Size = sizeof(SetupData);
    	Status = pRS->GetVariable(L"Setup", &SetupGuid, NULL, &Size, &SetupData);
       
       if(SetupData.SecureWipeEnable==1){
          pOEMPopupBootIndex->SelectIndex[Index] = Index;
          pOEMPopupBootIndex->OEMIndexHandle[Index] = NULL;
          pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0xFF;
          pOEMPopupBootIndex->BootOrderIndex[Index] = 0xFB;//Index number of secure Wipe BootOrder
          listboxBBSPopupData->PtrItems[Index].ItemToken = STRING_TOKEN(STR_POPUP_MENU_SECURE_WIPE);
          listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
          listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
          listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
          Index++; 
        }
#endif  
//>>tinglu porting secure Wipe
#if POPUP_MENU_ENTER_SETUP
    listboxBBSPopupData->PtrItems[Index].ItemToken = STRING_TOKEN(STR_POPUPMENU_ENTER_SETUP);
    listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
    listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
    listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
    Index++;
#endif
    
    if(POPUP_MENU_CAPSULE_UPDATE)
    {
        listboxBBSPopupData->PtrItems[Index].ItemToken = STRING_TOKEN(STR_POPUPMENU_CAPSULE_UPDATE);
        listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
        listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
        listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_FOCUS;// [ASP_MOD]+
        Index++;
    }
    
    if(IsGuiMode == TRUE)
    {
        pOEMPopupBootIndex->SelectIndex[Index] = Index;
        pOEMPopupBootIndex->OEMIndexHandle[Index] = NULL;
        pOEMPopupBootIndex->UEFIDeviceFlag[Index] = 0xFF;
        pOEMPopupBootIndex->BootOrderIndex[Index] = 0xFA;
        listboxBBSPopupData->PtrItems[Index].ItemToken = STRING_TOKEN(STR_BBS_POPUP_TITLE3_STRING);  // SIM_CtrlP_STRING1
        listboxBBSPopupData->PtrItems[Index].Callback = (VOID*)NULL ;
        listboxBBSPopupData->PtrItems[Index].CallbackContext = (VOID*)NULL ;
        listboxBBSPopupData->PtrItems[Index].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        listboxBBSPopupData->PtrItems[Index].Key.Key.ScanCode = SCAN_DELETE;
        listboxBBSPopupData->PtrItems[Index].Key.Key.UnicodeChar = 0 ;
        listboxBBSPopupData->PtrItems[Index].Key.KeyShiftState = 0 ;
        
        //gDeploymentBootModeIndex = Index;
        //LEM_DEBUG (( DEBUG_VERBOSE,"[Lenovo Boot Sequence] gDeploymentBootModeIndex %x \n", gDeploymentBootModeIndex));
        Index++;
    }
    
    VariableSize = sizeof(OEM_POPUP_BOOT_INDEX);

    Status = gRT->SetVariable(
                L"OEMPopupBootIndex",
                &guidOEMPopupBootIndex,
                EFI_VARIABLE_BOOTSERVICE_ACCESS,
                VariableSize,
                pOEMPopupBootIndex
            );
    
    listboxBBSPopupData->ItemCount = Index;

    if(!LEMIsCsmOff())
    {       
        Size = sizeof(SetupData);
        Status = pRS->GetVariable(L"Setup", &SetupGuid, NULL, &Size, &SetupData);
        if (EFI_ERROR(Status)) return EFI_NOT_FOUND;
    }
// [ASP_MOD] +>>
    if(IsGuiMode == TRUE )
	{
		for(i=0; i<listboxBBSPopupData->ItemCount; i++)
		{
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
			if(SetupData.BootOptionFilter == 2 /* UEFI */)
			{
				if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) 
					listboxBBSPopupData->PtrItems[i].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;//continue;
			}
			else if (SetupData.BootOptionFilter == 1 /* LEGACY */) 
			{
				if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x01 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) 
					listboxBBSPopupData->PtrItems[i].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;//continue;
			}
			else if (SetupData.BootOptionFilter == 0) //Auto
			{
				if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) 
					listboxBBSPopupData->PtrItems[i].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;//continue;
			}
#else
			// UEFI only
			if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) 
                listboxBBSPopupData->PtrItems[i].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;//continue;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
		}
		
		Status = gEsaInterfaceForTSE->DisplayPostMenu (
					gHiiHandle, 	
					listboxBBSPopupData->TitleToken, 
					listboxBBSPopupData->Help1Token,	  
					listboxBBSPopupData->PtrItems,
					listboxBBSPopupData->ItemCount ,
					&Selection
				);
		LEM_DEBUG (( DEBUG_VERBOSE , "  F12 DisplayPostMenu = %r,Selection = %x \n", Status,Selection)) ;
        if((gDeploymentBootMode || gMaintenanceBootMode) && EFI_ERROR (Status))
            gRT->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
		
		if(!EFI_ERROR (Status) && Selection != 0xFF)
		{   
		    UINT16 Index ;
		    VariableSize = sizeof(OEM_POPUP_BOOT_INDEX);

		    pOEMPopupBootIndex = EfiLibAllocateZeroPool(VariableSize);

		    Status = gRT->GetVariable (L"OEMPopupBootIndex",
		         			           &guidOEMPopupBootIndex,
		         			           NULL,
		         			           &VariableSize,
		         			           pOEMPopupBootIndex);

		    if(!EFI_ERROR(Status)) {				
		        LEM_DEBUG (( DEBUG_VERBOSE, "  Selection %d  \n", Selection ));
		        Index = pOEMPopupBootIndex->BootOrderIndex[Selection];
		        LEM_DEBUG(( DEBUG_VERBOSE , "  Index = %x \n",Index));
		        if(Index == 0xfa) {
#if defined DEPLOYMENT_BOOT_MODE_SUPPORT && DEPLOYMENT_BOOT_MODE_SUPPORT
		            gDeploymentBootMode = !gDeploymentBootMode;
#endif
#if defined MAINTENANCE_BOOT_MODE_SUPPORT && MAINTENANCE_BOOT_MODE_SUPPORT
		            gMaintenanceBootMode = !gMaintenanceBootMode;
#endif
#if DEPLOYMENT_BOOT_MODE_SUPPORT || MAINTENANCE_BOOT_MODE_SUPPORT
		            gDisplayAgain = !gDisplayAgain;
#endif
#if defined POPUP_MENU_SECURE_WIPE && POPUP_MENU_SECURE_WIPE ==1
		        }//tinglu porting>>
		        else if((Index == 0xfB)){
		            HandlePopupMenuEnterSecureWipeAction();
		        //tinglu porting<<
#endif
		        }else {
		            if(Index == 0xff) {
		                gEnterSetup = TRUE;
		                return EFI_SUCCESS;
		            }
		                           
		            if(ECSPressRunIntoSetupFlag)  return  EFI_SUCCESS;
		            
		            SetDeploymentBootModeVar();
		            SetFastBootVarBbsPopupCalled();
		            
		            Status = BootLaunchBootNow( Index ,POPUP_MENU_SHOW_ALL_BBS_DEVICES);
		        }
		    }
		}
		
		MemFreePointer((VOID**)&newControlInfo);
        MemFreePointer((VOID**)&listboxBBSPopupData->PtrItems);
        MemFreePointer((VOID**)&listboxBBSPopupData);
	}
	else
	{
#if defined(LENOVO_TSE_BUILD)
#if ESA_BUILD_AS_SEPARATE_DRIVER
#else
// [ASP_MOD] +<<
    if ( gListBox.Create( &ListBoxCtrl ) == EFI_SUCCESS )
    {
        Status = gListBox.InitializeBBSPopup( ListBoxCtrl, listboxBBSPopupData );
        // Free allocated init data
        MemFreePointer((VOID**)&newControlInfo);
        MemFreePointer((VOID**)&listboxBBSPopupData->PtrItems);
        MemFreePointer((VOID**)&listboxBBSPopupData);

        if(Status == EFI_SUCCESS )
        {
            ListBoxCtrl->Sel = 1; 
    
            for(i=0; i<listboxBBSPopupData->ItemCount; i++)
            {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                if(SetupData.BootOptionFilter == 2 /* UEFI */)
                {
                    if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
                }
                else if (SetupData.BootOptionFilter == 1 /* LEGACY */) 
                {
                    if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x01 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
                }
                else if (SetupData.BootOptionFilter == 0) //Auto
                {
                    if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
                }
#else
                //UEFI Only
                if(pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x00 || pOEMPopupBootIndex->UEFIDeviceFlag[i] == 0x02) continue;
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
                ListBoxCtrl->Sel = i;
                break;    
            }

            ListBoxCtrl->QuitPopupLoop = 0 ;

            gListBox.SetCallback(ListBoxCtrl, NULL,  _OEMUEFIPopupBBSCallback, NULL);

            gListBox.Draw( ListBoxCtrl );
            
            MouseStop();	//LEM_D201500714_FL_EIP225843
            DoRealFlushLines();
            MouseRefresh();	//LEM_D201500714_FL_EIP225843
            
            while(!ListBoxCtrl->QuitPopupLoop)
            {
                if ( action->Input.Type != ACTION_TYPE_NULL )
                    gAction.ClearAction( action );

                gListBox.Draw( ListBoxCtrl );
                
                MouseStop();	//LEM_D201500714_FL_EIP225843
                DoRealFlushLines();
                MouseRefresh();	//LEM_D201500714_FL_EIP225843

                if ( gAction.GetAction( action ) != EFI_SUCCESS )
                    continue;

                Status = POPUPHandleAction( ListBoxCtrl, action );
                
                if( ( Status == EFI_UNSUPPORTED) &&
                    ( action->Input.Type == ACTION_TYPE_KEY ) )
                {
                        //InvalidActionHookHook();
                }
        
                if(ControlActionAbort == MapControlKeysHook(action->Input.Data.AmiKey)) {
                    if(gDeploymentBootMode || gMaintenanceBootMode)
                        gRT->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
                    else
                        ListBoxCtrl->QuitPopupLoop = 1;
                }
                //LEM_DEBUG (( DEBUG_VERBOSE , "  gDisplayAgain %x \n",gDisplayAgain)) ;
                if(gDisplayAgain) break;
            }
        }
    }

    //  enable the following cleanup code if it going to come out this loop.
    gListBox.Destroy( ListBoxCtrl,TRUE );
    ListBoxCtrl = NULL;

    FlushLines( 0, gMaxRows - 1 );
    
    MouseStop();	//LEM_D201500714_FL_EIP225843
    DoRealFlushLines();    
    MouseRefresh();	//LEM_D201500714_FL_EIP225843
// [ASP_MOD] +>>>
#endif
#endif
	}
// [ASP_MOD] +<<<
    MemFreePointer((VOID**)&pOEMPopupBootIndex);
    if(gEnterSetup) return EFI_SUCCESS;
    if(ECSPressRunIntoSetupFlag)  return  EFI_SUCCESS;
#if ESA_BUILD_AS_SEPARATE_DRIVER
#else
    if(gEnterCapsuleUpdateMenu) DrawPopupCapsuleUpdateMenu();
    //if(!gEnterCapsuleUpdateMenu) DrawOEMBootSequPopupMenu();
#endif
    if(gDisplayAgain) DrawOEMBootSequPopupMenu();
    
    //if(gDeploymentBootMode)
    //    gRT->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
    
    gBootFlow = BOOT_FLOW_CONDITION_NORMAL;         // BBS popup flow also, should behave normally on entering into setup. Fixed for root page ordering
    Status = pRS->SetVariable (L"BootFlow", 
                               &_gBootFlowGuid, 
                               EFI_VARIABLE_BOOTSERVICE_ACCESS,
                               sizeof (gBootFlow),
                               &gBootFlow);

    
    // This will never Happen
    return Status;
}
//LEM_D20130227_IG_POPUP Start

/**
 * Function that will be called instead of generic TSE callback on BBS Popup boot path.
 *    
 *
 */

VOID 
EFIAPI 
OemFastBootBbsBootHook(VOID)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Lenovo Fast Boot] OemFastBootBbsBootHook entry \n"));
    
#if defined POST_TIME_TUNING_SUPPORT && POST_TIME_TUNING_SUPPORT
    Size = sizeof(SetupData);
    Status = pRS->GetVariable(L"Setup", &SetupGuid, NULL, &Size, &SetupData);
    if(EFI_ERROR(Status)) return;
    if(!SetupData.FastBoot) return;
    
//-    FastBootBbsBootHook();
#endif
}
 
/**
    Procedure:   OemBbsBoot
    Description:  
    
    @param  
    
    @retval 
**/
VOID OemBbsBoot(VOID)
{
   
    EFI_STATUS    Status = EFI_SUCCESS;
    UINTN         OrderSize=0;
    UINT32        Attribute=0;
    UINTN         Count=0;
    UINT16        *BootOrder=NULL;
    UINT8         Index;
    
    return; //Bbs Popup boot fail ,follow BOOT_FLOW_CONDITION_NORMAL
    
    BootOrder = VarGetNvramName( L"BootOrder", &gEfiGlobalVariableGuid, &Attribute, &OrderSize);
    Count = OrderSize / sizeof (UINT16);

    for(Index = 0; Index < gBootOptionCount; Index++ )
    {
        if(gBootData[Index].Option == *(BootOrder))
            break;
    }
    
    
    if(gEnterSetup != TRUE)
        BootLaunchBootNow(Index, POPUP_MENU_SHOW_ALL_BBS_DEVICES) ;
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
