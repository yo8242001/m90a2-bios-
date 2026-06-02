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


//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include "minisetup.h"
#include "MessageBox.h"
#include "LEMTseEsa.h"
#include <GenericVar.h>
#include "Protocol\LEMDiskRelatedProtocol.h"
#include "Include\Protocol\AMIPostMgr.h"
#include "Protocol\HiiConfigAccess.h"
#include "Protocol\PasswordEncodeProtocol.h"
#include <Protocol\PciIo.h>
#include <Protocol\PciRootBridgeIo.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <Protocol\DevicePath.h>
#include <Protocol\AMIPostMgr.h>
#include "HdpSetupScreenVfr.h"
//LEM_D20140703_CZ_HddEraseApp  Start 
#include "Protocol\SimplePointer.h"
#include "Protocol\SimpleTextIn.h"
//LEM_D20140703_CZ_HddEraseApp End
#include <LEMHddSecurity.h>
//support multiLang >>
#include "AMITSEStrTokens.h"
#include "LenovoModulePkg\Universal\MultiLanguageSupport\MultiLanguageSupport.h"
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
//support multiLang <<

#if defined L_AMD_Platform && L_AMD_Platform==1
static UINT8   gLNVPowerState;
#endif
//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS DoHdpErase(
    IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
    IN EFI_BROWSER_ACTION Action,
    IN EFI_QUESTION_ID KeyValue,
    IN UINT8 Type,
    IN EFI_IFR_TYPE_VALUE *Value,
    OUT EFI_BROWSER_ACTION_REQUEST *ActionRequest
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT8   ProgressBox;
static UINTN    Percent;
AMI_POST_MGR_KEY    OutKey;
CHAR16   *Title = NULL;//support multiLang [] = L"WARNING";
CHAR16   *Message = NULL;//support multiLang [] = L"Security erase is in progress, please don't turn off the computer!";
CHAR16   Legend[] = L"";
VOID    *ProgerssHandle = NULL;

static LEM_DISK_RELATED_PROTOCOL * LemDiskRelatedPortocol = NULL;
static IDENTIFY_DATA  IdentifyData={0} ;
static UINT32  EraseCommandTimeout =0;
static EFI_GUID gEfiLenovoPasswordEncodeProtocolGuid = EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL_GUID;
static  EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *LenovoPasswordEncodeProtocol = NULL;
static  AMI_POST_MANAGER_PROTOCOL *mPostMgr = NULL;
//static    UINTN flag=0;
EFI_GUID gHdpEraseAppSetup = HDPERASE_FORM_SET_GUID;
static  EFI_EVENT gKeyTimer = NULL;
/*
	Call Back function of HDP Erase APP
*/
EFI_HII_CONFIG_ACCESS_PROTOCOL CallBack = {NULL,NULL,DoHdpErase};
CALLBACK_INFO SetupCallBack[] =
{
    // Last field in every structure will be filled by the Setup
    { &gHdpEraseAppSetup, &CallBack, HDPERASE_FORM_SET_CLASS, 0, 0},
};
//LEM_D20140703_CZ_HddEraseApp  Start 
static WaitCount = 0;
//LEM_D20140703_CZ_HddEraseApp  End
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  TimerStopTimer
    Description:function to stop the timer event.
  
        
    @param[in]EFI_EVENT *Event
    
    @retval   EFI_STATUS 
    
**/

EFI_STATUS AppTimerStopTimer( EFI_EVENT *Event )
{
    EFI_STATUS Status = EFI_SUCCESS;

    if ( ( Event == NULL ) || ( *Event == NULL ) )
        return Status;

    gBS->CloseEvent( *Event );
    *Event = NULL;

    return Status;
}
//LEM_D20140703_CZ_HddEraseApp Start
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
//LEM_D20140703_CZ_HddEraseApp End
 
