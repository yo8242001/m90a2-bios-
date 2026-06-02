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
// $Header:\TCG\AmiTcgPlatformDxe\LenTcgPlatformDxe.c   2013/03/28 10:00:15    Cliff $
//
// $Revision: X $
//
// $Date:2013/03/28 10:00:15  $
//******************************************************************************
// Revision History
// ----------------
// $Log:TCG\AmiTcgPlatformDxe\LenTcgPlatformDxe.c$
// 1. 2013/03/28 10:00:15   Cliff
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LenTcgPlatformDxe.c
//
// Description: 
//      simple description of this file
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include <Protocol\TcgService.h>
#include <Protocol\TpmDevice.h>
#include <AmiTcg\AmiTcgPlatformDxeLib.h>
#include <AmiTcg\TcmPc.h>
//#include <AcpiRes.h>
#include <token.h>
#include <Protocol\TcgPlatformSetupPolicy.h>
#include <AmiTcgPlatformDxeStrDefs.h>
#include "AmiTcg\tcg.h"
#if (SetupChecksum_SUPPORT)
#include <Protocol\NvRamCheckSumProtocol.h>
#endif
#include "AmiTcg\AmiTcgPlatformDxe.h"
#ifdef OA2RomHole_SUPPORT
#if (OA2RomHole_SUPPORT)
#include <Include\OA2RomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#endif
#endif
#include "Protocol\AmiSmbios.h"
#include "GenericVar.h"
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
//#include "Core\EM\SecurityPkg\SecureBootMod.h"
#endif
#include <Library/DebugLib.h>

#define EFI_ACPI_TABLE_VERSION_X        (EFI_ACPI_TABLE_VERSION_2_0 | EFI_ACPI_TABLE_VERSION_3_0 | EFI_ACPI_TABLE_VERSION_4_0)
#define EFI_ACPI_TABLE_VERSION_ALL      (EFI_ACPI_TABLE_VERSION_1_0B|EFI_ACPI_TABLE_VERSION_X)

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
UINTN Stringlen(char *string) {
    UINTN length=0;
    while(*string++) length++;
    return length;
}

EFI_STATUS TcgLibGetDsdt(EFI_PHYSICAL_ADDRESS *DsdtAddr, EFI_ACPI_TABLE_VERSION Version);

extern UINT8 SupportInfo;
extern VOID UpdateAslCallback(
        IN EFI_EVENT ev,
        IN VOID      *ctx);


extern 
EFI_STATUS
EFIAPI
TcgMeasureActionI (
  IN      CHAR8             *String,
  IN      UINT32            PCRIndex
  );

extern EFI_STATUS  read_TPM_capabilities(
        IN EFI_TCG_PROTOCOL* tcg, TPM_Capabilities_PermanentFlag *cap );

extern UINT8 CheckTpmOwnership(
    IN EFI_TCG_PROTOCOL *tcg );

extern TPM_VOLATILE_FLAGS read_volatile_flags(
    IN EFI_TCG_PROTOCOL* tcg );

extern EFI_STATUS
GetFFSDataAddress(
 IN EFI_GUID    Guid,
 IN UINTN       FvAddress,
 OUT UINTN     *DateAddress,
 OUT UINTN      *DateSize
);

extern TPM_RESULT execute_request(
    IN UINT8 rqst );

extern void RequestSystemReset(
        IN EFI_RESET_TYPE type );


static  BOOLEAN PhysicalPresenceLifeTimeLock = FALSE;

typedef struct {
    UINT8       physicalPresenceLifetimeLock;
} LIFE_TIME_LOCK;

#define TPM_PP_LIFE_LOCK_VARIABLE_GUID \
    {0x9e87b499, 0xaa6a, 0x48cc, 0x82, 0x7b, 0x90, 0x23, 0xe7, 0xba, 0xa3, 0xa2}

