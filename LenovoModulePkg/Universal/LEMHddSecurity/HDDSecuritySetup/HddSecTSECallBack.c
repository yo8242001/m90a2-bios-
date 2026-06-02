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
// $Header:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecTSECallBack.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecTSECallBack.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: HddSecTSECallBack.c
//
// Description: TSE call backs in HDD security form.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include "token.h"
#include <AutoId.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\HiiString.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
//#include <Protocol\PDiskInfo.h>
//#include <Protocol\PIDEController.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <Library\LEMPOSTErrorLib.h>
#include <LEMHddSecurity.h>
#include "string.h"
#include "HiiLib.h"
#include "LEMTseEsa.h"
 //LEM_CZ_D20140522_EventLog_Add Start
#include <GenericVar.h> 
 //LEM_CZ_D20140522_EventLog_Add End
#include "AMITSEStrTokens.h"
#include "SetupStringID.h"
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <LEMCommonDef.h>

#include "AMIVfr.h"
#include "PwdLib.h"
#include "variable.h"
//#include "MessageBox.h"
//AMI_IFR_MSGBOX is defined in "MessageBox.h", here directly copy it to avoid compile error
#include <Setup.h>

///
/// This specify the length of buffer which HII get the string and place it to.
/// The buffer use stack space, so you should care that and define a suitable value,
/// no too lager, no too small
///
#define HDD_STRING_LENGTH 256

#ifndef AMI_IFR_MSGBOX
typedef struct _IFR_MSGBOX
{ // this structure is, in some way, following EFI_IFR structures
    UINT8   Opcode, Length;
    UINT16  Title;
    /*EFI_HII_HANDLE*/VOID *    TextHandle;
    UINT16  Text;
}AMI_IFR_MSGBOX;
#endif

#pragma pack(push,1)
typedef struct {
    UINT8   HddPortIndex;
    UINT8   HddPrintedPort;
    UINT8   ActualPort;
    BOOLEAN IsDataValid;
}LOCAL_HDD_STATE_RECORD;
#pragma pack(pop)

typedef enum{
  HDDPasswordDisabled,
  HDDPasswordUser,
  HDDPasswordUserMaster
}HDD_PASSWORD_STATE; 

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT16    SingleHddPwdString[] = { 
            STRING_TOKEN( STR_SET_HDD1_PASSWORD ),
            STRING_TOKEN( STR_SET_HDD2_PASSWORD ),
            STRING_TOKEN( STR_SET_HDD3_PASSWORD )
//                STRING_TOKEN( STR_SET_NVME4_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME5_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME6_ADMIN_PASSWORD ),
};
UINT16    DualHddMasterPwdString[] = { 
            STRING_TOKEN( STR_SET_HDD1_MASTER_PASSWORD ),
            STRING_TOKEN( STR_SET_HDD2_MASTER_PASSWORD ),
            STRING_TOKEN( STR_SET_HDD3_MASTER_PASSWORD )
//                STRING_TOKEN( STR_SET_NVME4_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME5_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME6_ADMIN_PASSWORD ),
};
UINT16    DualHddUserPwdString[] = { 
            STRING_TOKEN( STR_SET_HDD1_USER_PASSWORD ),
            STRING_TOKEN( STR_SET_HDD2_USER_PASSWORD ),
            STRING_TOKEN( STR_SET_HDD3_USER_PASSWORD )
//                STRING_TOKEN( STR_SET_NVME4_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME5_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME6_ADMIN_PASSWORD ),
};

static EFI_HII_HANDLE  gSetupHiiHandle = NULL;
static LEM_SATA_PORT_OVERRIDE_PROTOCOL  *LemHddPortOverrideProtocol = NULL;
static LEM_DISK_RELATED_PROTOCOL        *LemDiskRelatedPortocol = NULL;
static EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *PasswordEncodeProtocol = NULL;
//LEM_D20140616_CZ_SetupLayoutUpdate Start
static EFI_HII_STRING_PROTOCOL   *gHiiString=NULL;
//LEM_D20140616_CZ_SetupLayoutUpdate End
static UINT8  gTotalPortNums = 0;
LEM_HDD_SECURITY_CONFIG  *LocalSecurityConfig = NULL;
IDENTIFY_DATA            *LocalIdentifyData = NULL;
LOCAL_HDD_STATE_RECORD   *LocalHddStateRecord = NULL;
UINT8   HDPRetryCount = 0;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
static
VOID
ClrLEMHDPInNvramBuffer(
  IN  UINT8    HDDPasswordType,
  IN  UINT8    *Serial_Number_10
);

EFI_STATUS
EfiLibNamedEventSignal (
  IN EFI_GUID            *Name
  );

/**
    Procedure:  GetHiiString
    Description:This function Reads a String from HII
        
    @param[in] EFI_HII_HANDLE   HiiHandle  - Efi Hii Handle
    @param[in] STRING_REF       Token      - String Token
    @param[in][out] UINTN       *pDataSize - Length of the StringBuffer
    @param[in][out] EFI_STRING  *ppData    - The buffer to receive the characters in the string.
   
    
    @retval EFI_STATUS - Depending on result
    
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

//LEM_D20140616_CZ_SetupLayoutUpdate Start

/**
    Procedure:  GetTokenString
    Description:Get Token String.
        
    @param[in] CHAR8 *String
    @param[in] UINTN *pos
   
    
    @retval CHAR8* text
    
**/
static CHAR8* GetTokenString(CHAR8 *String, UINTN *pos)
{
    CHAR8         *text;
    UINTN         i = 0, count = 0, j = 0;

    do
    {
        if(String[i] == ';')
        {
            break;
        }
        count++;
    }while(String[i++]);    
    pBS->AllocatePool(EfiBootServicesData, (1 + count) * sizeof(CHAR8), &text);
    if (text != NULL) {
        pBS->SetMem (text, (1 + count) * sizeof(CHAR8), 0);
    }
    if(text != NULL)
    {
        i = 0;
        do
        {
            text[j++] = String[i++];
        }while(j < count);
            *pos = i;
    }
   
    return text;
}

/**
    Procedure:  GetTokenCount
    Description: Get token count.
        
    @param[in] CHAR8 *String   
    
    @retval 
    
**/
static UINTN GetTokenCount(CHAR8 *String)
{
    UINTN         count = 0;
    UINTN         j = 0;
    BOOLEAN       token = FALSE;
    
    do
    {
        if(String[j] == ';')
        {
            if(token)
                count++;
                token = FALSE;
        }else
        {
            token = TRUE;
        }
    }while(String[j++]);

    return (token? (count + 1) : count);
}

/**
    Procedure:  GetHiiLangString
    Description:  This function Reads a String from HII
        
    @param[in] EFI_HII_HANDLE   Handle 
    @param[in] STRING_REF       Token     - String Token
    @param[in] BOOLEAN               Raw,
    @param[in] CHAR16                *LanguageType,
    @param[in][out]UINTN             *BufferLength,
    @param[out] CHAR16               *StringBuffer  
    
    @retval EFI_STATUS
    
**/
static EFI_STATUS GetHiiLangString(
    IN EFI_HII_HANDLE        Handle,
    IN STRING_REF            Token,
    IN BOOLEAN               Raw,
    IN CHAR16                *LanguageType,
    IN OUT UINTN             *BufferLength, //in units of UINT16
    OUT CHAR16               *StringBuffer  
)
{
    EFI_STATUS                Status;
    
    Status = pBS->LocateProtocol( &gEfiHiiStringProtocolGuid, 
                                     NULL, 
                                     &gHiiString);
    if (EFI_ERROR(Status)) return Status;

    Status = gHiiString->GetString (
                    gHiiString,
                    (CHAR8*) LanguageType,
                    Handle,
                    Token,
                    StringBuffer,
                    BufferLength,
                    NULL);
    if (!EFI_ERROR(Status)) return Status;    
    if (Status==EFI_BUFFER_TOO_SMALL)
    {
        Status = gHiiString->GetString (
                    gHiiString,
                    (CHAR8*) LanguageType,
                    Handle,
                    Token,
                    StringBuffer,
                    BufferLength,
                    NULL);
    } 
    return Status;
}

//LEM_D20140616_CZ_SetupLayoutUpdate End
 