/**
    Procedure:  TimerCreateTimer
    Description:function to create a timer event and to set the timer
  
        
    @param[in]EFI_EVENT *Event
    @param[in]EFI_EVENT_NOTIFY Callback,
    @param[in]VOID *Context
    @param[in]EFI_TIMER_DELAY Delay, 
    @param[in]UINT64 Trigger,
    @param[in]EFI_TPL CallBackTPL 
    
    @retval   EFI_STATUS 
    
**/
EFI_STATUS AppTimerCreateTimer( EFI_EVENT *Event, EFI_EVENT_NOTIFY Callback,
        VOID *Context, EFI_TIMER_DELAY Delay, UINT64 Trigger, EFI_TPL CallBackTPL )
{
    EFI_STATUS Status;
    UINT32 EventType = EFI_EVENT_TIMER;

    if ( Callback != NULL )
        EventType |= EFI_EVENT_NOTIFY_SIGNAL;
    
    Status = pBS->CreateEvent(
            EventType,
            CallBackTPL,
            Callback,
            Context,
            Event
            );

    if ( EFI_ERROR( Status ) )
        return Status;

    Status = pBS->SetTimer( *Event, Delay, Trigger );
    if ( EFI_ERROR( Status ) )
        AppTimerStopTimer( Event );

    return Status;
}

/**
    Procedure:  UpdateProgressBarTo100Percent
    Description: Timer Event CallBack Function To Update Progress Bar
  
        
    @param[in]
    
    @retval 
    
**/

VOID UpdateProgressBarTo100Percent()
{
    mPostMgr->DisplayProgress(AMI_PROGRESS_BOX_UPDATE,Title,Message,Legend,100,(VOID**)&ProgerssHandle,&OutKey);
}  
 
/**
    Procedure:  DisableInput
    Description: Disable PowerButton SMI and Keyboard function before Flash Boot Block
  
        
    @param[in]
    
    @retval 
    
**/
VOID
DisableInput(
)
{
    UINT8   Data = 0;
    // Disable PWR Button SMI
    IoWrite16(PM_BASE_ADDRESS + 0x02, IoRead16(PM_BASE_ADDRESS + 0x02) & 0xFEDF);
//LEM_D20140703_CZ_HddEraseApp Start	
#if defined(LNV_DISCONNECT_CONSOLE_IN) && (LNV_DISCONNECT_CONSOLE_IN == 1)
     DisConnectConsoleIn();
#endif
//LEM_D20140703_CZ_HddEraseApp End	
    #if defined L_AMD_Platform && L_AMD_Platform==1
    // Disable PWR Button SMI
     Data = ReadSbSmiIo8(0xac);
     gLNVPowerState = Data & (BIT6+BIT7);
     Data &= ~(BIT06+BIT7); // Disable PBtn
     WriteSbSmiIo8 (0xac,Data); 
    #endif

//    OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);
}
 
/**
    Procedure:  EnableInput
    Description: Enable PowerButton SMI and Keyboard function 
  
        
    @param[in]
    
    @retval 
    
**/
VOID
EnableInput(
)
{
    UINT8 Data=0;

    //Clear All PM  Statuses
    IoWrite16(PM_BASE_ADDRESS,IoRead16(PM_BASE_ADDRESS));
    // Re-ensable PWR Button SMI
    IoWrite16(PM_BASE_ADDRESS + 0x02, BIT05 + BIT08);

    #if defined L_AMD_Platform && L_AMD_Platform==1
    // Enable PWR Button SMI
     Data = ReadSbSmiIo8(0xac);
//     gPowerState = Data & (BIT6+BIT7);
     Data |= gLNVPowerState; // Enable PBtn
     WriteSbSmiIo8 (0xac,Data); 
    #endif


 //   pBS->RestoreTPL(OldTpl);
}

/**
    Procedure:  UpdateProgressBar
    Description: Timer Event CallBack Function To Update Progress Bar
  
        
    @param[in]EFI_EVENT Event,
    @param[in]VOID *Context
    
    @retval 
    
**/
VOID UpdateProgressBar(
    IN EFI_EVENT Event, 
    IN VOID *Context
)
{
    UINTN   temp;

    Percent+=1;

    temp = Percent*100 / EraseCommandTimeout;

    if(temp>=100){
        return;
    }

    mPostMgr->DisplayProgress(AMI_PROGRESS_BOX_UPDATE,Title,Message,Legend,temp,(VOID**)&ProgerssHandle,&OutKey);
}
 