#define AMI_GLOBAL_VARIABLE_GUID \
    {0x1368881,0xc4ad,0x4b1d,0xb6,0x31,0xd5,0x7a,0x8e,0xc8,0xdb,0x6b}

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#if (LEN_TCG_SUPPORT && LENTCPA_SUPPORT)
//**********************************************************************
//<AMI_PHDR_START>
//
// Procedure:   LenRequestSystemReset
//
// Description: Requests for system reset through core else creates a call
//                back to execute reset
//
// Input:       IN EFI_RESET_TYPE type
//
// Output:      VOID
//
// Modified:
//
// Referrals:
//
// Notes:
//<AMI_PHDR_END>
//**********************************************************************
void LenRequestSystemReset(
    IN EFI_RESET_TYPE type )
{
#if ( SetupChecksum_SUPPORT )
    EFI_GUID                gNvRamCheckSumProtocolGuid = NVRAM_CHECKSUM_PROTOCOL_GUID;
    NVRAM_CHECKSUM_PROTOCOL *pNvRamCheckSumProtocol;
    UINTN                   Size = sizeof(UINT32);
    UINT32                  Count = 0;
#endif
#if defined(CORE_COMBINED_VERSION) && (CORE_COMBINED_VERSION > 262797)
    EFI_GUID                guidVar = AMI_GLOBAL_VARIABLE_GUID;
#else
    EFI_GUID                guidVar = EFI_GLOBAL_VARIABLE;
#endif

#if ( SetupChecksum_SUPPORT )
    Status = gBS->LocateProtocol(&gNvRamCheckSumProtocolGuid, NULL, (void **)&pNvRamCheckSumProtocol);
    if(!EFI_ERROR(Status)) {
        TRACE((TRACE_ALWAYS,"run UpdateNvRamCheckSum() \n"));        
        pNvRamCheckSumProtocol->UpdateNvRamCheckSum(); 
    }
    
    Status = gRT->GetVariable(L"MonotonicCounter", &guidVar,
                               NULL, &Size, &Count);
                                     
    // if not found, then this is the first boot ,Skip resetsystem to fix bios hang 0x55
    if (!EFI_ERROR( Status ) && (Count >= 3)){                                 
        gRT->ResetSystem( type, 0, 0, NULL );
    }
#endif   
}

//**********************************************************************
//<AMI_PHDR_START>
//
// Procedure:   LenCheckTpmOwnership
//
// Description: Executes TPM operation to read capabilities
//
// Input:       IN EFI_TCG_PROTOCOL *tcg
//
// Output:      void
//
// Modified:
//
// Referrals:
//
// Notes:
//<AMI_PHDR_END>
//**********************************************************************
EFI_STATUS LENTCPAMeasureAction()
{
    EFI_STATUS      Status = EFI_SUCCESS;
    UINTN           VariableSize;
    UINT8           SysPwdInvalidError;
    UINT8           ChassisErrorFlag;
 

    VariableSize = sizeof(UINT8);
   Status = gRT->GetVariable(
                            L"SysPwdInvalidError",
                            &gLenovoGlobalVariableGuid,
                            NULL,
                            &VariableSize,
                            &SysPwdInvalidError);            
    if(SysPwdInvalidError){
        Status = TcgMeasureActionI (TSS_ACTION_PASSWORD_FAILURE,(UINT32)AMI_PCRi_IPL_CONFIG_AND_DATA);                
    };

    //Get Chassis Error Flag!!!
    VariableSize = sizeof(UINT8);
    Status = gRT->GetVariable(L"ChassisErrorFlag",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VariableSize,
                              &ChassisErrorFlag);

    if(ChassisErrorFlag){
        Status = TcgMeasureActionI (TSS_ACTION_CHASSIS_INTRUSION,(UINT32)AMI_PCRi_IPL_CONFIG_AND_DATA);                
    }
    return  Status;

}


