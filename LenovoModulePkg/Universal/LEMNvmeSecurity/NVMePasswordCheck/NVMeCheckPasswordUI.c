//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <GenericVar.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\SimpleTextOut.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
#include <Protocol\LEMHddPasswordStringProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Library\OEMEMLib.h>
#include <Library\LnvBeepLib.h>
#include "NVMePasswordCheck.h"
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Protocol\LEMKeyboardLayoutProtocol.h>
#include <Library\LEMBSPLib.h>
#include <LEMBootMode.h>
#include <Protocol\LEMErrorMessage.h>
#include <Library\LEMPOSTErrorLib.h>

#include "LenovoModulePkg\Universal\LEMNvmeSecurity\LEMNVMeDynamicSetup\LEMNVMeDynamicSetup.h"
//#include "AmiModulePkg\Nvme\NvmeController.h"
//#include <AmiModulePkg\Include\Protocol\AmiNvmeController.h>
#include "NVMePasswordCheck.h"

#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>

#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NvmeSecuritySetup\NvmeSecuritySetup.h>
#include <Protocol\TseInterfacesUsedOnLEMProtocol.h>
#include <Protocol\AMIPostMgr.h>
#include <Library\LEMTseLib.h>
#include <LEMTseEsa.h>
#include "AMITSEStrTokens.h"
#include <Library\HiiLib.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------        
extern EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *NvmePasswordEncodeProtocol;
extern LEM_SATA_PORT_OVERRIDE2_PROTOCOL      *sLEMSataPortOverride2Protocol;
extern EFI_SYSTEM_TABLE  *gST;

BOOLEAN 
OemCheckIsAllowedPasswordChar(CHAR16 Char);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
BOOLEAN
FingerPrintUnlockNVMePassword(
  IN  UINT8                             PCIeSlotNum,
  IN  UINT8                             Hdd_Password_Rev_92,
  IN  LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
  IN  IDENTIFY_CONTROLLER_DATA          *NVMeIdentifyData
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static UINTN  gMaxX = 0, gMaxY = 0;
static UINT32 OriginalScreenMode = 0;
static AMI_POST_MANAGER_PROTOCOL *mPostMgr = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
/**
    Procedure:  PrepareConsoles
    Description: 
    
    @param[in] 
    
    @retval EFI_STATUS
    
**/
static EFI_STATUS
PrepareConsoles()
{
    EFI_STATUS   Status = EFI_SUCCESS;
    INT32        i = 0;
    UINTN        ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    LEM_POST_FLAG_PROTOCOL   *PostFlagProtocol = NULL;
    EFI_GRAPHICS_OUTPUT_PROTOCOL            *GOP = NULL;
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL           mEfiColors = {0x00, 0x00, 0x00, 0x00};
    UINT32 HorizontalResolution = 0;
    UINT32 VerticalResolution = 0;
    UINT8                    LogoIndex = LogoIndexDefaultLogo;
    AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol = NULL;
    
    
    Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    
    pBS->Stall(2*1000*1000);    //Delay 2S after Lenovo Logo
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(PostFlagProtocol != NULL){
           POST_FLAG_READ_MARCO(PostFlagProtocol, LogoIndex, sizeof(UINT8), &LogoIndex);
           if(LogoIndex == LogoIndexRomholeLogo){//image is romhole logo, don't show energystar logo
               Status = pBS->LocateProtocol(
                           &gEfiGraphicsOutputProtocolGuid,
                           NULL, 
                           &GOP                    
                           );
               if(GOP != NULL)
               {
                   HorizontalResolution = GOP->Mode->Info->HorizontalResolution;
                   VerticalResolution = GOP->Mode->Info->VerticalResolution;
                   Status = GOP->Blt(GOP,&mEfiColors,EfiBltVideoFill,0,0,0,0,HorizontalResolution,VerticalResolution,HorizontalResolution); 
               }
           }
    }
    
    Status = pST->ConOut->Reset( pST->ConOut, FALSE );
    if(EFI_ERROR(Status)) return Status;
    
    OriginalScreenMode = pST->ConOut->Mode->Mode;
    for ( i = 0; i < pST->ConOut->Mode->MaxMode; i++ ){
        Status = pST->ConOut->QueryMode( pST->ConOut, i, &gMaxX, &gMaxY );
        if(EFI_ERROR(Status)) continue;
        
        if( (gMaxX == LEM_POST_TEXT_RESOLUTION_X)  && (gMaxY==LEM_POST_TEXT_RESOLUTION_Y)){
            pST->ConOut->SetMode( pST->ConOut, i );
            break;
        }
    }
    
    // if do not find the screen resolution we want, use the current screen mode
    if(i == pST->ConOut->Mode->MaxMode){
        pST->ConOut->QueryMode(pST->ConOut,pST->ConOut->Mode->Mode, &gMaxX, &gMaxY);
    }
    
    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );

    if(PostFlagProtocol != NULL) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:  RestoreScreenMode
    Description: 
    
    @param[in] 
    
    @retval EFI_STATUS
    
**/
static EFI_STATUS
RestoreScreenMode()
{
    pST->ConOut->EnableCursor( pST->ConOut, FALSE);
    pST->ConOut->SetMode( pST->ConOut, OriginalScreenMode );
    return EFI_SUCCESS;
}
 
/**
    Procedure:  WaitForOneKey
    Description: 
    
    @param[in] 
    
    @retval VOID
    
**/
static VOID 
WaitForOneKey(
AMI_EFIKEYCODE_PROTOCOL   *pKeyCodeProtocol,        
AMI_EFI_KEY_DATA          *AmiKey
)
{
    EFI_STATUS Status = EFI_SUCCESS;

    if ( pKeyCodeProtocol != NULL )
    {
        while(TRUE)
        {
            Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, AmiKey );
            if(! EFI_ERROR( Status )) break;   
        }
    }
}

static VOID ClearScreenLine(
  IN  UINTN  Y
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    CHAR16       *NullStr16 = NULL;  //L"                                                                      ";
    UINTN        i;
    
    if(Y<gMaxY){
        Status = pBS->AllocatePool(EfiBootServicesData, gMaxX*sizeof(CHAR16)  , &NullStr16);
        if(EFI_ERROR(Status)) return;
        MemSet(NullStr16, gMaxX*sizeof(CHAR16), 0x00);
        for(i=0; i<gMaxX-1; i++) NullStr16[i] = L' ';
        
        pST->ConOut->SetCursorPosition( pST->ConOut, 0, Y);     
        pST->ConOut->OutputString( pST->ConOut, NullStr16);  
        
        pBS->FreePool(NullStr16);
    }
}

