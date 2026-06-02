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
// $Header:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecSetup.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\LEMHddSecurity\HDDSecuritySetup\HddSecSetup.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: HddSecSetup.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
//#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <SetupStrDefs.h>
#include <Protocol/HiiString.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include <Protocol/LEMDiskRelatedProtocol.h>
#include <LEMHddSecurity.h>
#include <GenericVar.h>

///
/// This specify the length of buffer which HII get the string and place it to.
/// The buffer use stack space, so you should care that and define a suitable value,
/// no too lager, no too small
///
#define HDD_STRING_LENGTH 256

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_GUID  guidSetup = SETUP_GUID;
//LEM_D20140616_CZ_SetupLayoutUpdate Start
static EFI_HII_STRING_PROTOCOL   *gHiiString=NULL;
//LEM_D20140616_CZ_SetupLayoutUpdate End

//NVMe Password >>
#if LEMNvmeSecurity_SUPPORT
EFI_STATUS 
InitNvmeSecuritySetupStrings(EFI_HII_HANDLE HiiHandle, 
					UINT16 Class, 
					UINT16 SubClass, 
					UINT16 Key
					);
#endif
//NVMe Password <<

#if defined HardDiskDynamicSetup_SUPPORT && HardDiskDynamicSetup_SUPPORT
VOID
UpdateHdpDynamicSetupGaryOutSuppressVar (
        IN EFI_EVENT Event,
        IN VOID *Context
);
#endif

#if defined LEMNVMeDynamicSetup_SUPPORT && LEMNVMeDynamicSetup_SUPPORT
VOID
UpdateLEMNVMeHdpDynamicSetupGaryOutSuppressVar (
        IN EFI_EVENT Event,
        IN VOID *Context
);
#endif

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
    Procedure:  GetHiiString
    Description: This function Reads a String from HII
        
    @param[in] EFI_HII_HANDLE   HiiHandle - Efi Hii Handle
    @param[in] STRING_REF       Token     - String Token
    @param[in][OUT] UINTN       *pDataSize - Length of the StringBuffer
    @param[in][out]EFI_STRING   *ppData - The buffer to receive the characters in the string.
    
    @retval    EFI_STATUS - Depending on result
    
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
    Description: Get Token String.
        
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
    Description: This function Reads a String from HII
        
    @param[in] EFI_HII_HANDLE   HiiHandle  - Efi Hii Handle
    @param[in] STRING_REF       Token      - String Token
    @param[in][out] UINTN       *pDataSize - Length of the StringBuffer
    @param[in][out] EFI_STRING  *ppData    - The buffer to receive the characters in the string.
   
    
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

//LEM_D20140616_CZ_SetupLayoutUpdate Start
//VOID 
//InitHddSecSetupStrings (
//    EFI_HII_HANDLE      HiiHandle, 
//    UINT16              Class
//)
static EFI_GUID              gEfiLEMSataPortOverrideProtocolGuid = EFI_LEM_SATAPORT_OVERRIDE_PROTOCOL_GUID;    
static EFI_GUID              gEfiLEMDiskRelatedProtocolGuid = EFI_LEM_DISK_RELATED_PROTOCOL_GUID;    
static LEM_SATA_PORT_OVERRIDE_PROTOCOL  *LemHddPortOverrideProtocol = NULL;
static LEM_DISK_RELATED_PROTOCOL        *LemDiskRelatedPortocol = NULL;