//Modify for TCG SETUP
EFI_STATUS
EFIAPI LenProcessTcgSetup()
{
    UINT8                           setup_enable;
    UINT8                           tpm_enabled;
    UINT8                           setup_operation;
    UINT8                           Disable = 0;
    EFI_STATUS                      Status;
    EFI_TCG_PROTOCOL                *tcg;
    UINT8                           TpmCap;
    EFI_TPM_DEVICE_PROTOCOL         *TpmDevice;
    TPM_Capabilities_PermanentFlag  cap;
    TPM_VOLATILE_FLAGS              Volatileflags;
    UINT8                           support;
    UINT8                           HRDW_Present = AMI_TPM_HARDWARE_PRESET;
    UINT8                           TpmOwner;
#if CONFIRM_SETUP_CHANGE
    EFI_EVENT                       ev;
#endif
    UINT8                           SetupErrorState = 0;
    void                            *SimpleIn = NULL;
    static void                     *reg;
    AMI_TCG_DXE_FUNCTION_OVERRIDE_PROTOCOL      *POverride;
    UINT8                           enable_old=0xff;
    UINTN                           Size=sizeof(UINT8);
    UINT8                           temp_data;
    BOOLEAN                         PhysicalPresenceLifeTimeLock = FALSE;
//LEM_D20140909_FL_TPMSTATUSCANNOTCHANGE Start
    TCG_CONFIGURATION               Config;
    TCG_PLATFORM_SETUP_PROTOCOL     *ProtocolInstance;
//LEM_D20140909_FL_TPMSTATUSCANNOTCHANGE End
#if (OA2RomHole_SUPPORT && OA2RomHole_SUPPORT ==1 )  
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
#endif    
    EFI_STATUS                      Status1;
    LIFE_TIME_LOCK                  TcgLifeTimeData;
    EFI_GUID                        TPMLockGuid = TPM_PP_LIFE_LOCK_VARIABLE_GUID;
//When tpm status is Disable/Deactive and SETUP ITEM isn't Disable,Don't remove TPM.msc.
//LENOVO_D20111206_TPM_1
    UINTN                           VariableSize;   
    UINT8                           TPMDisableCommand = 0;
    EFI_PHYSICAL_ADDRESS            DsdtAddress = 0;
    ACPI_HDR                        *Dsdt;
    EFI_EVENT                       Event;
    static VOID                     *Dsdtreg;
    
    Status = gBS->LocateProtocol(&AmiSetTcgReadytobootGuid,
                                 NULL,
                                 (void **)&POverride );
   
    if(!EFI_ERROR(Status)){
        return (POverride->Function());
    }

    Status = gBS->LocateProtocol( &gEfiTpmDeviceProtocolGuid, NULL, (void **)&TpmDevice );

    if ( EFI_ERROR( Status ))
    {
        return Status;
    }

    Status = gBS->LocateProtocol( &gEfiTcgProtocolGuid, NULL, (void **)&tcg );

    if ( EFI_ERROR( Status ))
    {
        DEBUG((-1, "Error: failed to locate TCG protocol: %r\n"));
        return Status;
    }

    if(!IsTcmSupportType()){
        TpmDevice->Init( TpmDevice );
    }

    Status = read_TPM_capabilities( tcg, &cap);
    TpmOwner = CheckTpmOwnership( tcg );

    if(!IsTcmSupportType()){
        Volatileflags = read_volatile_flags( tcg );
        TpmDevice->Close( TpmDevice );
    }
//LEM_D20121218_YS_WHQLTCGPPITest Start
/*    
{
    EFI_GUID                                        Oempolicyguid = AMI_BIOSPPI_FLAGS_MANAGEMENT_GUID;
    PERSISTENT_BIOS_TPM_MANAGEMENT_FLAGS_PROTOCOL   *OemTpmBiosPolicy;
    PERSISTENT_BIOS_TPM_FLAGS                       TpmNvflags; 
    UINT32                                          Attributes;
    SETUP_DATA                                      SetupData;  
    EFI_GUID                                        gSetupGuid = SETUP_GUID;
    VariableSize                                    = sizeof(SETUP_DATA);

    Status = pBS->LocateProtocol( &Oempolicyguid, NULL, &OemTpmBiosPolicy);
    if(!EFI_ERROR(Status)){
        Status = OemTpmBiosPolicy->ReadBiosTpmflags(&TpmNvflags);
    }
    Status = pRS->GetVariable( L"Setup", &gSetupGuid, NULL, &VariableSize, &SetupData );
    
    SetupData.TPMPPRequestForProvisioning  =   ~(TpmNvflags.NoPpiProvision);
    SetupData.TPMPPRequestForClear         =   ~(TpmNvflags.NoPpiClear);
    Attributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS;
    Status = pRS->SetVariable( L"Setup", &gSetupGuid, Attributes, VariableSize, &SetupData);
}
*/
//LEM_D20121218_YS_WHQLTCGPPITest End
//When tpm status is Disable/Deactive and SETUP ITEM isn't Disable,Don't remove TPM.msc.
//LENOVO_D20111206_TPM_1
    VariableSize = sizeof (UINT8);
    Status1 = gRT->GetVariable(L"TPMDisableCommand",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &VariableSize,
                              &TPMDisableCommand );
    if(EFI_ERROR(Status1))TPMDisableCommand =0;
#if (OA2RomHole_SUPPORT && OA2RomHole_SUPPORT ==1 )  
    Status1 = gBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, (void **)&gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status1 = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status1))
        {
            if(SysManuSetting.MFGDone == 0){
                UINT8    enableold;
                ////add selection to the TPM STATUS item
                if(cap.disabled | cap.deactivated){
                    if(cap.disabled == 1 && cap.deactivated == 1)
                         enableold = 0;
                    else{
                         enableold = 2;
                    }   
                }else enableold = 1;    

                Status = gRT->SetVariable(   //restore flag
                              L"TpmEnableOld",
                              &gLenovoGlobalVariableGuid,
                              EFI_VARIABLE_NON_VOLATILE | 
                              EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                              EFI_VARIABLE_RUNTIME_ACCESS,
                              sizeof (UINT8),
                              &enableold
                              );
            }
        }
    }
    DEBUG((-1,"CZ  SysManuSetting.MFGDone is %x\n",SysManuSetting.MFGDone));
