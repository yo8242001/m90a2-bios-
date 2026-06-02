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
// $Header:\LenovoPkg\Universal\NetworkOffLineLocker\OneTimePassword.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\NetworkOffLineLocker\OneTimePassword.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OneTimePassword.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\ConsoleControl.h>
#include <Protocol/AmiKeyCode.h>
#include <Protocol\SimpleTextOut.h>
#include <Protocol\AMIPostMgr.h>
#include <Protocol\SimplePointer.h>
#include <Protocol\SimpleTextIn.h>
#include <KeyboardCommonDefinitions.h>
#include <Protocol\SMBios.h>
#include <Protocol\AmiSmbios.h>
#include <Protocol\NOLProtocol.h>
#include <Library\OEMEMLib.h>
#include <NOLCommon.h>
#include "minisetup.h"
#include "screen.h"
#include "OTPMD5Lib.h"


#define EDIT_LINE_ATTRB     EFI_BACKGROUND_BLACK | EFI_WHITE  
#define MAX_INPUT_CYCLES    3

#define RANDOM_NUM_LENGTH    8

#define SYSTEM_PAP_LENGTH    PW_ASSETID_LENGTH

//----------------------------------------------------------------------
// External Function/Variable Declaration
//---------------------------------------------------------------------
VOID SetDesiredTextMode();
VOID DrawWindow( UINTN Left, UINTN Top, UINTN Width, UINTN Height, UINT8 Attrib, BOOLEAN Border, BOOLEAN Shadow );
VOID DrawBorder( UINTN Left, UINTN Top, UINTN Width, UINTN Height );
VOID DrawStringWithAttribute( UINTN Col, UINTN Row, CHAR16 *String, UINT8 Attrib );
VOID FlushLines( UINTN Top, UINTN Bottom );
VOID DoRealFlushLines();
VOID ClearScreen( UINT8 Attrib );
VOID DrawLineWithAttribute( UINTN Col, UINTN Row, UINTN Length, CHAR16 Type, UINT8 Attrib );
UINTN EfiStrLen (IN CHAR16   *String);
EFI_STATUS GetSystemUUID( EFI_GUID *uuid);
VOID OTP_Rand( UINT8* Buffer, UINTN Length);

extern SCREEN_BUFFER	*gActiveBuffer;
extern BOOLEAN gEnterSetup;
//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------


//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------
UINT32 gPacketID = 1;

static EFI_CONSOLE_CONTROL_SCREEN_MODE BackupMode;
static UINTN   gMaxX, gMaxY;

EFI_GUID  gUUID;
UINT8     gRandomNum[RANDOM_NUM_LENGTH];

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
    Procedure:   Unicode2Int
    Description: convert a UINT16 char to a UINT8 number
    
    @param[in]CHAR16 wchar
    
    @retval   CHAR8

**/
static CHAR8 Unicode2Int( CHAR16 wchar){
    CHAR8   AsciiChar;

    AsciiChar = (CHAR8)wchar;

    if (( AsciiChar >= '0') && ( AsciiChar <= '9') ){
        AsciiChar = AsciiChar - '0';
    } else if (( AsciiChar >= 'A') && (AsciiChar <= 'F') ){
        AsciiChar = AsciiChar - 'A' + 0x0a;
    } else if (( AsciiChar >= 'a') && (AsciiChar <= 'f') ){
        AsciiChar = AsciiChar - 'a'+ 0x0a;
    } else {
        AsciiChar = 0;
    }
    return AsciiChar;
}
 
/**
    Procedure:   AssemHex
    Description: 
    
    @param[in]CHAR8 High
    @param[in]CHAR8 Low
    
    @retval   UINT8

**/
static UINT8 AssemHex(CHAR8 High, CHAR8 Low){
    return (High<<4)+Low;
}
 
/**
    Procedure:   ConvertUStr2Hex
    Description: 
    
    @param[in]CHAR16 UCharHigh
    @param[in]CHAR16 UcharLow
    
    @retval   UINT8

**/
static UINT8 ConvertUStr2Hex(CHAR16 UCharHigh, CHAR16 UcharLow){
    UINT8 HighHex, LowHex;

    HighHex = Unicode2Int(UCharHigh);
    LowHex = Unicode2Int(UcharLow);

    return AssemHex(HighHex,LowHex);
}
 
/**
    Procedure:   Ascii2Int
    Description: 
    
    @param[in]CHAR8 AsciiChar
    
    @retval   CHAR8

**/
static CHAR8 Ascii2Int( CHAR8 AsciiChar){

    if (( AsciiChar >= '0') && ( AsciiChar <= '9') ){
        AsciiChar = AsciiChar - '0';
    } else if (( AsciiChar >= 'A') && (AsciiChar <= 'F') ){
        AsciiChar = AsciiChar - 'A' + 0x0a;
    } else if (( AsciiChar >= 'a') && (AsciiChar <= 'f') ){
        AsciiChar = AsciiChar - 'a'+ 0x0a;
    } else {
        AsciiChar = 0;
    }
    return AsciiChar;
}
 