/**
    Procedure:  StartProgressBar
    Description: Function to StartProgressBar
  
        
    @param[in] 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
StartProgressBar(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    Status = pBS->LocateProtocol(&gAmiPostManagerProtocolGuid, NULL, &mPostMgr);
    if(EFI_ERROR(Status))   return  Status;

    Percent =0;

    ProgressBox = AMI_PROGRESS_BOX_INIT;
    Status = mPostMgr->DisplayProgress (ProgressBox,Title,Message,Legend,Percent,&ProgerssHandle,(AMI_POST_MGR_KEY*)&OutKey);

    Status = AppTimerCreateTimer( &gKeyTimer, UpdateProgressBar, NULL, TimerPeriodic, 25*TIMER_ONE_SECOND, EFI_TPL_CALLBACK );


    return  Status;
}
 
/**
    Procedure:  DestroyProgressBar
    Description: Function to DestroyProgressBar
  
        
    @param[in] 
    
    @retval  
    
**/
VOID
DestroyProgressBar(
)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    if(mPostMgr == NULL)    return  ;

    AppTimerStopTimer(gKeyTimer);

    ProgressBox = AMI_PROGRESS_BOX_CLOSE;
    Status = mPostMgr->DisplayProgress (ProgressBox,Title,Message,Legend,Percent,&ProgerssHandle,(AMI_POST_MGR_KEY*)&OutKey);

    return;
}
 
