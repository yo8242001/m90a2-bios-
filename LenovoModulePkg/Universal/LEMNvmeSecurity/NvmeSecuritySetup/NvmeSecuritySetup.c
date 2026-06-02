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

//**********************************************************************
// $Header: /Alaska/Tools/template.c 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.c $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <NvmeSecuritySetup.c>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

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

#include <Protocol\CollectBootInfoProtocol.h>
#include <CollectBootInfo.h>

#include "GenericVar.h"
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NvmeSecuritySetup\NvmeSecuritySetup.h>
//#include "AmiModulePkg\Nvme/NvmeController.h"
//#include <Protocol/AmiNvmeController.h>
#include <LenovoModulePkg/Universal/LEMNvmeSecurity/NVMePasswordCheck/NVMePasswordCheck.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\NvmeSecuritySetup\NvmeSecuritySetup.h>
#include <LenovoModulePkg\Universal\LEMNvmeSecurity\LEMNVMeDynamicSetup\LEMNVMeDynamicSetup.h>

///
/// This specify the length of buffer which HII get the string and place it to.
/// The buffer use stack space, so you should care that and define a suitable value,
/// no too lager, no too small
///
#define NVME_STRING_LENGTH 256

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
static LEM_SATA_PORT_OVERRIDE2_PROTOCOL     *sLEMSataPortOverride2Protocol = NULL;
static LEM_DISK_RELATED2_PROTOCOL       *sLEMDiskRelated2Portocol = NULL;
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//EFI_GUID  guidSetup = SETUP_GUID;
static EFI_HII_STRING_PROTOCOL   *gHiiString=NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:  GetHiiString
    Description: This function Reads a String from HII
    
    @param[in]EFI_HII_HANDLE   HiiHandle - Efi Hii Handle
    @param[in]STRING_REF       Token     - String Token
    @param[in][out]UINTN        *pDataSize - Length of the StringBuffer
    @param[out]EFI_STRING      *ppData - The buffer to receive the characters in the string.
    
    @retval  EFI_STATUS - Depending on result
    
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