//LRNOVO_D20110617_TCG >>
#endif 
    if(cap.physicalPresenceLifetimeLock == 1 && cap.disabled == 1 && cap.deactivated == 1 && cap.physicalPresenceHWEnable == 0 && cap.physicalPresenceCMDEnable == 0){
        PhysicalPresenceLifeTimeLock = TRUE;
        TcgLifeTimeData.physicalPresenceLifetimeLock=1;
    }else{
        PhysicalPresenceLifeTimeLock = FALSE;
        TcgLifeTimeData.physicalPresenceLifetimeLock=0;
    }
    //suppress tcg form in Setup
    Status = gRT->SetVariable(
                L"PPLifeTimelock",
                &TPMLockGuid,
                EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                sizeof(LIFE_TIME_LOCK),
                &TcgLifeTimeData
                ); 

//LRNOVO_D20110617_TCG <<

    if ( EFI_ERROR( readTpmSetup( &tpm_enabled, &setup_enable,
                                    &setup_operation, &support )))
    {
        return Status;
    }
// Remove TPM node from ACPI space only when we disable TPM from setup
//  support = 1;
    DEBUG((-1,"\n setup_enable:%x,TPMDisableCommand:%x \n",setup_enable,TPMDisableCommand));
    TpmCap = (cap.disabled | cap.deactivated);

    //update onwership and Deactivated statuses
    Status = UpdateTpmCapSetup(cap.disabled,
                      cap.deactivated,
                      TpmOwner,
                      HRDW_Present, 
                      SetupErrorState );

    if(EFI_ERROR(Status))return Status;

    if(PhysicalPresenceLifeTimeLock){
        SupportInfo = 0;
//When tpm status is Disable/Deactive and SETUP ITEM isn't Disable,Don't remove TPM.msc.
//LENOVO_D20111206_TPM_1        
//-LENOVO_D110202_TPM  }else  if( cap.disabled == 1 && cap.deactivated == 1){
    }else  if( cap.disabled == 1 && cap.deactivated == 1 && (TPMDisableCommand == TCPA_PPIOP_DEACT_DSBL || setup_enable ==0)){
        SupportInfo = 0;
    }else{
        SupportInfo = 1;
    }
   
    Status = TcgLibGetDsdt(&DsdtAddress, EFI_ACPI_TABLE_VERSION_ALL);

    if (!EFI_ERROR(Status))
    {
        Dsdt = (ACPI_HDR*)DsdtAddress;
        // Update and Sync the whole ASL variable.
        UpdateAslCallback( NULL, NULL);
    }
    else
    {
        Status = gBS->CreateEventEx( EFI_EVENT_NOTIFY_SIGNAL,
                                           EFI_TPL_CALLBACK, UpdateAslCallback, NULL, &gEfiAcpiTableGuid, &Event );
    }  
    
    Status = gBS->LocateProtocol (&gTcgPlatformSetupPolicyGuid,  NULL, (void **)&ProtocolInstance);
    if (EFI_ERROR (Status)) {
        return Status;
    }
    
    CopyMem(&Config, &ProtocolInstance->ConfigFlags, sizeof(TCG_CONFIGURATION));
    