/**
    Procedure:   ConvertAscii2Hex
    Description: 
    
    @param[in]CHAR16 CharHigh
    @param[in]CHAR16 charLow
    
    @retval   UINT8

**/
static UINT8 ConvertAscii2Hex(CHAR8 charHigh, CHAR8 charLow){
    UINT8 HighHex, LowHex;

    HighHex = Ascii2Int(charHigh);
    LowHex = Ascii2Int(charLow);

    return AssemHex(HighHex,LowHex);
}
 
/**
    Procedure:   ConvertByteTo2ASCII
    Description: 
    
    @param[in]UINT8 *strOutput
    @param[in]UINT8 Value
    
    @retval   UINT8

**/
static VOID ConvertByteTo2ASCII(UINT8 *strOutput,UINT8 Value)
{
    UINT8 temp = (UINT8)(Value>>4);

    if (temp<=9) 
        strOutput[0] = temp+'0';
    else
        strOutput[0] = temp+'A'-0x0A;

    if ((Value&0x0f) <= 9) 
        strOutput[1] = (UINT8)(Value&0x0f)+'0';
    else
        strOutput[1] = (UINT8)(Value&0x0f)+'A'-0x0A;
}
 
/**
    Procedure:   ConvertRandomNumToStr
    Description: ext, 0x9A to byte[2], byte[0]='9', byte[1]='A'
    
    @param[in]UINT8 *strOutput,
    @param[in]UINT8 *RandomBuf,
    @param[in]UINT8 RLen
    
    @retval    

**/
static VOID  ConvertRandomNumToStr(
    UINT8 *strOutput,
    UINT8 *RandomBuf,
    UINT8 RLen)
{
    UINT8 i = 0;

    for (i=0; i< RLen; i++){
        ConvertByteTo2ASCII((UINT8*)&strOutput[i*2],RandomBuf[i]);
    }
}
 
/**
    Procedure:   DisablePowerButton
    Description: Disable Power Button when AFU.
    
    @param[in] 
    
    @retval    

**/
static VOID DisablePowerButton(VOID)
{
    // Disable PWR Button SMI
    IoWrite16(PM_BASE_ADDRESS + 0x02, IoRead16(PM_BASE_ADDRESS + 0x02) & 0xFEDF);
}
 
/**
    Procedure:   WaitForOneKey
    Description:  
    
    @param[in] AMI_EFI_KEY_DATA *AmiKey
    
    @retval    

**/
static VOID WaitForOneKey(AMI_EFI_KEY_DATA *AmiKey)
{
	EFI_STATUS Status;
    AMI_EFIKEYCODE_PROTOCOL     *pKeyCodeProtocol = NULL;
    EFI_GUID gAmiEfiKeycodeProtocolGuid = AMI_EFIKEYCODE_PROTOCOL_GUID;

    while(1){
        Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gAmiEfiKeycodeProtocolGuid, (void*)&pKeyCodeProtocol);
        if(!EFI_ERROR(Status)) break;
    }

    if ( pKeyCodeProtocol != NULL )
    {
        while(TRUE)
        {
            Status = pKeyCodeProtocol->ReadEfikey( pKeyCodeProtocol, AmiKey );
            if(! EFI_ERROR( Status ))
                break;
        }
    }
}
 
/**
    Procedure:   DisConnectConsoleIn
    Description:  
    
    @param[in] 
    
    @retval    

**/
static VOID DisConnectConsoleIn()
{
    EFI_STATUS  Status;
    UINTN       HandleCount;
    EFI_HANDLE  *HandleBuffer = NULL;
    UINTN       Index;
    EFI_GUID    gSimplePointerGuid = EFI_SIMPLE_POINTER_PROTOCOL_GUID;
    EFI_GUID    gEfiSimpleTextInProtocolGuid = EFI_SIMPLE_TEXT_INPUT_PROTOCOL_GUID;
                                      
    //disconnect all SimpleTextIn controller ...
    Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gEfiSimpleTextInProtocolGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
    if (!EFI_ERROR (Status)) {
        for (Index = 0; Index < HandleCount; Index++) {
            Status = pBS->DisconnectController (HandleBuffer[Index], NULL, NULL);
        }
        pBS->FreePool (HandleBuffer);
    }

    HandleBuffer = NULL;
    Status = pBS->LocateHandleBuffer (
                  ByProtocol,
                  &gSimplePointerGuid,
                  NULL,
                  &HandleCount,
                  &HandleBuffer
                  );
    if (!EFI_ERROR (Status)) {
        for (Index = 0; Index < HandleCount; Index++) {
            Status = pBS->DisconnectController (HandleBuffer[Index], NULL, NULL);
        }
        pBS->FreePool (HandleBuffer);
    }

    return ;
}
 