/**
    Procedure:  SetupLocalGetLemHddConfig
    Description:  This function Reads a String from HII
        
    @param[in] UINT8                    InputPrintedPortNum,
    @param[in] LEM_HDD_SECURITY_CONFIG  *SecurityConfig,
    @param[in] IDENTIFY_DATA            *IdentifyData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetupLocalGetLemHddConfig(
  IN UINT8                    InputPrintedPortNum,
  IN LEM_HDD_SECURITY_CONFIG  *SecurityConfig,
  IN IDENTIFY_DATA            *IdentifyData

)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        i;
    UINT8        PrintedPortNum = 0;
    UINT8        ActualPortNum = 0;
    LOCAL_HDD_STATE_RECORD   *RecordPtr = NULL;
    static BOOLEAN  DoOnce = FALSE;
    
    if(!SecurityConfig) return EFI_INVALID_PARAMETER;
    if(!IdentifyData) return EFI_INVALID_PARAMETER;
    if(gTotalPortNums==0) return EFI_NOT_FOUND;
    
    if(!DoOnce){
        DoOnce = TRUE;
        
        // allocate a LocalHddStateRecord Array , each HDD's StateRecord will save into it.
        pBS->AllocatePool(EfiBootServicesData, sizeof(LOCAL_HDD_STATE_RECORD)*gTotalPortNums,  &LocalHddStateRecord); 
        if(!LocalHddStateRecord) return EFI_OUT_OF_RESOURCES;
        MemSet(LocalHddStateRecord ,sizeof(LOCAL_HDD_STATE_RECORD)*gTotalPortNums, 0x00);
        
        // allocate a LocalSecurityConfig Array , each HDD's SecurityConfig will save into it.
        pBS->AllocatePool(EfiBootServicesData, sizeof(LEM_HDD_SECURITY_CONFIG)*gTotalPortNums,  &LocalSecurityConfig); 
        if(!LocalSecurityConfig) return EFI_OUT_OF_RESOURCES;
        MemSet(LocalSecurityConfig ,sizeof(LEM_HDD_SECURITY_CONFIG)*gTotalPortNums, 0x00);
        
        // allocate a LocalIdentifyData Array , each HDD's IdentifyData will save into it.
        pBS->AllocatePool(EfiBootServicesData, sizeof(IDENTIFY_DATA)*gTotalPortNums,  &LocalIdentifyData); 
        if(!LocalIdentifyData) return EFI_OUT_OF_RESOURCES;
        MemSet(LocalIdentifyData ,sizeof(IDENTIFY_DATA)*gTotalPortNums, 0x00);
        
        for(i=0; i<gTotalPortNums; i++){
            Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex( 0, i,&PrintedPortNum,&ActualPortNum);
            if(EFI_ERROR(Status))  continue;

            Status = LemDiskRelatedPortocol->GetLemHddSecurityConfig(PrintedPortNum, &LocalSecurityConfig[i],TRUE);
            if(EFI_ERROR(Status))  continue;
            
            Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData(PrintedPortNum, &LocalIdentifyData[i]);
            if(EFI_ERROR(Status))  continue;

            LocalHddStateRecord[i].HddPortIndex = i;
            LocalHddStateRecord[i].HddPrintedPort = PrintedPortNum;
            LocalHddStateRecord[i].ActualPort = ActualPortNum;
            LocalHddStateRecord[i].IsDataValid = TRUE;
        }
    }
    
    // search record to see if this port is valid
    for(i=0; i < gTotalPortNums; i++){
        if(LocalHddStateRecord[i].HddPrintedPort == InputPrintedPortNum) {
            RecordPtr = &LocalHddStateRecord[i];
            break;
        }
    }
    if(RecordPtr==NULL) return EFI_NOT_FOUND;
    if(RecordPtr->HddPrintedPort != InputPrintedPortNum) return EFI_NOT_FOUND;
    if(RecordPtr->IsDataValid != TRUE) return EFI_NOT_FOUND;
    
    // data is valid , copy the SecurityConfig and IdentifyData
    MemCpy( (VOID*)SecurityConfig, (VOID*)&LocalSecurityConfig[i] , sizeof(LEM_HDD_SECURITY_CONFIG));
    MemCpy( (VOID*)IdentifyData,   (VOID*)&LocalIdentifyData[i] ,   sizeof(IDENTIFY_DATA));
    
    return EFI_SUCCESS;
}

/**
  Update the HDD setup string, it is setup callback, the routine will be
  invoked when you set HDP

  @param PrintedPortNum Printed Port Number
  @param HDDPasswordState Hard Disk Password State

**/
VOID
HddSecUpdateSetupString (
    UINT8  PrintedPortNum ,
    UINT8  HDDPasswordState
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    STRING_REF  DisableStrID = 0 ,
                UserStrID = 0,
                UserMasterStrID = 0 ,
                HddSetupStrID = 0 ;
    UINTN       StringSize ;
    CHAR16      String[HDD_STRING_LENGTH] ;
    UINT16      Hdd_Password_Rev_92 = 0 ;
    
    
    EfiLibNamedEventSignal(&gLenovoPasswordUpdateGuid);
    
    if ( !gSetupHiiHandle ) return ;

    if ( PrintedPortNum > (SETUP_MAX_HDD_NUMBER-1) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Warining: [LHS] PrintedPort is too large to found it inside max hdd number\n" )) ;
        return ;
    }

    switch ( PrintedPortNum )
    {
    case 0 :
        HddSetupStrID   = SetupStrID_SataPort0 ;
        DisableStrID    = SetupStrID_Port0Disable ;
        UserStrID       = SetupStrID_Port0User;
        UserMasterStrID = SetupStrID_Port0Master;
        break ;
    case 1 :
        HddSetupStrID   = SetupStrID_SataPort1 ;
        DisableStrID    = SetupStrID_Port1Disable ;
        UserStrID       = SetupStrID_Port1User ;
        UserMasterStrID = SetupStrID_Port1Master ;
        break ;
    case 2 :
        HddSetupStrID   = SetupStrID_SataPort2 ;
        DisableStrID    = SetupStrID_Port2Disable ;
        UserStrID       = SetupStrID_Port2User ;
        UserMasterStrID = SetupStrID_Port2Master ;
        break ;
    case 3 :
        HddSetupStrID   = SetupStrID_SataPort3 ;
        DisableStrID    = SetupStrID_Port3Disable ;
        UserStrID       = SetupStrID_Port3User ;
        UserMasterStrID = SetupStrID_Port3Master ;
        break ;
    case 4 :
        HddSetupStrID   = SetupStrID_SataPort4 ;
        DisableStrID    = SetupStrID_Port4Disable ;
        UserStrID       = SetupStrID_Port4User ;
        UserMasterStrID = SetupStrID_Port4Master ;
        break ;
    case 5 :
        HddSetupStrID   = SetupStrID_SataPort5 ;
        DisableStrID    = SetupStrID_Port5Disable ;
        UserStrID       = SetupStrID_Port5User ;
        UserMasterStrID = SetupStrID_Port5Master ;
        break ;
    case 6 :
        HddSetupStrID   = SetupStrID_SataPort6 ;
        DisableStrID    = SetupStrID_Port6Disable ;
        UserStrID       = SetupStrID_Port6User ;
        UserMasterStrID = SetupStrID_Port6Master ;
        break ;
    case 7 :
        HddSetupStrID   = SetupStrID_SataPort7 ;
        DisableStrID    = SetupStrID_Port7Disable ;
        UserStrID       = SetupStrID_Port7User ;
        UserMasterStrID = SetupStrID_Port7Master ;
        break ;
    case 8 :
        HddSetupStrID   = SetupStrID_SataPort8 ;
        DisableStrID    = SetupStrID_Port8Disable ;
        UserStrID       = SetupStrID_Port8User ;
        UserMasterStrID = SetupStrID_Port8Master ;
        break ;
    case 9 :
        HddSetupStrID   = SetupStrID_SataPort9 ;
        DisableStrID    = SetupStrID_Port9Disable ;
        UserStrID       = SetupStrID_Port9User ;
        UserMasterStrID = SetupStrID_Port9Master ;
        break ;
    case 10 :
        HddSetupStrID   = SetupStrID_SataPort10 ;
        DisableStrID    = SetupStrID_Port10Disable ;
        UserStrID       = SetupStrID_Port10User ;
        UserMasterStrID = SetupStrID_Port10Master ;
        break ;
    case 11 :
        HddSetupStrID   = SetupStrID_SataPort11 ;
        DisableStrID    = SetupStrID_Port11Disable ;
        UserStrID       = SetupStrID_Port11User ;
        UserMasterStrID = SetupStrID_Port11Master ;
        break ;
    case 12 :
        HddSetupStrID   = SetupStrID_SataPort12 ;
        DisableStrID    = SetupStrID_Port12Disable ;
        UserStrID       = SetupStrID_Port12User ;
        UserMasterStrID = SetupStrID_Port12Master ;
        break ;
        
    case 13 :
        HddSetupStrID   = SetupStrID_SataPort13 ;
        DisableStrID    = SetupStrID_Port13Disable ;
        UserStrID       = SetupStrID_Port13User ;
        UserMasterStrID = SetupStrID_Port13Master ;
        break ;
        
    case 14 :
        HddSetupStrID   = SetupStrID_SataPort14 ;
        DisableStrID    = SetupStrID_Port14Disable ;
        UserStrID       = SetupStrID_Port14User ;
        UserMasterStrID = SetupStrID_Port14Master ;
        break ;
        
    case 15 :
        HddSetupStrID   = SetupStrID_SataPort15 ;
        DisableStrID    = SetupStrID_Port15Disable ;
        UserStrID       = SetupStrID_Port15User ;
        UserMasterStrID = SetupStrID_Port15Master ;
        break ;
        
    case 16 :
        HddSetupStrID   = SetupStrID_SataPort16 ;
        DisableStrID    = SetupStrID_Port16Disable ;
        UserStrID       = SetupStrID_Port16User ;
        UserMasterStrID = SetupStrID_Port16Master ;
        break ;
        
     default :
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM][LHS] Error!!! HddSec PrintedPortNum %d, No match port \n",PrintedPortNum )) ;
        return ;
    }
    StringSize = HDD_STRING_LENGTH ; // set the string size to save the specific string
    if ( HDDPasswordState == HDDPasswordDisabled )
    {
        Status = HiiLibGetString ( gSetupHiiHandle , DisableStrID , &StringSize , String ) ;
    }
    else if ( HDDPasswordState == HDDPasswordUser )
    {
        Status = HiiLibGetString ( gSetupHiiHandle , UserStrID , &StringSize , String ) ;
    }
    else if ( HDDPasswordState == HDDPasswordUserMaster )
    {
        Status = HiiLibGetString ( gSetupHiiHandle , UserMasterStrID , &StringSize , String ) ;
    }
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Get HDD String %r, don't update string and return directly\n" , Status )) ;
        return ;
    }
    Status = HiiLibSetString ( gSetupHiiHandle , HddSetupStrID , String ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LHS] Set HDD String %r\n" , Status )) ;
    if ( EFI_ERROR(Status) )
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Set Nvme string have failed, please debug it to figure out what happened\n" )) ;

    return ;
}
 
