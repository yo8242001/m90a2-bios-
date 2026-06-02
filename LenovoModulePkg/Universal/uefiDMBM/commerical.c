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
// $Header:\LenovoPkg\Universal\uefiDMBM\uefiDMBM.c   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\uefiDMBM\uefiDMBM.c $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: uefiDMBM.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <AMIVfr.h>
#include <Setup.h>
#include <Protocol\SimpleFileSystem.h>
#include <Library\OEMEMLib.h>
#include <GenericVar.h>
#include <UefiDMBMLib.h>
#include <LEMCommonDef.h>
#include "HookInt13Protocol.h"
#include <Include\LEMTseEsa.h>
#if defined Embedded_Uefi_Okr_SUPPORT && Embedded_Uefi_Okr_SUPPORT
#include "EmbeddedUefiOkr\EmbeddedUefiOkrProtocol.h"
#endif


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN gEnterSetup;
extern 
EFI_STATUS LaunchLRSImage(
  IN  EFI_HANDLE  LRSHandle,
  IN  CHAR16      *ImageName
);
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
CHAR16     *efiEDUFileName = EFI_EDU_FILE_NAME;
CHAR16     *efiOKRFileName = EFI_OKR_FILE_NAME; 
//LEM_D20150114_CZ_IntegrateOKR Start
CHAR16   *efilrsbootmgrName = EFI_LRS_BOOTMGR_NAME;
//LEM_D20150114_CZ_IntegrateOKR End
EFI_HANDLE    LrsEDUHandle = NULL;
EFI_HANDLE    LrsOKRHandle = NULL;
//LEM_D20150114_CZ_IntegrateOKR Start
EFI_HANDLE  LrsBootMgrHandle = NULL;
//LEM_D20150114_CZ_IntegrateOKR End
//LEM_D20180206_CZ_Bootlenovobt.efi Start
EFI_HANDLE  LrsRNRHandle = NULL;
CHAR16     *efiRNRName = EFI_LENOVOBT_FILE_NAME;
//LEM_D20180206_CZ_Bootlenovobt.efi End
BOOLEAN     IsDMBMScanned = FALSE;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:  CheckIfLRSLoaderIsPresent
    Description:This routine will get the LRS type, 1-EDU 2-OKR
        
    @param[in]  EFI_HANDLE InHandle ,
    @param [OUT]    UINTN* xLrsType
    
    @retval  
    
**/
EFI_STATUS
CheckIfLRSLoaderIsPresent(
    IN    EFI_HANDLE InHandle ,
    OUT    UINTN* xLrsType
)
{
    EFI_STATUS    Status;
    EFI_HANDLE    Handle;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL    *FileSystem = NULL;
    EFI_FILE_PROTOCOL    *pRootFile=NULL;
    EFI_FILE_PROTOCOL   *pFile=NULL;


    //Initialzie the lrstype
    *xLrsType =0;
    Handle=InHandle;

    Status=pBS->HandleProtocol(Handle,&gEfiSimpleFileSystemProtocolGuid, &FileSystem);
    if (EFI_ERROR (Status)) return    Status;

    Status=FileSystem->OpenVolume(FileSystem,&pRootFile);
    if (EFI_ERROR (Status)) return    Status;
   
#if defined(UEFI_DMBM_EDU_SUPPORT) && (UEFI_DMBM_EDU_SUPPORT==1)     
    Status =pRootFile->Open(pRootFile,&pFile,(CHAR16*)efiEDUFileName,EFI_FILE_MODE_READ,0);
    if (!EFI_ERROR (Status)){
        *xLrsType |= LRS_TYPE_EDU;
    }
    if(pFile) {
        pFile->Close(pFile);     
        pFile = NULL;
    }
    Status =pRootFile->Open(pRootFile,&pFile,(CHAR16*)efiOKRFileName,EFI_FILE_MODE_READ,0);
    if (!EFI_ERROR (Status)) {
         *xLrsType |= LRS_TYPE_OKR;
    }
    if(pFile) {
        pFile->Close(pFile);     
        pFile = NULL;
    }                
#else
    Status =pRootFile->Open(pRootFile,&pFile,(CHAR16*)efiOKRFileName,EFI_FILE_MODE_READ,0);
    if (!EFI_ERROR (Status)) {
         *xLrsType |= LRS_TYPE_OKR;
    }
    if(pFile) {
        pFile->Close(pFile);     
        pFile = NULL;
    }    
#endif
//LEM_D20150114_CZ_IntegrateOKR Start
    Status =pRootFile->Open(pRootFile,&pFile,(CHAR16*)efilrsbootmgrName,EFI_FILE_MODE_READ,0);
    if (!EFI_ERROR (Status)) {
         *xLrsType |= LRS_TYPE_BOOTMGR;
    }
    if(pFile) {
        pFile->Close(pFile);    
        pFile = NULL;
    }
//LEM_D20150114_CZ_IntegrateOKR End
//LEM_D20180206_CZ_Bootlenovobt.efi Start
    Status =pRootFile->Open(pRootFile,&pFile,(CHAR16*)efiRNRName,EFI_FILE_MODE_READ,0);
    if (!EFI_ERROR (Status)) {
        *xLrsType |= LRS_TYPE_RNR;
    }
    if(pFile) {
        pFile->Close(pFile);    
        pFile = NULL;
    }
//LEM_D20180206_CZ_Bootlenovobt.efi End    
    if(pRootFile)pRootFile->Close(pRootFile);

    return    Status;
}