/**
  Initialize HDD setup string, so you can see multiple language.
  The routine will be invoked when enter HDD security page.

  Use String in the loop, and not initialize it in every cycle,
  if it will import potential issue? the HiiGetString will save the string from
  the offset 0 of the buffer, i think it will not occur the potential issue.

  @param HiiHandle Current page handle.
  @param Class     Current page class.
  @param SubClass  Current page subclass
  @param Key       Current page key, it is critical

  @return EFI_STATUS Always return success, @todo if need support other status?
**/
EFI_STATUS
InitHddSecSetupStrings (
    EFI_HII_HANDLE  HiiHandle ,
    UINT16          Class ,
    UINT16          SubClass ,
    UINT16          Key
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    UINTN                       StringSize          = 0 ;
    UINT8                       HddIndex            = 0 ,
                                PrintedPortNum      = 0 ,
                                ActualPortNum       = 0 ,
                                TotalPortNums       = 0 ,
                                Hdd_Password_Rev_92 = 0 ;
    STRING_REF                  DisableStrID    = 0 ,
                                UserStrID       = 0 ,
                                UserMasterStrID = 0 ,
                                HddSetupStrID   = 0 ;
    CHAR16                      String[HDD_STRING_LENGTH] ;
    EFI_GUID                    SetupGuid = SETUP_GUID ;
    LEM_HDD_SECURITY_CONFIG     SecurityConfig ;
    IDENTIFY_DATA               IdentifyData ;
    LEM_HDD_SECURITY_CONFIG_ALL gLemHddSecurityConfig ;
    EFI_GUID                    gLEMHddSecurityConfigVariableGuid =
                                LEM_HDD_SECURITY_CONFIG_VAR_GUID ;

    if ( Class != SECURITY_FORM_SET_CLASS ) return EFI_SUCCESS ;

#if defined HardDiskDynamicSetup_SUPPORT && HardDiskDynamicSetup_SUPPORT
    UpdateHdpDynamicSetupGaryOutSuppressVar ( NULL , NULL ) ;
#endif
#if defined LEMNVMeDynamicSetup_SUPPORT && LEMNVMeDynamicSetup_SUPPORT
    UpdateLEMNVMeHdpDynamicSetupGaryOutSuppressVar ( NULL , NULL ) ;
#endif

    if ( LemHddPortOverrideProtocol == NULL )
    {
        Status = pBS->LocateProtocol ( &gEfiLEMSataPortOverrideProtocolGuid ,
                                NULL , &LemHddPortOverrideProtocol ) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LHS] Locate SataProtOverride %r\n" , Status )) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN , "Warning: [LHS] No HDD detect, jump to check NVME\n" )) ;
            goto NVMe_Exit ;
        }
    }

    if ( LemDiskRelatedPortocol == NULL )
    {
        /// \todo DiskRelated is not good name, need rename it
        Status = pBS->LocateProtocol( &gEfiLEMDiskRelatedProtocolGuid ,
                                NULL , &LemDiskRelatedPortocol ) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LHS] Locate DiskRelated %r\n" , Status )) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN , "Waring: [LHS] No DiskRelated protocol, clear all HDD and jump to check NVME\n" )) ;
            for ( HddIndex=0 ; HddIndex < SETUP_MAX_HDD_NUMBER ; HddIndex++ )
                gLemHddSecurityConfig.Present[HddIndex] = 0;
            Status = pRS->SetVariable ( LEMHddSecurityConfigVarName ,
                                        &gLEMHddSecurityConfigVariableGuid ,
                                        EFI_VARIABLE_BOOTSERVICE_ACCESS ,
                                        sizeof(LEM_HDD_SECURITY_CONFIG_ALL) ,
                                        &gLemHddSecurityConfig
                                        ) ;
            goto NVMe_Exit ;
        }
    }

    //
    //Get the total port numbers,SecurityConfig,IdentifyData
    //
    Status = LemHddPortOverrideProtocol->ReadSataPortNums ( &TotalPortNums ) ;
    if ( EFI_ERROR(Status) )
    {
        LEM_DEBUG (( DEBUG_WARN , "Warning: [LHS] Execute HddPortOverride instance %r, jump to check NVME\n" , Status )) ;
        goto NVMe_Exit ;
    }
    if(TotalPortNums > SETUP_MAX_HDD_NUMBER) {
        LEM_DEBUG (( DEBUG_WARN , "Warning: Detect %d ports and exceed the max supported port %d, jump to check NVME\n" ,
                TotalPortNums , SETUP_MAX_HDD_NUMBER )) ;
        goto NVMe_Exit ;
    }

    for( HddIndex = 0 ; HddIndex < TotalPortNums ; HddIndex++ )
    {
        Status = LemHddPortOverrideProtocol->ReadSataPortNumByIndex ( 0 ,
                    HddIndex , &PrintedPortNum , &ActualPortNum ) ;
        if ( EFI_ERROR(Status) ) continue ;

        Status = LemDiskRelatedPortocol->GetLemHddSecurityConfig (
                    PrintedPortNum , &SecurityConfig , TRUE ) ;
        if ( EFI_ERROR(Status) ) continue ;

        if ( PrintedPortNum > SETUP_MAX_HDD_NUMBER-1 )
        {
            LEM_DEBUG (( DEBUG_WARN , "Warning: [LHS] Invalid port number, it larger max HDD number, check next HDD\n" )) ;
            continue ;
        }

        LEM_DEBUG (( DEBUG_VERBOSE, "\n[LHS]HddIndex[%x]: Present=%x, Supported=%x, Enabled=%x, PrintedPortNum=%x\n" ,
                HddIndex , SecurityConfig.Present , SecurityConfig.Supported ,
                SecurityConfig.Enabled , PrintedPortNum )) ;

        if ( !SecurityConfig.Present ) continue;
        if ( !SecurityConfig.Supported ) continue;

        Status = LemDiskRelatedPortocol->GetLemDiskIdentifyData (
                    PrintedPortNum , &IdentifyData ) ;
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_WARN , "Warning: [LHS] Can't get IdentifyData, maybe you need delete, please double check and i will skip the device temporarily\n" )) ;
            continue ;
        }
        Hdd_Password_Rev_92 = IdentifyData.Master_Password_Rev_92 & 0x0003 ;

        switch ( PrintedPortNum )
        {
        case 0 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT0) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_0_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_0_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_0_MASTER_PW) ;
            break ;
        case 1 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT1) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_1_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_1_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_1_MASTER_PW) ;
            break ;
        case 2 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT2) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_2_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_2_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_2_MASTER_PW) ;
            break ;
        case 3 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT3) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_3_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_3_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_3_MASTER_PW) ;
            break ;
        case 4 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT4) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_4_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_4_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_4_MASTER_PW) ;
            break ;
        case 5 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT5) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_5_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_5_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_5_MASTER_PW) ;
            break ;
        case 6 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT6) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_6_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_6_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_6_MASTER_PW) ;
            break ;
        case 7 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT7) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_7_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_7_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_7_MASTER_PW) ;
            break ;
        case 8 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT8) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_8_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_8_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_8_MASTER_PW) ;
            break ;
        case 9 :
            HddSetupStrID   = STRING_TOKEN(STR_HDDSEC_SATA_PORT9) ;
            DisableStrID    = STRING_TOKEN(STR_SATA_PORT_9_DISABLE_PW) ;
            UserStrID       = STRING_TOKEN(STR_SATA_PORT_9_USER_PW) ;
            UserMasterStrID = STRING_TOKEN(STR_SATA_PORT_9_MASTER_PW) ;
            break ;
        default :
            break ;
        }
        StringSize = HDD_STRING_LENGTH ; // always initialize the string size to avoid too small
        if ( !SecurityConfig.Enabled )
        {
            Status = HiiLibGetString ( HiiHandle , DisableStrID , &StringSize , String ) ;
        }
        else
        {
            if ( Hdd_Password_Rev_92 == Rev92_USER_MASTER &&
                    SecurityConfig.MasterPasswordStatus )
            { // HDD have USER+MASTER
                Status = HiiLibGetString ( HiiHandle , UserMasterStrID , &StringSize , String ) ;
            }
            else
            {
                Status = HiiLibGetString ( HiiHandle , UserStrID , &StringSize , String ) ;
            }
        }
        if ( EFI_ERROR(Status) )
        {
            LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Get HDD String %r, skip set current device language\n" , Status )) ;
            continue ;
        }
        Status = HiiLibSetString ( HiiHandle , HddSetupStrID , String ) ;
        LEM_DEBUG (( DEBUG_VERBOSE , "[LHS] Set HDD String %r\n" )) ;
        if ( EFI_ERROR(Status) )
            LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Set Nvme string have failed, please debug it to figure out what happened\n" )) ;
    }

NVMe_Exit :
#if LEMNvmeSecurity_SUPPORT
    InitNvmeSecuritySetupStrings ( HiiHandle , Class , SubClass , Key ) ;
#endif    
    return EFI_SUCCESS ;
}

#if defined HdpEraseUnit_SUPPORT && HdpEraseUnit_SUPPORT
EFI_STATUS InitHddEraseSecSetupVar(EFI_HII_HANDLE HiiHandle, UINT16 Class, UINT16 SubClass, UINT16 Key)
{
    if(Class != SECURITY_FORM_SET_CLASS) return EFI_SUCCESS;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LL]InitHddEraseSecSetupVar\n"));  
    
#if defined HardDiskDynamicSetup_SUPPORT && HardDiskDynamicSetup_SUPPORT
    UpdateHdpDynamicSetupGaryOutSuppressVar(NULL, NULL);
#endif
    
#if defined LEMNVMeDynamicSetup_SUPPORT && LEMNVMeDynamicSetup_SUPPORT
    UpdateLEMNVMeHdpDynamicSetupGaryOutSuppressVar(NULL, NULL);
#endif
    
    return EFI_SUCCESS;
}
#endif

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
