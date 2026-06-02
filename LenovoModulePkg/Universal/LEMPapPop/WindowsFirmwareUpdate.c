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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <HOB.h>
#include "AmiHobs.h"
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Library\HobLib.h>
#include <GenericVar.h>
#include <Guid/CapsuleVendor.h>
#include <Library\OEMEMLib.h>
#if defined(LnvBeepLib_SUPPORT) && (LnvBeepLib_SUPPORT == 1)
#include <Library\LnvBeepLib.h>
#endif
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <Protocol\LEMSataPortOverrideProtocol.h>
#include <Protocol\LEMFingerPrintProtocol.h>
#include <Protocol\LEMErrorMessage.h>
#include <Setup.h>
#include <LenovoPkg\Include\LEMRomIDFFS.h>
#include <Protocol\LEMRomLayoutProtocol.h>
#include <LEMTseEsa.h>
#include <Protocol\CollectBootInfoProtocol.h>
#include "PostUnlockPasswordLcl.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

void DrawWindow( UINTN Left, UINTN Top, UINTN Width, UINTN Height, UINT8 Attrib, BOOLEAN Border, BOOLEAN Shadow );
void ClearScreen( UINT8 Attrib );
void DrawStringWithAttribute( UINTN Col, UINTN Row, CHAR16 *String, UINT8 Attrib );
void FlushLines( UINTN Top, UINTN Bottom );
void DoRealFlushLines();
void SetDesiredTextMode();
BOOLEAN BootNextIsLinuxFwupdater();
void DestroyLinuxFwupdaterOption();
EFI_STATUS BootGetBootOptions(VOID);

//extern EFI_GUID gAmiTseUserPasswordValidGuid;
extern EFI_GUID gAmiTseAdminPasswordValidGuid;
extern UINTN gMaxRows;
extern UINTN gMaxCols;
extern EFI_GUID     gAmiGlobalVariableGuid;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

#define FLASH_DEVICE_BASE_ADDRESS       (0xFFFFFFFF-FLASH_SIZE+1) 
//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    IsBiosCapsuleUpdate
    
    @param 
    
    @retval BOOLEAN
    
**/
static
BOOLEAN
IsBiosCapsuleUpdate()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    RECOVERY_IMAGE_HOB          *RecoveryHob = NULL;
    
    
    RecoveryHob = GetFirstGuidHob(&gAmiRecoveryImageHobGuid);
    if(RecoveryHob == NULL) return FALSE;
    
    if((RecoveryHob->Status == EFI_SUCCESS) && (RecoveryHob->Address != 0))
    {
        return TRUE;
    }
    
    return FALSE;
}

/**
    CheckWFUFlag
    
    @param 
    
    @retval BOOLEAN
    
**/
static
BOOLEAN CheckWFUFlag()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
#if SUPPORT_ESRT
    UINTN           VariableSize = 0;
    UINT8           WFUFlag = 0;
    extern EFI_GUID gAmiGlobalVariableGuid;
    
    
    //easy to DEBUG
#if defined LEM_DEBUG_ENABLE && LEM_DEBUG_ENABLE
    if( !IsBiosCapsuleUpdate() )
        return FALSE ;
    else
        return TRUE;
#endif
    
    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable( L"WinFWUpdate",
                      &gAmiGlobalVariableGuid,
                      NULL,
                      &VariableSize,
                      &WFUFlag );
    if ( (!EFI_ERROR(Status)) && (WFUFlag == 1) && IsBiosCapsuleUpdate() ) return TRUE;
#endif
    
    return FALSE;
}

/**
    GetRecoveryImage
        get the base address of recovery image
        
    @param IN EFI_HANDLE ImageHandle,
    @param IN EFI_SYSTEM_TABLE *SystemTable
    
    @retval RECOVERY_IMAGE_HOB*
    
**/
static
RECOVERY_IMAGE_HOB*
GetRecoveryImage(
    IN EFI_HANDLE ImageHandle, 
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS              Status;
    RECOVERY_IMAGE_HOB      *RecoveryHob = NULL;
    EFI_GUID                RecoveryHobGuid = AMI_RECOVERY_IMAGE_HOB_GUID;
    
    
    RecoveryHob = GetEfiConfigurationTable(SystemTable, &gEfiHobListGuid);
    
    if (RecoveryHob!=NULL)
    {
        // there should only be one Recovery HOB installed 
        // so only look for the first one
        Status = FindNextHobByGuid(&RecoveryHobGuid, &RecoveryHob);
    }
    
    if(RecoveryHob->Status != EFI_SUCCESS) return NULL;
    
    return  RecoveryHob;  //May be NULL
}