#if (OA2RomHole_SUPPORT && OA2RomHole_SUPPORT ==1 )
    //If mfgdone bit not set ,TPM Status must be always active.
    if(!EFI_ERROR(Status1) && (SysManuSetting.MFGDone == 0)){
        if(Config.TpmOperation == TCPA_PPIOP_CLEAR && !PhysicalPresenceLifeTimeLock){
            setup_enable = 14;
            goto execute;
        }
        if(( cap.disabled == 0 && cap.deactivated == 0)||PhysicalPresenceLifeTimeLock){ 
             return TRUE;
        }else{
             setup_enable = 1;
             goto execute;
        }
#else
    if(0){
#endif  
    }else{    
        //update onwership and Deactivated statuses
        Config.TpmEnaDisable = cap.disabled;
        Config.TpmActDeact   = cap.deactivated;
        Config.TpmOwnedUnowned  = TpmOwner;
        Config.TpmError    = 0;
        
        if(TpmCap)
        {
            DEBUG((-1,"\n TPMCAP Disable in setup \n"));
             if(cap.disabled == 1 && cap.deactivated == 1 && (TPMDisableCommand == TCPA_PPIOP_DEACT_DSBL || setup_enable ==0))
             {
                 UpdateTpmSetup(0 , Disable );
                 Config.TpmEnable = 0;
                 Config.TpmOperation = 0;
             }else{
                  UpdateTpmSetup(2 , Disable );
                 Config.TpmEnable = 2;
                 Config.TpmOperation = 0;
             }
        }
        else
        {
            DEBUG((-1,"\n TPMCAP Enable in setup \n"));
            UpdateTpmSetup(1 , Disable );
            Config.TpmEnable = 1;
            Config.TpmOperation = 0;
        }
        
        Config.PpiSetupSyncFlag = 0;
        
        ProtocolInstance->UpdateStatusFlags(&Config, FALSE);  
    }

    Status = gRT->GetVariable(
                              L"TpmStatusOld",
                              &gLenovoGlobalVariableGuid,
                              NULL,
                              &Size,
                              &enable_old);
            
    if((!EFI_ERROR(Status))&&(enable_old&0x80)&&(setup_operation==0))
    {
        // enable_old=0;
        setup_enable=enable_old & 0x7f;
        enable_old=0;
        Status = gRT->SetVariable(   //restore flag
                      L"TpmStatusOld",
                      &gLenovoGlobalVariableGuid,
                      EFI_VARIABLE_NON_VOLATILE | 
                      EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                      EFI_VARIABLE_RUNTIME_ACCESS,
                      sizeof (UINT8),
                      &enable_old
                      );
        if(setup_enable !=0){
            goto execute;
        }
    } 
    
#if (defined(CONFIRM_SETUP_CHANGE) && (CONFIRM_SETUP_CHANGE == 0))
    if( setup_operation  )
    {
        DEBUG((-1, "\n ENABLE == Setup in setup \n"));
        temp_data= (setup_enable | 0x80);
        Status = gRT->SetVariable(
                      L"TpmStatusOld",
                      &gLenovoGlobalVariableGuid,
                      EFI_VARIABLE_NON_VOLATILE | 
                      EFI_VARIABLE_BOOTSERVICE_ACCESS | 
                      EFI_VARIABLE_RUNTIME_ACCESS,
                      sizeof (UINT8),
                      &temp_data
        );

        if ( execute_request( setup_operation ) != 0 )
        {
            //Do nothing but update setup to display TPM ERROR on execution of 
            //setup command and continue to boot
            Config.TpmError = AMI_TPM_HARDWARE_SETUP_REQUEST_ERROR;
            SetupErrorState = AMI_TPM_HARDWARE_SETUP_REQUEST_ERROR;
            Status = UpdateTpmCapSetup(cap.disabled,
                      cap.deactivated,
                      TpmOwner,
                      HRDW_Present, 
                      SetupErrorState );
//            RequestSystemReset( EfiResetCold );
           ProtocolInstance->UpdateStatusFlags(&Config, FALSE);
           if(EFI_ERROR(Status))return Status;

        }
        else {
            //reset to update setup
            ProtocolInstance->UpdateStatusFlags(&Config, TRUE);
            RequestSystemReset( EfiResetCold );
        }
    }else if ( tpm_enabled != setup_enable  )
    {
execute:
        DEBUG((-1, "\n TMP_ENABLE != Setup in setup \n"));
        LEM_DEBUG (( DEBUG_VERBOSE , "[IG]execute:setup_enable = %x\n" , setup_enable )) ;
        if(setup_enable == 0 ){
            setup_enable = TCPA_PPIOP_DEACT_DSBL;
            gRT->SetVariable(L"TPMDisableCommand",          
                             &gLenovoGlobalVariableGuid,
                             EFI_VARIABLE_NON_VOLATILE
                             | EFI_VARIABLE_BOOTSERVICE_ACCESS
                             | EFI_VARIABLE_RUNTIME_ACCESS,
                             sizeof (UINT8),
                             &setup_enable );
//LENOVO_D20111230_TPM <<
        }else if(setup_enable == 1 ){
            setup_enable = TCPA_PPIOP_ENABLE_ACTV;
        }else if(setup_enable == 2 ){
            setup_enable = TCPA_PPIOP_ENABLE_DEACTV;
        }
        else if(setup_enable == 14 ){
            setup_enable = TCPA_PPIOP_CLEAR_ENACT;
        }
        if ( execute_request( setup_enable ))
        {
            //Do nothing but update setup to display TPM ERROR on execution of 
            //setup command and continue to boot
            Config.TpmError = AMI_TPM_HARDWARE_SETUP_REQUEST_ERROR;
            SetupErrorState = AMI_TPM_HARDWARE_SETUP_REQUEST_ERROR;
            UpdateTpmCapSetup(cap.disabled,
                      cap.deactivated,
                      TpmOwner,
                      HRDW_Present, 
                      SetupErrorState );
            Config.TpmOperation = 0;
            ProtocolInstance->UpdateStatusFlags(&Config, FALSE);           
        } else {  
            Config.TpmOperation = 0;
            ProtocolInstance->UpdateStatusFlags(&Config, TRUE);
            RequestSystemReset( EfiResetCold );
        }
    }
#else
        Status = gBS->LocateProtocol(&gEfiSimpleTextInProtocolGuid,NULL,(void **)&SimpleIn );

        if(setup_enable != (~( cap.disabled | cap.deactivated )& BIT00)) {
            
            DEBUG((DEBUG_INFO, "\n TMP_ENABLE != Setup in setup \n"));
            if ( setup_enable == 0)
            {
                ppi_request = TCPA_PPIOP_DEACT_DSBL;
            }
            else if ( setup_enable == 1 )
            {
                ppi_request = TCPA_PPIOP_ENABLE_ACTV;
            }
            else if(setup_enable == 2)
            {
                ppi_request = TCPA_PPIOP_ENABLE_DEACTV;
            }
        } else if ( Config.TpmOperation ) {
            
           DEBUG((DEBUG_INFO, "\n ENABLE == Setup in setup \n"));
         
           ppi_request = setup_operation;

           Config.TpmOperation = 0;
        }
       
        DEBUG((DEBUG_INFO, "ppi_request %x \n",ppi_request));
        
        if(ppi_request > 0  && ppi_request <= TCPA_PPIOP_ENABLE_DEACTV)
        {
          Config.Reserved5 = TRUE;
          ProtocolInstance->UpdateStatusFlags(&Config, NvRamFlag);
        
        if (SimpleIn != NULL) {
            
          run_PPI_UI( NULL, NULL );
          
        } else {
            
          Status = gBS->CreateEvent( EFI_EVENT_NOTIFY_SIGNAL,
                                 EFI_TPL_CALLBACK,
                                 run_PPI_UI,
                                 0,
                                 &ev );
          ASSERT( !EFI_ERROR( Status ));

          Status = gBS->RegisterProtocolNotify(
                                 &gBdsAllDriversConnectedProtocolGuid,
                                 ev,
                                 &reg );
            ASSERT( !EFI_ERROR( Status ));
          }
        }  
#endif        
    return Status;
}
#endif
//LenovoEM_COREMOD_End >>>    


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