EFI_STATUS HiiLibGetStringEx(
    IN EFI_HII_HANDLE HiiHandle, IN UINT16 StringId, IN CHAR8 *Language,
    IN OUT UINTN *StringSize, OUT EFI_STRING String
);
 
/**
    Procedure:  DrawRequireHDPScreen
    Description: 
    
    @param[in]UINT8   PcieSlot,
    @param[in]UINT8   PcieNvmeIndex,
    @param[in]UINT8   HddPasswordType,
    @param[in]UINTN    UserInputStrLen,
    @param[in]BOOLEAN  DrawInvalidPassword,
    @param[in]BOOLEAN  UserAndMasterHdp,
    @param[in]EFI_STRING  KeyboardLayout
    
    @retval VOID
    
**/
static VOID
DrawRequireHDPScreen(
  IN  UINT8    PcieSlot,
  IN  UINT8    PcieNvmeIndex,
  IN  UINT8    HddPasswordType,
  IN  UINTN    UserInputStrLen,
  IN  BOOLEAN  DrawInvalidPassword,
  IN  BOOLEAN  UserAndMasterHdp,
  IN  EFI_STRING  KeyboardLayout
)
{
    UINTN    		ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    UINT8    		X = 0,Y = 0;    
    UINT8    		i = 0;
    static   UINT8    InputPwdLineY = 0;
    CHAR16   		ScreenOutputString[100];
    CHAR16   		StarsString[100];
    BOOLEAN 		DrawLine0 = FALSE;
    BOOLEAN 		DrawLine1 = FALSE;
    BOOLEAN 		DrawAll = FALSE;
    static UINT8 	CurrentPrintedPort = 0xff;
    static UINT8 	CurrentHdpType = 0xff;
    static BOOLEAN 	CurrentDrawInvalid = FALSE;
    static BOOLEAN 	StringDrawed = FALSE;
    UINTN DriverTypeStrSize;
    CHAR16 DriverTypeStr[512] = L"";
    EFI_STATUS Status;
    STRING_REF                      StrName;
    
    CHAR16 *pStringDisplay = NULL ;
    EFI_GUID                gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT64                  HandleAddr = 0; 
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return ;
    POST_FLAG_READ_MARCO(PostFlagProtocol, TSEHiiHandle, sizeof(UINT64),&HandleAddr);
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieNvmeStringRef(sLEMSataPortOverride2Protocol, PcieSlot, PcieNvmeIndex, &StrName);
    LEM_DEBUG (( DEBUG_INFO, "[LHS] ReadPcieNvmeStringRef %r StrName %x \n",Status,StrName));
    if(EFI_ERROR(Status)) return;
    
    DriverTypeStrSize = sizeof(DriverTypeStr);
    Status = HiiLibGetStringEx(sLEMSataPortOverride2Protocol->HiiHandle, StrName, "en-US", &DriverTypeStrSize, DriverTypeStr);
    if(EFI_ERROR(Status)) return;
    
    if(!StringDrawed || (CurrentDrawInvalid != DrawInvalidPassword)){
        CurrentDrawInvalid = DrawInvalidPassword;
        DrawLine0 = TRUE;
    }
    
    if(!StringDrawed || (CurrentHdpType!=HddPasswordType) ) {
        CurrentHdpType = HddPasswordType;
        DrawLine1 = TRUE;
    }
    
    if(CurrentPrintedPort != PcieSlot){
        DrawAll = TRUE;
        StringDrawed = FALSE;
        CurrentPrintedPort = PcieSlot;
    }
    
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
    
    MemSet( (VOID*)ScreenOutputString , sizeof(ScreenOutputString), 0x00 );
    MemSet( (VOID*)StarsString , sizeof(StarsString), 0x00 );
    
    for(i=0; ( (i<UserInputStrLen) && (i < sizeof(StarsString)/sizeof(CHAR16)-1 ) && (i < gMaxX)) ; i++){
        StarsString[i] = L'*';
    }
    
    //Line0
    if(DrawLine0||DrawAll){
        ClearScreenLine(0);
        pST->ConOut->SetCursorPosition( pST->ConOut, X, Y+0);     
        if(DrawInvalidPassword) 
        {
            //pST->ConOut->OutputString( pST->ConOut, L"Invalid Password!");  
            pStringDisplay = HiiGetString( (EFI_HII_HANDLE)HandleAddr, STRING_TOKEN(STR_ERROR_PSWD),NULL );
            pST->ConOut->OutputString( pST->ConOut, pStringDisplay);  
        }
        else  {
            //pST->ConOut->OutputString( pST->ConOut, L"System Security: NVMe Password Required");  
            pStringDisplay = HiiGetString( (EFI_HII_HANDLE)HandleAddr, STRING_TOKEN(STR_LEM_NVME_PWD_REQUIRED),NULL );
            pST->ConOut->OutputString( pST->ConOut, pStringDisplay);  
        }
    }
    
    //Line1
    if(DrawLine1||DrawAll){
        if(KeyboardLayout != NULL) {
            ClearScreenLine(1);
            LEM_DEBUG((DEBUG_VERBOSE,"\n KeyboardLayout in draw routine: %s", KeyboardLayout));
            Swprintf(ScreenOutputString,L"Keyboard Layout: %s",KeyboardLayout);
            pST->ConOut->SetCursorPosition( pST->ConOut, X, Y+1);
            pST->ConOut->OutputString (pST->ConOut, ScreenOutputString);
            LEM_DEBUG((DEBUG_VERBOSE,"\n ScreenOutputString: %s", ScreenOutputString));
            MemSet( (VOID*)ScreenOutputString ,sizeof(ScreenOutputString), 0x00);
            ClearScreenLine(2);
            pST->ConOut->SetCursorPosition( pST->ConOut, X, Y+2);
            InputPwdLineY = Y+3;
        } else {
            ClearScreenLine(1);
            pST->ConOut->SetCursorPosition( pST->ConOut, X, Y+1);
            InputPwdLineY = Y+2;
        }

//EIP577869 update OpalPasswordSupport minimum patch >>*
        if(HddPasswordType==ADMIN_NVME_HDP){
            Swprintf(ScreenOutputString, L"Enter %s Admin Password and Press <Enter>:", DriverTypeStr);//shaun: just a sample need todo
//EIP577869 update OpalPasswordSupport minimum patch <<*
        } else {
            Swprintf(ScreenOutputString, L"Enter %s User Password and Press <Enter>:", DriverTypeStr);
        }
    
        pST->ConOut->OutputString( pST->ConOut, ScreenOutputString);  
    }
    
    if(!StringDrawed ||DrawAll){  
        // Last-2
        pST->ConOut->SetCursorPosition( pST->ConOut, X, gMaxY-3);  
        pStringDisplay = HiiGetString( (EFI_HII_HANDLE)HandleAddr, STRING_TOKEN(STR_LEM_ESC_WITH_NVME_LOCK),NULL);
        //pST->ConOut->OutputString( pST->ConOut, L"Press ESC to continue with NVMe locked");
        pST->ConOut->OutputString( pST->ConOut, pStringDisplay);
        ColorAttrib = EFI_BACKGROUND_BLACK | EFI_WHITE;
        pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
        pST->ConOut->SetCursorPosition( pST->ConOut, X + 6, gMaxY-3);  
        pST->ConOut->OutputString( pST->ConOut, L"ESC");  
        
        // Last-1
        if(UserAndMasterHdp)
        {
            ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
            pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
            pST->ConOut->SetCursorPosition( pST->ConOut, X, gMaxY-2);
            pStringDisplay = HiiGetString( (EFI_HII_HANDLE)HandleAddr, STRING_TOKEN(STR_LEM_F1_SWITCH_HDP_PART1),NULL);
            //pST->ConOut->OutputString( pST->ConOut, L"Press F1 to switch between Master Password and User Password");  
            pST->ConOut->OutputString( pST->ConOut, pStringDisplay);
            ColorAttrib = EFI_BACKGROUND_BLACK | EFI_WHITE;
            pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
            //pST->ConOut->SetCursorPosition( pST->ConOut, X + 6, gMaxY-2);
            pST->ConOut->OutputString( pST->ConOut, L"F1 ");
            ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
            pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
            pStringDisplay = HiiGetString( (EFI_HII_HANDLE)HandleAddr, STRING_TOKEN(STR_LEM_F1_SWITCH_HDP_PART2),NULL);
            pST->ConOut->OutputString( pST->ConOut, pStringDisplay);
            
        }
    }
    
    //input Line
    ClearScreenLine(InputPwdLineY);
    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
    pST->ConOut->SetCursorPosition( pST->ConOut, X, InputPwdLineY); 
    pST->ConOut->OutputString( pST->ConOut, StarsString); 
    pST->ConOut->SetCursorPosition( pST->ConOut, i, InputPwdLineY); 
    pST->ConOut->EnableCursor( pST->ConOut, TRUE );
    
    StringDrawed = TRUE;
    
    return;
}