/**
    Procedure:  UpdateHddSecurityState
    Description:  This function Reads a String from HII
        
    @param[in] UINT8  PrintedPortNum, 
    @param[in] UINT8  HDDPasswordState
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
UpdateHddSecurityState(
  UINT8  PrintedPortNum, 
  UINT8  HDDPasswordState
)
{
    EFI_STATUS                  Status = EFI_SUCCESS; 
    UINT8                       i = 0;
    LOCAL_HDD_STATE_RECORD      *RecordPtr = NULL;
//LEM_CZ_D20140522_EventLog_Add Start	
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1   
    UINT8                       HardDiskPwdChangedFlag = 0;
    UINT8                       BIOSSetupDataChangedFlag = 0;
#endif
//LEM_CZ_D20140522_EventLog_Add End
    
    //
    // search record to see if this port is valid
    // 
    for(i=0; i < gTotalPortNums; i++){
        if(LocalHddStateRecord[i].HddPrintedPort == PrintedPortNum) {
            RecordPtr = &LocalHddStateRecord[i];
            break;
        }
    }
    if(RecordPtr==NULL) return EFI_NOT_FOUND;
    if(RecordPtr->HddPrintedPort!=PrintedPortNum) return EFI_NOT_FOUND;
    if(RecordPtr->IsDataValid != TRUE) return EFI_NOT_FOUND;
    
    //  update states 
    if(HDDPasswordState==HDDPasswordDisabled){
        LocalSecurityConfig[i].Enabled = FALSE;
        LocalIdentifyData[i].Master_Password_Rev_92 = 0x00;
    }
    else if(HDDPasswordState==HDDPasswordUser){
        LocalSecurityConfig[i].Enabled = TRUE;
        LocalIdentifyData[i].Master_Password_Rev_92 = 0x01;
    }
    else if(HDDPasswordState==HDDPasswordUserMaster){
        LocalSecurityConfig[i].Enabled = TRUE;
        LocalIdentifyData[i].Master_Password_Rev_92 = 0x02;
    }
    
    //
    // update Setup strings
    //
    HddSecUpdateSetupString(PrintedPortNum, HDDPasswordState);
 //LEM_CZ_D20140522_EventLog_Add Start
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1    
    HardDiskPwdChangedFlag = 0x01; 
    
    //LEM_DEBUG (( DEBUG_VERBOSE, "check HardDiskPwdChangedFlag = %X \n", HardDiskPwdChangedFlag));
    
    Status = pRS->SetVariable( LEMHDPChangedFlagVarName,
                        &gLenovoGlobalVariableGuid,
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                        sizeof(UINT8),
                        &HardDiskPwdChangedFlag
                      );
    BIOSSetupDataChangedFlag = 0x01;
    
    Status = pRS->SetVariable( LEMSetUpdataChangedVarName,
                        &gLenovoGlobalVariableGuid,
                        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                        sizeof(UINT8),
                        &BIOSSetupDataChangedFlag
                      );
    
#endif
//LEM_CZ_D20140522_EventLog_Add End
    
    return EFI_SUCCESS;
}
 
/**
    Procedure:  UnlockHddPassword
    Description: do real unlock hdd password  with non-hashed password
        
    @param[in] LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
    @param[in] UINT8                      HDDPasswordType,
    @param[in] UINT8                     *Serial_Number_10,
    @param[in] CHAR16                    *PasswordTextUser,
    @param[in] CHAR16                    *PasswordTextMaster
    
    @retval TRUE:  HDD is unlocked.
            OTHER :  unlock fail.
**/
EFI_STATUS
UnlockHddPassword(
  IN LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
  IN UINT8                      HDDPasswordType,
  IN UINT8                     *Serial_Number_10,
  IN CHAR16                    *PasswordTextUser,
  IN CHAR16                    *PasswordTextMaster
)
{
    EFI_STATUS   Status  = EFI_SUCCESS;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        BufferUser[32];  
    UINT8        BufferMaster[32];  
    UINTN        UserSize = 0;
    UINTN        MasterSize = 0;
    UINT16       Control = 0x0000;
    UINT8        RevisionCode = 0x01; 
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]UnlockHddPassword\n"));
    
    if(!IDEPasswordSecurity) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==USER_HDP) && (PasswordTextUser==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==MASTER_HDP) && (PasswordTextMaster==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==USER_OR_MASTER) && (PasswordTextUser==NULL) && (PasswordTextMaster==NULL) ) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType!=USER_HDP) && (HDDPasswordType!=MASTER_HDP) && (HDDPasswordType!=USER_OR_MASTER) ) return EFI_INVALID_PARAMETER;
    
    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);

    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDDPasswordType=%x\n",HDDPasswordType));
    
    if(HDDPasswordType==USER_HDP)
    {
        Control = 0x0000;
        
        // Firstly hash the input string
        UserSize = Wcslen(PasswordTextUser)* sizeof(CHAR16);
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextUser,
                            UserSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            Serial_Number_10,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        
        MemSet(BufferUser, sizeof(BufferUser), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(BufferUser,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
        
        Status = IDEPasswordSecurity->SecurityUnlockPassword(
                            (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                            Control,
                            BufferUser
                            );
        MemSet(HddPassword, LEM_PASSWORD_LENGTH, 0x00); 
        MemSet(BufferUser, LEM_PASSWORD_LENGTH, 0x00); 
        return Status;
    }
    
    if(HDDPasswordType == MASTER_HDP)
    {
        Control = 0x0001;
        
        // Firstly hash the input string
        MasterSize = Wcslen(PasswordTextMaster)* sizeof(CHAR16);
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextMaster,
                            MasterSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            Serial_Number_10,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        
        MemSet(BufferMaster, sizeof(BufferMaster), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(BufferMaster,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
        
        Status = IDEPasswordSecurity->SecurityUnlockPassword(
                            (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                            Control,
                            BufferMaster
                            );
        MemSet(HddPassword, LEM_PASSWORD_LENGTH, 0x00); 
        MemSet(BufferMaster, LEM_PASSWORD_LENGTH, 0x00); 
        return Status;
    }
    
    return EFI_INVALID_PARAMETER;
}
 
/**
    Procedure:  UpdateSecurityConfigVar
    Description: Update the security config varaible under setup engine.
        
    @param[in]UINT8  PortNum
    
    @retval  
    
**/
void
UpdateSecurityConfigVar(
  IN  UINT8  PortNum
)
{
    LEM_HDD_SECURITY_CONFIG_ALL  LemHddSecurityConfig;

    ReadSpecialVariable(&gLEMHddSecurityConfigVariableGuid,LEMHddSecurityConfigVarName, sizeof(LEM_HDD_SECURITY_CONFIG_ALL),&LemHddSecurityConfig);
    
    LemHddSecurityConfig.Enabled[PortNum] =0;

    WriteSpecialVariable(&gLEMHddSecurityConfigVariableGuid,LEMHddSecurityConfigVarName, sizeof(LEM_HDD_SECURITY_CONFIG_ALL),&LemHddSecurityConfig);
    
    return;
}
 
/**
    Procedure:  DisableHddPassword
    Description: Update the security config varaible under setup engine.
        
    @param[in]LEM_HDD_SECURITY_PROTOCOL * IDEPasswordSecurity,
    @param[in]UINT8    HDDPasswordType,
    @param[in]UINT8    *Serial_Number_10,
    @param[in]UINT8    PortNum 
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
DisableHddPassword(
  IN  LEM_HDD_SECURITY_PROTOCOL * IDEPasswordSecurity,
  IN  UINT8    HDDPasswordType,
  IN  UINT8    *Serial_Number_10,
  IN  UINT8    PortNum 
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        Buffer[32];
    CHAR16       DisableString[]=L"DIS";
    UINT16       Control = 0x0000;
    UINT8        RevisionCode = 0x00;
    
    if(!IDEPasswordSecurity) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType!=USER_HDP) && (HDDPasswordType!=MASTER_HDP) ) return EFI_INVALID_PARAMETER;

    MemSet(Buffer, sizeof(Buffer), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
    MemCpy(Buffer,(VOID*)DisableString, sizeof(DisableString));     //Hdd only supports 32 byte password.
    
    if(HDDPasswordType==USER_HDP){
        Control = 0x0000;
    }
    if(HDDPasswordType==MASTER_HDP){
        Control = 0x0001;
    }

    // set a temp string
    Status = IDEPasswordSecurity->SecuritySetPassword(
                    (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                    Control,
                    Buffer,
                    RevisionCode
                    );
    if(!EFI_ERROR(Status))
    {
        // do real disable
        Status = IDEPasswordSecurity->SecurityDisablePassword(
                    (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                    Control,
                    Buffer);
        
        //Need sync security config, setup request this var valid immediatly.
        UpdateSecurityConfigVar(PortNum);
        ClrLEMHDPInNvramBuffer(MASTER_HDP, Serial_Number_10);
        ClrLEMHDPInNvramBuffer(USER_HDP, Serial_Number_10);
    }
    
    return Status;
}
 
/**
    Procedure:  ClrLEMHDPInNvramBuffer
    Description: Update the security config varaible under setup engine.
        
    @param[in]UINT8    HDDPasswordType,
    @param[in]UINT8    *Serial_Number_10
    
    @retval 
    
**/
static
VOID
ClrLEMHDPInNvramBuffer(
  IN  UINT8    HDDPasswordType,
  IN  UINT8    *Serial_Number_10
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(Serial_Number_10, HDDPasswordType, 0, NULL);
    
    return;
}
 
/**
    Procedure:  UpdateLEMHDPToNvramBuffer
    Description: 
        
    @param[in]UINT8                      HDDPasswordType,
    @param[in]IDENTIFY_DATA             *IdentifyData,
    @param[in]IDENTIFY_DATA             *IdentifyData,
    
    @retval 
    
**/
VOID
UpdateLEMHDPToNvramBuffer(
 IN UINT8                      HDDPasswordType,
 IN IDENTIFY_DATA             *IdentifyData,
 IN UINT8                     *HashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(IdentifyData->Serial_Number_10, HDDPasswordType, PW_ASSETID_LENGTH, HashedBuffer);
    
    return;
}

/**
    Procedure:  NewHddPassword
    Description: 
        
    @param[in]LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
    @param[in]UINT8                      HDDPasswordType,
    @param[in]IDENTIFY_DATA             *IdentifyData,
    @param[in]CHAR16                    *PasswordTextUser,
    @param[in]CHAR16                    *PasswordTextMaster
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
NewHddPassword(
 IN LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity,
 IN UINT8                      HDDPasswordType,
 IN IDENTIFY_DATA             *IdentifyData,
 IN CHAR16                    *PasswordTextUser,
 IN CHAR16                    *PasswordTextMaster
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        BufferUser[32];  
    UINT8        BufferMaster[32];  
    UINTN        UserSize = 0;
    UINTN        MasterSize = 0;
    UINT16       Control = 0x0000;
    UINT8        RevisionCode = 0x01;
    
    if(!IDEPasswordSecurity) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==USER_HDP) && (PasswordTextUser==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==MASTER_HDP) && (PasswordTextMaster==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==USER_OR_MASTER) && (PasswordTextUser==NULL) ) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType!=USER_HDP) && (HDDPasswordType!=MASTER_HDP) && (HDDPasswordType!=USER_OR_MASTER) ) return EFI_INVALID_PARAMETER;

    //
    // update User
    //
    if(HDDPasswordType==USER_HDP){
        RevisionCode = 0x01;
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
        UserSize = Wcslen(PasswordTextUser)* sizeof(CHAR16);

        // Firstly hash the input string
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextUser,
                            UserSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->Serial_Number_10,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        MemSet(BufferUser, sizeof(BufferUser), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(BufferUser,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
        MemSet(BufferMaster, sizeof(BufferMaster), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(BufferMaster,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
        
        // If HDD have not a master password, after set user password successfully, 
        // BIOS should set the same value to master password automatically.
        // here set master
        Control = 0x0001;
        Status = IDEPasswordSecurity->SecuritySetPassword(
                        (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                        Control,
                        BufferMaster,
                        RevisionCode
                        );
        UpdateLEMHDPToNvramBuffer(MASTER_HDP,IdentifyData,HashedBuffer);
        if(!EFI_ERROR(Status))
        {
            // here set user
            Control = 0x0000;
            Status = IDEPasswordSecurity->SecuritySetPassword(
                            (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                            Control,
                            BufferUser,
                            RevisionCode
                            );
            UpdateLEMHDPToNvramBuffer(USER_HDP,IdentifyData,HashedBuffer);
        }
        
        // buffer clear 
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
        MemSet(BufferMaster, LEM_PASSWORD_LENGTH, 0x00); 
        MemSet(BufferUser, LEM_PASSWORD_LENGTH, 0x00); 
        
        return Status;
    }
    
    //
    // update Master
    //
    if(HDDPasswordType==MASTER_HDP){
        RevisionCode = 0x02;
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
        MasterSize = Wcslen(PasswordTextMaster)* sizeof(CHAR16);

        // Firstly hash the input string
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextMaster,
                            MasterSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->Serial_Number_10,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        MemSet(BufferMaster, sizeof(BufferMaster), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(BufferMaster,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
        
        // here set master
        Control = 0x0001;
        Status = IDEPasswordSecurity->SecuritySetPassword(
                        (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                        Control,
                        BufferMaster,
                        RevisionCode
                        );
        if(!EFI_ERROR(Status)) UpdateLEMHDPToNvramBuffer(MASTER_HDP,IdentifyData,HashedBuffer);
        
        // buffer clear 
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        MemSet(BufferMaster, LEM_PASSWORD_LENGTH, 0x00); 
        
        return Status;
    }
    
    //
    // update User + Master
    //
    if(HDDPasswordType==USER_OR_MASTER){
        RevisionCode = 0x02;

        // if HDDPasswordType is USER_OR_MASTER but PasswordTextMaster is NULL, mean User+Master but only update User!
        if(PasswordTextMaster!=NULL){
            // now hash master string
            MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
            MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
            MasterSize = Wcslen(PasswordTextMaster)* sizeof(CHAR16);

            // Firstly hash the input string master
            Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                                (CHAR16*)PasswordTextMaster,
                                MasterSize,
                                HashedBuffer,
                                VALID_HASH_RESULT_LENGTH
                                );
            if(EFI_ERROR(Status)) return Status;

            // Secondly use (hashed buffer + HddSerialNumber) and hash again
            Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                                HashedBuffer,
                                VALID_HASH_RESULT_LENGTH,
                                IdentifyData->Serial_Number_10,
                                HddPassword,
                                LEM_PASSWORD_LENGTH
                                );
            if(EFI_ERROR(Status)) return Status;
            
            //
            // copy buffer and set master
            //
            MemSet(BufferMaster, sizeof(BufferMaster), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
            MemCpy(BufferMaster,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
            
            Control = 0x0001;
            Status = IDEPasswordSecurity->SecuritySetPassword(
                            (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                            Control,
                            BufferMaster,
                            RevisionCode
                            );
            if(!EFI_ERROR(Status)) UpdateLEMHDPToNvramBuffer(MASTER_HDP,IdentifyData,HashedBuffer);
            if(EFI_ERROR(Status)) return Status;

            // clear buffer
            MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
            MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
            MemSet(BufferMaster, LEM_PASSWORD_LENGTH, 0x00); 
        }

        // now hash user string
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        UserSize = Wcslen(PasswordTextUser)* sizeof(CHAR16);
        
        // Firstly hash the input string user
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextUser,
                            UserSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->Serial_Number_10,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;

        //
        //  copy buffer and set user
        //
        MemSet(BufferUser, sizeof(BufferUser), 0x00); // init all 32 bytes buffer to zero , IDEPasswordSecurity need a 32 bytes buffer
        MemCpy(BufferUser,(VOID*)HddPassword,PW_ASSETID_LENGTH); 

        Control = 0x0000;
        Status = IDEPasswordSecurity->SecuritySetPassword(
                        (LEM_HDD_IDE_SECURITY_PROTOCOL *)IDEPasswordSecurity,
                        Control,
                        BufferUser,
                        RevisionCode
                        );
        if(!EFI_ERROR(Status)) UpdateLEMHDPToNvramBuffer(USER_HDP,IdentifyData,HashedBuffer);
        
        // clear buffer
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        MemSet(BufferUser, LEM_PASSWORD_LENGTH, 0x00); 

        return Status;
    }
    
    return EFI_INVALID_PARAMETER;
}

/**
    Procedure:  IsInputHDPTextSame
    Description: Translate the password text to lenovo style and compare these input data.
        
    @param[in] CHAR16 *Password1,
    @param[in] CHAR16 *Password2
    
    @retval BOOLEAN
    
**/
BOOLEAN IsInputHDPTextSame(CHAR16 *Password1, CHAR16 *Password2)
{
	
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN   HdpTextSize = 0;   
    UINT8   HashedBuffer1[VALID_HASH_RESULT_LENGTH],HashedBuffer2[VALID_HASH_RESULT_LENGTH];

    
    MemSet((UINT8*)HashedBuffer1, sizeof(HashedBuffer1), 0x00);
    MemSet((UINT8*)HashedBuffer2, sizeof(HashedBuffer2), 0x00);

    HdpTextSize = Wcslen(Password1)* sizeof(CHAR16);

    // Firstly hash the input string1
    Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode( \
                                (CHAR16*)Password1,\
                                HdpTextSize,\
                                HashedBuffer1,\
                                VALID_HASH_RESULT_LENGTH\
                                );
    if(EFI_ERROR(Status)) return FALSE;

    HdpTextSize = Wcslen(Password2)*sizeof(CHAR16);

    // Firstly hash the input string2
    Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode( \
                                 (CHAR16*)Password2,\
                                  HdpTextSize,\
                                  HashedBuffer2,\
                                  VALID_HASH_RESULT_LENGTH\
                                  );
    if(EFI_ERROR(Status)) return FALSE;
    
    if(!MemCmp(HashedBuffer1, HashedBuffer2, VALID_HASH_RESULT_LENGTH))
        return TRUE;
    
    return  FALSE;
}
 
/**
    Procedure:  HddSecurityCallBackHandle
    Description:  
        
    @param[in] VOID   *pControlData ,
    @param[in] UINT16  Key 
    
    @retval  
    
**/
VOID HddSecurityCallBackHandle(
  IN  VOID   *pControlData ,
  IN  UINT16  Key 
)
{
    EFI_STATUS            Status = EFI_SUCCESS;
    UINT8                 HddIndex = 0;
    UINT8                 PrintedPortNum = 0;
    UINT8                 Hdd_Password_Rev_92 = 0;
    UINT8                 RetValue = -1;
    CHAR16                *Text1 = NULL;
    CHAR16                *Text2 = NULL;
    CHAR16                *OldUserPassword = NULL;
    CHAR16                *OldMasterPassword = NULL;
    LEM_HDD_SECURITY_CONFIG   SecurityConfig;
    IDENTIFY_DATA             IdentifyData;
    LEM_HDD_SECURITY_PROTOCOL         *IDEPasswordSecurity = NULL;
    EFI_GUID        sysAccessGuid = SYSTEM_ACCESS_GUID;
    SYSTEM_ACCESS   *SystemAccessValue =NULL;
    UINTN           size = 0;
    UINT8       SeupUIMode;
    EFI_GUID    SetupGuid = SETUP_GUID;
    UINTN       TseEsaSwitchSize = sizeof(UINT8);
    
   SystemAccessValue = VarGetNvramName( L"SystemAccess", &sysAccessGuid, NULL, &size );
    //
    // Get the HDD Index in Setup Page by Key
    //
    HddIndex = Key - LENOVO_HDP_PRINTED_SATA_DYNAMIC_00;  //LEM_SATA_PORT0_KEY; 
    
    PrintedPortNum = HddIndex;    
    LEM_DEBUG((DEBUG_INFO,"PrintedPortNum = %x \n ",PrintedPortNum));
    Status = SetupLocalGetLemHddConfig(PrintedPortNum, &SecurityConfig,  &IdentifyData );
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] SetupLocalGetLemHddConfig=%r\n",Status));
    if(EFI_ERROR(Status)) return;

    Status = LemDiskRelatedPortocol->GetLemSecurityProtocolInterface(PrintedPortNum, &IDEPasswordSecurity);
    if(EFI_ERROR(Status)) return; 
    
    Status = pRS->GetVariable(L"TseEsaSwitch",
                &SetupGuid,
                NULL,
                &TseEsaSwitchSize, &SeupUIMode);
    LEM_DEBUG((DEBUG_INFO,"GetVariable TseEsaSwitch Status = %r \n ",Status));
    if(EFI_ERROR(Status)) return;
    
    Hdd_Password_Rev_92 = IdentifyData.Master_Password_Rev_92 & 0x0003;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]PrintedPortNum[%x]:Present= %x,Supported= %x,Enabled=%x,Locked=%x,Frozen=%x,User=%x, Master=%x, Rev_92=%x\n",PrintedPortNum,
                    SecurityConfig.Present, SecurityConfig.Supported ,SecurityConfig.Enabled, SecurityConfig.Locked,
                    SecurityConfig.Frozen ,SecurityConfig.UserPasswordStatus, SecurityConfig.MasterPasswordStatus,Hdd_Password_Rev_92)); 
    
    // check the HDD status
    if(!SecurityConfig.Present) return;
    if(!SecurityConfig.Supported) return;

    if(SecurityConfig.Frozen) {
        RetValue = LemPswSetupMessagebox(HDP_FROZEN_MSGBOX);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDP_FROZEN_MSGBOX RetValue=%x\n",RetValue));
        return;
    }

    if(!SecurityConfig.Enabled) {
        // if do not have no any old password
        RetValue = LemPswSetupMessagebox(SET_HDP_ALL_MSGBOX);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]SET_HDP_ALL_MSGBOX RetValue=%x\n", RetValue));
        if(RetValue==0)
        {
            // set a new user only
            Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_USER_HDP, SingleHddPwdString[HddIndex], &Text1, &Text2 ); 
			if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL)  
			        && (Wcslen(Text1)!=0)&& (Wcslen(Text1) == Wcslen(Text2)) && IsInputHDPTextSame(Text1,Text2)){
                // if input string OK
                RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED); 
                if(RetValue==0){
                    Status = NewHddPassword(IDEPasswordSecurity, USER_HDP, &IdentifyData, Text1 , NULL);
                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] NewHddPassword USER_HDP=%r\n",Status));
                    if(!EFI_ERROR(Status)){
                        // Update Hdd Status and String
                        UpdateHddSecurityState(PrintedPortNum, HDDPasswordUser);
                    }
                    else
                    {
                        LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                    }
                }
            }
            else
            {
                if(Status != EFI_ABORTED)
                    LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            }
            if(Text1!=NULL)  pBS->FreePool(Text1);
            if(Text2!=NULL)  pBS->FreePool(Text2);
        }
        else if(RetValue==1)
        {
            CHAR16  *Text3 = NULL;
            CHAR16  *Text4 = NULL;
            
            //
            // set a new user+master
            //
            RetValue = LemPswSetupMessagebox(SET_HDP_MASTER_MSGBOX); // "First, set master hdp" //EIP577869*
            if(RetValue==0){
                // set a new master 
                Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_MASTER_HDP, DualHddMasterPwdString[HddIndex], &Text1, &Text2 );
                if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL)  && (Wcslen(Text1)!=0)&& (Wcslen(Text1) == Wcslen(Text2)) && IsInputHDPTextSame(Text1,Text2)){
                    // if input user password string OK
                    RetValue = LemPswSetupMessagebox(SET_HDP_USER_MSGBOX); // "Then, set user hdp" //EIP577869*
                    if(RetValue==0){
                        Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_USER_HDP, DualHddUserPwdString[HddIndex], &Text3, &Text4 );
                        if(!EFI_ERROR(Status) && (Text3!=NULL) && (Text4!=NULL)  && (Wcslen(Text3)!=0) && (Wcslen(Text3)==Wcslen(Text4)) && IsInputHDPTextSame(Text3,Text4) ){
                            // if input master password string OK
                            RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED); 
                            if(RetValue==0){
                                Status = NewHddPassword(IDEPasswordSecurity, USER_OR_MASTER, &IdentifyData, Text3 , Text1); //todo //EIP577869*
                                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] NewHddPassword USER_OR_MASTER=%r\n",Status));
                                if(!EFI_ERROR(Status)){
                                    // Update Hdd Status and String
                                    UpdateHddSecurityState(PrintedPortNum, HDDPasswordUserMaster);
                                }
                                else
                                {
                                    LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX); 
                                }
                            }
                            else
                            {
                                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC or other condition 996\n"));
                            }
                        }
                        else
                        {
                            if(Status != EFI_ABORTED){ // ESC will return EFI_UNSUPPORTED
                                LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX); 
                            }
                            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC or other condition 997\n"));   
                        }
                    }
                    else
                    {
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC or other condition 999\n"));
                    }
                }
                else
                {
                    if(Status != EFI_ABORTED){ // ESC will return EFI_UNSUPPORTED
                        LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX); 
                    }
                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC or other condition 998\n"));
                }
            }
            else
            {
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC or other condition 899\n"));
            }

            if(Text1!=NULL)  pBS->FreePool(Text1);
            if(Text2!=NULL)  pBS->FreePool(Text2);
            if(Text3!=NULL)  pBS->FreePool(Text3);
            if(Text4!=NULL)  pBS->FreePool(Text4);
        }
        else
        {
            //ESC or other condition
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL]TBD!! ESC or other condition 898\n"));
        }
        return;
    }

    if(Hdd_Password_Rev_92 == Rev92_USER_MASTER &&  SecurityConfig.MasterPasswordStatus) {
        RetValue = LemPswSetupMessagebox(CHANGE_ALL_HDP_MSGBOX);
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] CHANGE_ALL_HDP_MSGBOX \n"));
        if(RetValue==0)
        {
            // user is selected.
            // here ask for old hdd user password
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ask for old hdd user password\n"));
            if(SeupUIMode == 0)
                Status = LemPswSetupPopupEdit(pControlData, SINGLE_POPUP_EDIT,0, &OldUserPassword, NULL );
            else 
                Status = LemPswSetupPopupEditEx(pControlData, TRIPLE_POPUP_EDIT_SET_USER_HDP, &OldUserPassword, &Text1, &Text2 );
            
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ask for old hdd user password ,Status %r,len %x\n",Status,Wcslen(OldUserPassword)));            
            if(!EFI_ERROR(Status) && (OldUserPassword!=NULL))                
            {
                // unlock with old hdd user password
                if(Wcslen(OldUserPassword)){
                    Status = UnlockHddPassword(IDEPasswordSecurity, USER_HDP, IdentifyData.Serial_Number_10, OldUserPassword, NULL);
                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] UnlockHddPassword USER_HDP=%r\n",Status));
                
                    if(EFI_ERROR(Status)){
                        // if fail, try unlock master password, so use master password can update user
                        Status = UnlockHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, NULL, OldUserPassword);
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] UnlockHddPassword MASTER_HDP=%r\n",Status));
                    }
                }

                if(EFI_ERROR(Status) || !Wcslen(OldUserPassword)){
                    Status = EFI_INVALID_PARAMETER;
                    HDPRetryCount++;
                }else
                    HDPRetryCount = 0;
                
                if(HDPRetryCount>=3){
                    LEMLogPswInvalidError();
                    LemErrorMessageHaltSystem(TRUE);
                }
                
                if(!EFI_ERROR(Status))
                {
                    // ask for the new hdd user password
                    if (SeupUIMode == 0)
                        Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_USER_HDP,0, &Text1, &Text2 );
                    else ;
                    
                    //Update the new password 
                    //Condition1:  Text1&2  are not NULL 
                    if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL) 
                            && (Wcslen(Text1)!=0) && (Wcslen(Text1)==Wcslen(Text2)) && IsInputHDPTextSame(Text1,Text2) )
                    {
                        // input is valid,  need to modify hdd user password
                        RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                        if(RetValue==0){
                            Status = NewHddPassword(IDEPasswordSecurity, USER_OR_MASTER, &IdentifyData, Text1, NULL);
                            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] NewHddPassword USER_HDP=%r\n",Status));
                            if(!EFI_ERROR(Status))
                            {
                                // Update Hdd Status and String
                                UpdateHddSecurityState(PrintedPortNum, HDDPasswordUserMaster);
                            }
                            else
                            {
                                LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                            }
                        }
                    }
                    //Condition2: Text1&2 are NULL , judge the password whether it is Master Password
                    else if(!EFI_ERROR(Status) && (Wcslen(Text1)==0) && (Wcslen(Text2)==0))
                    {
                        // if input is NULL string , need to disable hdd user password , 
                        // Note!!! here Lenovo require should use Master Password to disable 
                        // so here try unlock Master password with old hdd user password that just inputed
						if((SystemAccessValue != NULL) && (SystemAccessValue->Access == SYSTEM_PASSWORD_USER)){
							LemPswSetupMessagebox(UHDP_CLEAR_BYPOP_MSGBOX);
							return;
						}
                        Status = UnlockHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, NULL, OldUserPassword);
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] UnlockHddPassword MASTER_HDP=%r\n",Status));
                        
                        if(!EFI_ERROR(Status))
                        {
                            RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                            if(RetValue==0){
                                Status = DisableHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, PrintedPortNum);
                                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] DisableHddPassword MASTER_HDP=%r\n",Status));
                                if(!EFI_ERROR(Status)){
                                    // Update Hdd Status and String
                                    UpdateHddSecurityState(PrintedPortNum, HDDPasswordDisabled);
                                }
                                else
                                {
                                    LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                                }
                            }
                        }
                        else
                        {
                            // here input right user password but new user string is empty , should try unlock master with this user
                            
                            // Use a loop that always ask for input strings ( especially input empty string when unlock master fail)
                            while(TRUE)
                            {
                                LemPswSetupMessagebox(REQ_MASTER_DISABLE_PSWD_MSGBOX);
                                
                                // ask for the hdd user password
                                if(OldUserPassword!=NULL)  pBS->FreePool(OldUserPassword);
                                OldUserPassword = NULL;
                                
                                if (SeupUIMode == 0)
                                    Status = LemPswSetupPopupEdit(pControlData, SINGLE_POPUP_EDIT,0, &OldUserPassword, NULL );
                                else
                                {   
                                    if(Text1) pBS->FreePool(Text1);
                                    if(Text2) pBS->FreePool(Text2);
                                    Text1 = NULL;
                                    Text2 = NULL;
                                    Status = LemPswSetupPopupEditEx(pControlData, TRIPLE_POPUP_EDIT_SET_USER_HDP, &OldUserPassword,  &Text1, &Text2 );
                                }
                                
                                if(!EFI_ERROR(Status) && (OldUserPassword!=NULL) && (Wcslen(OldUserPassword)!=0))
                                {
                                    // unlock with old hdd user password
                                    Status = UnlockHddPassword(IDEPasswordSecurity, USER_HDP, IdentifyData.Serial_Number_10, OldUserPassword, NULL);
                                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] UnlockHddPassword USER_HDP=%r\n",Status));
                                    
                                    if(EFI_ERROR(Status)){
                                        // if fail, try unlock master password, so use master password can update user
                                        Status = UnlockHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, NULL, OldUserPassword);
                                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] UnlockHddPassword MASTER_HDP=%r\n",Status));
                                    }
                                    
                                    if(!EFI_ERROR(Status))
                                    {
                                        if(SeupUIMode == 0)
                                        {
                                            if(Text1) pBS->FreePool(Text1);
                                            if(Text2) pBS->FreePool(Text2);
                                            Text1 = NULL;
                                            Text2 = NULL;
                                            // ask for the new hdd user password
                                            Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_USER_HDP,0, &Text1, &Text2 );
                                        }
                                        else ;
                                        
                                        if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL) 
                                                && (Wcslen(Text1)!=0) && (Wcslen(Text1)==Wcslen(Text2)) && (IsInputHDPTextSame(Text1,Text2)) )
                                        {
                                            // input is valid,  need to modify hdd user password
                                            RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                                            if(RetValue==0){
                                                Status = NewHddPassword(IDEPasswordSecurity, USER_OR_MASTER, &IdentifyData, Text1, NULL);
                                                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] NewHddPassword USER_HDP=%r\n",Status));
                                                if(!EFI_ERROR(Status))
                                                {
                                                    // Update Hdd Status and String
                                                    UpdateHddSecurityState(PrintedPortNum, HDDPasswordUserMaster);
                                                    break;
                                                }
                                                else
                                                {
                                                    LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                                                    break;
                                                }
                                            }
                                            else
                                            {
                                                break;
                                            }
                                        }
                                        else if(!EFI_ERROR(Status) && (Wcslen(Text1)==0) && (Wcslen(Text2)==0))
                                        {
                                            // if input blank string
                                            Status = UnlockHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, NULL, OldUserPassword);
                                            if(!EFI_ERROR(Status))
                                            {
                                                RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                                                if(RetValue==0){
                                                    Status = DisableHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, PrintedPortNum);
                                                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] DisableHddPassword MASTER_HDP=%r\n",Status));
                                                    if(!EFI_ERROR(Status)){
                                                        // Update Hdd Status and String
                                                        UpdateHddSecurityState(PrintedPortNum, HDDPasswordDisabled);
                                                        break;
                                                    }
                                                    else
                                                    {
                                                        LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                                                        break;
                                                    }
                                                }
                                                else
                                                {
                                                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 750"));
                                                    break;   
                                                }
                                            }
                                            else
                                            {
                                                // unlock master fail, loop again.
                                                continue;   
                                            }
                                        }
                                        else
                                        {
                                            // ESC ...
                                            if(Status != EFI_ABORTED){
                                                LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                                            }
                                            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 760"));
                                            break;
                                        }
                                    }
                                    else
                                    {
                                        // unlock fail.
                                        LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                                        break;
                                    }
                                }
                                else
                                {
                                    if(Status != EFI_UNSUPPORTED){
                                        LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                                    }
                                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 770"));
                                    break;
                                }
                            }
                        } 
                    }
                    else
                    {
                        if(Status != EFI_ABORTED){
                            LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                        }
                        // other error conditon when input a new password
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 780"));
                    }
                    if(Text1!=NULL)  pBS->FreePool(Text1);
                    if(Text2!=NULL)  pBS->FreePool(Text2);
                }
                else
                {
                    // if unlock fail 
                    LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                }
            }
            else
            {
                if(Status != EFI_UNSUPPORTED){
                    LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                }
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 700\n"));
            }
            
            if(OldUserPassword!=NULL)  pBS->FreePool(OldUserPassword);
            if(Text1!=NULL)  pBS->FreePool(Text1);
            if(Text2!=NULL)  pBS->FreePool(Text2);
        }
        else if(RetValue==1)
        {
        	if((SystemAccessValue != NULL) && (SystemAccessValue->Access == SYSTEM_PASSWORD_USER)){
        		LemPswSetupMessagebox(MHDP_CHANGE_BYPOP_MSGBOX);
        		return;
        	}
            // master is selected.
            // here ask for old hdd master password
            if (SeupUIMode == 0)
                Status = LemPswSetupPopupEdit(pControlData, SINGLE_POPUP_EDIT,0, &OldMasterPassword, NULL );
            else 
            {
                if(Text1) pBS->FreePool(Text1);
                if(Text2) pBS->FreePool(Text2);
                Text1 = NULL;
                Text2 = NULL;
                Status = LemPswSetupPopupEditEx(pControlData, TRIPLE_POPUP_EDIT_SET_MASTER_HDP, &OldMasterPassword, &Text1, &Text2 ); 
            }
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ask for old hdd master password ,Status %r, len %x\n",Status, Wcslen(OldMasterPassword)));                
            if(!EFI_ERROR(Status) && (OldMasterPassword!=NULL))
            {
                // unlock with old hdd master password
                if(Wcslen(OldMasterPassword)){                
                    Status = UnlockHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, NULL, OldMasterPassword);
                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] UnlockHddPassword MASTER_HDP=%r\n",Status));
                }    

                if(EFI_ERROR(Status) || !Wcslen(OldMasterPassword)){
                    Status = EFI_INVALID_PARAMETER;
                    HDPRetryCount++;
                }else
                    HDPRetryCount = 0;
                
                if(HDPRetryCount>=3){
                    LEMLogPswInvalidError();
                    LemErrorMessageHaltSystem(TRUE);
                }
                
                if(!EFI_ERROR(Status))
                {
                    // ask for the new hdd master password
                    if (SeupUIMode == 0)
                        Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_MASTER_HDP,0, &Text1, &Text2 );
                    else ;
                    
                    if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL) 
                            && (Wcslen(Text1)!=0) && (Wcslen(Text1)==Wcslen(Text2)) && IsInputHDPTextSame(Text1,Text2) )
                    {
                        // input is valid,  need to modify hdd master password
                        RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                        if(RetValue==0){
                            Status = NewHddPassword(IDEPasswordSecurity, MASTER_HDP, &IdentifyData, NULL, Text1);
                            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] NewHddPassword MASTER_HDP=%r\n",Status));
                            if(!EFI_ERROR(Status))
                            {
                                // Update Hdd Status and String
                                UpdateHddSecurityState(PrintedPortNum, HDDPasswordUserMaster);  // keep state User+Master
                            }
                            else
                            {
                                LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                            }
                        }
                    }
                    else if(!EFI_ERROR(Status) && (Wcslen(Text1)==0) && (Wcslen(Text2)==0))
                    {
                        // if input is NULL string , need to disable hdd password
                        RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                        if(RetValue==0){
                            Status = DisableHddPassword(IDEPasswordSecurity, MASTER_HDP, IdentifyData.Serial_Number_10, PrintedPortNum);
                            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] DisableHddPassword MASTER_HDP=%r\n",Status));
                            if(!EFI_ERROR(Status)){
                                // Update Hdd Status and String
                                UpdateHddSecurityState(PrintedPortNum, HDDPasswordDisabled);
                            }
                            else
                            {
                                LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                            }
                        }
                    }
                    else
                    {
                        // other error conditon when input a new password or ESC
                        if(Status != EFI_ABORTED){
                            LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                        } 
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 501\n"));
                    }
                    if(Text1!=NULL)  pBS->FreePool(Text1);
                    if(Text2!=NULL)  pBS->FreePool(Text2);
                }
                else
                {
                    // unlock fail
                    LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                }
                
                if(OldMasterPassword!=NULL)  pBS->FreePool(OldMasterPassword);
            }
            else
            {
                if(Status != EFI_UNSUPPORTED){
                    LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                }   
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 500\n"));
            }
        }
        else
        {
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 600\n"));
        }
        return;
    }
    else
    {
        // Only have User , here ask for old hdd user password
        if (SeupUIMode == 0)
            Status = LemPswSetupPopupEdit(pControlData, SINGLE_POPUP_EDIT,0, &OldUserPassword, NULL );
        else 
            Status = LemPswSetupPopupEditEx(pControlData, TRIPLE_POPUP_EDIT_SET_USER_HDP, &OldUserPassword, &Text1, &Text2 );
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[LL]ask for old hdd user password 2,Status %r, len %x\n",Status, Wcslen(OldUserPassword)));           
        if(!EFI_ERROR(Status) && (OldUserPassword!=NULL))
        {
            // unlock with old hdd user password
            if(Wcslen(OldUserPassword)){           
                Status = UnlockHddPassword(IDEPasswordSecurity, USER_HDP, IdentifyData.Serial_Number_10, OldUserPassword, NULL);
                LEM_DEBUG (( DEBUG_VERBOSE, "[LL] UnlockHddPassword USER_HDP=%r\n",Status));
            }
            if(EFI_ERROR(Status) || !Wcslen(OldUserPassword)){
                Status = EFI_INVALID_PARAMETER;
                HDPRetryCount++;
            }else
                HDPRetryCount = 0;   
            
            if(HDPRetryCount>=3){
                LEMLogPswInvalidError();
                LemErrorMessageHaltSystem(TRUE);
            }

            if(!EFI_ERROR(Status))
            {
                // ask for the new hdd user password
                if (SeupUIMode == 0)
                    Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_USER_HDP,0, &Text1, &Text2 );
                else ;
                
                if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL) && (Wcslen(Text1)!=0) && (Wcslen(Text1)==Wcslen(Text2)) && IsInputHDPTextSame(Text1,Text2) )
                {
                    // input is valid,  need to modify hdd user password
                    RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                    if(RetValue==0){
                        Status = NewHddPassword(IDEPasswordSecurity, USER_HDP, &IdentifyData, Text1, NULL);
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] NewHddPassword USER_HDP=%r\n",Status));
                        if(!EFI_ERROR(Status))
                        {
                            // Update Hdd Status and String
                            UpdateHddSecurityState(PrintedPortNum, HDDPasswordUser);
                        }
                        else
                        {
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                        }
                    }
                }
                else if(!EFI_ERROR(Status) && (Wcslen(Text1)==0) && (Wcslen(Text2)==0))
                {
//LEM_FL_D20150522_EIP218722 -Start
                    // if input is NULL string , need to disable hdd user password , 
                    // Note!!! here Lenovo require should use Master Password to disable 
                    // so here try unlock Master password with old hdd user password that just inputed
                    if((SystemAccessValue != NULL) && (SystemAccessValue->Access == SYSTEM_PASSWORD_USER)){
                        LemPswSetupMessagebox(UHDP_CLEAR_BYPOP_MSGBOX);
                        return;
                    }
//LEM_FL_D20150522_EIP218722 -End
                    // if input is NULL string , need to disable hdd user password
                    RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                    if(RetValue==0){
                        Status = DisableHddPassword(IDEPasswordSecurity, USER_HDP, IdentifyData.Serial_Number_10, PrintedPortNum);
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] DisableHddPassword USER_HDP=%r\n",Status));
                        if(!EFI_ERROR(Status)){
                            // Update Hdd Status and String
                            UpdateHddSecurityState(PrintedPortNum, HDDPasswordDisabled);
                        }
                        else
                        {
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                        }
                    }
                }
                else
                {
                    // esc or other error conditon when input a new password
                    if(Status != EFI_ABORTED){
                        LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                    } 
                    LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 498\n"));
                }
                if(Text1!=NULL)  pBS->FreePool(Text1);
                if(Text2!=NULL)  pBS->FreePool(Text2);
            }
            else
            {
                // if unlock fail
                LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            }
        }
        else
        {
            if(Status != EFI_UNSUPPORTED){
                LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            } 
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 499\n"));   
        }
        
        if(OldUserPassword!=NULL)  pBS->FreePool(OldUserPassword);
        
        return;
    }
}