/**
    Procedure:   SaveScreenBuffer
    Description:  function to get the backup of the screen.
    
    @param[in] 
    
    @retval    

**/
static VOID *SaveScreenBuffer( VOID )
{
	SCREEN_BUFFER *Buffer;

	Buffer = EfiLibAllocatePool( sizeof(SCREEN_BUFFER) );

	if ( Buffer != NULL )
	{
		MemCopy( Buffer, gActiveBuffer, sizeof(SCREEN_BUFFER) );
		Buffer->ScreenTag = SAVE_SCREEN_TAG;
	}

	return (VOID *)Buffer;
}
 
/**
    Procedure:   RestoreScreenBuffer
    Description: function to restore the screen from the saved screen buffer.
    
    @param[in] VOID *ScreenBuffer
    
    @retval    

**/
static VOID RestoreScreenBuffer( VOID *ScreenBuffer )
{
	SCREEN_BUFFER *Buffer = (SCREEN_BUFFER *)ScreenBuffer;

	MouseStop();

	if ( ( Buffer == NULL ) || ( Buffer->ScreenTag != SAVE_SCREEN_TAG ) )
		return;

	///Clear Original data in the buffers before restoring with saved screen buffer.
	MemSet(gActiveBuffer, sizeof(SCREEN_BUFFER), 0);
	MemSet(gFlushBuffer, sizeof(SCREEN_BUFFER), 0);

	MemCopy( gActiveBuffer, Buffer, sizeof(SCREEN_BUFFER) );
	gActiveBuffer->ScreenTag = ACTIVE_SCREEN_TAG;

	//FlushLines( 0, gMaxRows - 1 );
	//DoRealFlushLines();

	MemFreePointer( (VOID **)&Buffer );

	MouseRefresh();
}
 
/**
    Procedure:   DrawMiddleLine
    Description:  
    
    @param[in] UINTN Col,
    @param[in] UINTN Row
    @param[in] UINTN Length
    @param[in] UINT8 Attrib
    
    @retval    

**/
static
VOID
DrawMiddleLine(UINTN Col, UINTN Row, UINTN Length, UINT8 Attrib )
{
    DrawLineWithAttribute( Col, Row, 1, BOXDRAW_VERTICAL_RIGHT, Attrib);
    DrawLineWithAttribute( Col+1, Row, Length-2, BOXDRAW_HORIZONTAL, Attrib);
    DrawLineWithAttribute( Col+Length-1, Row, 1, BOXDRAW_VERTICAL_LEFT, Attrib);
}
 
/**
    Procedure:   DrawHaltSystemWindow
    Description:  
    
    @param[in]  UINTN CenterX,
    @param[in] UINTN CenterY
    
    @retval    

**/
static
VOID
DrawHaltSystemWindow(UINTN CenterX, UINTN CenterY)
{
    UINT8	      ColorAttrib = 0;
    CHAR16        *HaltStr = L"Input OTP error 3 times, System HALT!";
    UINTN         MaxStrlen;
    UINTN         X,Y;
    UINTN         Width,Height;

    ColorAttrib = EFI_BACKGROUND_RED | EFI_WHITE;
    MaxStrlen = Wcslen(HaltStr);

    Width = MaxStrlen+2+2; //add 2 sideline and 2 blank
    X = CenterX - Width/2 ; 
    Height = 3;
    Y = CenterY - Height/2;
    
    // Clear the Screen
	ClearScreen( EFI_BACKGROUND_BLACK | EFI_BLACK );

    DrawWindow( X, Y, Width,Height, ColorAttrib, TRUE, FALSE );

    ColorAttrib = EFI_BACKGROUND_RED | EFI_WHITE;
    DrawStringWithAttribute( X+(Width-MaxStrlen)/2, Y + 1, HaltStr, ColorAttrib );

    FlushLines(0, gMaxY-1);        
    DoRealFlushLines();
}
 