#if defined(UEFI_DMBM_EDU_SUPPORT) && (UEFI_DMBM_EDU_SUPPORT==1)

/**
    Procedure:  GetEDUSetupFlag
    Description:This routine will get the EDUSetupFlag 
        
    @param[in] [OUT] UINT8    *Flag
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS GetEDUSetupFlag(
    IN OUT UINT8    *Flag
)
{
    EFI_STATUS    Status;
    UINT8        EDUSetupFlag;
    UINT32      Attributes;
    UINTN        VariableSize;

    VariableSize = sizeof(UINT8);
    Status = pRS->GetVariable(L"EDUSetup",
            &gLenovoDmVariableGuid,
            &Attributes,
            &VariableSize,
            &EDUSetupFlag
            );
    *Flag = EDUSetupFlag;
    return Status;
}

/**
    Procedure:  SetEDUSupportVAR
    Description:the variable will be used in security.vfr
        
    @param[in] UINT8 Data
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
SetEDUSupportVAR(
  IN  UINT8 Data
)
{
    EFI_STATUS   Status;
    LEM_EDU_SUPPORT  EDUSupport;
    
    EDUSupport.EduSupportFlag = Data;
    
    Status = pRS->SetVariable( \
                LemEDUSupportVar, \
                &gLenovoGlobalVariableGuid, \
                VARATTRIBUTES_NV_BS,\
                sizeof(LEM_EDU_SUPPORT),
                &EDUSupport
                );

    return  Status;
}

/**
    Procedure:  SetEDUSetupFlag
    Description: This routine will set the EDUSetupFlag 
        
    @param[in] [OUT] UINT8    Flag
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS SetEDUSetupFlag(
    IN OUT UINT8    Flag
)
{
    EFI_STATUS    Status;
    UINTN         VariableSize;

    VariableSize = sizeof(UINT8);
    Status = pRS->SetVariable(
                        L"EDUSetup",
                        &gLenovoDmVariableGuid,
                        EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                        VariableSize,
                        &Flag);
    
    if(LRS_EDU_NO_SETUPMODE == Flag)
        SetEDUSupportVAR(0x00);
    
    return Status;
}


/**
    Procedure:  SetEDUBIOSSetup
    Description: This routine will Set the L"EDUBIOSSetup"
        
    @param[in] [OUT] UINT8    Flag
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS SetEDUBIOSSetup(
    IN OUT UINT8    Flag
)
{
    EFI_STATUS    Status;
    UINTN        VariableSize;

    VariableSize = sizeof(UINT8);
    Status = pRS->SetVariable(
                        L"EDUBIOSSetup",
                        &gLenovoDmVariableGuid,
                        EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                        VariableSize,
                        &Flag);
    return Status;
}

/**
    Procedure:  ReSetEDUCSMCtrl
    Description:This routine will ReSet the L"EDUCSMCtrl" to the current CsmLaunch value
        
    @param[in]
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS ReSetEDUCSMCtrl()
{
    EFI_STATUS    Status = EFI_SUCCESS;
    UINT8         EDUCSMCtrl;
    UINTN         VariableSize;

    //EDUCsmCtrl
    //00H : Auto    (Current BIOS Setting)
    //01H:  Enable (Current BIOS Setting - Always)
    //02H : Disable (Current BIOS Setting - Never)
    //04H:  Enable (EDU request status )
    //08H:  Disable (EDU request status)
    if(LEMIsCsmOff()){
        EDUCSMCtrl = 0x02;
    }
    else
    {
        EDUCSMCtrl = 0x01;
    }

    VariableSize = sizeof(UINT8);
    Status = pRS->SetVariable(
                        L"EDUCSMCtrl",
                        &gLenovoDmVariableGuid,
                        EFI_VARIABLE_RUNTIME_ACCESS | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_NON_VOLATILE,
                        VariableSize,
                        &EDUCSMCtrl);
    return    Status;
}

/**
    Procedure:  ClearCsmItemGrayOut
    Description: 
        
    @param[in]
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS ClearCsmItemGrayOut()
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8        CsmItemGrayOut;
    UINTN        VariableSize = sizeof(UINT8);
    EFI_GUID    gEfiSetupGuid = SETUP_GUID;

    CsmItemGrayOut = 0;
    Status = pRS->SetVariable(
                L"CsmItemGrayOut",
                &gEfiSetupGuid,
                EFI_VARIABLE_BOOTSERVICE_ACCESS,
                VariableSize,
                &CsmItemGrayOut);
    return Status;
}
#endif  //UEFI_DMBM_EDU_SUPPORT

/**
    Procedure:  LaunchEmbeddedUefiOKRImage
    Description: 
        
    @param[in]
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS 
LaunchEmbeddedUefiOKRImage()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    
    
#if defined Embedded_Uefi_Okr_SUPPORT && Embedded_Uefi_Okr_SUPPORT
{
    EMBEDDED_UEFI_OKR_PROTOCOL  *EmbeddedUefiOkrProtocol = NULL;
    EFI_GUID        gEmbeddedUefiOkrProtocolGuid = EMBEDDED_UEFI_OKR_PROTOCOL_GUID;
    
    Status = pBS->LocateProtocol(&gEmbeddedUefiOkrProtocolGuid, NULL, &EmbeddedUefiOkrProtocol);
    if(!EFI_ERROR(Status)){
        if(EmbeddedUefiOkrProtocol->EmbeddedUefiOKRSupported()){
            EmbeddedUefiOkrProtocol->LaunchEmbeddedUefiOKR();
        }
    }
}
#endif
    
    return Status;
}

/**
    Procedure:  PrepareUefiDMBMInformation
    Description: This routine will prepare the uefi dmbm information for launch 
        
    @param[in]
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
PrepareUefiDMBMInformation(
)
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           HandleCount = 0;
    EFI_HANDLE      *Handles  = NULL;
    UINTN           i;
    UINTN           LRSType = 0;

    if(IsDMBMScanned) return Status;

    //get handle list which support simple file protocol
    Status=pBS->LocateHandleBuffer(ByProtocol,&gEfiSimpleFileSystemProtocolGuid,NULL, &HandleCount, &Handles);
    if (EFI_ERROR (Status) || HandleCount == 0){ 
        IsDMBMScanned = TRUE;
        return Status;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] PrepareUefiDMBMInformation HandleCount is %x\n" ,HandleCount));   

    for(i=0;i<HandleCount;i++){

        //Commercial uefi dmbm is present in MBR partition 
        Status = CheckIfIsGptPartition(Handles[i]);
        LEM_DEBUG (( DEBUG_VERBOSE , "  CheckGpt=%r\n", Status ));
        if(EFI_ERROR(Status)){
            Status = CheckIfIsMbrPartition(Handles[i]);
            LEM_DEBUG (( DEBUG_VERBOSE , "  CheckMbr=%r\n", Status ));
        }    
        if(EFI_ERROR(Status))    continue;

        //Check if this partition contian the LRSLoader.efi, if yes
        //will set flag for popup shown
        //LrsType will record the type of LRS, bit0-EDU bit1-OKR
        Status = CheckIfLRSLoaderIsPresent(Handles[i],&LRSType);
        if(!LRSType) continue;
    
        // only record the last Handle that can LRS on it
        if(LRSType & LRS_TYPE_EDU)    LrsEDUHandle = Handles[i];
        if(LRSType & LRS_TYPE_OKR)    LrsOKRHandle = Handles[i];
//LEM_D20150114_CZ_IntegrateOKR Start
        if(LRSType & LRS_TYPE_BOOTMGR)  LrsBootMgrHandle = Handles[i];
//LEM_D20150114_CZ_IntegrateOKR End   
//LEM_D20180206_CZ_Bootlenovobt.efi Start
        if(LRSType & LRS_TYPE_RNR)  LrsRNRHandle = Handles[i];
//LEM_D20180206_CZ_Bootlenovobt.efi End            
    }
 
    LEM_DEBUG (( DEBUG_VERBOSE , "  PrepareUefiDMBMInformation LRSType is %x\n" ,LRSType));   

    IsDMBMScanned = TRUE;
    return    Status;    
}

/**
    Procedure:  DoUefiDMBMCommercial
    Description:  
        
    @param[in]
    
    @retval  VOID
    
**/
VOID CheckAndLaunchImage(
        IN EFI_EVENT    Event,
        IN VOID       *Context)
{   
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        BootKey = UEFI_DMBM_NO_KEYPRESSED;
    UINT8        HotKey = UEFI_DMBM_NO_KEYPRESSED;
    
    
    Status = GetDMBMBootKey(&BootKey);
    SetDMBMBootKey(0); 
    Status = GetDMBMHOTKey(&HotKey);
    
    if(EFI_ERROR(Status)) HotKey = UEFI_DMBM_NO_KEYPRESSED;
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] UEFI DMBM HotKey is %x\n" ,HotKey)); 

    if( HotKey == UEFI_DMBM_BLUE_BUTTON ){
        HotKey = UEFI_DMBM_F2_HOTKEY;
    }
    
    if( FilterHotKeyWhenErrorShown()==TRUE ){
        if(HotKey == UEFI_DMBM_F2_HOTKEY ){
            HotKey = UEFI_DMBM_NO_KEYPRESSED;
        }
    }
    
    SetDMBMHOTKey(HotKey);
