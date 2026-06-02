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
#include <AutoId.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\HiiString.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMPostFlagProtocol.h>
#include <Protocol\PasswordEncodeProtocol.h>
#include <LEMHddSecurity.h>
#include "string.h"
#include "HiiLib.h"
#include "LEMTseEsa.h"
 //LEM_CZ_D20140522_EventLog_Add Start
#include <GenericVar.h> 
 //LEM_CZ_D20140522_EventLog_Add End
#include "AMITSEStrTokens.h"
#include "NVMeSetupStringID.h"
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Library\LEMPOSTErrorLib.h>
#include <LEMCommonDef.h>

#include "AMIVfr.h"
#include "PwdLib.h"
#include "variable.h"
//#include "MessageBox.h"
#include "LenovoModulePkg\Universal\LEMNvmeSecurity\LEMNVMeDynamicSetup\LEMNVMeDynamicSetup.h"
//#include "AmiModulePkg\Nvme\NvmeController.h"
//#include <AmiModulePkg\Include\Protocol\AmiNvmeController.h>
#include "LenovoModulePkg\Universal\LEMNvmeSecurity\NVMePasswordCheck\NVMePasswordCheck.h"
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NvmeSecuritySetup\NvmeSecuritySetup.h>

#include <Setup.h>

///
/// This specify the length of buffer which HII get the string and place it to.
/// The buffer use stack space, so you should care that and define a suitable value,
/// no too lager, no too small
///
#define NVME_STRING_LENGTH 256

//AMI_IFR_MSGBOX is defined in "MessageBox.h", here directly copy it to avoid compile error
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

//EIP577869 update OpalPasswordSupport minimum patch >>*
typedef enum{
  HDDPasswordDisabled,
  NVMePasswordAdmin,
  NVMePasswordAdminUser
}NVME_PASSWORD_STATE; 
//EIP577869 update OpalPasswordSupport minimum patch <<*

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//EIP577869 update OpalPasswordSupport minimum patch >>+
#define NVME_NONE_PASSWORD_EXIST         0
#define NVME_USER_PASSWORD_EXIST         1
#define NVME_ADMIN_PASSWORD_EXIST        2
#define NVME_USERADMIN_PASSWORD_EXIST    3
static  UINT8         NvmePasswordStatus ;
static  UINT8         FirstTimeIn = TRUE ;
//EIP577869 update OpalPasswordSupport minimum patch <<+

static EFI_HII_HANDLE  gSetupHiiHandle = NULL;
static LEM_SATA_PORT_OVERRIDE_PROTOCOL  *LemHddPortOverrideProtocol = NULL;
static LEM_DISK_RELATED_PROTOCOL        *LemDiskRelatedPortocol = NULL;
static EFI_LENOVO_PASSWORD_ENCODE_PROTOCOL   *PasswordEncodeProtocol = NULL;
//LEM_D20140616_CZ_SetupLayoutUpdate Start
static EFI_HII_STRING_PROTOCOL   *gHiiString=NULL;
//LEM_D20140616_CZ_SetupLayoutUpdate End
static UINT8  gTotalPortNums = 0;
static LEM_HDD_SECURITY_CONFIG  *LocalSecurityConfig = NULL;
static IDENTIFY_DATA            *LocalIdentifyData = NULL;
static LOCAL_HDD_STATE_RECORD   *LocalHddStateRecord = NULL;
static UINT8   HDPRetryCount = 0;
//static EFI_GUID	gLEMNvmeSecurityConfigVariableGuid = {0x708a1160, 0x562e, 0x4060, 0xb5, 0x61, 0x35, 0xad, 0xad, 0x37, 0xde, 0x62};
//EFI_GUID gLEMNvmeSecurityConfigVariableGuid = LEM_NVME_SECURITY_CONFIG_VAR_GUID;

static LEM_SATA_PORT_OVERRIDE2_PROTOCOL     *sLEMSataPortOverride2Protocol = NULL;
static LEM_DISK_RELATED2_PROTOCOL       *sLEMDiskRelated2Portocol = NULL;
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
static
VOID
ClrLEMHDPInNvramBuffer(
  IN  UINT8    HDDPasswordType,
  IN  UINT8    *SerialNumber
);

EFI_STATUS
EfiLibNamedEventSignal (
  IN EFI_GUID            *Name
  );

/**
    Procedure:  GetHiiString
    Description:This function Reads a String from HII
    
    @param[in]EFI_HII_HANDLE   HiiHandle - Efi Hii Handle
    @param[in]STRING_REF       Token     - String Token
    @param[in][OUT] UINTN      *pDataSize - Length of the StringBuffer
    @param[OUT]EFI_STRING      *ppData - The buffer to receive the characters in the string.
    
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
    Description:Get token count.
    
    @param[in]CHAR8 *String
    @param[in]UINTN *pos
    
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
    Description:Get token count.
    
    @param[in]CHAR8 *String
    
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
    Description:This function Reads a String from HII
    
    @param[in]EFI_HII_HANDLE   HiiHandle - Efi Hii Handle
    @param[in]STRING_REF       Token     - String Token
    @param[in][OUT] UINTN        *pDataSize - Length of the StringBuffer
    @param[OUT]EFI_STRING      *ppData - The buffer to receive the characters in the string.
    
    @retval EFI_STATUS - Depending on result
    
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
    Description:This  
    
    @param[in]UINT8                    InputPrintedPortNum,
    @param[in]LEM_HDD_SECURITY_CONFIG  *SecurityConfig,
    @param[in]IDENTIFY_DATA            *IdentifyData
    
    @retval EFI_STATUS - Depending on result
    
**/
static EFI_STATUS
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