/**
    WFU Check RomID
    
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
WFUCheckRomID()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    RECOVERY_IMAGE_HOB          *RecoveryHob = NULL; 
    UINT8*      RamAddress = NULL;
    LEM_ROM_LAYOUT_PROTOCOL     *gLemRomLayoutProtocol = NULL;
    UINTN       DateAddress = 0;
    UINTN       DateSize = 0;
    UINTN       RamBaseAddres =0;
    EFI_GUID    gLEMRomIdFFSGuid = LEM_ROMID_FFS_GUID;
    //CHAR8       *strProjectId = CONVERT_TO_STRING(LENOVO_BIOS_Version);//FWKT13A
    CHAR8       *pOEMRomID = CONVERT_TO_STRING(OEM_ROM_ID_MAJOR);
    UINTN       Size = Strlen(CONVERT_TO_STRING(OEM_ROM_ID_MAJOR));
    UINTN                       MaxRomAreaNum,i;
    EFI_PHYSICAL_ADDRESS        Address;
    //EFI_GUID    gLemRomLayoutProtocolGuid = LEM_ROM_LAYOUT_PROTOCOL_GUID;
    
    RecoveryHob = GetRecoveryImage(NULL, pST);
    LEM_DEBUG (( DEBUG_VERBOSE , "  RecoveryHob:%x \n",RecoveryHob));
    if(RecoveryHob == NULL)
    {
        return EFI_NOT_FOUND;
    }
    
    RamAddress = (UINT8*)RecoveryHob->Address;
    RamBaseAddres = ((UINTN)RamAddress+(FV_MAIN_BASE - FLASH_DEVICE_BASE_ADDRESS));
    
    Status = GetFFSDataAddress(gLEMRomIdFFSGuid, (UINTN)RamBaseAddres, &DateAddress, &DateSize);
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetFFSDataAddress: %r \n",Status));
    if(!EFI_ERROR(Status)) return Status;
    
    Status = pBS->LocateProtocol (&gLemRomLayoutProtocolGuid, NULL, &gLemRomLayoutProtocol);
    if(EFI_ERROR(Status)) return Status;
    
    Status = gLemRomLayoutProtocol->LemGetMaximumRomAreaNumber(&MaxRomAreaNum);
    if(EFI_ERROR(Status)) return Status;
    
    for(i=0; i<MaxRomAreaNum; i++)
    {
        Status = gLemRomLayoutProtocol->LemGetRomAreaAddressByIndex(i, &Address);
        if(EFI_ERROR(Status)) continue;
        
        Status = GetFFSDataAddress(gLEMRomIdFFSGuid, (UINTN)Address, &DateAddress, &DateSize);
        LEM_DEBUG (( DEBUG_VERBOSE , "  GetFFSDataAddress222: %r \n",Status));
        if(!EFI_ERROR(Status)) break;
    }
    
    if(MemCmp((CHAR8*)DateAddress, (CHAR8*)pOEMRomID, Size)){
        return EFI_INCOMPATIBLE_VERSION;
    }else{
        LEM_DEBUG (( DEBUG_VERBOSE , "  ROM ID Matched Successes!!! \n"));
        return EFI_SUCCESS;
    }
}

/**
    WFUErrorMessageHaltSystem
        This function will halt system and show error box
    
    @param IN  BOOLEAN UnderSetup
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
WFUErrorMessageHaltSystem(
    IN  BOOLEAN UnderSetup
)
{
    UINTN   CurrXPos, CurrYPos;
    UINTN   DlogWidth = 32;
    UINTN   DlogHeight = 3;
    UINT8   ColorAttrib;
    //CHAR16  *Str1 = L" Setup Warning\n\rWindows UEFI Firmware update will be disabled,since\n\r there is wrong BIOS package";
    CHAR16  *Str1 = L"ROM ID Error... System Halted";
    
    
    CurrXPos = (gMaxCols - DlogWidth) / 2;
    CurrYPos = (gMaxRows - DlogHeight) / 2;
    ColorAttrib = (EFI_WHITE << 4) | EFI_RED;
    pST->ConOut->SetAttribute( pST->ConOut, ColorAttrib );

    if(!UnderSetup) //Keep current background under setup..
        ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
    
    DrawWindow( CurrXPos, CurrYPos, DlogWidth, DlogHeight, ColorAttrib, TRUE, TRUE );
    
    DrawStringWithAttribute( CurrXPos+1, CurrYPos+1, Str1, ColorAttrib );
    FlushLines( CurrYPos, CurrYPos+DlogHeight );
    DoRealFlushLines();
    
    LemBeep(NULL,1,2,50000);
    pBS->RaiseTPL( TPL_HIGH_LEVEL );
    // Halt here !!!
    for(;1;);
    
    return EFI_SUCCESS;
}

/**
    SetWFUPAPErrorFlag
        
    @param 
    
    @retval VOID
    
**/
static
VOID SetWFUPAPErrorFlag()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       WFUPAPErrorFlag = 1;
    
    Status = pRS->SetVariable( L"WFUPAPError",
                      &gAmiGlobalVariableGuid,
                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                      sizeof(UINT8),
                      &WFUPAPErrorFlag );
    
    return;
}