/**
    Procedure:   DrawOTPInputErrorWindow
    Description:  
    
    @param[in]  UINTN CenterX,
    @param[in]  UINTN CenterY
    
    @retval    

**/
VOID
DrawOTPInputErrorWindow(UINTN CenterX, UINTN CenterY)
{
    UINT8	      ColorAttrib = 0;
    CHAR16        *WarningStr = L"Warning";
    CHAR16        *CheckOPTFailStr = L"OTP check failed!";
    CHAR16        *ContinueStr = L"Continue";
    UINTN         MaxStrlen;
    UINTN         X,Y;
    UINTN         Width,Height;

    ColorAttrib = EFI_BACKGROUND_RED | EFI_WHITE;
    MaxStrlen = MAX( Wcslen(WarningStr),Wcslen(CheckOPTFailStr));
    MaxStrlen = MAX( MaxStrlen, Wcslen(ContinueStr));

    if(MaxStrlen%2!=0) MaxStrlen+=1;

    Width = MaxStrlen+2+2; //add 2 sideline and 2 blank
    X = CenterX - Width/2 ; 
    Height = 8;
    Y = CenterY - Height/2;
    
    DrawWindow( X, Y, Width,Height, ColorAttrib, TRUE, TRUE );
    DrawMiddleLine( X, Y+2, Width, ColorAttrib);

    ColorAttrib = EFI_BACKGROUND_RED | EFI_WHITE;
    DrawStringWithAttribute( X+(Width-Wcslen(WarningStr))/2, Y + 1, WarningStr, ColorAttrib );
    DrawStringWithAttribute( X+(Width-MaxStrlen)/2, Y + 3, CheckOPTFailStr, ColorAttrib );
    ColorAttrib = EFI_BACKGROUND_BLACK | EFI_WHITE;
    DrawStringWithAttribute( X+(Width-Wcslen(ContinueStr))/2, Y + 5, ContinueStr, ColorAttrib );

    FlushLines(0, gMaxY-1);       
    DoRealFlushLines();
}
 
/**
    Procedure:   DrawOTPMainWindows
    Description:  
    
    @param[in]  UINTN CurrentX,
    @param[in]  UINTN CurrentY
    @param[in]  UINTN    Width, 
    @param[in]  UINTN    Height, 
    @param[in]  EFI_GUID *Uuid,
    @param[in]  UINT8    *RandomNum,
    @param[in]  CHAR16   *InputBuffer,  
    @param[in]  UINTN    MaxInputLen
    
    @retval    EFI_STATUS

**/
EFI_STATUS
DrawOTPMainWindows(
    UINTN    CurrentX, 
    UINTN    CurrentY, 
    UINTN    Width, 
    UINTN    Height, 
    EFI_GUID *Uuid,
    UINT8    *RandomNum,
    CHAR16   *InputBuffer, 
    UINTN    MaxInputLen
)
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8	      ColorAttrib = 0;
    CHAR16        *OTP = L"One Time Password Windows";
                                           //[ 01020304-0506-0708-090A-0B0C0D0E0F10 ]
    CHAR16        *MachineID = L"Machine ID: [                                      ]";
    CHAR16        *Key =       L"Key:        [                                      ]";
    CHAR16        *EnterOTP =  L"Enter OTP:  [                                      ]";
    CHAR16        *InputOTP =               L"                                      ";  
    UINTN         CurrentEditLineX = 0, CurrentEditLineY = 0;
    UINTN         CursorX,CursorY;
    UINTN         BufferLen;

    Swprintf(MachineID, L"Machine ID: [ %G ]", Uuid);
    Swprintf(Key,       L"Key:        [ %02X%02X%02X%02X%02X%02X%02X%02X ]",\
                             RandomNum[0],RandomNum[1],RandomNum[2],RandomNum[3],
                             RandomNum[4],RandomNum[5],RandomNum[6],RandomNum[7]);
    DrawWindow( CurrentX, CurrentY, Width,Height, EFI_BACKGROUND_BLUE | EFI_WHITE, TRUE, FALSE );

    ColorAttrib = EFI_BACKGROUND_BLUE | EFI_WHITE;
    DrawMiddleLine(CurrentX, CurrentY+2, Width, ColorAttrib);
    DrawStringWithAttribute( CurrentX+(Width-Wcslen(OTP))/2, CurrentY + 1, OTP, ColorAttrib );
    DrawStringWithAttribute( CurrentX+1, CurrentY+4, MachineID, ColorAttrib );
    DrawStringWithAttribute( CurrentX+1, CurrentY+5, Key, ColorAttrib );
    DrawStringWithAttribute( CurrentX+1, CurrentY+6, EnterOTP, ColorAttrib );

    ColorAttrib = EDIT_LINE_ATTRB;
    CurrentEditLineX = CurrentX+14;
    CurrentEditLineY = CurrentY+6;
    DrawStringWithAttribute( CurrentEditLineX, CurrentEditLineY, InputOTP, ColorAttrib ); 

    if(InputBuffer[0]!=0){
        ColorAttrib = EDIT_LINE_ATTRB;
        CurrentEditLineX = CurrentX+14;
        CurrentEditLineY = CurrentY+6;
        DrawStringWithAttribute( CurrentEditLineX, CurrentEditLineY, InputBuffer, ColorAttrib ); 
    }

    FlushLines(0, gMaxY-1); 
    DoRealFlushLines();

    //Set cursor
    BufferLen = Wcslen(InputBuffer);
    if(BufferLen>=MaxInputLen){
        CursorX = CurrentEditLineX+MaxInputLen-1;
        CursorY = CurrentEditLineY;
    } else {
        CursorX = CurrentEditLineX + BufferLen;
        CursorY = CurrentEditLineY;
    }
    pST->ConOut->SetCursorPosition(pST->ConOut, CursorX, CursorY);
    pST->ConOut->EnableCursor( pST->ConOut, TRUE );

    return  Status;
}
 