/**
    Procedure:  DrawExceededMaxRetryCount
    Description: 
    
    @param[in] 
    
    @retval VOID
    
**/
static VOID
DrawExceededMaxRetryCount()
{
    CHAR16      WarningMsgStr0[] = L"Maximum number of NVMe Password attempts have been exceeded."; //the 2 strins should have same length
    CHAR16      WarningMsgStr1[] = L"System must be powered off before the NVMe can be unlocked. "; //the 2 strins should have same length
    CHAR16      *Line0 = NULL, *Line1 = NULL, *Line2 = NULL,*Line3 = NULL;
    CHAR16      *StrPtr = NULL;
    UINTN       StrLen = 0;
    UINTN       i;
    UINTN       ColorAttrib = EFI_BACKGROUND_LIGHTGRAY|EFI_RED; //(EFI_WHITE << 4) | EFI_RED ; //EFI_TEXT_ATTR(EFI_RED, ~EFI_BACKGROUND_BLACK);  //EFI_RED  EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY;
    UINTN       WindowsX, WindowsY;
    UINTN       WindowsLen = 0;    
    
    LemBeep(NULL,1,2,50000);
    
    pST->ConOut->ClearScreen( pST->ConOut );
    pST->ConOut->EnableCursor( pST->ConOut, FALSE );

    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );
    
    // computer the MAX String Length , here assume Str0 and Str1 have the same length
    StrLen = Wcslen(WarningMsgStr1);
    
    // the windows require size
    WindowsLen = StrLen+2;
    
    pBS->AllocatePool(EfiBootServicesData, (WindowsLen+1)*sizeof(CHAR16), &Line0);
    if(!Line0) return;
    pBS->AllocatePool(EfiBootServicesData, (WindowsLen+1)*sizeof(CHAR16), &Line1);
    if(!Line1) return;
    pBS->AllocatePool(EfiBootServicesData, (WindowsLen+1)*sizeof(CHAR16), &Line2);
    if(!Line2) return;
    pBS->AllocatePool(EfiBootServicesData, (WindowsLen+1)*sizeof(CHAR16), &Line3);
    if(!Line3) return;
    
    MemSet(Line0, (WindowsLen+1)*sizeof(CHAR16), 0x00);
    MemSet(Line1, (WindowsLen+1)*sizeof(CHAR16), 0x00);
    MemSet(Line2, (WindowsLen+1)*sizeof(CHAR16), 0x00);
    MemSet(Line3, (WindowsLen+1)*sizeof(CHAR16), 0x00);
    
    //init line0
    for(i=0, StrPtr=Line0 ; i<WindowsLen; i++){
        if(i==0) {
            StrPtr[i] = BOXDRAW_DOWN_RIGHT;
        }
        else if(i==WindowsLen-1) {
            StrPtr[i] = BOXDRAW_DOWN_LEFT;
        }
        else{
            StrPtr[i] = BOXDRAW_HORIZONTAL; 
        }
    }

    //init line1
    for(i=0, StrPtr=Line1 ; i<WindowsLen; i++){
        if(i==0) {
            StrPtr[i] = BOXDRAW_VERTICAL;
        }
        else if(i==WindowsLen-1) {
            StrPtr[i] = BOXDRAW_VERTICAL;
        }
        else{
            StrPtr[i] = ' '; 
        }
    }
    MemCpy( &Line1[1] , (VOID*)WarningMsgStr0 , StrLen*sizeof(CHAR16));

    //init line2
    for(i=0, StrPtr=Line2 ; i<WindowsLen; i++){
        if(i==0) {
            StrPtr[i] = BOXDRAW_VERTICAL;
        }
        else if(i==WindowsLen-1) {
            StrPtr[i] = BOXDRAW_VERTICAL;
        }
        else{
            StrPtr[i] = ' '; 
        }
    }
    MemCpy( &Line2[1] , (VOID*)WarningMsgStr1 , StrLen*sizeof(CHAR16));

    // init line3
    for(i=0, StrPtr=Line3 ; i<WindowsLen; i++){
        if(i==0) {
            StrPtr[i] = BOXDRAW_UP_RIGHT;
        }
        else if(i==WindowsLen-1) {
            StrPtr[i] = BOXDRAW_UP_LEFT;
        }
        else{
            StrPtr[i] = BOXDRAW_HORIZONTAL; 
        }
    }
    
    WindowsX = gMaxX/2 - StrLen/2;
    WindowsY = gMaxY/2 - 2;
    
    // print lines
    pST->ConOut->SetCursorPosition( pST->ConOut, WindowsX, WindowsY);  
    pST->ConOut->OutputString( pST->ConOut, Line0);
    pST->ConOut->SetCursorPosition( pST->ConOut, WindowsX, WindowsY+1);  
    pST->ConOut->OutputString( pST->ConOut, Line1);  
    pST->ConOut->SetCursorPosition( pST->ConOut, WindowsX, WindowsY+2);  
    pST->ConOut->OutputString( pST->ConOut, Line2); 
    pST->ConOut->SetCursorPosition( pST->ConOut, WindowsX, WindowsY+3);  
    pST->ConOut->OutputString( pST->ConOut, Line3);     
    
}