/**
    Procedure:  _LenovoTseHdpEncode
    Description: This routine will encode the hdp followed lenovo's spec
  
        
    @param[in] UINT8 *Password,
    @param[in] UINTN MaxSize,
    @param[in] UINT8 *HddSerialNumber
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
_LenovoTseHdpAppEncode(UINT8 *Password, UINTN MaxSize, UINT8 *HddSerialNumber)
{
    EFI_STATUS  Status;
    UINT8       pHdpBuffer[LEM_PASSWORD_LENGTH];
    EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL *LenovoPasswordEncodeProtocol = NULL;

    Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&LenovoPasswordEncodeProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE, "LocateProtocol gEfiLenovoPasswordEncodeProtocolGuid454545 Status = %r\n",Status));

    if(EFI_ERROR(Status))   return  Status;
    
    //Store Hash256 HDP for system reset from Windows.
    MemSet( pHdpBuffer, LEM_PASSWORD_LENGTH, 0 ); 
    Status = LenovoPasswordEncodeProtocol->EfiLenovoHdpEncode(
                    Password,
                    VALID_HASH_RESULT_LENGTH,
                    HddSerialNumber,
                    pHdpBuffer,
                    LEM_PASSWORD_LENGTH
                    );
    LEM_DEBUG (( DEBUG_VERBOSE, "LenovoPasswordEncodeProtocol->EfiLenovoHdpEncode pHashedBuffer Status = %r\n",Status));

    if(EFI_ERROR(Status)) return    Status;
    
    MemSet( Password, MaxSize, 0 ); 
    MemCpy( Password, pHdpBuffer, (MaxSize < PW_ASSETID_LENGTH) ? MaxSize : PW_ASSETID_LENGTH);
    
    return Status;
}
 
/**
    Procedure:  SendEraseUnitCommand
    Description: Function to SendEraseUnitCommand
  
        
    @param[in] UINT16   Index,
    @param[in] UINT8    * Text
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
SendEraseUnitCommand(
    IN UINT16   Index,
    IN UINT8    * Text
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       Buffer[32]={0};
    UINT8       HddSerialNumber[HDD_SERIAL_NUMBER_LENGTH];
    UINT16  Control = 0; //Only user Password //LEM_D20151117_KG_HDDErase
    LEM_HDD_SECURITY_PROTOCOL *IDEPasswordSecurity=NULL;
//LEM_D20151117_KG_HDDErase Start   
    UINT32  EraseCommandTimeoutMax;
    UINT16  IdentifyDataEraseModeTimeoutValue;
//LEM_D20151117_KG_HDDErase End
    
    if(LemDiskRelatedPortocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "LocateProtocol gEfiLEMDiskRelatedProtocolGuid Status = %r\n",Status));
            if(EFI_ERROR(Status))  return Status; 
                               }
    Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData((UINT8)Index, &IdentifyData);      
    LEM_DEBUG (( DEBUG_VERBOSE, "LemDiskRelatedPortocol GetLemDiskIdentifyData Status = %r\n",Status));
    if(EFI_ERROR(Status))   return  Status;
  
//LEM_D20151117_KG_HDDErase Start
   //Get Erase Unit Command time..
    //Bit 8 of word 80 is a copy of ATA8-ACS is supported
    if(IdentifyData.Major_Revision_80 & BIT10){// If supports ACS-3 
	    
	    //Bit 5 of word 128 is a copy of Enhanced security erase supported
	    if(IdentifyData.Security_Status_128 & BIT5 ) {
		    IdentifyDataEraseModeTimeoutValue = (UINT32)IdentifyData.Time_Esecurity_Earse_90;
		    Control |= BIT1;
	    } else {
		    IdentifyDataEraseModeTimeoutValue = (UINT32)IdentifyData.Time_security_Earse_89;
	    }	    
	    
            // The definition of Identify Data Word 90 and Word 89 in ACS-3
            // Bit 15 is 1=Extended Time is reported in bits 14:0
            //        is 0=Time is reported in bits 7:0
            
            // ACS-3 Table A.40 & Table A.41
            // Table A.40 - Short format ENHANCED SECURITY ERASE TIME field
            // Value    Time
            // 0        Value not specified
            // 1..254   (Value*2) minutes
            // 255      >508 minutes
            //
            // Table A.41 - Extended format ENHANCED SECURITY ERASE TIME field
            // Value    Time
            // 0        Value not specified
            // 1..32766 (Value*2) minutes
            // 32767    >65532 minutes	    
            if(IdentifyDataEraseModeTimeoutValue & BIT15){
                EraseCommandTimeout = (UINT32)(IdentifyDataEraseModeTimeoutValue & 0x7FFF);
                EraseCommandTimeoutMax = 32766;
            } else {
                EraseCommandTimeout = (UINT32)(IdentifyDataEraseModeTimeoutValue & 0xFF);
                EraseCommandTimeoutMax = 254;
            }  
    }else{// Older ATA/ATAPI Spec
	    //IdentifyDataEraseModeTimeoutValue= (UINT32)IdentifyData.Time_security_Earse_89;
	    //Bit 5 of word 128 is a copy of Enhanced security erase supported
	    if(IdentifyData.Security_Status_128 & BIT5 ) {
		    EraseCommandTimeout = (UINT32)IdentifyData.Time_Esecurity_Earse_90;
		    Control |= BIT1;
	    } else {
		    EraseCommandTimeout = (UINT32)IdentifyData.Time_security_Earse_89;
	    }	  
	    EraseCommandTimeoutMax = 254;
    }
    
    if(EraseCommandTimeout <= EraseCommandTimeoutMax) {
        EraseCommandTimeout = EraseCommandTimeout * 2 * 60 /30; //Value * 2S
    }/* else {
        EraseCommandTimeout = 0; // Infinite Timeout
    }*/ 
    
    ERASE_COMMAND_TIMEOUT_MULTIPLY(EraseCommandTimeout)
    
//     EraseCommandTimeout= (UINT32)IdentifyData.Time_security_Earse_89;
//     if(EraseCommandTimeout <= 254)// {
//     EraseCommandTimeout=EraseCommandTimeout * 2 * 60 /30; //Value * 2S
//LEM_D20151117_KG_HDDErase End     
    
    //Get HDD Serial number
    MemSet(HddSerialNumber , HDD_SERIAL_NUMBER_LENGTH, 0x00);   
    MemCpy(HddSerialNumber,(UINT8*)IdentifyData.Serial_Number_10,HDD_SERIAL_NUMBER_LENGTH);
    
    //unlock hdd password
    Status = _LenovoTseHdpAppEncode (Text, HDD_SETUP_PASSWORD_LENGTH * sizeof(CHAR16), HddSerialNumber);
    LEM_DEBUG (( DEBUG_VERBOSE, "_LenovoTseHdpEncode  HDD_SETUP_PASSWORD_LENGTH Status = %r\n",Status));
        
    MemCpy(Buffer,(UINT8*)Text,32);
    Status = LemDiskRelatedPortocol->GetLemSecurityProtocolInterface((UINT8)Index, &IDEPasswordSecurity);
    LEM_DEBUG (( DEBUG_VERBOSE, "LemDiskRelatedPortocol GetLemSecurityProtocolInterface Status = %r\n",Status));
    if(EFI_ERROR(Status))   return  Status;