/**
    Procedure:   RandomKeyToSystemOTP
    Description:  
    
    @param[in]  UINT8 *RandomNum,
    @param[in][out]UINT8 *SystemOTP
    
    @retval    

**/
RandomKeyToSystemOTP(
  IN      UINT8 *RandomNum,
  IN OUT  UINT8 *SystemOTP
)
{
    UINT8           *MD5OutStr = NULL;
	UINT8           RandomNumStr[RANDOM_NUM_LENGTH*2+1] = {0};

    // generate MD5 key of random key
    ConvertRandomNumToStr(RandomNumStr,RandomNum, RANDOM_NUM_LENGTH);
    MD5OutStr = MD5_sign( RandomNumStr , RANDOM_NUM_LENGTH*2);

    // ext: md5 0102030405060708 is: 
    //          6b741269B8310ED10155099679CF85A9
    // OTP:     6716B30D ( 1, 3, 5, 7 ,9, 11, 13 , 15)
    SystemOTP[0] = ConvertAscii2Hex( MD5OutStr[1-1], MD5OutStr[3-1]);
    SystemOTP[1] = ConvertAscii2Hex( MD5OutStr[5-1], MD5OutStr[7-1]);
    SystemOTP[2] = ConvertAscii2Hex( MD5OutStr[9-1], MD5OutStr[11-1]);
    SystemOTP[3] = ConvertAscii2Hex( MD5OutStr[13-1], MD5OutStr[15-1]);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]SystemOTP=%X,%X,%X,%X\n", SystemOTP[0] , SystemOTP[1],SystemOTP[2] ,SystemOTP[3]  ));
}
 