#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
 
/**
    Procedure:   LEMClearPostError0199Function
    Description: Lenovo Desktop POST Error Specification 
                 When this error occurs (0199) ,if user choses "F2 to resume" and inputs the correct
                 password in the POST ,then this error should be cleared at next boot
    
    @param[in] 
    
    @retval VOID
    
**/
static
void
LEMClearPostError0199Function(
)
{
	EFI_STATUS	Status = EFI_SUCCESS;
	EFI_GUID    LenovoClearPost0199ErrorGuid = LENOVO_POSTF2HOTKEY_AND_CORRECTPASS_CLEAR0199ERROR_GUID;
	LENOVO_POST_F2HOTKEY_CORRECTPASS_CLEAR0199ERROR_PROTOCOL	*mLemPostF2AndCorrectPassClear0199 = NULL;
	
	Status = pBS->LocateProtocol(&LenovoClearPost0199ErrorGuid, NULL, &mLemPostF2AndCorrectPassClear0199);
	if(EFI_ERROR(Status)) return;

	mLemPostF2AndCorrectPassClear0199->LEMCorrectPasswordInput();
	mLemPostF2AndCorrectPassClear0199->LEMClearPostError0199();

	return;
}
#endif
 
/**
    Procedure:  SaveLNVHddPasswordToNvram
    Description: Save Hdd Password To Nvram at POST
    
    @param[in] UINT8                        HddPasswordType,
    @param[in] IDENTIFY_CONTROLLER_DATA     *IdentifyData,
    @param[in] UINT32                       BufferSize,
    @param[in] UINT8                        *HashedBuffer
    
    @retval VOID
    
**/
static
void
SaveLNVHddPasswordToNvram(
        IN UINT8                        HddPasswordType,
        IN IDENTIFY_CONTROLLER_DATA     *IdentifyData,
        IN UINT32                       BufferSize,
        IN UINT8                        *HashedBuffer
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(IdentifyData->SerialNumber, HddPasswordType, (UINT8)BufferSize, HashedBuffer);

    return;
}
 
//EIP577869 update OpalPasswordSupport minimum patch >>*
/**
    Procedure:  UnlockNVMeWithUSEROrADMINHDP
    Description: Use USER or ADMIN password to unlock M.2 SSD.
    
    @param[in] AMI_HDD_SECURITY_PROTOCOL   *AMIHDDSecurityProtocol,
    @param[in] UINT8                        PCIeSlotNum,
    @param[in] UINT8                        PasswordType,
    @param[in] UINT8                        *HashedBuffer,
    @param[in] IDENTIFY_CONTROLLER_DATA     *NVMeIdentifyData,
    @param[in] UINT8                        Hdd_Password_Rev_92
    
    @retval TRUE:  unlock successfully
            FALSE: failed
**/
BOOLEAN UnlockNVMeWithUSEROrADMINHDP(
        IN AMI_HDD_SECURITY_PROTOCOL   *AMIHDDSecurityProtocol,
        IN UINT8                        PCIeSlotNum,
        IN UINT8                        PasswordType,
        IN UINT8                        *HashedBuffer,
        IN IDENTIFY_CONTROLLER_DATA     *NVMeIdentifyData,
        IN UINT8                        Hdd_Password_Rev_92
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT16                      Control = 0x0000;
    UINT8                       Buffer[33];
    UINT8                       HddPassword[LEM_PASSWORD_LENGTH];
    LEM_PASSWORD_STORE_PROTOCOL *LemPasswordStoreProtocol = NULL;
    UINT8                       *SaveHddHashedBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UnlockNVMeWithUSEROrADMINHDP NVME Start \n"));
    if(!NvmePasswordEncodeProtocol) return FALSE;
    
    if(PasswordType == USER_NVME_HDP){
        Control = 0x0000;
    }else if(PasswordType == ADMIN_NVME_HDP){
        Control = 0x0001;
    }else{
        return FALSE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "PasswordType = %x\n",PasswordType ));
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    
    Status = NvmePasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            NVMeIdentifyData->SerialNumber,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] EfiLenovoHdpEncode = %r \n",Status));
    if(EFI_ERROR(Status)) return FALSE;
    
    MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
    MemCpy(Buffer,(VOID*)HddPassword, PW_ASSETID_LENGTH); 
    
    Status = AMIHDDSecurityProtocol->SecurityUnlockPassword(
                            (AMI_HDD_SECURITY_PROTOCOL *)AMIHDDSecurityProtocol,
                            Control,
                            Buffer
                            );
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol);
    if(!EFI_ERROR(Status) && LemPasswordStoreProtocol){
        Status = pBS->AllocatePool(EfiBootServicesData, VALID_HASH_RESULT_LENGTH , &SaveHddHashedBuffer);
        MemSet((void*)SaveHddHashedBuffer, VALID_HASH_RESULT_LENGTH, 0x00);
        MemCpy((UINT8*)SaveHddHashedBuffer, (UINT8*)HashedBuffer, VALID_HASH_RESULT_LENGTH);
        if(!EFI_ERROR(Status)){
            Status = LemPasswordStoreProtocol->SaveHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, PCIeSlotNum, PasswordType, VALID_HASH_RESULT_LENGTH, Hdd_Password_Rev_92, SaveHddHashedBuffer); //LEM_D20150625_IH_WMIHDPWType
            LEM_DEBUG (( DEBUG_VERBOSE, "SaveHddPasswordByPrintPort= %r\n",Status ));
            if(SaveHddHashedBuffer) pBS->FreePool(SaveHddHashedBuffer);
        }
    }
    
    return TRUE;
}
 