#if defined(UEFI_DMBM_EDU_SUPPORT) && (UEFI_DMBM_EDU_SUPPORT==1)
    //4. Check the DMBM Boot Key(F4 pressed , Bootkey==0dh?)
    if(BootKey == UEFI_DMBM_F4_HOTKEY || HotKey == UEFI_DMBM_F4_HOTKEY){
        Status = PrepareUefiDMBMInformation();
        if(LrsEDUHandle!=NULL){
            Status = LaunchLRSImage(LrsEDUHandle,efiEDUFileName);
        }
    }
#endif
    //5. Check the DMBM Boot Key( F2 pressed, Bootkey==08h?)
    if(BootKey == UEFI_DMBM_F2_HOTKEY || HotKey == UEFI_DMBM_F2_HOTKEY){
        //Prepare the uefi dmbm information
        Status = PrepareUefiDMBMInformation();
        if(LrsOKRHandle!=NULL){
               SetDMBMBootKey(0); //set DMBMBootKey to 0 just before invoke LenovoOKR
               Status = LaunchLRSImage (LrsOKRHandle,efiOKRFileName);
        }else{
            Status = LaunchEmbeddedUefiOKRImage();
        }
        
        if(LrsBootMgrHandle!=NULL){
            SetDMBMBootKey(0); //set DMBMBootKey to 0 just before invoke LenovoOKR
            Status = LaunchLRSImage (LrsBootMgrHandle,efilrsbootmgrName);
        }
//LEM_D20180206_CZ_Bootlenovobt.efi Start 
        if(LrsRNRHandle!=NULL){
            SetDMBMBootKey(0); //set DMBMBootKey to 0 just before invoke LenovoOKR
            Status = LaunchLRSImage (LrsRNRHandle,efiRNRName);
        }
//LEM_D20180206_CZ_Bootlenovobt.efi End         
    }
    pBS->CloseEvent(Event);
}