//EIP577869 update OpalPasswordSupport minimum patch >>*
/**
  Update the NVME setup string, it is setup callback, the routine will be
  invoked when you set HDP.

  @param PrintedPortNum Printed Port Number
  @param HDDPasswordState Hard Disk Password State

**/
static
VOID
HddSecUpdateSetupString (
    UINT8  PrintedPortNum ,
    UINT8  HDDPasswordState
)
{

    EFI_STATUS              Status = EFI_SUCCESS ;
    STRING_REF              DisableStrID    = 0 ,
                            AdminStrID       = 0 ,
                            AdminUserStrID = 0 ,
                            NVMeSetupStrID  = 0 ;
    UINTN                 StringSize = 0 ;
    CHAR16                String[NVME_STRING_LENGTH] ;
    UINT16                Hdd_Password_Rev_92 = 0 ;
    LSPO_PCIE_SLOT_NVME   *PcieNvme = NULL ;
    UINT8                 Slot = 0 ;
    
    
    EfiLibNamedEventSignal(&gLenovoPasswordUpdateGuid);
    
    if ( !gSetupHiiHandle ) return ;
    if ( PrintedPortNum > (MAX_SUPPORTED_NVME_NUMBER-1) )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LHS] PrintedPort exceed the max supported NVME number\n" )) ;
        return ;
    }

    Status = sLEMSataPortOverride2Protocol->ReadNvme (
                sLEMSataPortOverride2Protocol , PrintedPortNum , &PcieNvme ) ;
    if ( EFI_ERROR(Status) ) return ;
    Slot = PcieNvme->LspoPcieSlot->Slot ;

    switch ( Slot )
    {
    case 0 :
        NVMeSetupStrID  = SetupStrID_NVMePort0 ;
        DisableStrID    = SetupStrID_NVMePort0Disable ;
        AdminStrID      = SetupStrID_NVMePort0Admin ;
        AdminUserStrID  = SetupStrID_NVMePort0User ;
        break ;
    case 1 :
        NVMeSetupStrID  = SetupStrID_NVMePort1 ;
        DisableStrID    = SetupStrID_NVMePort1Disable ;
        AdminStrID      = SetupStrID_NVMePort1Admin ;
        AdminUserStrID  = SetupStrID_NVMePort1User ;
        break ;
    case 2 :
        NVMeSetupStrID  = SetupStrID_NVMePort2 ;
        DisableStrID    = SetupStrID_NVMePort2Disable ;
        AdminStrID      = SetupStrID_NVMePort2Admin ;
        AdminUserStrID  = SetupStrID_NVMePort2User ;
        break ;
    case 3 :
        NVMeSetupStrID  = SetupStrID_NVMePort3 ;
        DisableStrID    = SetupStrID_NVMePort3Disable ;
        AdminStrID      = SetupStrID_NVMePort3Admin ;
        AdminUserStrID  = SetupStrID_NVMePort3User ;
        break ;
    case 4 :
        NVMeSetupStrID  = SetupStrID_NVMePort4 ;
        DisableStrID    = SetupStrID_NVMePort4Disable ;
        AdminStrID      = SetupStrID_NVMePort4Admin ;
        AdminUserStrID  = SetupStrID_NVMePort4User ;
        break ;
    case 5 :
        NVMeSetupStrID  = SetupStrID_NVMePort5 ;
        DisableStrID    = SetupStrID_NVMePort5Disable ;
        AdminStrID      = SetupStrID_NVMePort5Admin ;
        AdminUserStrID  = SetupStrID_NVMePort5User ;
        break ;
    case 6 :
        NVMeSetupStrID  = SetupStrID_NVMePort6 ;
        DisableStrID    = SetupStrID_NVMePort6Disable ;
        AdminStrID      = SetupStrID_NVMePort6Admin ;
        AdminUserStrID  = SetupStrID_NVMePort6User ;
        break ;
    case 7 :
        NVMeSetupStrID  = SetupStrID_NVMePort7 ;
        DisableStrID    = SetupStrID_NVMePort7Disable ;
        AdminStrID      = SetupStrID_NVMePort7Admin ;
        AdminUserStrID  = SetupStrID_NVMePort7User ;
        break ;
    case 8 :
        NVMeSetupStrID  = SetupStrID_NVMePort8 ;
        DisableStrID    = SetupStrID_NVMePort8Disable ;
        AdminStrID      = SetupStrID_NVMePort8Admin ;
        AdminUserStrID  = SetupStrID_NVMePort8User ;
        break ;
    case 9 :
        NVMeSetupStrID  = SetupStrID_NVMePort9 ;
        DisableStrID    = SetupStrID_NVMePort9Disable ;
        AdminStrID      = SetupStrID_NVMePort9Admin ;
        AdminUserStrID  = SetupStrID_NVMePort9User ;
        break ;
    case 10 :
        NVMeSetupStrID  = SetupStrID_NVMePort10 ;
        DisableStrID    = SetupStrID_NVMePort10Disable ;
        AdminStrID      = SetupStrID_NVMePort10Admin ;
        AdminUserStrID  = SetupStrID_NVMePort10User ;
        break ;
    case 11 :
        NVMeSetupStrID  = SetupStrID_NVMePort11 ;
        DisableStrID    = SetupStrID_NVMePort11Disable ;
        AdminStrID      = SetupStrID_NVMePort11Admin ;
        AdminUserStrID  = SetupStrID_NVMePort11User ;
        break ;
    case 12 :
        NVMeSetupStrID  = SetupStrID_NVMePort12 ;
        DisableStrID    = SetupStrID_NVMePort12Disable ;
        AdminStrID      = SetupStrID_NVMePort12Admin ;
        AdminUserStrID  = SetupStrID_NVMePort12User ;
        break ;
    default :
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM][LHS] Error!!! NVMe Security Slot %d, No match port \n",Slot )) ;
        return ;
    }
    StringSize = NVME_STRING_LENGTH ; // set the string size to save the specific string
    if ( HDDPasswordState == HDDPasswordDisabled )
    {
        Status = HiiLibGetString ( gSetupHiiHandle , DisableStrID , &StringSize , String ) ;
    }
    else if ( HDDPasswordState == NVMePasswordAdmin )
    {
        Status = HiiLibGetString ( gSetupHiiHandle , AdminStrID , &StringSize , String ) ;
    }
    else if ( HDDPasswordState == NVMePasswordAdminUser )
    {
        Status = HiiLibGetString ( gSetupHiiHandle , AdminUserStrID , &StringSize , String ) ;
    }
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Get HDD String %r, don't update string and return directly\n" , Status )) ;
        return ;
    }
    Status = HiiLibSetString ( gSetupHiiHandle , NVMeSetupStrID , String ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "[LHS] Set HDD String %r\n" , Status )) ;
    if ( EFI_ERROR(Status) )
        LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Set Nvme string have failed, please debug it to figure out what happened\n" )) ;

    return;   
}
//EIP577869 update OpalPasswordSupport minimum patch <<*

/**
    Procedure:  UpdateHddSecurityState
    Description:  
    
    @param[in]UINT8 PrintedPortNum,
    @param[in] UINT8 HDDPasswordState
    
    @retval  
    
**/
static EFI_STATUS
UpdateHddSecurityState(UINT8 PrintedPortNum, UINT8 HDDPasswordState)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LOCAL_HDD_STATE_RECORD      *RecordPtr = NULL;
    UINTN                       VarSize = 0;
//LEM_CZ_D20140522_EventLog_Add Start
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
    UINT8                       HardDiskPwdChangedFlag = 0;
    UINT8                       BIOSSetupDataChangedFlag = 0;
#endif
//LEM_CZ_D20140522_EventLog_Add End
//    NVME_SECURITY_RECEIVE_BUFFER    *SecReceiveBuffer = NULL;
    
    
//    Status = sLEMDiskRelated2Portocol->GetNvmeSecReceiveBuffer(PrintedPortNum, &SecReceiveBuffer);
//    if(EFI_ERROR(Status)) return Status;
    
    //  update states 
    if(HDDPasswordState==HDDPasswordDisabled){
        //LocalSecurityConfig[i].Enabled = FALSE;
        //LocalIdentifyData[i].Master_Password_Rev_92 = 0x00;
//		SecReceiveBuffer->MasterPwdIdentifier  &= 0xfcff;
    }
    else if(HDDPasswordState==NVMePasswordAdmin){ //EIP577869*
        //LocalSecurityConfig[i].Enabled = TRUE;
        //LocalIdentifyData[i].Master_Password_Rev_92 = 0x01;
//		SecReceiveBuffer->MasterPwdIdentifier  |= 0x0100;
    }
    else if(HDDPasswordState==NVMePasswordAdminUser){ //EIP577869*
        //LocalSecurityConfig[i].Enabled = TRUE;
        //LocalIdentifyData[i].Master_Password_Rev_92 = 0x02;
//	    SecReceiveBuffer->MasterPwdIdentifier  |= 0x0200;
    }
    
    //
    // update Setup strings
    //
    HddSecUpdateSetupString(PrintedPortNum, HDDPasswordState);
//LEM_CZ_D20140522_EventLog_Add Start
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1    
    HardDiskPwdChangedFlag = 0x01; 

    //LEM_DEBUG (( DEBUG_VERBOSE, "check HardDiskPwdChangedFlag = %X \n", HardDiskPwdChangedFlag));
    Status = pRS->SetVariable(
		        LEMHDPChangedFlagVarName,
		        &gLenovoGlobalVariableGuid,
		        EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
		        sizeof(UINT8),
		        &HardDiskPwdChangedFlag
                        );
    
    BIOSSetupDataChangedFlag = 0x01;
    Status = pRS->SetVariable(
		           LEMSetUpdataChangedVarName,
                           &gLenovoGlobalVariableGuid,
                           EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                           sizeof(UINT8),
                           &BIOSSetupDataChangedFlag
                           );			