/**
    Procedure:  UnlockHDDWithHdpBackupInNvram
    Description: 
    
    @param[in] UINT8                         PCIeSlotNum,
    @param[in] AMI_HDD_SECURITY_PROTOCOL     *IDEPasswordSecurity,
    @param[in] IDENTIFY_CONTROLLER_DATA      *IdentifyData,
    @param[in] UINT8                         Hdd_Password_Rev_92
    
    @retval TRUE:  user input HDP unlock success; 
            FALSE: failed
**/
static
BOOLEAN
UnlockHDDWithHdpBackupInNvram(
  IN  UINT8                         PCIeSlotNum,
  IN  AMI_HDD_SECURITY_PROTOCOL     *NVMePasswordSecurity,
  IN  IDENTIFY_CONTROLLER_DATA      *IdentifyData,
  IN  UINT8                         Hdd_Password_Rev_92
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    LEM_POST_FLAG_PROTOCOL              *PostFlagProtocol = NULL;
    UINT8                               IsHdpRequired = 0;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    UINT8                               HddPasswordBufferSize;
    UINT8                               *HashedBuffer = NULL;
    
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) return FALSE;
    
    POST_FLAG_READ_MARCO(PostFlagProtocol, IsHdpRequired, sizeof(UINT8),&IsHdpRequired);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] NVME UnlockHDDWithHdpBackupInNvram \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "IsHdpRequired %x\n",IsHdpRequired));
    if(IsHdpRequired) return FALSE; //AUTO
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return FALSE;
    
    Status = LemHdpBackupToNvramProtocol->ReadHdpFromNvram(IdentifyData->SerialNumber, USER_NVME_HDP, &HddPasswordBufferSize, &HashedBuffer);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReadHdpFromNvram USER_NVME_HDP = %r\n",Status));
    if(!EFI_ERROR(Status)){
        if(UnlockNVMeWithUSEROrADMINHDP(NVMePasswordSecurity, PCIeSlotNum, USER_NVME_HDP, HashedBuffer, IdentifyData, Hdd_Password_Rev_92))
            goto UnlockByHdpInNvramSuccess;
    }
    
    Status = LemHdpBackupToNvramProtocol->ReadHdpFromNvram(IdentifyData->SerialNumber, ADMIN_NVME_HDP, &HddPasswordBufferSize, &HashedBuffer);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] ReadHdpFromNvram ADMIN_NVME_HDP = %r\n",Status));
    if(!EFI_ERROR(Status)){
        if(UnlockNVMeWithUSEROrADMINHDP(NVMePasswordSecurity, PCIeSlotNum, ADMIN_NVME_HDP, HashedBuffer, IdentifyData, Hdd_Password_Rev_92))
            goto UnlockByHdpInNvramSuccess;
    }
    
    return FALSE;
    
UnlockByHdpInNvramSuccess:
    return TRUE;
}
 