/**
    Procedure:   DrawOTPMainWindows
    Description:  
    
    @param[in]  UINTN CurrentX,
    @param[in]  UINTN CurrentY
    @param[in]  UINTN    Width, 
    @param[in]  UINTN    Height, 
    @param[in]  EFI_GUID *Uuid,
    @param[in]  UINT8    *RandomNum,
    
    @retval    EFI_STATUS

**/
EFI_STATUS
DrawOneTimePasswordWindow(
    IN UINTN    CurrentX, 
    IN UINTN    CurrentY, 
    IN UINTN    Width, 
    IN UINTN    Height,
    IN EFI_GUID *Uuid,
    IN UINT8    *RandomNum
)
{
    AMI_EFI_KEY_DATA AmiKey;
    EFI_STATUS      Status = EFI_ABORTED;
    CONST UINT8     OTPLen = 4; 
    UINT8           SystemOTP[4];
    CHAR16          *InputBuffer ;
    UINTN           BufferLen;
    UINTN           BufferLenMax = OTPLen*2;
    UINT8           i;
    UINT8           BufferIndex;
    UINT8           Screen[4];
    UINT8           MaxInputCycle = 0;
    BOOLEAN         HaltSystem = FALSE;
    LEM_POST_FLAG_PROTOCOL      *PostFlagProtocol = NULL;
    
    
//LEM_D20150731_FL_UsbKbdHotPlug Start
    EFI_TPL CurrentTpl = 0;
    CurrentTpl = pBS->RaiseTPL( TPL_HIGH_LEVEL ); //we store the current TPL
    pBS->RestoreTPL( TPL_APPLICATION); //setting the TPL level as application Level TPL
//LEM_D20150731_FL_UsbKbdHotPlug End   
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    LEMHotKeyInactive(PostFlagProtocol);

    Status = pBS->AllocatePool(EfiBootServicesData, (BufferLenMax+1)*sizeof(CHAR16), &InputBuffer);
    if(EFI_ERROR(Status))   goto Exit;
    pBS->SetMem(InputBuffer,(BufferLenMax+1)*sizeof(CHAR16), 0 );
    pBS->SetMem(Screen,sizeof(Screen), 0 );
    
    // init SystemOTP
    pBS->SetMem(SystemOTP,sizeof(SystemOTP), 0);

    // get systemOTP
    RandomKeyToSystemOTP(&RandomNum[0] , &SystemOTP[0]);

    // Clear the Screen
	ClearScreen( EFI_BACKGROUND_BLACK | EFI_BLACK );

// enable below code to debug OTP debug_start
//{
//    CHAR16 *OTPValueStr = L"DBG:OTP is:[              ]";
//
//    pBS->SetMem(OTPValueStr,sizeof(OTPValueStr), 0);
//
//    Swprintf(OTPValueStr, L"[TEST]OTP is:[ %02X%02X%02X%02X ]", SystemOTP[0],SystemOTP[1],SystemOTP[2],SystemOTP[3]);
//    DrawStringWithAttribute( (gMaxX-Wcslen(OTPValueStr))/2, gMaxY-1, OTPValueStr, EFI_BACKGROUND_RED | EFI_WHITE );
//}
// debug_end

    DrawOTPMainWindows(CurrentX,CurrentY,Width,Height,Uuid,RandomNum,InputBuffer,BufferLenMax);

    BufferLen = 0;
    while(TRUE)
    {
        WaitForOneKey(&AmiKey);

        if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN)
        {
            i = 0;
            if(Wcslen(InputBuffer) == OTPLen*2) { //if input buffer len is 8
                for(i=0,BufferIndex=0;i<OTPLen;i++,BufferIndex+=2){
                    Screen[i] = ConvertUStr2Hex(InputBuffer[BufferIndex],InputBuffer[BufferIndex+1]);
                    if( Screen[i]!= SystemOTP[i]) break;
                }
            }

            if(i<OTPLen){ //not equal
                    DrawOTPInputErrorWindow( CurrentX+(Width/2) , CurrentY+(Height/2));

                    while(TRUE)
                    {
                        WaitForOneKey(&AmiKey);

                        if(AmiKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN){
                            break;
                        }
                    }

                    DrawOTPMainWindows(CurrentX,CurrentY,Width,Height,Uuid,RandomNum,InputBuffer,BufferLenMax);

                    if(++MaxInputCycle >= MAX_INPUT_CYCLES) {
                        HaltSystem = TRUE;
                        break;
                    }
                    Status = EFI_ABORTED;
            }

            if(i == OTPLen){ //compare ok
                Status = EFI_SUCCESS;
                goto _DrawOneTimePasswordWindowEnd ;   // free buffer and go on POST.
                break;
            }
            if(HaltSystem){ //will lock system
                Status = EFI_ABORTED;
                goto _DrawOneTimePasswordWindowEnd ;   // free buffer and lock system.
                break;
            }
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
            //-LEM_DEBUG (( DEBUG_VERBOSE, "Key.ScanCode = %x, Key.UnicodeChar = %x, Key.PS2ScanCode = %x\n", AmiKey.Key.ScanCode, AmiKey.Key.UnicodeChar, AmiKey.PS2ScanCode));
            if(AmiKey.Key.UnicodeChar == CHAR_BACKSPACE)
            {
                BufferLen = Wcslen(InputBuffer);
                if(BufferLen>=BufferLenMax){
                    BufferLen = BufferLenMax;
                }                    
                if(BufferLen>0){
                    BufferLen=BufferLen-1;
                }
                InputBuffer[BufferLen] = 0;
            }
            else
            {
                if(AmiKey.Key.UnicodeChar != 0)
                {
                    BufferLen = Wcslen(InputBuffer);
                    if(BufferLen>=BufferLenMax) BufferLen=BufferLenMax-1;
                    InputBuffer[BufferLen] = AmiKey.Key.UnicodeChar;
                }
            }
            //LEM_DEBUG (( DEBUG_VERBOSE, "[OTP]InputBuffer=%S\n",InputBuffer);
            DrawOTPMainWindows(CurrentX,CurrentY,Width,Height,Uuid,RandomNum,InputBuffer,BufferLenMax);
        }
        
    }

_DrawOneTimePasswordWindowEnd:
    if(InputBuffer){
        pBS->FreePool(InputBuffer);
    }

    if(HaltSystem){
        DrawHaltSystemWindow( gMaxX/2 , gMaxY/2);
#if defined(LNV_DISCONNECT_CONSOLE_IN) && (LNV_DISCONNECT_CONSOLE_IN == 1)
        DisConnectConsoleIn();
#endif
        DisablePowerButton();
        //will lock system
        EFI_DEADLOOP();
    }

    // Clear the Screen
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_BLACK );
    FlushLines(0, gMaxY-1); 
    DoRealFlushLines();

Exit:
    LEMHotKeyActive(PostFlagProtocol,0xFFFF);