#endif     
//LEM_CZ_D20140522_EventLog_Add End

    return EFI_SUCCESS;
}

//EIP577869 update OpalPasswordSupport minimum patch >>*
/**
    Procedure:  UnlockNVMePassword
    Description: do real unlock NVMe password  with non-hashed password 
    
    @param[in]AMI_HDD_SECURITY_PROTOCOL         *NVMePasswordSecurity,
    @param[in]UINT8                             HDDPasswordType,
    @param[in]UINT8                            *Serial_Number_10,
    @param[in]CHAR16                           *PasswordTextUser,
    @param[in]CHAR16                           *PasswordTextAdmin
    
    @retval TRUE:  HDD is unlocked.
            OTHER :  unlock fail.
    
**/
static EFI_STATUS
UnlockNVMePassword(
  IN AMI_HDD_SECURITY_PROTOCOL         	*NVMePasswordSecurity,
  IN UINT8                      	HDDPasswordType,
  IN UINT8                     		*Serial_Number_10,
  IN CHAR16                    		*PasswordTextUser,
  IN CHAR16                    		*PasswordTextAdmin
)
{
    EFI_STATUS   Status  = EFI_SUCCESS;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        BufferUser[33];  
    UINT8        BufferAdmin[33];  
    UINTN        UserSize = 0;
    UINTN        AdminSize = 0;
    UINT16       Control = 0x0000;
    UINT8        i;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]UnlockNVMePassword\n"));
    
    if(!NVMePasswordSecurity) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==USER_NVME_HDP) && (PasswordTextUser==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==ADMIN_NVME_HDP) && (PasswordTextAdmin==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType!=USER_NVME_HDP) && (HDDPasswordType!=ADMIN_NVME_HDP)) return EFI_INVALID_PARAMETER;
    
    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);

    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]HDDPasswordType=%x\n",HDDPasswordType));
    if(HDDPasswordType==USER_NVME_HDP)
    {
        Control = 0x0000;
        // Firstly hash the input string
        UserSize = Wcslen(PasswordTextUser)* sizeof(CHAR16);
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextUser=\n"));
        for(i = 0; i < UserSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextUser[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextUser,
                            UserSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
        for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            Serial_Number_10,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        
        MemSet(BufferUser, sizeof(BufferUser), 0x00); // init all 32 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
        MemCpy(BufferUser,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
//        MemCpy(BufferUser,(VOID*)PasswordTextUser,PW_ASSETID_LENGTH); 
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]BufferUser=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)BufferUser[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        
        Status = NVMePasswordSecurity->SecurityUnlockPassword(
                            (AMI_HDD_SECURITY_PROTOCOL *)NVMePasswordSecurity,
                            Control,
                            BufferUser
                            );
        MemSet(HddPassword, LEM_PASSWORD_LENGTH, 0x00); 
        MemSet(BufferUser, LEM_PASSWORD_LENGTH, 0x00); 
        return Status;
    }

    if(HDDPasswordType == ADMIN_NVME_HDP)
    {
        Control = 0x0001;
        // Firstly hash the input string
        AdminSize = Wcslen(PasswordTextAdmin)* sizeof(CHAR16);
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextAdmin=\n"));
        for(i = 0; i < AdminSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextAdmin[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextAdmin,
                            AdminSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
        for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            Serial_Number_10,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        
        MemSet(BufferAdmin, sizeof(BufferAdmin), 0x00); // init all 32 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
        MemCpy(BufferAdmin,(VOID*)HddPassword,PW_ASSETID_LENGTH);
//        MemCpy(BufferAdmin,(VOID*)PasswordTextAdmin,PW_ASSETID_LENGTH); 
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]BufferAdmin=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)BufferAdmin[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        
        Status = NVMePasswordSecurity->SecurityUnlockPassword(
                            (AMI_HDD_SECURITY_PROTOCOL *)NVMePasswordSecurity,
                            Control,
                            BufferAdmin
                            );
        MemSet(HddPassword, LEM_PASSWORD_LENGTH, 0x00); 
        MemSet(BufferAdmin, LEM_PASSWORD_LENGTH, 0x00); 
        return Status;
    }

    return EFI_INVALID_PARAMETER;
}

/**
    Procedure:  UpdateSecurityConfigVar
    Description: Update the security config varaible under setup engine.
    
    @param[in] UINT8  PortNum
    
    @retval 
    
**/
static void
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
    Procedure:  DisableNVMePassword
    Description: 
    
    @param[in]AMI_HDD_SECURITY_PROTOCOL * NVMePasswordSecurity,
    @param[in]UINT8    HDDPasswordType,
    @param[in]UINT8    *Serial_Number_10,
    @param[in]UINT8    PortNum,
    @param[in]CHAR16   *PasswordTextAdmin 
    
    @retval EFI_STATUS
    
**/
static EFI_STATUS
DisableNVMePassword(
  IN  AMI_HDD_SECURITY_PROTOCOL * NVMePasswordSecurity,
  IN  UINT8    HDDPasswordType,
  IN  UINT8    *Serial_Number_10,
  IN  UINT8    PortNum,
  IN  CHAR16   *PasswordTextAdmin
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];  
    UINT8        Buffer[33];
    UINTN        AdminSize = 0;
    UINT16       Control = 0x0000;
    UINT8        RevisionCode = 0x00;
    UINT8        i;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]DisableNVMePassword\n"));
    
    if(!NVMePasswordSecurity) return EFI_INVALID_PARAMETER;
    if(PasswordTextAdmin ==  NULL) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType!=USER_NVME_HDP) && (HDDPasswordType!=ADMIN_NVME_HDP) ) return EFI_INVALID_PARAMETER;
    
    // Firstly hash the input string
    AdminSize = Wcslen(PasswordTextAdmin)* sizeof(CHAR16);
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextAdmin=\n"));
    for(i = 0; i < AdminSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextAdmin[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "[\n"));
    Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                        (CHAR16*)PasswordTextAdmin,
                        AdminSize,
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH
                        );
    if(EFI_ERROR(Status)) return Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
    for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

    // Secondly use (hashed buffer + HddSerialNumber) and hash again
    Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                        HashedBuffer,
                        VALID_HASH_RESULT_LENGTH,
                        Serial_Number_10,
                        HddPassword,
                        LEM_PASSWORD_LENGTH
                        );
    if(EFI_ERROR(Status)) return Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
    for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    
    MemSet(Buffer, sizeof(Buffer), 0x00); // initialize all 32 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
    MemCpy(Buffer,(VOID*)HddPassword, PW_ASSETID_LENGTH);     //HDD only supports 32 byte password.
//    MemCpy(Buffer,(VOID*)PasswordTextAdmin, PW_ASSETID_LENGTH);
    
    if(HDDPasswordType==USER_NVME_HDP){
        Control = 0x0000;
    }
    if(HDDPasswordType==ADMIN_NVME_HDP){
        Control = 0x0001;
    }

    // do real disable
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]Buffer=\n"));
    for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)Buffer[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    
    Status = NVMePasswordSecurity->SecurityDisablePassword(
                    (AMI_HDD_SECURITY_PROTOCOL *)NVMePasswordSecurity,
                    Control,
                    Buffer);
        
    if(!EFI_ERROR(Status)){
        //Need sync security config, setup request this var valid immediatly.
        UpdateSecurityConfigVar(PortNum);
        if(HDDPasswordType==ADMIN_NVME_HDP){
            ClrLEMHDPInNvramBuffer(ADMIN_NVME_HDP, Serial_Number_10);
        }
        ClrLEMHDPInNvramBuffer(USER_NVME_HDP, Serial_Number_10);
    }
    
    return Status;
}
//EIP577869 update OpalPasswordSupport minimum patch <<*
 