/**
    Procedure:  UnlockHddPasswordByType
    Description:  do real unlock hdd password  with non-hashed password 
    
    @param[in] AMI_HDD_SECURITY_PROTOCOL  *NVMePasswordSecurity,
    @param[in] IDENTIFY_CONTROLLER_DATA   *IdentifyData,
    @param[in] UINT8                      HddPasswordType, 
    @param[in] UINTN                      PasswordSizeInByte,
    @param[in] CHAR8                      *Password,
    @param[in] [out] UINT32                     *pFirstEncodedBufferSize, 
    @param[in] [out] UINT8                      **pFirstEncodedBuffer 
    
    @retval TRUE:  HDD is unlocked.
            OTHER :  unlock fail.   
**/
static BOOLEAN
UnlockHddPasswordByType(
  IN     AMI_HDD_SECURITY_PROTOCOL  *NVMePasswordSecurity,
  IN     IDENTIFY_CONTROLLER_DATA   *IdentifyData,
  IN     UINT8                      HddPasswordType, 
  IN     UINTN                      PasswordSizeInByte,
  IN     CHAR8                      *Password,
  IN OUT UINT32                     *pFirstEncodedBufferSize,   //Optional, NULL if no need
  IN OUT UINT8                      **pFirstEncodedBuffer       //Optional, NULL if no need, user's responsibility to free the buffer
)
{
    EFI_STATUS   Status  = EFI_SUCCESS;
    UINT16       Control = 0x0000,i=0;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        Buffer[33];   
    UINT8        *OutBuffer = NULL;   
    
    LEM_DEBUG (( DEBUG_VERBOSE, "UnlockHddPasswordByType\n"));
    
    if(!NvmePasswordEncodeProtocol) return FALSE;
    if(!NVMePasswordSecurity) return FALSE;
    if(!IdentifyData) return FALSE;
    if(PasswordSizeInByte==0) return FALSE;
    if(!Password) return FALSE;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "HddPasswordType = %x\n",HddPasswordType));
    
    if(HddPasswordType == USER_NVME_HDP) {
        Control = 0x0000;
    } else if(HddPasswordType == ADMIN_NVME_HDP) {
        Control = 0x0001;
    } else {
        return FALSE;
    }
    
    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    
    // Firstly hash the input string
    Status = NvmePasswordEncodeProtocol->EfiLenovoPasswordEncode(
                        (CHAR16*)Password,
                        PasswordSizeInByte,
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH
                        );
    if(EFI_ERROR(Status)) return FALSE;

    // Secondly use (hashed buffer + HddSerialNumber) and hash again
    Status = NvmePasswordEncodeProtocol->EfiLenovoHdpEncode(
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH,
                        IdentifyData->SerialNumber,
                        HddPassword,
                        LEM_PASSWORD_LENGTH
                        );
    if(EFI_ERROR(Status)) return FALSE;

    MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
    MemCpy(Buffer,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
//    MemCpy(Buffer,(VOID*)Password,PW_ASSETID_LENGTH); 
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]Buffer=\n"));
    for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)Buffer[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    
    Status = NVMePasswordSecurity->SecurityUnlockPassword(
                        (AMI_HDD_SECURITY_PROTOCOL *)NVMePasswordSecurity,
                        Control,
                        Buffer
                        );
    LEM_DEBUG (( DEBUG_VERBOSE , "SecurityUnlockPassword Status = %r \n",Status));
    // if unlock success, Out the first hashed buffer for future usage.
    if(!EFI_ERROR(Status)){
        if(pFirstEncodedBufferSize!=NULL && pFirstEncodedBuffer!=NULL){
            Status = pBS->AllocatePool(EfiBootServicesData, VALID_HASH_RESULT_LENGTH , &OutBuffer); 
            if(!EFI_ERROR(Status)){
                MemSet(OutBuffer, VALID_HASH_RESULT_LENGTH ,0x00);
                MemCpy(OutBuffer,(VOID*)HashedBuffer,  VALID_HASH_RESULT_LENGTH); 
                
                *pFirstEncodedBufferSize = VALID_HASH_RESULT_LENGTH; 
                *pFirstEncodedBuffer = OutBuffer;
            }
        } else {
            MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        }
    }
    
    MemSet((UINT8*)Buffer, sizeof(Buffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    
    if(!EFI_ERROR(Status)){
        return TRUE;
    }
    return FALSE;
}
 
/**
    Procedure:  PromoteUIUnlockHDD
    Description:   
    
    @param[in]  
    
    @retval TRUE:  user input HDP unlock success; 
            OTHER :  unlock fail.   
**/
BOOLEAN
PromoteUIUnlockNVMe(
  IN  UINT8                             PcieSlot,
  IN  UINT8                             PcieNvmeIndex,
  IN  UINT8                             Hdd_Password_Rev_92,
  IN  AMI_HDD_SECURITY_PROTOCOL         *NVMePasswordSecurity,
  IN  IDENTIFY_CONTROLLER_DATA          *IdentifyData
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    BOOLEAN     IsHddUnlocked = FALSE;
    UINT8       HddPasswordType = ADMIN_NVME_HDP;
    UINT8       RetryCount = MAX_HDP_RETRY_COUNT;
    CHAR16      *InputStr = NULL;
    CHAR16      *StringTail = NULL;
    UINTN       MaxInputSize = HDD_SETUP_PASSWORD_LENGTH * sizeof(CHAR16);
    UINT32      FirstEncodedBufferSize = 0;
    UINT8       *FirstEncodedBuffer = NULL;    
    BOOLEAN     ExceedMaxRetryTimes = FALSE;    
    BOOLEAN     DrawInvalidPassword = FALSE;
    AMI_EFI_KEY_DATA  			AmiKey;
    AMI_EFIKEYCODE_PROTOCOL   	*pKeyCodeProtocol = NULL;
    LEM_PASSWORD_STORE_PROTOCOL *LemPasswordStoreProtocol = NULL;    
    EFI_TPL 					CurrentTpl = 0;     //LEM_D20150731_FL_UsbKbdHotPlug
    //LEM_NVMESLOT_INDEX		NVMeSlotIndex;
    UINTN                       VarSize = 0;
    UINT16                      SecurityStatus = 0;
    UINT32                      NvmePasswordFlags = 0; 
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL  *pTseInterfacesUsedOnLEM = NULL;
    AMI_POST_MGR_KEY         HotKeyList[] = {                                                                     //index
                                {{SCAN_DELETE,  CHAR_NULL},            LEFT_CONTROL_PRESSED | LEFT_ALT_PRESSED},    //0     //never come here
                                {{SCAN_NULL,    CHAR_CARRIAGE_RETURN}, 0},                                          //1
                                {{EFI_SCAN_ESC, CHAR_NULL},            0},                                          //2
                                
                                {{SCAN_F1,      CHAR_NULL},            0}                                           //3     //keep the last one, maybe removed from KeyList
                            };
    UINT16                   HotKeyListCount = 0;
    UINT16                   pSelection = 0;    //DO NOT MODIFY THE DEFAULT VALUE !
    CHAR16  *HelpLine1[] = {
                L"Press",
                L" F1",
                L" to switch between Admin Password and User Password"};
    CHAR16 MessageString[100] = {0};
    CHAR16 PromptString[100] = {0};
    CHAR16 *TitleString = (CHAR16 *)L"System Security: Hard Disk Password Required";
    UINT8       SetupModeSelect = 0;
    UINTN           DriverTypeStrSize = 0;
    CHAR16          DriverTypeStr[512] = L"";
    STRING_REF      StrName;
    EFI_GRAPHICS_OUTPUT_PROTOCOL* _gop;
    BOOLEAN                     bUserAndAdminHdp = FALSE;
    LEM_KEYBOARD_LAYOUT_PROTOCOL  *LEMKeyboardLayoutProtocol = NULL;
    CHAR16                        *KeyboardLayout = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] PromoteUIUnlockNVMe entry \n"));
    
    if(PcieSlot > MAX_SUPPORTED_NVME_NUMBER - 1) return FALSE;
        
    Status = NVMePasswordSecurity ->ReturnIdePasswordFlags(NVMePasswordSecurity, &NvmePasswordFlags);
    if(EFI_ERROR(Status)) return FALSE;
    
    //
    if( ((NvmePasswordFlags & BIT12) == 0) && ((NvmePasswordFlags & BIT13) == 0))
    {
        //BIT12&13 were set by Data Store table. If error occured when 
        //  get the Data Store table , skip the password check UI .
        LEM_DEBUG (( DEBUG_WARN, "[CHL] No password installed or password installed by third party \n"));
        return FALSE;
    }
    //
    
    if(!(NvmePasswordFlags & BIT16)){
        LEM_DEBUG (( DEBUG_WARN, "[LHS] NO Admin HDP, unexpected condition!! \n"));
        return FALSE;
    }
    
    if(UnlockHDDWithHdpBackupInNvram(PcieSlot, NVMePasswordSecurity, IdentifyData, Hdd_Password_Rev_92)) return TRUE;
    if(FingerPrintUnlockNVMePassword(PcieSlot, Hdd_Password_Rev_92, NVMePasswordSecurity, IdentifyData)) return TRUE;
    
    if( Hdd_Password_Rev_92 == Rev92_USER_ADMIN && (NvmePasswordFlags & BIT17) 
            || (NvmePasswordFlags & BIT12))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  User And Admin Hdp installed \n" ));
        bUserAndAdminHdp = TRUE;
    }
    else
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  Admin Hdp installed \n" ));
        bUserAndAdminHdp = FALSE;
    }
    //bUserAndAdminHdp = TRUE; //Always set it to TRUE
    
    Status = PrepareConsoles();
    if(EFI_ERROR(Status)) {
        LEM_DEBUG (( DEBUG_VERBOSE, "[HDP]PrepareConsoles Failed =%r\n",Status ));
        return FALSE;
    }
    
    Status = sLEMSataPortOverride2Protocol->ReadPcieNvmeStringRef(sLEMSataPortOverride2Protocol, PcieSlot, PcieNvmeIndex, &StrName);
    LEM_DEBUG (( DEBUG_INFO, "[LHS] ReadPcieNvmeStringRef %r StrName %x \n",Status,StrName));
    if(!EFI_ERROR(Status))
    {
        DriverTypeStrSize = sizeof(DriverTypeStr);
        Status = HiiLibGetStringEx(sLEMSataPortOverride2Protocol->HiiHandle, StrName, "en-US", &DriverTypeStrSize, DriverTypeStr);
        LEM_DEBUG (( DEBUG_INFO, "[LHS] HiiLibGetStringEx %r \n",Status));
    }
    
    Status = pBS->LocateProtocol(&gTseInterfacesUsedOnLEMProtocolGuid, NULL, (VOID **)&pTseInterfacesUsedOnLEM);
    if(EFI_ERROR(Status)) pTseInterfacesUsedOnLEM = NULL;
    