/**
    Procedure:  HddSecurityFormCallback
    Description: call back function to in hdd security setup.
        
    @param[in]VOID *pControlData,
    @param[in]UINT16 Key,
    @param[in]UINT8 Flags
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS HddSecurityFormCallback(VOID *pControlData,UINT16 Key,UINT8 Flags)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_GUID    gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;    
    EFI_GUID    gEfiLEMSataPortOverrideProtocolGuid = EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID;    
    EFI_GUID    gEfiLEMDiskRelatedProtocolGuid = EFI_LEM_DISK_RELATED_PROTOCOL_GUID;    
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
    UINT64      HandleAddr = 0;  
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HddSecurityFormCallback key is %x \n",Key));
    
    if( Key < LENOVO_HDP_PRINTED_SATA_DYNAMIC_00 || Key >= (LENOVO_HDP_PRINTED_SATA_DYNAMIC_00 + SETUP_MAX_HDD_NUMBER) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "  Invalid Key \n"));
        return EFI_NOT_FOUND;
    }
    
    if(PostFlagProtocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
        if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return EFI_NOT_FOUND;
    }
    
    if(gSetupHiiHandle==NULL ){
        //POST_FLAG_READ_MARCO(PostFlagProtocol, SetupHiiHandle, sizeof(EFI_HII_HANDLE),&gSetupHiiHandle);
        POST_FLAG_READ_MARCO(PostFlagProtocol, SetupHiiHandle, sizeof(UINT64),&HandleAddr);
        gSetupHiiHandle = (EFI_HII_HANDLE)HandleAddr;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]gSetupHiiHandle = %x\n", (UINTN)gSetupHiiHandle));  

    if(LemHddPortOverrideProtocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverrideProtocolGuid,NULL, &LemHddPortOverrideProtocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "  Locate gEfiLEMSataPortOverrideProtocolGuid %r \n",Status));
        if(EFI_ERROR(Status))  return Status;
        
        //Get the total port numbers.
        Status = LemHddPortOverrideProtocol->ReadSataPortNums(&gTotalPortNums);
        LEM_DEBUG (( DEBUG_VERBOSE, "  ReadSataPortNums %r \n",Status));
        if(EFI_ERROR(Status))  return Status;
    }
    

    if(LemDiskRelatedPortocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMDiskRelatedProtocolGuid,NULL, &LemDiskRelatedPortocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "  Locate gEfiLEMDiskRelatedProtocolGuid %r \n",Status));
        if(EFI_ERROR(Status))  return Status; 
    }
    
    if(PasswordEncodeProtocol == NULL)
    {
        Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeProtocol);
        LEM_DEBUG (( DEBUG_VERBOSE, "  Locate gEfiLenovoPasswordEncodeProtocolGuid %r \n",Status));
        if(EFI_ERROR(Status))  return Status; 
    }

    
    HddSecurityCallBackHandle(pControlData,Key);
    
    return EFI_SUCCESS;
}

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