//LEM_D20151117_KG_HDDErase    Control =0; //Only user Password

    //Disable Power Button
    DisableInput();
    
    // First try user password to unlock the Hdd password
    Status = IDEPasswordSecurity->SecurityEraseUnit(
                                (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                                Control,
                                Buffer
                                );
    LEM_DEBUG (( DEBUG_VERBOSE , "  SecurityEraseUnit %r \n",Status));

    return  Status;
}

//support multiLang >>

/**
    Procedure:  GetHiiString
    Description:This function Reads a String from HII
  
        
    @param[in]EFI_HII_HANDLE   HiiHandle - Efi Hii Handle
    @param[in] STRING_REF       Token     - String Token
    @param[in][out]UINTN        *pDataSize - Length of the StringBuffer
    @param[out]EFI_STRING      *ppData - The buffer to receive the characters in the string.
    
    @retval  EFI_STATUS
    
**/
static
EFI_STATUS GetHiiString(
    IN EFI_HII_HANDLE HiiHandle,
    IN STRING_REF Token,
    IN OUT UINTN *pDataSize, OUT EFI_STRING *ppData
)
{
    EFI_STATUS Status;
    
    if (!*ppData) *pDataSize=0;
    
    Status = HiiLibGetString(HiiHandle, Token, pDataSize, *ppData);
    if (!EFI_ERROR(Status)) return Status;
    //--- If size was too small free pool and try with right size, which was passed
    if (Status==EFI_BUFFER_TOO_SMALL)
    {
        if (*ppData) pBS->FreePool(*ppData);
        
        if (!(*ppData=Malloc(*pDataSize))) return EFI_OUT_OF_RESOURCES;
        
        Status = HiiLibGetString(HiiHandle, Token, pDataSize, *ppData);
    }
    
    return Status;
}
//support multiLang <<
 