//LEM_D20150731_FL_UsbKbdHotPlug Start
    CurrentTpl = pBS->RaiseTPL( TPL_HIGH_LEVEL ); //we store the current TPL
    pBS->RestoreTPL(TPL_APPLICATION); //setting the TPL level as application Level TPL
//LEM_D20150731_FL_UsbKbdHotPlug End
    
    pBS->AllocatePool(EfiBootServicesData, sizeof(CHAR16)+MaxInputSize ,  &InputStr); 
    if(!InputStr) return FALSE;
    MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
    StringTail = InputStr;
    
    //init to 0x00
    MemSet( (VOID*)&AmiKey , sizeof(AMI_EFI_KEY_DATA) , 0x00);
    
    Status = pBS->LocateProtocol (
                                 &gEfiGraphicsOutputProtocolGuid, 
                                 NULL, 
                                 (VOID**) &_gop
                                 );
    LEM_DEBUG (( DEBUG_VERBOSE, "  Locate gEfiGraphicsOutputProtocolGuid %r \n",Status ));
    if (!EFI_ERROR (Status)) 
    { 
        SetupModeSelect = GetSetupModeSelect();
    }
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    LEMHotKeyInactive(PostFlagProtocol);
    
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StopTseKeyTimer();
    
    Status = pBS->LocateProtocol(&gLemPasswordStoreProtocolGuid, NULL, (VOID **)&LemPasswordStoreProtocol); 
    
    Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &mPostMgr);
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_ERROR, "[LEM] Locate AmiPostManagerProtocol %r \n",Status));
        mPostMgr = NULL;
        SetupModeSelect = 0;
    }
    
    Status = pBS->LocateProtocol(&gLenovoKeyboardLayoutProtocolGuid, NULL, &LEMKeyboardLayoutProtocol);
    if(!EFI_ERROR(Status)) {
        KeyboardLayout = LEMKeyboardLayoutProtocol->LenovoGetKeyboardLayoutLang(LEMKeyboardLayoutProtocol);
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "Hdd_Password_Rev_92 in NVMeCheckPasswordUI.c = %x \n",Hdd_Password_Rev_92));
    do 
    {
        if(RetryCount==0) {
            ExceedMaxRetryTimes = TRUE;
            break;
        }
        
        if(SetupModeSelect == 1)   //ESA MODE
        {
#if defined(ESA_CUSTOM_SUPPORT) && (ESA_CUSTOM_SUPPORT == 1)
            HotKeyListCount = sizeof(HotKeyList)/sizeof(AMI_POST_MGR_KEY);
            
            //remove
            //{SCAN_F1,      CHAR_NULL},            0}
            if( !bUserAndAdminHdp )
            {
                if(HotKeyListCount)
                {
                    HotKeyListCount = HotKeyListCount - 1;
                }
            }
            
            if(HddPasswordType == USER_NVME_HDP)
                Swprintf(MessageString, L"Enter System %s User Password",DriverTypeStr);//shaun:just a sample need todo
            else 
                Swprintf(MessageString, L"Enter System %s Admin Password",DriverTypeStr);
            
            if(HddPasswordType == USER_NVME_HDP)
                Swprintf(PromptString, L"Enter User Password");//shaun:just a sample need todo
            else 
                Swprintf(PromptString, L"Enter Admin Password");
            
            pSelection = 0;  //re-init
            gST->ConIn->Reset( gST->ConIn, FALSE );
            Status = mPostMgr->GetPasswordEx( InputStr,
                                   HDD_SETUP_PASSWORD_LENGTH,
                                   TitleString,
                                   (CHAR16 *)&MessageString,
                                   ( bUserAndAdminHdp ) ? HelpLine1 : NULL,
                                   NULL,
                                   HotKeyList,
                                   HotKeyListCount,
                                   (CHAR16 *)&PromptString,
                                   &pSelection );
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] GetPasswordEx %r pSelection %x \n",Status,pSelection));
            //press 'Enter' key, return Success, pSelection = 0xFF (ESA default value)
            if(Status == EFI_ABORTED)
            {
                pSelection = 2; //EFI_SCAN_ESC
            }
            else
            {
                if(pSelection >= HotKeyListCount) pSelection = 1;   //CHAR_CARRIAGE_RETURN
            }
            
            LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] pSelection %x \n",pSelection));