/**
    Procedure:  ClrLEMHDPInNvramBuffer
    Description: 
    
    @param[in] UINT8    HDDPasswordType,
    @param[in] UINT8    *SerialNumber
    
    @retval EFI_STATUS
    
**/
static
VOID
ClrLEMHDPInNvramBuffer(
  IN  UINT8    HDDPasswordType,
  IN  UINT8    *SerialNumber
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(SerialNumber, HDDPasswordType, 0, NULL);
    
    return;
}
 
/**
    Procedure:  UpdateLEMHDPToNvramBuffer
    Description: 
    
    @param[in] UINT8    HDDPasswordType,
    @param[in]IDENTIFY_CONTROLLER_DATA  *IdentifyData,
    @param[in]UINT8                     *HashedBuffer
    
    @retval  
    
**/
static
VOID UpdateLEMHDPToNvramBuffer(
 IN UINT8                     HDDPasswordType,
 IN IDENTIFY_CONTROLLER_DATA  *IdentifyData,
 IN UINT8                     *HashedBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LEM_HDP_BACKUP_TO_NVRAM_PROTOCOL    *LemHdpBackupToNvramProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gLemHdpBackupToNvramProtocolGuid, NULL, &LemHdpBackupToNvramProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = LemHdpBackupToNvramProtocol->SaveHdpToNvram(IdentifyData->SerialNumber, HDDPasswordType, PW_ASSETID_LENGTH, HashedBuffer);
    
    return;
}
 