/**
    CheckLVFSBootOption
        
    @param 
    
    @retval VOID
    
**/
VOID CheckLVFSBootOption()
{
    EFI_STATUS    Status;
    EFI_GUID EfiVariableGuid = EFI_GLOBAL_VARIABLE;
    UINT16 BootNext = 0xffff;
    UINT16 BootNextLenovo = 0xffff;
    UINTN Size;
            
    BootGetBootOptions();
    
    Size = sizeof(BootNextLenovo);
    Status = pRS->GetVariable( L"BootNextLenovo", &gLenovoGlobalVariableGuid, NULL, &Size, &BootNextLenovo);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Get 'BootNextLenovo' %r \n" , Status )) ;
    if(!EFI_ERROR(Status) && BootNextLenovo != 0xffff )
    {
        Size = 0;
        Status = pRS->SetVariable( L"BootNextLenovo",
                &gLenovoGlobalVariableGuid,
                EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                Size, NULL );
        
        if(BootNextIsLinuxFwupdater(BootNextLenovo))
        {
            DestroyLinuxFwupdaterOption();
                    
            {
                COLLECT_BOOT_INFO_PROTOCOL *gCollectBootInfoProtocol = NULL;
                        
                Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
                if(EFI_ERROR(Status)) return;
                    
                Status = gCollectBootInfoProtocol->DeletBootInfoByBootOption(BootNext);
                        
            }
        }
    }
    
    Size = sizeof(BootNext);
    Status = pRS->GetVariable(L"BootNext", &EfiVariableGuid, NULL, &Size, &BootNext);
    LEM_DEBUG (( DEBUG_VERBOSE , "  Get 'BootNext' %r \n" , Status )) ;
    if(!EFI_ERROR(Status) && BootNext != 0xffff)
    {
        if(BootNextIsLinuxFwupdater(BootNext))
        {
            Size = sizeof(BootNext);
            Status = pRS->SetVariable( L"BootNextLenovo",
                                      &gLenovoGlobalVariableGuid,
                                      EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                                      Size, &BootNext );
            }
    }
    
    return;
}

/**
    Require PAP When Windows Firmware Update

    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
RequirePapWhenWindowsFirmwareUpdate()
{
    EFI_STATUS    Status;
    UINTN         VarSize = 0;
    SETUP_DATA    SetupData;
    UINTN         VariableSize = 0;
    EFI_GUID      gSetupGuid = SETUP_GUID;
    UINT32        Attribute,Attributes;
    EFI_GUID      gEfiCapsuleVendorGuid = EFI_CAPSULE_VENDOR_GUID;
    
    if( !CheckWFUFlag() ) goto exit;
    
    Status = WFUCheckRomID();
    if(EFI_ERROR(Status))
    {
        VariableSize = sizeof(SETUP_DATA);
        Status = pRS->GetVariable ( L"Setup", &gSetupGuid, &Attribute, &VariableSize, &SetupData );
        if(!EFI_ERROR(Status))
        {
#if defined Lenovo_Setup_SUPPORT && Lenovo_Setup_SUPPORT
            //Disabled WindowsUEFIFirmwareUpdate
            SetupData.WindowsUEFIFirmwareUpdate = 0;
#endif
            Status = pRS->SetVariable ( L"Setup", &gSetupGuid, Attribute, VariableSize, &SetupData );
        }
        
        SetWFUPAPErrorFlag();
        //Clear EFI_CAPSULE_VARIABLE_NAME in case of being involved in capsule reset dead loop.
        if(pRS->GetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, &Attributes, &VarSize, NULL) ==EFI_BUFFER_TOO_SMALL){
            pRS->SetVariable(L"CapsuleUpdateData", &gEfiCapsuleVendorGuid, Attributes,0,NULL);
        }
        
        SetDesiredTextMode();
        pST->ConOut->EnableCursor( pST->ConOut, FALSE ); 
        WFUErrorMessageHaltSystem(FALSE);
    }
    
    //Get Setup Variable
    VariableSize = sizeof(SETUP_DATA);
    Status = pRS->GetVariable( L"Setup",
                      &gSetupGuid,
                      NULL,
                      &VariableSize,
                      &SetupData );
    if( !EFI_ERROR(Status) )
    {
        //"Yes"
        if( SetupData.Flashing_Check_PAP_Enable ) return TRUE;
    }
    
exit:
    return FALSE;   //default
}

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