#endif
        }
        else
        {
            DrawRequireHDPScreen(PcieSlot, PcieNvmeIndex, HddPasswordType, Wcslen(InputStr), DrawInvalidPassword, bUserAndAdminHdp, KeyboardLayout);
            
            if(!pKeyCodeProtocol){
                while(1){
                    Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
                    if(!EFI_ERROR(Status)) break;
                }
            }
            
            WaitForOneKey(pKeyCodeProtocol, &AmiKey);
            LEM_DEBUG (( DEBUG_VERBOSE , "Key.ScanCode = %x, Key.UnicodeChar = %x, Key.PS2ScanCode = %x \n", AmiKey.Key.ScanCode, AmiKey.Key.UnicodeChar, AmiKey.PS2ScanCode));
            
            DrawInvalidPassword = FALSE;
        }
        
        if( (AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN) ||
            (HotKeyList[pSelection].Key.UnicodeChar == CHAR_CARRIAGE_RETURN)
          )
        {
            pST->ConOut->EnableCursor( pST->ConOut, FALSE );
            RetryCount--;
            //if(*InputStr != 0x00)  // input string is valid
            //{    // Need prompt failure when no password inut , so remove the none password situation
                LEM_DEBUG (( DEBUG_VERBOSE , "InputStr password = %s \n",*InputStr));
                // init FirstEncodedBuffer and size to zero
                if(FirstEncodedBuffer!=NULL && FirstEncodedBufferSize!=0 ){
                    pBS->FreePool(FirstEncodedBuffer);
                    FirstEncodedBuffer = NULL;
                }
                /*if( Hdd_Password_Rev_92 == Rev92_USER_ADMIN && (NvmePasswordFlags & BIT17) ){ // HDD have USER+Admin
                    IsHddUnlocked = UnlockHddPasswordByType(NVMePasswordSecurity,
                				IdentifyData, 
                				HddPasswordType, 
                				Wcslen(InputStr)*sizeof(CHAR16), 
                				(UINT8*)InputStr,
                				&FirstEncodedBufferSize, 
                				&FirstEncodedBuffer
                				);
                    MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
                    StringTail = InputStr;
                    if(IsHddUnlocked) break;
                }
                else 
                { 
                    // HDD only have Admin, User password is not exist,
                    // In prompt windows and HDD have no User
                    IsHddUnlocked = UnlockHddPasswordByType(NVMePasswordSecurity,
                		    IdentifyData, 
                		    ADMIN_NVME_HDP,          
                		    Wcslen(InputStr)*sizeof(CHAR16), 
                		    (UINT8*)InputStr,    
                		    &FirstEncodedBufferSize, 
                		    &FirstEncodedBuffer
                		    );
                    MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
                    StringTail = InputStr;
                    if(IsHddUnlocked) {
                        HddPasswordType = ADMIN_NVME_HDP;
                        break;
                    }
                }*/
				
                //NVME unlock , do not care the password type
                IsHddUnlocked = UnlockHddPasswordByType(NVMePasswordSecurity,
                            IdentifyData, 
                            HddPasswordType, 
                            Wcslen(InputStr)*sizeof(CHAR16), 
                            (UINT8*)InputStr,
                            &FirstEncodedBufferSize, 
                            &FirstEncodedBuffer
                            );
                MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
                StringTail = InputStr;
                if(IsHddUnlocked) break;
                
                // here unlock failed
                MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
                StringTail = InputStr;
                DrawInvalidPassword = TRUE;
                
                if((SetupModeSelect == 1) && RetryCount)   //ESA MODE
                {
                    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->DisplayMsgBoxEx(HDP_CHECKEC_FAIL_MSGBOX);
                }
                
                continue;
            //}
			// Need prompt failure when no password input
            /*else  
            { 
                // if input string is invalid
                MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
                StringTail = InputStr;
                DrawInvalidPassword = TRUE;
                continue;   
            }*/
        }
        else if ( (( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == EFI_SCAN_ESC)) ||
                  (( HotKeyList[pSelection].Key.UnicodeChar == CHAR_NULL ) && ( HotKeyList[pSelection].Key.ScanCode == EFI_SCAN_ESC))
                )
        {
            // Clear all input String
            MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
            StringTail = InputStr;

            break;
        }
        else if( ( (( AmiKey.Key.UnicodeChar == CHAR_NULL ) && ( AmiKey.Key.ScanCode == SCAN_F1 )) ||
                   (( HotKeyList[pSelection].Key.UnicodeChar == CHAR_NULL ) && ( HotKeyList[pSelection].Key.ScanCode == SCAN_F1 )) ) &&
                 bUserAndAdminHdp
               )
        {
            // Clear all input String
            MemSet( (VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
            StringTail = InputStr;
            // Swich the User/Master
            if(HddPasswordType == USER_NVME_HDP) 
            {
                HddPasswordType = ADMIN_NVME_HDP;
            }
            else if(HddPasswordType == ADMIN_NVME_HDP)
            {
                HddPasswordType = USER_NVME_HDP;
            }
            continue;
        }
        //EIP273591 >>>
        else if ( ( AmiKey.KeyState.KeyShiftState & ( RIGHT_CONTROL_PRESSED | LEFT_CONTROL_PRESSED ) &&
                    AmiKey.KeyState.KeyShiftState & ( RIGHT_ALT_PRESSED | LEFT_ALT_PRESSED ) &&
                    AmiKey.Key.ScanCode == EFI_SCAN_DEL ) )
        {
            pRS->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
            EFI_DEADLOOP();
        }
        //EIP273591 <<<
        else
        {
            if(AmiKey.Key.UnicodeChar == CHAR_BACKSPACE){
                if( StringTail > InputStr){
                    StringTail--;
                }
                *StringTail = 0x00;
            }
            else if((AmiKey.Key.UnicodeChar != 0) && OemCheckIsAllowedPasswordChar(AmiKey.Key.UnicodeChar)) {
                if( Wcslen(InputStr)< HDD_SETUP_PASSWORD_LENGTH){//MAX input length is 64 
                    *StringTail = AmiKey.Key.UnicodeChar;
                    StringTail++;
                }
            }
        }
    }while(TRUE);
    
    if(KeyboardLayout != NULL) {
        pBS->FreePool(KeyboardLayout);
    }
    
    if(ExceedMaxRetryTimes){
        LEMLogPswInvalidError();
        
        if(SetupModeSelect == 1)
        {
            if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->DisplayMsgBoxEx(HDP_FATAL_ERROR_MSGBOX);
        }
        else
            DrawExceededMaxRetryCount();
        
        pBS->RaiseTPL( TPL_HIGH_LEVEL );
        EFI_DEADLOOP();
    }
    
    MemSet((VOID*)InputStr , sizeof(CHAR16)+MaxInputSize , 0x00);
    pBS->FreePool(InputStr);
    
    //save the FirstEncodedBuffer 
    if(IsHddUnlocked && LemPasswordStoreProtocol!=NULL){
        if(FirstEncodedBuffer!=NULL && FirstEncodedBufferSize!=0 ){
            //record the first hashed buffer
            LEM_DEBUG (( DEBUG_VERBOSE, "FirstEncodedBufferSize=%x\n", FirstEncodedBufferSize));
            LEM_DEBUG (( DEBUG_VERBOSE, "PcieSlot =%x , HddPasswordType = %x \n", PcieSlot , HddPasswordType));
            LemPasswordStoreProtocol->SaveHddPasswordByPrintPort(LEM_NVME_HARDDISK_PASSWORD, PcieSlot, HddPasswordType,FirstEncodedBufferSize,Hdd_Password_Rev_92, FirstEncodedBuffer); //LEM_D20150625_IH_WMIHDPWType
            SaveLNVHddPasswordToNvram(HddPasswordType, IdentifyData, FirstEncodedBufferSize, FirstEncodedBuffer);
#if defined POSTF2HotKeyAndCorrectPassClear0199 && POSTF2HotKeyAndCorrectPassClear0199
            LEMClearPostError0199Function();
#endif
        }
    }
    
    //free buffer
    if(FirstEncodedBuffer!=NULL && FirstEncodedBufferSize!=0 ){
        pBS->FreePool(FirstEncodedBuffer);
        FirstEncodedBuffer = NULL;
    }
    
    Status = RestoreScreenMode();
    
    LEMHotKeyActive(PostFlagProtocol,0xFFFF);
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StartTseKeyTimer();
    
//LEM_D20150731_FL_UsbKbdHotPlug Start
    pBS->RaiseTPL( TPL_HIGH_LEVEL ); // Raising the TPL before reverting back as TPL may be changes in between
    pBS->RestoreTPL( CurrentTpl );  //reverting back the original TPL
//LEM_D20150731_FL_UsbKbdHotPlug End
    return IsHddUnlocked;
}
//EIP577869 update OpalPasswordSupport minimum patch <<*

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