//LEM_D20150731_FL_UsbKbdHotPlug Start
    pBS->RaiseTPL( TPL_HIGH_LEVEL ); // Raising the TPL before reverting back as TPL may be changes in between
    pBS->RestoreTPL( CurrentTpl );  //reverting back the original TPL
//LEM_D20150731_FL_UsbKbdHotPlug End    
    return Status;
}
 
/**
    Procedure:   SetOTPScreenEnv
    Description:  
    
    @param[in] 
    
    @retval    EFI_STATUS

**/
EFI_STATUS SetOTPScreenEnv(){

    EFI_STATUS                     Status = EFI_SUCCESS;
    EFI_CONSOLE_CONTROL_PROTOCOL   *ConsoleControl = NULL;
    EFI_CONSOLE_CONTROL_SCREEN_MODE Mode;

    Status = pBS->LocateProtocol(&gEfiConsoleControlProtocolGuid,NULL,&ConsoleControl);
    if (EFI_ERROR(Status)) return Status;

    if (ConsoleControl==NULL || pST->ConOut==NULL) return EFI_NOT_AVAILABLE_YET;
       
    Status = ConsoleControl->GetMode(ConsoleControl,&Mode,NULL,NULL);
    if (EFI_ERROR(Status)) return Status;

//    if (Mode!=EfiConsoleControlScreenText)
//    {
//        BackupMode = Mode;
//	    Status = ConsoleControl->SetMode( ConsoleControl, EfiConsoleControlScreenText );
//    }

    SetDesiredTextMode();
    return Status;
}
 
/**
    Procedure:   RestoreScreenEnv
    Description:  
    
    @param[in] 
    
    @retval    EFI_STATUS

**/
EFI_STATUS RestoreScreenEnv()
{
    EFI_STATUS                     Status = EFI_SUCCESS;
    EFI_CONSOLE_CONTROL_PROTOCOL   *ConsoleControl = NULL;

    if (BackupMode!=EfiConsoleControlScreenText)
    {
        Status = pBS->LocateProtocol(&gEfiConsoleControlProtocolGuid,NULL,&ConsoleControl);
        if (EFI_ERROR(Status)) return Status;
	    Status = ConsoleControl->SetMode( ConsoleControl, BackupMode );
    }

    return Status;
}
 
/**
    Procedure:   DoOneTimePassword
    Description:  
    
    @param[in] EFI_EVENT        Event,
    @param[in] VOID             *Context
    
    @retval     

**/
VOID DoOneTimePassword (
    IN EFI_EVENT        Event,
    IN VOID             *Context )
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           X,Y;
    UINTN           WindowXMaxLen = 54;
    UINTN           WindowYMaxLen = 8;
    VOID            *ScreenBuffer = NULL;
    EFI_GUID        *uuid = NULL;
    UINT8           *RandomNum = NULL;

    uuid = &gUUID;
    RandomNum = &gRandomNum[0];

    // set screen mode
    SetOTPScreenEnv();

    // query the screen resolution
    pST->ConOut->QueryMode(pST->ConOut,pST->ConOut->Mode->Mode, &gMaxX, &gMaxY);

    // set the position of OTP screen
    X = (gMaxX-WindowXMaxLen)/2;
    Y = (gMaxY-WindowYMaxLen)/2;
    
    // save orginal screen buffer
    ScreenBuffer = SaveScreenBuffer();

    // draw OTP
    Status = DrawOneTimePasswordWindow(X, Y, WindowXMaxLen, WindowYMaxLen, uuid, RandomNum);

    // restore screen buffer
    RestoreScreenBuffer( ScreenBuffer );

    // restore screen mode
    RestoreScreenEnv();

    pBS->CloseEvent(Event);
}
 