/**
    Procedure:  GetTokenString
    Description:Get Token String.
    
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

//EIP577869 update OpalPasswordSupport minimum patch >>*
/**
  Initialize NVME setup string, so you can see multiple language.
  The routine will be invoked when enter NVME security page.

  Use String in the loop, and not initialize it in every cycle,
  if it will result potential issue? the HiiGetString will save the string from
  the offset 0 of the buffer, i think it will not occur the potential issue.

  @param HiiHandle Current page handle.
  @param Class     Current page class.
  @param SubClass  Current page subclass
  @param Key       Current page key, it is critical

  @return EFI_STATUS Always return success, @todo if need support other status?
**/
EFI_STATUS
InitNvmeSecuritySetupStrings (
    EFI_HII_HANDLE  HiiHandle ,
    UINT16          Class ,
    UINT16          SubClass ,
    UINT16          Key
)
{
    EFI_STATUS                  Status = EFI_SUCCESS ;
    UINT8                       Hdd_Password_Rev_92 = 0 ;
    STRING_REF                  NvmeDisableStrID    = 0 ,
                                NvmeAdminStrID       = 0 ,
                                NvmeAdminUserStrID = 0 ,
                                NvmeSetupStrID      = 0 ;
    CHAR16                      String[NVME_STRING_LENGTH] = {0} ;
    UINT16                      TypeIndex           = 0 ,
                                IndexOffset         = 0 ,
                                TotalPcieNvmeNum    = 0 ;
    UINTN                       StringSize ;
    UINT8                       Slot = 0 ;
    UINT8                       MaxNvmeNum = 0,NVMeNum = 0 ;
    AMI_HDD_SECURITY_PROTOCOL   *NVMeSecurityProtocol = NULL ;
    AMI_HDD_SECURITY_FLAGS      SecurityConfig ;
    AMI_HDD_PASSWORD_FLAGS      IdePasswordFlags ;
    LSPO_PCIE_SLOT_NVME         *PcieNvme = NULL ;

    if ( Class != SECURITY_FORM_SET_CLASS ) return EFI_SUCCESS ;

    LEM_DEBUG (( DEBUG_VERBOSE, "[LHS] InitNvmeSecuritySetupStrings entry \n"));

    if ( sLEMSataPortOverride2Protocol == NULL )
    {
        Status = pBS->LocateProtocol ( &gEfiLEMSataPortOverride2ProtocolGuid ,
                            NULL , &sLEMSataPortOverride2Protocol ) ;
        if ( EFI_ERROR(Status) ) return Status ;
    }
    if ( sLEMDiskRelated2Portocol == NULL )
    {
        Status = pBS->LocateProtocol ( &gEfiLEMDiskRelated2ProtocolGuid ,
                            NULL , &sLEMDiskRelated2Portocol ) ;
        if ( EFI_ERROR(Status) ) return Status ;
    }

    Status = sLEMSataPortOverride2Protocol->ReadMaxNvmeNum (
                        sLEMSataPortOverride2Protocol , &MaxNvmeNum ) ;
    LEM_DEBUG (( DEBUG_INFO , "[LHS] ReadMaxNvmeNum %r MaxNvmeNum %x \n" ,
            Status , MaxNvmeNum )) ;
    if ( !EFI_ERROR(Status) )
    {
        for ( NVMeNum = 0 ;
                NVMeNum<MaxNvmeNum && NVMeNum<MAX_SUPPORTED_NVME_NUMBER ;
                NVMeNum++ )
        {
            Status = sLEMDiskRelated2Portocol->GetNvmeSecurityProtocol (
                        NVMeNum , &NVMeSecurityProtocol ) ;
            LEM_DEBUG (( DEBUG_INFO, "[LHS] NVMeNum %x GetNvmeSecurityProtocol %r \n" ,
                        NVMeNum , Status )) ;
            if ( EFI_ERROR(Status) ) continue ;
            Status = NVMeSecurityProtocol->ReturnSecurityStatus (
                                NVMeSecurityProtocol , &SecurityConfig ) ;
            LEM_DEBUG (( DEBUG_INFO , "[LHS] ReturnSecurityStatus %r SecurityConfig %x \n" ,
                        Status , SecurityConfig )) ;
            if ( EFI_ERROR(Status) ) continue ;
            Status = NVMeSecurityProtocol->ReturnIdePasswordFlags (
                                NVMeSecurityProtocol , &IdePasswordFlags ) ;
            LEM_DEBUG (( DEBUG_INFO, "[LHS] ReturnIdePasswordFlags %r IdePasswordFlags %x \n" ,
                        Status , IdePasswordFlags )) ;
            if ( EFI_ERROR(Status) ) continue ;

            if ( IdePasswordFlags & 0x00020000 || IdePasswordFlags & BIT12 ) //EIP600309 >>*
            {
                Hdd_Password_Rev_92 = Rev92_USER_ADMIN;
            }
            else if( IdePasswordFlags & 0x00010000 )
            {
                Hdd_Password_Rev_92 = Rev92_ADMIN;
            }
            LEM_DEBUG (( DEBUG_INFO , "[LHS] Hdd_Password_Rev_92 %x \n" ,
                        Hdd_Password_Rev_92 )) ;

            Status = sLEMSataPortOverride2Protocol->ReadNvme (
                            sLEMSataPortOverride2Protocol , NVMeNum , &PcieNvme ) ;
            if ( EFI_ERROR(Status) ) continue ;

            Slot = PcieNvme->LspoPcieSlot->Slot ;
            LEM_DEBUG (( DEBUG_INFO , "[LHS] Slot %x \n" , Slot )) ;

            switch ( Slot )
            {
            case 0 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT0) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_0_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_0_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_0_USER_PW) ;
                break ;
            case 1 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT1) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_1_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_1_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_1_USER_PW) ;
                break ;
            case 2 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT2) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_2_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_2_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_2_USER_PW) ;
                break ;
            case 3 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT3) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_3_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_3_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_3_USER_PW) ;
                break ;
            case 4 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT4) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_4_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_4_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_4_USER_PW) ;
                break ;
            case 5 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT5) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_5_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_5_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_5_USER_PW) ;
                break ; 
            case 6 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT6) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_6_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_6_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_6_USER_PW) ;
                break ;
            case 7 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT7) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_7_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_7_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_7_USER_PW) ;
                break ;
            case 8 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT8) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_8_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_8_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_8_USER_PW) ;
                break ;
            case 9 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT9) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_9_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_9_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_9_USER_PW) ;
                break ;
            case 10 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT10) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_10_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_10_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_10_USER_PW) ;
                break ;
            case 11 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT11) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_11_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_11_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_11_USER_PW) ;
                break ;
            case 12 :
                NvmeSetupStrID      = STRING_TOKEN(STR_HDDSEC_NVME_PORT12) ;
                NvmeDisableStrID    = STRING_TOKEN(STR_NVME_PORT_12_DISABLE_PW) ;
                NvmeAdminStrID      = STRING_TOKEN(STR_NVME_PORT_12_ADMIN_PW) ;
                NvmeAdminUserStrID  = STRING_TOKEN(STR_NVME_PORT_12_USER_PW) ;
                break ;
            default :
                LEM_DEBUG (( DEBUG_VERBOSE , "[LHS]Exceed the defined NVME slot number, it is abnormal, need double check it\n" )) ;
                break ;
            }
            StringSize = NVME_STRING_LENGTH ; // always initialize the string size to avoid too small
            if ( !(SecurityConfig & SECURITY_STATUS_ENABLED) )
            {
                Status = HiiLibGetString ( HiiHandle , NvmeDisableStrID , &StringSize , String ) ;
            }
            else 
            {
                if ( (Hdd_Password_Rev_92 == Rev92_USER_ADMIN) &&
                        (BIT17 & IdePasswordFlags || IdePasswordFlags & BIT12) ) //EIP600309 >>*
                           Status = HiiLibGetString ( HiiHandle ,
                                                        NvmeAdminUserStrID ,
                                                        &StringSize ,
                                                        String ) ;
                else
                    Status = HiiLibGetString ( HiiHandle , NvmeAdminStrID ,
                                                &StringSize , String ) ;
            }
            if ( EFI_ERROR(Status) )
            {
                LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Get Nvme String %r, skip set current device language\n" , Status )) ;
                continue ;
            }
            Status = HiiLibSetString ( HiiHandle , NvmeSetupStrID , String ) ;
            LEM_DEBUG (( DEBUG_VERBOSE , "[LHS] Set Nvme String %r\n" , Status )) ;
            if ( EFI_ERROR(Status) )
                LEM_DEBUG (( DEBUG_ERROR , "Error: [LHS] Set Nvme string have failed, please debug it to figure out what happened\n" )) ;
        }
    }
    return EFI_SUCCESS ;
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