//EIP577869 update OpalPasswordSupport minimum patch >>*
/**
    Procedure:  NewNVMePassword
    Description: 
    
    @param[in]UINT8                     HDDPasswordType,
    @param[in]AMI_HDD_SECURITY_PROTOCOL *NVMePasswordSecurity,
    @param[in]IDENTIFY_CONTROLLER_DATA  *IdentifyData,
    @param[in]CHAR16                    *PasswordTextUser,
    @param[in]CHAR16                    *PasswordTextAdmin
    
    @retval  EFI_STATUS
    
**/
static EFI_STATUS NewNVMePassword(
 IN AMI_HDD_SECURITY_PROTOCOL *NVMePasswordSecurity,
 IN UINT8                     HDDPasswordType,
 IN IDENTIFY_CONTROLLER_DATA  *IdentifyData,
 IN CHAR16                    *PasswordTextUser,
 IN CHAR16                    *PasswordTextAdmin
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        BufferUser[66];  
    UINT8        BufferAdmin[33];  
    UINTN        UserSize = 0;
    UINTN        AdminSize = 0;
    UINT16       Control = 0x0000;
    UINT8        RevisionCode = 0x00;
    UINT8        i;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]NewNVMePassword\n"));
    
    if(!NVMePasswordSecurity) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==USER_NVME_HDP) && (PasswordTextUser==NULL || PasswordTextAdmin==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType==ADMIN_NVME_HDP) && (PasswordTextAdmin==NULL)) return EFI_INVALID_PARAMETER;
    if((HDDPasswordType!=USER_NVME_HDP) && (HDDPasswordType!=ADMIN_NVME_HDP)) return EFI_INVALID_PARAMETER;

    
    //
    // update Admin
    //
    if(HDDPasswordType==ADMIN_NVME_HDP){
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
        AdminSize = Wcslen(PasswordTextAdmin)* sizeof(CHAR16);
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextAdmin=\n"));
        for(i = 0; i < AdminSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextAdmin[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Firstly hash the input string
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextAdmin,
                            AdminSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
        for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->SerialNumber,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        MemSet(BufferAdmin, sizeof(BufferAdmin), 0x00); // init all 32 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
        MemCpy(BufferAdmin,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
//        MemCpy(BufferAdmin,(VOID*)PasswordTextAdmin,PW_ASSETID_LENGTH); 
        
        // here set admin
        Control = 0x0001;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]BufferAdmin=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)BufferAdmin[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        Status = NVMePasswordSecurity->SecuritySetPassword(
                        (AMI_HDD_SECURITY_PROTOCOL *)NVMePasswordSecurity,
                        Control,
                        BufferAdmin,
                        RevisionCode
                        );
        LEM_DEBUG (( DEBUG_VERBOSE, "SecuritySetPassword Status = %r\n",Status));
        if(!EFI_ERROR(Status)) UpdateLEMHDPToNvramBuffer(ADMIN_NVME_HDP,IdentifyData,HashedBuffer);
        
        // buffer clear 
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        MemSet(BufferAdmin, LEM_PASSWORD_LENGTH, 0x00); 
        
        return Status;
    }
    
    //
    // update User
    //
    if(HDDPasswordType==USER_NVME_HDP){
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
        AdminSize = Wcslen(PasswordTextAdmin)* sizeof(CHAR16);
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextAdmin=\n"));
        for(i = 0; i < AdminSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextAdmin[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Firstly hash the input string
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextAdmin,
                            AdminSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
        for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->SerialNumber,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        MemSet(BufferUser, sizeof(BufferUser), 0x00); // init all (32+1)*2 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
        MemCpy(BufferUser,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
//        MemCpy(BufferUser,(VOID*)PasswordTextAdmin,PW_ASSETID_LENGTH); 
        
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
        UserSize = Wcslen(PasswordTextUser)* sizeof(CHAR16);
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextUser=\n"));
        for(i = 0; i < UserSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextUser[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Firstly hash the input string
        Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextUser,
                            UserSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
        for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

        // Secondly use (hashed buffer + HddSerialNumber) and hash again
        Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->SerialNumber,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
        if(EFI_ERROR(Status)) return Status;
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
        for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        
        MemCpy((BufferUser + PW_ASSETID_LENGTH + 1),(VOID*)HddPassword,PW_ASSETID_LENGTH); 
//        MemCpy((BufferUser + PW_ASSETID_LENGTH + 1),(VOID*)PasswordTextUser,PW_ASSETID_LENGTH);
        
        Control = 0x0002;
        
        LEM_DEBUG (( DEBUG_VERBOSE, "[IG]BufferUser=\n"));
        for(i = 0; i < 66; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)BufferUser[i]));
        LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
        
        Status = NVMePasswordSecurity->SecuritySetPassword(
                        (AMI_HDD_SECURITY_PROTOCOL *)NVMePasswordSecurity,
                        Control,
                        BufferUser,
                        RevisionCode
                        );
        UpdateLEMHDPToNvramBuffer(USER_NVME_HDP,IdentifyData,HashedBuffer);
        
        // buffer clear 
        MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
        MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
        MemSet(BufferUser, (LEM_PASSWORD_LENGTH+1)*2, 0x00);
        
        return Status;
    }
    
    return EFI_INVALID_PARAMETER;
}

/**
    Procedure:  ChangeNVMeAdminPassword
    Description: 
    
    @param[in]AMI_HDD_SECURITY_PROTOCOL *NVMePasswordSecurity,
    @param[in]IDENTIFY_CONTROLLER_DATA  *IdentifyData,
    @param[in]CHAR16                    *PasswordTextOldAdmin,
    @param[in]CHAR16                    *PasswordTextNewAdmin
    
    @retval  EFI_STATUS
    
**/
static EFI_STATUS ChangeNVMeAdminPassword(
 IN AMI_HDD_SECURITY_PROTOCOL *NVMePasswordSecurity,
 IN IDENTIFY_CONTROLLER_DATA  *IdentifyData,
 IN CHAR16                    *PasswordTextOldAdmin,
 IN CHAR16                    *PasswordTextNewAdmin
)
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        HashedBuffer[VALID_HASH_RESULT_LENGTH];
    UINT8        HddPassword[LEM_PASSWORD_LENGTH];   
    UINT8        BufferAdmin[66];  
    UINTN        OldAdminSize = 0;
    UINTN        NewAdminSize = 0;
    UINT16       Control = 0x0000;
    UINT8        RevisionCode = 0x00;
    UINT8        i;
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]ChangeNVMeAdminPassword\n"));
    
    if(!NVMePasswordSecurity) return EFI_INVALID_PARAMETER;
    if((PasswordTextOldAdmin==NULL) || (PasswordTextNewAdmin==NULL)) return EFI_INVALID_PARAMETER;

    
    //
    // change Admin
    //

    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
    OldAdminSize = Wcslen(PasswordTextOldAdmin)* sizeof(CHAR16);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextOldAdmin=\n"));
    for(i = 0; i < OldAdminSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextOldAdmin[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

    // Firstly hash the input string
    Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextOldAdmin,
                            OldAdminSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
    if(EFI_ERROR(Status)) return Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
    for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

    // Secondly use (hashed buffer + HddSerialNumber) and hash again
    Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->SerialNumber,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
    if(EFI_ERROR(Status)) return Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
    for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

    MemSet(BufferAdmin, sizeof(BufferAdmin), 0x00); // init all 32 bytes buffer to zero , NVMePasswordSecurity need a 32 bytes buffer
    MemCpy(BufferAdmin,(VOID*)HddPassword,PW_ASSETID_LENGTH); 
//    MemCpy(BufferAdmin,(VOID*)PasswordTextOldAdmin,PW_ASSETID_LENGTH); 
    
    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
        
    NewAdminSize = Wcslen(PasswordTextNewAdmin)* sizeof(CHAR16);
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]PasswordTextNewAdmin=\n"));
    for(i = 0; i < NewAdminSize; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)PasswordTextNewAdmin[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

    // Firstly hash the input string
    Status = PasswordEncodeProtocol->EfiLenovoPasswordEncode(
                            (CHAR16*)PasswordTextNewAdmin,
                            NewAdminSize,
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH
                            );
    if(EFI_ERROR(Status)) return Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HashedBuffer=\n"));
    for(i = 0; i < VALID_HASH_RESULT_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HashedBuffer[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));

    // Secondly use (hashed buffer + HddSerialNumber) and hash again
    Status = PasswordEncodeProtocol->EfiLenovoHdpEncode(
                            HashedBuffer,
                            VALID_HASH_RESULT_LENGTH,
                            IdentifyData->SerialNumber,
                            HddPassword,
                            LEM_PASSWORD_LENGTH
                            );
    if(EFI_ERROR(Status)) return Status;
    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]HddPassword=\n"));
    for(i = 0; i < LEM_PASSWORD_LENGTH; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",HddPassword[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    
    MemCpy((BufferAdmin + PW_ASSETID_LENGTH + 1),(VOID*)HddPassword,PW_ASSETID_LENGTH);
//    MemCpy((BufferAdmin + PW_ASSETID_LENGTH + 1),(VOID*)PasswordTextNewAdmin,PW_ASSETID_LENGTH);

    // here change admin
    Control = 0x0003;//Bit 0 : 0/1 User/Admin Password
                     //Bit 1 : Password Buffer has 
                     //        Old Admin(Master) Password and 
                     //        New User/Master Password

    LEM_DEBUG (( DEBUG_VERBOSE, "[IG]BufferAdmin=\n"));
    for(i = 0; i < 66; i++) LEM_DEBUG (( DEBUG_VERBOSE, "%x ",(UINT8*)BufferAdmin[i]));
    LEM_DEBUG (( DEBUG_VERBOSE, "\n"));
    
    Status = NVMePasswordSecurity->SecuritySetPassword(
                        (AMI_HDD_SECURITY_PROTOCOL *)NVMePasswordSecurity,
                        Control,
                        BufferAdmin,
                        RevisionCode
                        );
    if(!EFI_ERROR(Status)) UpdateLEMHDPToNvramBuffer(ADMIN_NVME_HDP,IdentifyData,HashedBuffer);
        
    // buffer clear 
    MemSet((UINT8*)HashedBuffer, sizeof(HashedBuffer), 0x00);
    MemSet((UINT8*)HddPassword, sizeof(HddPassword), 0x00);
    MemSet(BufferAdmin, (LEM_PASSWORD_LENGTH + 1)*2, 0x00); 
        
    return Status;
}
//EIP577869 update OpalPasswordSupport minimum patch <<*
 
/**
    Procedure:  IsInputHDPTextSame
    Description:  Translate the password text to lenovo style and compare these input data.
    
    @param[in]CHAR16 *Password1,
    @param[in]CHAR16 *Password2
    
    @retval  BOOLEAN
    
**/
static BOOLEAN IsInputHDPTextSame(CHAR16 *Password1, CHAR16 *Password2)
{
	
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN   HdpTextSize = 0;   
    UINT8   HashedBuffer1[VALID_HASH_RESULT_LENGTH],HashedBuffer2[VALID_HASH_RESULT_LENGTH];

    if( Wcslen(Password1) != Wcslen(Password2))
        return  FALSE;
    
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
 
//EIP577869 update OpalPasswordSupport minimum patch >>*
/**
    Procedure:  HddSecurityCallBackHandle
    Description:  
    
    @param[in] VOID *pControlData 
    @param[in] UINT16  Key
    
    @retval UINT16      *SecurityStatus
    @retval             Bit 0 : Security Supported
    @retval             Bit 1 : Security Enabled
    @retval             Bit 2 : Security Locked
    @retval             Bit 3 : Security Frozen
    @retval             Bit 4 : Security Count Expired
    @retval             Bit 5 : Enhanced Security Erase supported
    @retval             Bit 6 : Enhanced Security Erase supported
    @retval             Bit 8 : Security Level 0:High, 1:Maximum
    
**/
VOID 
NVMeSecurityCallBackHandle(
        IN  VOID *pControlData ,
        IN  UINT16  Key
)
{
    EFI_STATUS            			Status = EFI_SUCCESS;
    UINT8                 			NVMeIndex = 0;
    UINT8                 			PrintedPortNum = 0;
    UINT8                 			Hdd_Password_Rev_92 = 0;
    UINT8                 			RetValue = -1;
    CHAR16                			*Text1 = NULL;
    CHAR16                			*Text2 = NULL;
    CHAR16                			*OldAdminPassword = NULL;
//    LEM_HDD_SECURITY_CONFIG   		SecurityConfig;
    IDENTIFY_CONTROLLER_DATA        		*IdentifyData;
//    AMI_HDD_SECURITY_PROTOCOL       		*IDEPasswordSecurity = NULL;
//    EFI_GUID        				sysAccessGuid = SYSTEM_ACCESS_GUID;
//    SYSTEM_ACCESS   				*SystemAccessValue =NULL;
    UINTN           				size = 0;
    AMI_HDD_SECURITY_PROTOCOL			*NVMeSecurityProtocol = NULL;
    AMI_HDD_SECURITY_FLAGS          SecurityConfig;
    AMI_HDD_PASSWORD_FLAGS          IdePasswordFlags;
//    NVME_SECURITY_RECEIVE_BUFFER    *SecReceiveBuffer = NULL;
    
    UINT8       SeupUIMode;
    EFI_GUID    SetupGuid = SETUP_GUID;
    UINTN       TseEsaSwitchSize = sizeof(UINT8);
    
    UINT16    SingleNvmePwdString[] = { 
                STRING_TOKEN( STR_SET_NVME1_PASSWORD ),
                STRING_TOKEN( STR_SET_NVME2_PASSWORD ),
                STRING_TOKEN( STR_SET_NVME3_PASSWORD )
//                STRING_TOKEN( STR_SET_NVME4_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME5_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME6_ADMIN_PASSWORD ),
    };
    UINT16    DualNvmeAdminPwdString[] = { 
                STRING_TOKEN( STR_SET_NVME1_ADMIN_PASSWORD ),
                STRING_TOKEN( STR_SET_NVME2_ADMIN_PASSWORD ),
                STRING_TOKEN( STR_SET_NVME3_ADMIN_PASSWORD )
//                STRING_TOKEN( STR_SET_NVME4_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME5_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME6_ADMIN_PASSWORD ),
    };
    UINT16    DualNvmeUserPwdString[] = { 
                STRING_TOKEN( STR_SET_NVME1_USER_PASSWORD ),
                STRING_TOKEN( STR_SET_NVME2_USER_PASSWORD ),
                STRING_TOKEN( STR_SET_NVME3_USER_PASSWORD )
//                STRING_TOKEN( STR_SET_NVME4_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME5_ADMIN_PASSWORD ),
//                STRING_TOKEN( STR_SET_NVME6_ADMIN_PASSWORD ),
    };
    
    LEM_DEBUG((DEBUG_VERBOSE,"\nNVMeSecurityCallBackHandle\n"));
    
//    SystemAccessValue = VarGetNvramName( L"SystemAccess", &sysAccessGuid, NULL, &size );
    //
    // Get the HDD Index in Setup Page by Key
    //
    NVMeIndex = Key - LENOVO_NVME_DYNAMIC_00;
    LEM_DEBUG((DEBUG_VERBOSE,"NVMeIndex = %x \n" , NVMeIndex));
    
    Status = sLEMDiskRelated2Portocol->GetNvmeSecurityProtocol(NVMeIndex, &NVMeSecurityProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = sLEMDiskRelated2Portocol->GetNvmeIdentifyData(NVMeIndex, &IdentifyData);
    if(EFI_ERROR(Status)) return;
    
    Status = NVMeSecurityProtocol->ReturnSecurityStatus(NVMeSecurityProtocol, &SecurityConfig);
    if(EFI_ERROR(Status)) return;
    Status = NVMeSecurityProtocol->ReturnIdePasswordFlags(NVMeSecurityProtocol, &IdePasswordFlags);
    if(EFI_ERROR(Status)) return;
    
    Status = pRS->GetVariable(L"TseEsaSwitch",
                &SetupGuid,
                NULL,
                &TseEsaSwitchSize, &SeupUIMode);
    LEM_DEBUG((DEBUG_INFO,"GetVariable TseEsaSwitch Status = %r \n ",Status));
    if(EFI_ERROR(Status)) return;
    
    
    //Status = sLEMDiskRelated2Portocol->GetNvmeSecReceiveBuffer(NVMeIndex, &SecReceiveBuffer);
    //if(EFI_ERROR(Status)) return;
    
    //Hdd_Password_Rev_92 = IdentifyData.Master_Password_Rev_92 & 0x0003;
    //Hdd_Password_Rev_92 = (UINT8)(((SecReceiveBuffer->MasterPwdIdentifier>>8) | \
    //    (SecReceiveBuffer->MasterPwdIdentifier<<8)) & 0x0003);
    //if(IdePasswordFlags & 0x00010000){
    //    Hdd_Password_Rev_92 = Rev92_USER_MASTER;
    //}else if(IdePasswordFlags & 0x00020000){
    //    Hdd_Password_Rev_92 = Rev92_USER;
    //}
    
    LEM_DEBUG((DEBUG_INFO," IdePasswordFlags = %x " , IdePasswordFlags ));
    if(IdePasswordFlags & 0x00020000 || IdePasswordFlags & 0x00001000){
        Hdd_Password_Rev_92 = Rev92_USER_ADMIN;
        if (FirstTimeIn == TRUE)
        {
            FirstTimeIn = FALSE ;
            NvmePasswordStatus = NVME_USERADMIN_PASSWORD_EXIST ;
        }
    }else if(IdePasswordFlags & 0x00010000){
        Hdd_Password_Rev_92 = Rev92_ADMIN;
    }
    LEM_DEBUG((DEBUG_VERBOSE,"Hdd_Password_Rev_92 in NvmeSecurity  %x", Hdd_Password_Rev_92));
    
    if(!(SecurityConfig & SECURITY_STATUS_SUPPORTED)) return;// not supported
    
    if(SecurityConfig & SECURITY_STATUS_FROZEN) {//Security Frozen
        RetValue = LemPswSetupMessagebox(HDP_FROZEN_MSGBOX);
        return;
    }
    
    if(!(SecurityConfig & SECURITY_STATUS_ENABLED)) {//not Enabled
        // if do not have any old password
	    RetValue = LemPswSetupMessagebox(SET_NVMEP_ALL_MSGBOX);
        LEM_DEBUG((DEBUG_VERBOSE,"\n No password installed RetValue %x", RetValue));
        if(RetValue==0)
        {
            // set a new admin only
	        Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_ADMIN_NVMEP, SingleNvmePwdString[NVMeIndex], &Text1, &Text2);
            if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL)  && 
                    (Wcslen(Text1)!=0) && IsInputHDPTextSame(Text1,Text2)){
            // if input string OK
                Status = NewNVMePassword(NVMeSecurityProtocol, ADMIN_NVME_HDP, IdentifyData, NULL , Text1);
                if(Text1!=NULL)  pBS->FreePool(Text1);
                if(Text2!=NULL)  pBS->FreePool(Text2);
                if(!EFI_ERROR(Status)){
                    // Update Hdd Status and String
                    RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED); 
                    UpdateHddSecurityState(NVMeIndex, NVMePasswordAdmin);
                }
                else
                    LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
            }
            else
            {
                if(Status != EFI_ABORTED)
                    LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            }
        }
        if(RetValue==1)
        {
            CHAR16  *Text3 = NULL;
            CHAR16  *Text4 = NULL;
            //
            // set a new Admin + User
            //
            RetValue = LemPswSetupMessagebox(SET_NVMEP_ADMIN_MSGBOX); // "First, set ADMIN hdp"
            if(RetValue!=0) 
                return ;
            
            // set a new ADMIN 
            Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_ADMIN_NVMEP, DualNvmeAdminPwdString[NVMeIndex], &Text1, &Text2 );
            if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL)  && 
                    (Wcslen(Text1)!=0) && IsInputHDPTextSame(Text1,Text2)){
                // if input user password string OK
                RetValue = LemPswSetupMessagebox(SET_NVMEP_USER_MSGBOX); // "Then, set USER hdp"
                if(RetValue==0){
                    Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_USER_HDP, DualNvmeUserPwdString[NVMeIndex], &Text3, &Text4 );
                    if(!EFI_ERROR(Status) && (Text3!=NULL) && (Text4!=NULL)  && 
                            (Wcslen(Text3)!=0) && IsInputHDPTextSame(Text3,Text4) ){
                        // if input master password string OK
                        Status = NewNVMePassword(NVMeSecurityProtocol, ADMIN_NVME_HDP, IdentifyData, NULL , Text1);
                        LEM_DEBUG (( DEBUG_VERBOSE , "  NewNVMePassword ADMIN_NVME_HDP = %r \n",Status));
                        if(!EFI_ERROR(Status)){
                            // Update Hdd Status and String
                            UpdateHddSecurityState(NVMeIndex, NVMePasswordAdmin);
                            Status = NewNVMePassword(NVMeSecurityProtocol, USER_NVME_HDP, IdentifyData, Text3 , Text1);
                            LEM_DEBUG (( DEBUG_VERBOSE , "  NewNVMePassword USER_NVME_HDP = %r \n",Status));
                            if(!EFI_ERROR(Status)){
                                // Update Hdd Status and String
                                UpdateHddSecurityState(NVMeIndex, NVMePasswordAdminUser);
                                RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED); 
                            }
                            else
                                LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX); 
                        }
                        else{
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX); 
                        }
                        
                    }
                    else
                    {
                        if(Status != EFI_ABORTED){ // ESC will return EFI_UNSUPPORTED
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX); 
                        }
                        LEM_DEBUG (( DEBUG_VERBOSE , "[LL] ESC or other condition 997\n" )) ;   
                    }
                }
                else
                {
                    LEM_DEBUG (( DEBUG_VERBOSE , "[LL] ESC or other condition 999\n" )) ;
                }
            }
            else
            {
                if(Status != EFI_ABORTED){ // ESC will return EFI_ABORTED
                    LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX); 
                }
                LEM_DEBUG (( DEBUG_VERBOSE , "[LL] ESC or other condition 998\n" )) ;
            }
    
            if(Text1!=NULL)  pBS->FreePool(Text1);
            if(Text2!=NULL)  pBS->FreePool(Text2);
            if(Text3!=NULL)  pBS->FreePool(Text3);
            if(Text4!=NULL)  pBS->FreePool(Text4);
        }
        
        return;
    }
    
    if( (Hdd_Password_Rev_92 == Rev92_USER_ADMIN) || (NvmePasswordStatus == NVME_USERADMIN_PASSWORD_EXIST) ){  
        // BIT17 UserPassword Set Status.
        //if NVMe driver has Admin and User password at the same time.
        RetValue = LemPswSetupMessagebox(CHANGE_ALL_NVMEP_MSGBOX);
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RetValue369 = %x \n",RetValue));
        
        if(RetValue !=0 && RetValue!=1 )
        {
            //ESC pressed condition in Admin/User selected menu 
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 600\n"));
            return;
        }
        
        //Admin or User password type is selected, ask for old admin password to unlock
UserPasswordLoop:         
        if(SeupUIMode == 0)
            Status = LemPswSetupPopupEdit(pControlData, SINGLE_POPUP_EDIT,0, &OldAdminPassword, NULL );
        else 
        {
            if(RetValue == 0)//Admin is selected 
                Status = LemPswSetupPopupEditEx(pControlData, TRIPLE_POPUP_EDIT_SET_ADMIN_NVMEP, &OldAdminPassword, &Text1, &Text2 );
            else //User is selected 
                Status = LemPswSetupPopupEditEx(pControlData, TRIPLE_POPUP_EDIT_SET_USER_HDP, &OldAdminPassword, &Text1, &Text2 );
        }
        
        /*if( EFI_ERROR(Status) || (OldAdminPassword=NULL) )
        {
            if(Status != EFI_UNSUPPORTED){
                LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            }
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 700\n"));
        }*/
        if(!EFI_ERROR(Status) && (OldAdminPassword!=NULL))                
        {
            BOOLEAN   UserIn = FALSE ;
            if (RetValue == 1)//User password selected 
            {
                Status = UnlockNVMePassword(NVMeSecurityProtocol, USER_NVME_HDP, IdentifyData->SerialNumber, OldAdminPassword,NULL );
                if (!EFI_ERROR(Status)) UserIn = TRUE ;
            }
                
            if (RetValue == 0 || EFI_ERROR(Status))
            {
                Status = UnlockNVMePassword(NVMeSecurityProtocol, ADMIN_NVME_HDP, IdentifyData->SerialNumber, NULL, OldAdminPassword);
                if (!EFI_ERROR(Status)) UserIn = FALSE ;
            }
                
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UserIn = %x \n",UserIn));
            
            if( EFI_ERROR(Status) || !Wcslen(OldAdminPassword)){
                // if unlock fail 
                Status = EFI_INVALID_PARAMETER;
                HDPRetryCount++;
                if(HDPRetryCount >= 3){
                    LEMLogPswInvalidError();
                    LemErrorMessageHaltSystem(TRUE);
                }
                else 
                    LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            }
            else  //Handle right case 
            {
                HDPRetryCount = 0;
                if(RetValue == 0) // Admin is selected.
                {
                    // ask for the new NVMe Admin password
                    if (SeupUIMode == 0)
                        Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_ADMIN_NVMEP,0, &Text1, &Text2 );
                    else ;
                    
                    // To change Admin password 
                    //Condition1:  Text1&2  are not NULL 
                    if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL) 
                            && (Wcslen(Text1)!=0)  && IsInputHDPTextSame(Text1,Text2) )
                    {
                        Status = ChangeNVMeAdminPassword(NVMeSecurityProtocol, IdentifyData, OldAdminPassword, Text1);
                        LEM_DEBUG (( DEBUG_VERBOSE , "[kg] ChangeNVMeAdminPassword147 = %r \n",Status));
                        if(!EFI_ERROR(Status))
                        {
                            // Update NVMe Status and String
                            UpdateHddSecurityState(NVMeIndex, NVMePasswordAdminUser);
                            LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                        }
                        else
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                        
                    }
                    //Condition2: Text1&2 are NULL , judge the password whether it is Master Password
                    else if(!EFI_ERROR(Status) && (Wcslen(Text1)==0) && (Wcslen(Text2)==0))
                    {
                        Status = DisableNVMePassword(NVMeSecurityProtocol, ADMIN_NVME_HDP, IdentifyData->SerialNumber, NVMeIndex, OldAdminPassword);
                        if(!EFI_ERROR(Status)){
                            // Update Hdd Status and String
                            UpdateHddSecurityState(NVMeIndex, HDDPasswordDisabled);
                            NvmePasswordStatus = NVME_NONE_PASSWORD_EXIST ;
                            LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                        }
                        else
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                    }
                    else
                    {
                        if(Status != EFI_ABORTED){
                            LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                        }
                        // other error conditon when input a new password
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 780"));
                    }
                }
                if(RetValue == 1) //User password is selected
                {
                    // ask for the new hdd user password
                    if (SeupUIMode == 0)
                        Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_USER_HDP,0, &Text1, &Text2 );
                    else ;
                    
                    if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL) && 
                            (Wcslen(Text1)!=0) && (Wcslen(Text1)==Wcslen(Text2)) && IsInputHDPTextSame(Text1,Text2) )
                    {
                        // input is valid,  need to modify nvme user password
                        Status = NewNVMePassword(NVMeSecurityProtocol, USER_NVME_HDP, IdentifyData, Text1, OldAdminPassword); // todo 
                        LEM_DEBUG (( DEBUG_VERBOSE , "[kg] NewHddPassword USER_NVME_HDP = %r \n",Status));
                        if(!EFI_ERROR(Status))
                        {
                            // Update Hdd Status and String
                            UpdateHddSecurityState(NVMeIndex, NVMePasswordAdminUser);  // keep state Admin+User
                            if ( UserIn == FALSE )
                            {
                                Status = UnlockNVMePassword(NVMeSecurityProtocol, 
                                                            USER_NVME_HDP, 
                                                            IdentifyData->SerialNumber,
                                                            Text1,NULL );
                                LEM_DEBUG (( DEBUG_VERBOSE , "[CHL] Unlock after set new UHDP = %r \n",Status));
                            }
                            LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                        }
                        else
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                        
                    }
                    else if(!EFI_ERROR(Status) && (Wcslen(Text1)==0) && (Wcslen(Text2)==0))
                    {
                        if ( UserIn == TRUE )
                        {
                            LemPswSetupMessagebox(REQ_ADMIN_DISABLE_PSWD_MSGBOX);
                            goto UserPasswordLoop ;
                        }
                        else{
                            Status = DisableNVMePassword(NVMeSecurityProtocol, 
                                    ADMIN_NVME_HDP,
                                    IdentifyData->SerialNumber, 
                                    NVMeIndex, OldAdminPassword);
                            LEM_DEBUG (( DEBUG_VERBOSE , "[kg] DisableNVMePassword USER_NVME_HDP = %r \n",Status));
                        }
          
                        if(!EFI_ERROR(Status)){
                            // Update Hdd Status and String
                            UpdateHddSecurityState(NVMeIndex, HDDPasswordDisabled);
                            //NvmePasswordStatus = NVME_ADMIN_PASSWORD_EXIST ;
                            LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                        }
                        else
                            LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                    }
                    else
                    {
                        // other error conditon when input a new password or ESC
                        if(Status != EFI_ABORTED){
                            LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                        } 
                        LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 501\n"));
                    }
                }
                
                if(Text1!=NULL)  pBS->FreePool(Text1);
                if(Text2!=NULL)  pBS->FreePool(Text2);
            }
        }
        else
        {
            if(Status != EFI_UNSUPPORTED){
                LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            }
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 700\n"));
        }
        
        if(OldAdminPassword!=NULL)  pBS->FreePool(OldAdminPassword);
        return ;
    }
    else
    {
        // Only have admin , here ask for old nvme admin password
        if (SeupUIMode == 0)
            Status = LemPswSetupPopupEdit(pControlData, SINGLE_POPUP_EDIT,0, &OldAdminPassword, NULL );
        else
            Status = LemPswSetupPopupEditEx(pControlData, TRIPLE_POPUP_EDIT_SET_ADMIN_NVMEP, &OldAdminPassword, &Text1, &Text2 );
        
        LEM_DEBUG (( DEBUG_VERBOSE , "[kg] ask for old nvme admin password 2,Status %r, len %x \n",Status, Wcslen(OldAdminPassword)));
        if(!EFI_ERROR(Status) && (OldAdminPassword!=NULL))
        {
            Status = UnlockNVMePassword(NVMeSecurityProtocol, ADMIN_NVME_HDP, IdentifyData->SerialNumber, NULL, OldAdminPassword);
            LEM_DEBUG (( DEBUG_VERBOSE , "[kg] UnlockNVMePassword ADMIN_NVME_HDP = %r \n",Status));
            if(EFI_ERROR(Status) || !Wcslen(OldAdminPassword)){
                Status = EFI_INVALID_PARAMETER;
                HDPRetryCount++;
                if(HDPRetryCount>=3){
                    LEMLogPswInvalidError();
                    LemErrorMessageHaltSystem(TRUE);
                }
                // if unlock fail
                LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
                return ;
            }
            
            HDPRetryCount = 0;   
            // ask for the new Admin password
            if (SeupUIMode == 0)
                Status = LemPswSetupPopupEdit(pControlData, DUAL_POPUP_EDIT_SET_ADMIN_NVMEP,0, &Text1, &Text2 );
            else ;
            
            if(!EFI_ERROR(Status) && (Text1!=NULL) && (Text2!=NULL) && (Wcslen(Text1)!=0) && IsInputHDPTextSame(Text1,Text2) )
            {
                // input is valid,  need to modify nvme admin password
                Status = ChangeNVMeAdminPassword(NVMeSecurityProtocol, IdentifyData, OldAdminPassword, Text1);
                LEM_DEBUG (( DEBUG_VERBOSE , "[kg] ChangeNVMeAdminPassword = %r \n",Status));
                if(!EFI_ERROR(Status))
                {
                    // Update HDD Status and String
                    UpdateHddSecurityState(NVMeIndex, NVMePasswordAdmin);
                    LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                }
                else
                    LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
                
            }
            else if(!EFI_ERROR(Status) && (Wcslen(Text1)==0) && (Wcslen(Text2)==0))
            {
                //if((SystemAccessValue != NULL) && (SystemAccessValue->Access == SYSTEM_PASSWORD_USER)){
                //    LemPswSetupMessagebox(UHDP_CLEAR_BYPOP_MSGBOX);
                //    return;
                //}
                //LEM_FL_D20150522_EIP218722 -End
                // if input is NULL string , need to disable nvme admin password
                Status = DisableNVMePassword(NVMeSecurityProtocol, ADMIN_NVME_HDP, IdentifyData->SerialNumber, NVMeIndex, OldAdminPassword);
                LEM_DEBUG (( DEBUG_VERBOSE , "[LL] DisableNVMePassword ADMIN_NVME_HDP = %r \n",Status));
                if(!EFI_ERROR(Status)){
                    // Update Hdd Status and String
                    UpdateHddSecurityState(NVMeIndex, HDDPasswordDisabled);
                    RetValue = LemPswSetupMessagebox(CHANGES_HAVE_BEEN_SAVED);
                }
                else
                    LemPswSetupMessagebox(HDP_SET_PASSWORD_FAIL_MSGBOX);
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
            if(Status != EFI_UNSUPPORTED){
                LemPswSetupMessagebox(HDP_CHECKEC_FAIL_MSGBOX);
            } 
            LEM_DEBUG (( DEBUG_VERBOSE, "[LL] ESC 499\n"));   
        }
        if(OldAdminPassword!=NULL)  pBS->FreePool(OldAdminPassword);
        return;
    }
}
//EIP577869 update OpalPasswordSupport minimum patch <<*
 