/**
    Procedure:  CreateLaunchLRSImageEvent
    Description:  This routine will create ready to boot event to boot to OKR/EDU 
        
    @param[in]
    
    @retval  EFI_STATUS
    
**/
EFI_STATUS
CreateLaunchHotKeyImageEvent()
{
    EFI_STATUS  Status = EFI_SUCCESS;
#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
    EFI_EVENT   AfterReadyToBootEvent;
    VOID       *AfterReadyToBootReg = NULL;
    EFI_GUID    gAfteReadyToBootGuid = LENOVO_AFTER_READY_TO_BOOT_GUID;
    
#endif  
    

#if defined(LenovoTSE_SUPPORT) && (LenovoTSE_SUPPORT==1)
    Status = RegisterProtocolCallback(
        &gAfteReadyToBootGuid, CheckAndLaunchImage,
        NULL,&AfterReadyToBootEvent, &AfterReadyToBootReg
        );
    LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] AfteReadyToBoot = %r \n", Status)); 
#endif
    
    return    Status;
}

/**
    Procedure:  DoUefiDMBMCommercial
    Description:  
        
    @param[in]
    
    @retval  VOID
    
**/
VOID DoUefiDMBMCommercial()
{
    EFI_STATUS   Status = EFI_SUCCESS;
    UINT8        HotKey = UEFI_DMBM_NO_KEYPRESSED;     
#if defined(UEFI_DMBM_EDU_SUPPORT) && (UEFI_DMBM_EDU_SUPPORT==1)
    UINT8        EDUSetupFlag = 0; 
    EFI_GUID     UefiDMBMHookProtocolGuid  = UEFI_DMBM_HOOKINT13_PROTOCOL_GUID;
    UEFI_DMBM_HOOK_INT13_PROTOCOL    *pUefiDMBMHookInt13Protocol = NULL;
#endif

#if defined(UEFI_DMBM_EDU_SUPPORT) && (UEFI_DMBM_EDU_SUPPORT==1)
    //Prepare the uefi dmbm information
    Status = PrepareUefiDMBMInformation();
    if(LrsEDUHandle==NULL){
        SetEDUSetupFlag(LRS_EDU_NO_SETUPMODE);
#if defined CSM_SUPPORT && (CSM_SUPPORT==1)        
       // ReSetEDUCSMCtrl(); 
       // ClearCsmItemGrayOut();
#endif        
        SetEDUBIOSSetup(EDU_BIOS_SETUP_DISABLE);
    }

    //Check the EDU setup mode or not?
    Status = GetEDUSetupFlag(&EDUSetupFlag);
    if(EFI_ERROR(Status)) {
        EDUSetupFlag = LRS_EDU_NO_SETUPMODE;
        Status = SetEDUSetupFlag(EDUSetupFlag);
    }
    if( EDUSetupFlag != LRS_EDU_NO_SETUPMODE ){

        LEM_DEBUG (( DEBUG_VERBOSE , "[Uefi Dmbm] LRS_EDU_NO_SETUPMODE\n"));
        if(LrsEDUHandle!=NULL){
            // UEFI DMBM INT13 HOOK ROM Just be executed
            // while LenovoEDU.efi is exist and EDU is in setup mode(EDUSetup  !=  0),
            // while should disable legacy DMBM this time
            Status = pBS->LocateProtocol(&UefiDMBMHookProtocolGuid , NULL, &pUefiDMBMHookInt13Protocol);
            LEM_DEBUG (( DEBUG_VERBOSE , "  Locate HookInt13=%r\n",Status));
            if(!EFI_ERROR(Status)){
                Status = pUefiDMBMHookInt13Protocol->ActiveInt13Hook();
            }

            // load and execute edu image
            Status = CreateLaunchLRSImageEvent (LrsEDUHandle,efiEDUFileName);
            LEM_DEBUG (( DEBUG_VERBOSE , "  LaunchLRSImage=%r\n",Status));
        }
    }
#endif
  
    if(gEnterSetup) return;
 
    CreateLaunchHotKeyImageEvent();

    return;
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
//**                               All Rights Reserved                         **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