/**
    Procedure:  DoHdpErase
    Description:This function is a callback function , and will Send HDP ERASE COMMAND to HDD.
  
        
    @param[in]const EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
    @param[in]EFI_BROWSER_ACTION Action,
    @param[in]EFI_QUESTION_ID KeyValue,
    @param[in]UINT8 Type,
    @param[in]EFI_IFR_TYPE_VALUE *Value,
    @param[out]EFI_BROWSER_ACTION_REQUEST *ActionRequest
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS DoHdpErase(
    IN CONST EFI_HII_CONFIG_ACCESS_PROTOCOL *This,
    IN EFI_BROWSER_ACTION Action,
    IN EFI_QUESTION_ID KeyValue,
    IN UINT8 Type,
    IN EFI_IFR_TYPE_VALUE *Value,
    OUT EFI_BROWSER_ACTION_REQUEST *ActionRequest
)
{
    EFI_STATUS  Status = EFI_SUCCESS;   
    UINTN       VariableSize=0;
    UINT8   data[PW_ASSETID_LENGTH+1]={0};
    UINT16  Index=0;
    UINT8   *Text=NULL;
//support multiLang >>    
    EFI_GUID                gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;  
    EFI_STRING              EraseWarningTitle = NULL;
    EFI_STRING              EraseWarningMessage = NULL;
    UINTN                   StringSize = 0;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT64                  HandleAddr = 0;  
    EFI_HII_HANDLE          gHiiHandle = NULL;
    
    
    if(PostFlagProtocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
        if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return EFI_NOT_FOUND;          
    }
    
    if(gHiiHandle==NULL ){
        //POST_FLAG_READ_MARCO(PostFlagProtocol, SetupHiiHandle, sizeof(EFI_HII_HANDLE),&gSetupHiiHandle);
        POST_FLAG_READ_MARCO(PostFlagProtocol, TSEHiiHandle, sizeof(UINT64),&HandleAddr);
        gHiiHandle = (EFI_HII_HANDLE)HandleAddr;
    }
    
    Status  = GetHiiString(gHiiHandle, SetupStrID_WarnigTitle , &StringSize, &EraseWarningTitle);
    if(EFI_ERROR(Status)) return Status;
    Title = (CHAR16*)EraseWarningTitle;
    
    StringSize = 0;
    Status  = GetHiiString(gHiiHandle, SetupStrID_WarnigMessage , &StringSize, &EraseWarningMessage);
    if(EFI_ERROR(Status)) return Status;
    Message = (CHAR16*)EraseWarningMessage;
//support multiLang <<  
    
//LEM_D20140703_CZ_HddEraseApp Start            
    if (KeyValue != HDPERASE_INTERACTIVE_KEY) 
          return EFI_SUCCESS;     

    if(WaitCount < 4){
       WaitCount++;
          return EFI_SUCCESS;
    }
//LEM_D20140703_CZ_HddEraseApp End            
    VariableSize = sizeof(data);        
    Status = pRS->GetVariable (
                              LEMHDPEraseAppDataVarName,
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VariableSize,
                              data
                              );  
            if(EFI_ERROR(Status))   return Status;
            Index = data[PW_ASSETID_LENGTH];
    
    Status = pBS->AllocatePool( EfiBootServicesData, PW_ASSETID_LENGTH, &Text );
    if(EFI_ERROR(Status))   return Status;
    //MemSet( Text, PW_ASSETID_LENGTH, 0 ); 
    //Text = MallocZ(HDD_SETUP_PASSWORD_LENGTH* sizeof(CHAR16));
    
    //if ( Text == NULL ) return EFI_OUT_OF_RESOURCES;
    //pBS->SetMem (Text, PW_ASSETID_LENGTH, 0);    
    
    MemCpy(Text,data,PW_ASSETID_LENGTH);
    
    Status = StartProgressBar();
    LEM_DEBUG (( DEBUG_VERBOSE, "StartProgressBar begin Status = %r\n",Status));
    if(EFI_ERROR(Status)) return  Status;              
    
    Status = SendEraseUnitCommand(Index,Text);
    if(EFI_ERROR(Status)) return  Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "SendEraseUnitCommand  Status = %r\n",Status));
    
    if(Text != NULL)
       pBS->FreePool(Text);
    
    while(Percent <EraseCommandTimeout){};
       
    UpdateProgressBarTo100Percent();
    pBS->Stall(1000*2000); //1s
    
    //Enable PB
    EnableInput();
    
    //Destroy the progress bar
    DestroyProgressBar();
                
    //ReturnValue = LemPswSetupMessagebox(HDP_ERASE_UNIT_CONFIRM_MSGBOX);
    //LemPswSetupMessagebox(HDP_ERASE_UNIT_CONFIRM_MSGBOX);
    //Do clod reset..
//LEM_D20140703_CZ_HddEraseApp Start            
    IoWrite8(0xcf9,0x0e);
//LEM_D20140703_CZ_HddEraseApp End                         
    return Status;
}
 
/**
    Procedure:  HdpEraseAppCommandPresent
    Description:Function to process the app command
  
        
    @param[in] 
    
    @retval  BOOLEAN
    
**/
BOOLEAN
HdpEraseAppCommandPresent(
)
{
	EFI_STATUS	Status;
	UINTN		VariableSize;
	UINT8		data;

	VariableSize = sizeof(UINT8);
	Status = pRS->GetVariable (
                 LEMHDPERASEAppEnableVarName,
                 &gLenovoGlobalVariableGuid,
                 NULL,
                 &VariableSize,
                 &data
                 );


	if(EFI_ERROR(Status) || data!=0x55)	return	FALSE;
	return	TRUE;
}
 
/**
    Procedure:  HdpSetupScreenEntry
    Description:This is the standard EFI driver entry point , This driver will
                Load HDP Erase VFR to HII database
  
        
    @param[in] EFI_HANDLE ImageHandle - ImageHandle of the loaded driver
    @param[in] EFI_SYSTEM_TABLE SystemTable - Pointer to the System Table
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS EFIAPI HdpSetupScreenEntry (IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    if(!HdpEraseAppCommandPresent())
        return	EFI_SUCCESS;
    
    LoadResources(ImageHandle, sizeof(SetupCallBack) / sizeof(CALLBACK_INFO), SetupCallBack, NULL);
    
    return EFI_SUCCESS;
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