/**
    Procedure:  NVMeSecurityFormCallback
    Description:  call back function to in NVMe security setup.
    
    @param[in] VOID *pControlData 
    @param[in] UINT16  Key
    @param[in] UINT8 Flags
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS NVMeSecurityFormCallback(VOID *pControlData,UINT16 Key,UINT8 Flags)
{
    EFI_STATUS  			Status = EFI_SUCCESS;
    EFI_GUID    			gEfiLEMPostFlagProtocolGuid = EFI_LEM_POST_FLAG_PROTOCOL_GUID;      
    LEM_POST_FLAG_PROTOCOL  		*PostFlagProtocol = NULL;
    UINT64      			    HandleAddr = 0;  
    
    if( Key < LENOVO_NVME_DYNAMIC_00 || Key >= (LENOVO_NVME_DYNAMIC_00 + MAX_PCIE_SOLT_NUMBER) ) return EFI_NOT_FOUND;
    
    if(PostFlagProtocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid,NULL, &PostFlagProtocol);
        LEM_DEBUG (( DEBUG_VERBOSE , "  gEfiLEMPostFlagProtocolGuid = %r \n",Status));
        if(EFI_ERROR(Status)|| (PostFlagProtocol==NULL)) return Status;
    }
    
    if(gSetupHiiHandle==NULL ){
        //POST_FLAG_READ_MARCO(PostFlagProtocol, SetupHiiHandle, sizeof(EFI_HII_HANDLE),&gSetupHiiHandle);
        POST_FLAG_READ_MARCO(PostFlagProtocol, SetupHiiHandle, sizeof(UINT64),&HandleAddr);
        gSetupHiiHandle = (EFI_HII_HANDLE)HandleAddr;
    }
    
    if(sLEMDiskRelated2Portocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMDiskRelated2ProtocolGuid, NULL, &sLEMDiskRelated2Portocol);
        if(EFI_ERROR(Status)) return Status;
    }
    if(sLEMSataPortOverride2Protocol == NULL){
        Status = pBS->LocateProtocol(&gEfiLEMSataPortOverride2ProtocolGuid, NULL, &sLEMSataPortOverride2Protocol);
        if(EFI_ERROR(Status)) return Status;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]gSetupHiiHandle = %x\n", (UINTN)gSetupHiiHandle));  
    if(PasswordEncodeProtocol == NULL)
    {
        Status = pBS->LocateProtocol(&gEfiLenovoPasswordEncodeProtocolGuid, NULL, (VOID **)&PasswordEncodeProtocol); 
        if(EFI_ERROR(Status))  return Status; 
    }
    NVMeSecurityCallBackHandle(pControlData,Key);
    return EFI_SUCCESS;
}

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