/**
    Procedure:   DoNetworkOffLineLocker
    Description:  
    
    @param[in] 
    
    @retval     

**/
VOID DoNetworkOffLineLocker()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_GUID        UUID;
    UINT8           RandomNum[RANDOM_NUM_LENGTH];
    NOL_PROTOCOL    *pNolProtocol = NULL;
    NOL_SERVER_INFO NOLServerInfo;
    NOL_UDP_PACKET  *NolUdpPacket = NULL;
    EFI_TIME        TimeStamp;
    NOL_UDP_PACKET  *ReceivedUdp = NULL;
    UINT32          ReceivedUdpSize = 0;
    BOOLEAN         IsCommunicationSuccess = FALSE; 
    CHAR8           SystemOTP[4];
    EFI_EVENT       BeforeBootEvent;
    EFI_GUID        gNetworkOfflineLockerProtocolGuid = NOL_PROTOCOL_GUID;

    // if locate NOL protocol fail, return
    Status = pBS->LocateProtocol(&gNetworkOfflineLockerProtocolGuid, NULL, &pNolProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]Locate NolProtocol = %r\n", Status));
    if(EFI_ERROR(Status)) return ;

    // init UUID to 0xFF and get uuid
    pBS->SetMem(&UUID, sizeof(EFI_GUID) , 0xFF);
    Status = GetSystemUUID(&UUID);
    
    // get random number
    OTP_Rand(&RandomNum[0], RANDOM_NUM_LENGTH);

    // get NOL ServerInfo
    Status = pNolProtocol->GetNOLServerInfo(&NOLServerInfo);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]GetNOLServerInfo = %r\n", Status));
    if(EFI_ERROR(Status)) return ;

    // send and receive udp (clinet/server) 
    if(!EFI_ERROR(Status) && gEnterSetup!=TRUE){
        Status = pBS->AllocatePool(EfiBootServicesData, sizeof(NOL_UDP_PACKET), &NolUdpPacket);

        if(!EFI_ERROR(Status) && (NolUdpPacket!=NULL)){
            // Fill udp data packet
            pBS->SetMem(NolUdpPacket, sizeof(NOL_UDP_PACKET), 0);
            pRS->GetTime (&TimeStamp, NULL); 
            NolUdpPacket->NOLUdpData.PacketID = gPacketID++;
            pBS->CopyMem(&NolUdpPacket->NOLUdpData.MachineID, &UUID, sizeof(Machine_ID_INFO));
            NolUdpPacket->NOLUdpData.TimeStamp = TimeStamp;
            pBS->CopyMem(&(NolUdpPacket->NOLUdpData.Key[0]), &RandomNum[0], RANDOM_NUM_LENGTH);

            // Send out packet
            Status = pNolProtocol->SendNOLMsgToServer(
                                NOLServerInfo.IPAddress,
                                NOLServerInfo.ServerPort,
                                (VOID*)NolUdpPacket,
                                sizeof(NOL_UDP_PACKET)
                                );
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL]SendNOLMsgToServer=%r\n", Status));

            if(!EFI_ERROR(Status)){
                Status = pBS->AllocatePool(EfiBootServicesData, sizeof(NOL_UDP_PACKET), &ReceivedUdp);
                if(!EFI_ERROR(Status) && (ReceivedUdp!=NULL)){ 
                    ReceivedUdpSize = sizeof(NOL_UDP_PACKET);
                    Status = pNolProtocol->ReceiveNOLMsgFromServer(
                                    NOLServerInfo.IPAddress,
                                    NOLServerInfo.ServerPort,
                                    (VOID*)ReceivedUdp,
                                    &ReceivedUdpSize
                                    );
                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ReceiveNOLMsgFromServer=%r\n", Status));
                    // Check if data matchs?
                    if(!EFI_ERROR(Status)){
                        // get systemOTP
                        RandomKeyToSystemOTP(&RandomNum[0] , &SystemOTP[0]);
                        
                        IsCommunicationSuccess = FALSE;
                        while(TRUE){
                            // compare the received data except NOLUdpData.Key[]
                            if(MemCmp(ReceivedUdp,NolUdpPacket,\
                                sizeof(UINT32)+sizeof(UINT32)*3+sizeof(Machine_ID_INFO)+sizeof(EFI_TIME)))
                            {
                                break;
                            }
                
                            // compare the NOLUdpData.Key[] with OTP[]
                            if(ReceivedUdp->NOLUdpData.Key[0] != SystemOTP[0]) break;
                            if(ReceivedUdp->NOLUdpData.Key[1] != SystemOTP[1]) break;
                            if(ReceivedUdp->NOLUdpData.Key[2] != SystemOTP[2]) break;
                            if(ReceivedUdp->NOLUdpData.Key[3] != SystemOTP[3]) break;

                            // if all data include OTP match , message verify passed
                            IsCommunicationSuccess = TRUE; 
                            break;
                        }
                    }
                }
            }
        }
    }

    if(NolUdpPacket){
        pBS->FreePool(NolUdpPacket);
    }
    if(ReceivedUdp){
        pBS->FreePool(ReceivedUdp);
    }

    // Client/Server Communication passed
    if(IsCommunicationSuccess) return;

    // do OTP on Before Boot
    MemCpy( (VOID*)&gUUID, (VOID*)&UUID, sizeof(EFI_GUID));
    MemCpy( (VOID*)&gRandomNum, (VOID*)&RandomNum[0], RANDOM_NUM_LENGTH);
    Status = CreateReadyToBootEvent( TPL_NOTIFY, 
                                     DoOneTimePassword, 
                                     NULL, 
                                     &BeforeBootEvent );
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
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
