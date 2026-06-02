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
// $Header:\Universal\SwSmi\BiosSwSmi\534D0040\SetupLoadDefault.c   2013/11/1 18:08:39  DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/11/1 18:08:49 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0040\SetupLoadDefault.c $
//
// 2. 2014/6/12 16:16:52  DerekLun
// [TAG]    LEM_D20140612_CAPSULE0162ERROR
// [Symptom]0162 error will show with command afudos /n /sp /capsule.
//
// 1. 2013/11/1 18:08:52	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: SetupLoadDefault.c
//
// Description: 
//		Load setup default setting by srdos with command /f9.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Setup.h>
#include <GenericVar.h>
#include <Protocol/SmmBase.h>
#include <Protocol/SmmSwDispatch.h>
#include <Protocol/OemSwSmiDispatchProtocol.h>
#include <SetupLoadDefault.h>
#include <SwSmi534D0040.h>
#include <SwSmi534D0040Elinks.h>

#if defined AMI_SECUREBOOTPKG_MODULE_REVISION
#include "AmiSecureBootPkg\Include\SecureBoot.h"
#else
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
#include "AmiModulePkg\SecureBoot\SecureBoot.h"
#endif
#endif

#if defined UefiNetworkStack_SUPPORT && UefiNetworkStack_SUPPORT == 1
#include "AmiNetworkPkg\Include\Guid\NetworkStackSetup.h"
#endif
#include <Guid\OemExBootOrderGuid.h>
#include <OemExBootOrderCommon.h>
#include "NVRAM.h"
#include "AmiSetupVariable.h" //EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. 

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#ifndef LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH
#define LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH 0x20
#endif
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

#pragma pack(1)

typedef struct {
    CHAR16      *Name;
    EFI_GUID    Guid;
    UINTN       Offset;
    UINTN       Length;//<= sizeof(UINT64)
    UINT64      OriginalData;
}LOAD_DEFAULT_KEEP_SPECIAL_ITEM;

typedef struct _LEM_SPECIAL_ITEM_BEFORE_F9{
  UINT8     PasswordEncryptionAlgorithm;
  UINT8     OsOptimize;
//#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
  UINT8     LEMDeviceGuard;
//  UINT8     LEMCredentialGuard;
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT==1
  UINT8     SecureBootSupport;
  UINT8     DefaultKeyProvision;
#endif
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
  UINT8     Enable;
  UINT8     Ipv4Pxe;
  UINT8     Ipv6Pxe;
#endif
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
  UINT8     LowPowerS0Idle; 
  UINT8     TpmDeviceSelection; 
  UINT8     TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
  
  UINT8     Txt;	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +
#if defined Computrace_Version && Computrace_Version == 2
  UINT8     ComputraceAction;
#endif
} LEM_SPECIAL_ITEM_BEFORE_F9;

#pragma pack()

typedef VOID (SR_TOOL_F9_LIST) (VOID);
extern SR_TOOL_F9_LIST BEFORE_SRTOOL_F9_LOAD_DEFAULT_LIST EndOfBeforeSrToolF9List;
extern SR_TOOL_F9_LIST AFTER_SRTOOL_F9_LOAD_DEFAULT_LIST EndOfAfterSrToolF9List;
SR_TOOL_F9_LIST* BeforeSrToolF9LoadDefault[] = {BEFORE_SRTOOL_F9_LOAD_DEFAULT_LIST NULL};
SR_TOOL_F9_LIST* AfterSrToolF9LoadDefault[] = {AFTER_SRTOOL_F9_LOAD_DEFAULT_LIST NULL};

//items in below table will be restore after sr /f9 load default
//project can add the items needed
LOAD_DEFAULT_KEEP_SPECIAL_ITEM F9LoadDefaultSpecialItems[] = {
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, Serial_Num_Style), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, CustomPasswordMode), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, MaxPasswordRetry), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, PasswordChangeTime), sizeof(UINT8), 0},
#if defined NETWORK_OFFLINE_LOCKER_SUPPORT && NETWORK_OFFLINE_LOCKER_SUPPORT == 1
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, NOLSwitch), sizeof(UINT8), 0},
#endif
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, OsOptimize), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, LEMDeviceGuard), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, LEMCredentialGuard), sizeof(UINT8), 0},
//        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, CsmSupport), sizeof(UINT8), 0},
#if defined TseEsaSwitch_SUPPORT && TseEsaSwitch_SUPPORT == 1
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, TseEsaSwitch), sizeof(UINT8), 0},
#endif
        
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
//        {L"SecureBootSetup", SECURITY_FORM_SET_GUID, EFI_FIELD_OFFSET(SECURE_BOOT_SETUP_VAR, SecureBootSupport), sizeof(UINT8), 0},
//        {L"SecureBootSetup", SECURITY_FORM_SET_GUID, EFI_FIELD_OFFSET(SECURE_BOOT_SETUP_VAR, DefaultKeyProvision), sizeof(UINT8), 0},
#endif
        
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
//        {L"NetworkStackVar", NETWORK_STACK_GUID, EFI_FIELD_OFFSET(NETWORK_STACK, Enable), sizeof(UINT8), 0},
//        {L"NetworkStackVar", NETWORK_STACK_GUID, EFI_FIELD_OFFSET(NETWORK_STACK, Ipv4Pxe), sizeof(UINT8), 0},
//        {L"NetworkStackVar", NETWORK_STACK_GUID, EFI_FIELD_OFFSET(NETWORK_STACK, Ipv6Pxe), sizeof(UINT8), 0},
#endif
        
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, AccessSecuritySettings), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, AccessSMP), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, AllowPPResetSVP), sizeof(UINT8), 0},

        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, SetStrongPassword), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, SetMinimumPasswordLength), sizeof(UINT8), 0},
#if defined LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT && LEM_F9_WONT_CHANGE_KEYBOARD_LAYOUT == 1
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT == 1
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, KeyboardSelection), sizeof(UINT16), 0},
#endif
#endif
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, SataInterfaceMode), sizeof(UINT8), 0},
        {L"PchSetup", PCH_SETUP_GUID, EFI_FIELD_OFFSET(PCH_SETUP, RstPcieRemapEnabled[20]), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, LowPowerS0Idle), sizeof(UINT8), 0},
        {L"Setup", SETUP_GUID, EFI_FIELD_OFFSET(SETUP_DATA, TpmHWPresent), sizeof(UINT8), 0},
        {L"AmiWrapperSetup", ME_SETUP_GUID, EFI_FIELD_OFFSET(AMI_WRAPPER_SETUP, TpmDeviceSelection), sizeof(UINT8), 0},        
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
        {L"CpuSetup", CPU_SETUP_GUID, EFI_FIELD_OFFSET(CPU_SETUP, Txt), sizeof(UINT8), 0},		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +
//****** DO NOT WRITE BELOW THIS LINE *******
        {NULL, { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }, 0, 0, 0}   //End
};

LEM_SPECIAL_ITEM_BEFORE_F9 *LEMSpecialItemBeforeF9 = NULL;
LNV_ANY_PASSWORD_PRESENT LnvAnyPasswordPresent;


#if defined Computrace_Version && Computrace_Version == 2
    COMPUTRACE_GET_STATE    CptGetState;
    COMPUTRACE_DATA         ComputraceData;
    EFI_GUID                CptGetStateGuid    = COMPUTRACE_GET_STATE_GUID;
    EFI_GUID                ComputraceDataGuid = COMPUTRACE_DATA_GUID;
    UINT32                  CptGetStateAtt=0;
#endif

/**
    Procedure:   StoreLEMF9LoadDefaultSpecialItems
    Description: 
       
    @param[in] CHAR16 *VariableName
    @param[in] EFI_GUID *VendorGuid
    @param[in] VOID *Data
    
    @retval VOID
    
**/
VOID
StoreLEMF9LoadDefaultSpecialItems(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN VOID *Data
)
{
    UINTN           i = 0;
    UINT8           *Temp8 = (UINT8 *)Data;
    EFI_GUID        gSetupGuid = SETUP_GUID;
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    EFI_GUID        gSecureBootGuid = SECURITY_FORM_SET_GUID;
#endif
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    EFI_GUID        gNetworkStackGuid = NETWORK_STACK_GUID;
#endif
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    EFI_GUID                MeSetupGuid = ME_SETUP_GUID;
    EFI_GUID                    AmiWrapperSetupGuid = AMI_WRAPPER_SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    EFI_GUID                CpuSetupGuid = CPU_SETUP_GUID;	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] StoreLEMF9LoadDefaultSpecialItems entry \n")) ;
    
    for(i=0; F9LoadDefaultSpecialItems[i].Name; i++){
        if((!MemCmp(VariableName, F9LoadDefaultSpecialItems[i].Name, Wcslen(F9LoadDefaultSpecialItems[i].Name))) &&
           (!MemCmp(VendorGuid, &F9LoadDefaultSpecialItems[i].Guid, sizeof(EFI_GUID)))
          )
        {
            MemCpy(&F9LoadDefaultSpecialItems[i].OriginalData, &Temp8[F9LoadDefaultSpecialItems[i].Offset], F9LoadDefaultSpecialItems[i].Length);
        }
    }
    
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
    if(LEMSpecialItemBeforeF9 != NULL)
    {
    if( (!MemCmp(VariableName, L"Setup", Wcslen(L"Setup"))) &&
        (!MemCmp(VendorGuid, &gSetupGuid, sizeof(EFI_GUID)))
    )
    {
        LEMSpecialItemBeforeF9->OsOptimize     = ((SETUP_DATA*)Temp8)->OsOptimize;
        LEMSpecialItemBeforeF9->LEMDeviceGuard = ((SETUP_DATA*)Temp8)->LEMDeviceGuard;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
        LEMSpecialItemBeforeF9->LowPowerS0Idle = ((SETUP_DATA*)Temp8)->LowPowerS0Idle;
        LEMSpecialItemBeforeF9->TpmHWPresent = ((SETUP_DATA*)Temp8)->TpmHWPresent;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
        LEMSpecialItemBeforeF9->PasswordEncryptionAlgorithm = ((SETUP_DATA*)Temp8)->PasswordEncryptionAlgorithm;
#if defined Computrace_Version && Computrace_Version == 2
        LEMSpecialItemBeforeF9->ComputraceAction = ((SETUP_DATA*)Temp8)->ComputraceAction;
#endif
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 OsOptimize = %x, LEMDeviceGuard = %x, PasswordEncryptionAlgorithm = %x, LowPowerS0Idle = %x\n",
                         LEMSpecialItemBeforeF9->OsOptimize,
                         LEMSpecialItemBeforeF9->LEMDeviceGuard,
                         LEMSpecialItemBeforeF9->PasswordEncryptionAlgorithm,
						 LEMSpecialItemBeforeF9->LowPowerS0Idle )) ;
    }
    if( (!MemCmp(VariableName, L"AmiWrapperSetup", Wcslen(L"AmiWrapperSetup"))) &&
        (!MemCmp(VendorGuid, &AmiWrapperSetupGuid, sizeof(EFI_GUID)))
    )
    {
    	LEMSpecialItemBeforeF9->TpmDeviceSelection     = ((AMI_WRAPPER_SETUP*)Temp8)->TpmDeviceSelection;          
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 TpmDeviceSelection = %x\n",
                       LEMSpecialItemBeforeF9->TpmDeviceSelection )) ;
    }
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
    if( (!MemCmp(VariableName, L"CpuSetup", Wcslen(L"CpuSetup"))) &&
        (!MemCmp(VendorGuid, &CpuSetupGuid, sizeof(EFI_GUID)))
    )
    {
        LEMSpecialItemBeforeF9->Txt     = ((CPU_SETUP*)Temp8)->Txt;          
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 Txt = %x\n",
                       LEMSpecialItemBeforeF9->Txt )) ;
    }
	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if((!MemCmp(VariableName, L"SecureBootSetup", Wcslen(L"SecureBootSetup"))) &&
      (!MemCmp(VendorGuid, &gSecureBootGuid, sizeof(EFI_GUID)))
    )
    {
        LEMSpecialItemBeforeF9->SecureBootSupport   = ((SECURE_BOOT_SETUP_VAR*)Temp8)->SecureBootSupport;
        LEMSpecialItemBeforeF9->DefaultKeyProvision = ((SECURE_BOOT_SETUP_VAR*)Temp8)->DefaultKeyProvision;
        
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 SecureBootSupport = %x, DefaultKeyProvision = %x \n",
                         LEMSpecialItemBeforeF9->SecureBootSupport,
                         LEMSpecialItemBeforeF9->DefaultKeyProvision)) ;
    }
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
     
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if((!MemCmp(VariableName, L"NetworkStackVar", Wcslen(L"NetworkStackVar"))) &&
       (!MemCmp(VendorGuid, &gNetworkStackGuid, sizeof(EFI_GUID)))
    )
    {
        LEMSpecialItemBeforeF9->Enable  = ((NETWORK_STACK*)Temp8)->Enable;
        LEMSpecialItemBeforeF9->Ipv4Pxe = ((NETWORK_STACK*)Temp8)->Ipv4Pxe;
        LEMSpecialItemBeforeF9->Ipv6Pxe = ((NETWORK_STACK*)Temp8)->Ipv6Pxe;
        
        LEM_DEBUG (( DEBUG_VERBOSE , "    LEMSpecialItemBeforeF9 Enable = %x, Ipv4Pxe = %x, Ipv6Pxe = %x \n",
                         LEMSpecialItemBeforeF9->Enable,
                         LEMSpecialItemBeforeF9->Ipv4Pxe,
                         LEMSpecialItemBeforeF9->Ipv6Pxe)) ;
    }
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    } //LEMSpecialItemBeforeF9 != NULL
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
    return;
}


/**
    Procedure:   RestoreLEMF9SpecialItems
    Description: 
       
    @param[in] CHAR16 *VariableName,
    @param[in] EFI_GUID *VendorGuid,
    @param[in] VOID *Data
    
    @retval VOID
    
**/
VOID
RestoreLEMF9SpecialItems(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN VOID *Data
)
{
    UINTN           i = 0;
    UINT8           *Temp8 = (UINT8 *)Data;
    EFI_GUID        gSetupGuid = SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>
    EFI_GUID        MeSetupGuid = ME_SETUP_GUID; 
    EFI_GUID        AmiWrapperSetupGuid = AMI_WRAPPER_SETUP_GUID;
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    EFI_GUID        CpuSetupGuid = CPU_SETUP_GUID; 	//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled +
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    EFI_GUID        gSecureBootGuid = SECURITY_FORM_SET_GUID;
#endif
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    EFI_GUID        gNetworkStackGuid = NETWORK_STACK_GUID;
#endif
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RestoreLEMF9SpecialItems entry \n")) ;
    
    for(i=0; F9LoadDefaultSpecialItems[i].Name; i++){
        if((!MemCmp(VariableName, F9LoadDefaultSpecialItems[i].Name, Wcslen(F9LoadDefaultSpecialItems[i].Name))) &&
           (!MemCmp(VendorGuid, &F9LoadDefaultSpecialItems[i].Guid, sizeof(EFI_GUID)))
          )
        {
            MemCpy(&Temp8[F9LoadDefaultSpecialItems[i].Offset], &F9LoadDefaultSpecialItems[i].OriginalData, F9LoadDefaultSpecialItems[i].Length);
        }
    }
    
    //Configure SATA as
    //COMMENTS 3.Press F9 cannot load this item to default value.
    //NEED OEM+ODM Porting
    
    //RST PCIe Storage -> "RST Controlled/Not RST Controlled"
    //COMMENTS 3.Press F9 cannot load this item to default value.
    //NEED OEM+ODM Porting
    
    //Windows Modern Standby
    //COMMENTS 3. The current value of Windows Modern Standby should be not change when F9 load default.
    //NEED OEM+ODM Porting
    
    //TCG Security Device
    //COMMENTS 1. Press F9 cannot load this item to default value.
    //NEED OEM+ODM Porting
    
    
    //Lenovo BIOS Setup Layout Multi-Language V3.3_20190529.xls
    //Exit\Table E-2 : BIOS Default Setting & F9 (Load optimal Default) behavior (Raleated with the setting of OS Optimized Defaults)
    //2. Please refer to the comments column for detail porting note for each item.
//#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
//NEED OEM+ODM Porting Start

//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. >>    
	if(LEMSpecialItemBeforeF9 != NULL){
		if ((!MemCmp(VariableName,L"MeSetup", Wcslen(L"MeSetup"))) && 
            (!MemCmp(VendorGuid, &MeSetupGuid,sizeof(EFI_GUID))))
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "    Restore MeSetup \n")) ;
        }

		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled >>++
        if ((!MemCmp(VariableName,L"CpuSetup", Wcslen(L"CpuSetup"))) && 
            (!MemCmp(VendorGuid, &CpuSetupGuid,sizeof(EFI_GUID))))
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "    Restore CpuSetup \n")) ;
            ((CPU_SETUP*)Temp8)->Txt = LEMSpecialItemBeforeF9->Txt;
        }
		//EIP611867 [USI][Lenovo-AIO][M90a2] No mfgdone, POST time add after TXT set enabled <<++
		
        if ((!MemCmp(VariableName,L"AmiWrapperSetup", Wcslen(L"AmiWrapperSetup"))) && 
            (!MemCmp(VendorGuid, &AmiWrapperSetupGuid,sizeof(EFI_GUID))))
        {
            LEM_DEBUG (( DEBUG_VERBOSE , "    Restore AmiWrapperSetup \n")) ;
            ((AMI_WRAPPER_SETUP*)Temp8)->TpmDeviceSelection = LEMSpecialItemBeforeF9->TpmDeviceSelection;
        }
		
		if((!MemCmp(VariableName, L"Setup", Wcslen(L"Setup"))) &&
       	   (!MemCmp(VendorGuid, &gSetupGuid, sizeof(EFI_GUID)))
    	)
    	{
        	LEM_DEBUG (( DEBUG_VERBOSE , "    Restore Setup \n")) ;
			((SETUP_DATA*)Temp8)->LowPowerS0Idle = LEMSpecialItemBeforeF9->LowPowerS0Idle;
        	((SETUP_DATA*)Temp8)->TpmHWPresent = LEMSpecialItemBeforeF9->TpmHWPresent;
        	((SETUP_DATA*)Temp8)->TxtRestFlag = 1; //EIP657138 [USI][Lenovo-AIO][M90a-2] srwin issue. ++
        
        if(LnvAnyPasswordPresent.Present)
        {
            ((SETUP_DATA*)Temp8)->PasswordEncryptionAlgorithm = LEMSpecialItemBeforeF9->PasswordEncryptionAlgorithm;
            LEM_DEBUG (( DEBUG_VERBOSE , "    Restore PasswordEncryptionAlgorithm %x \n" ,((SETUP_DATA*)Temp8)->PasswordEncryptionAlgorithm)) ;
        }
        
#if defined Computrace_Version && Computrace_Version == 2
        if((ComputraceData.Flag == 1)||(ComputraceData.OptionState == 2)){//  Active ||  Permanently disable
        ((SETUP_DATA*)Temp8)->ComputraceAction =LEMSpecialItemBeforeF9->ComputraceAction;
       
       }
#endif 
        
#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
        if(LEMSpecialItemBeforeF9->LEMDeviceGuard)//Enabled
        {
            ((SETUP_DATA*)Temp8)->OsOptimize = 1;
        }
        else//Disabled
        {
            
        }
        
        if(LEMSpecialItemBeforeF9->OsOptimize)//Enabled
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            ((SETUP_DATA*)Temp8)->CsmSupport = 0;
            ((SETUP_DATA*)Temp8)->BootOptionFilter = 2;//Boot Mode = UEFI
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            //((SETUP_DATA*)Temp8)->STARTUP_OPTKEYDISP = 0;//Option Keys Display = Disabled
        }
        else//Disabled
        {
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            ((SETUP_DATA*)Temp8)->CsmSupport = 1;
            ((SETUP_DATA*)Temp8)->BootOptionFilter = 0;  //Boot Mode = Auto
#endif  //#if defined CSM_SUPPORT && CSM_SUPPORT == 1
            ((SETUP_DATA*)Temp8)->LNVBootPriority = 0; // Boot Priority = UEFI First
            //((SETUP_DATA*)Temp8)->STARTUP_OPTKEYDISP = 1;//Option Keys Display = Enabled
        }
#endif  //#if defined LEMDeviceGuard_SUPPORT && LEMDeviceGuard_SUPPORT == 1
    }
    
#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    if((!MemCmp(VariableName, L"SecureBootSetup", Wcslen(L"SecureBootSetup"))) &&
      (!MemCmp(VendorGuid, &gSecureBootGuid, sizeof(EFI_GUID)))
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "    Restore SecureBootSetup \n")) ;
        
        if(LEMSpecialItemBeforeF9->OsOptimize)//Enabled
        {
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->SecureBootSupport = 1;
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->DefaultKeyProvision = LEMSpecialItemBeforeF9->DefaultKeyProvision;
        }
        else//Disabled
        {
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->SecureBootSupport = 0;
            ((SECURE_BOOT_SETUP_VAR*)Temp8)->DefaultKeyProvision = LEMSpecialItemBeforeF9->DefaultKeyProvision;
        }
    }
#endif  //#if defined SecureBoot_SUPPORT && SecureBoot_SUPPORT == 1
    
#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    if((!MemCmp(VariableName, L"NetworkStackVar", Wcslen(L"NetworkStackVar"))) &&
       (!MemCmp(VendorGuid, &gNetworkStackGuid, sizeof(EFI_GUID)))
    )
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "    Restore NetworkStackVar \n")) ;
/*        
        if(LEMSpecialItemBeforeF9->OsOptimize)//Enabled
        {
            ((NETWORK_STACK*)Temp8)->Enable = 1;
            ((NETWORK_STACK*)Temp8)->Ipv4Pxe = 1;
            ((NETWORK_STACK*)Temp8)->Ipv6Pxe = 1;
        }
        else//Disabled
        {
            //F9 behavior: 
            //Keep as the current setting when OS Optimized Defaults is disabeld.
            ((NETWORK_STACK*)Temp8)->Enable = LEMSpecialItemBeforeF9->Enable;
            ((NETWORK_STACK*)Temp8)->Ipv4Pxe = LEMSpecialItemBeforeF9->Ipv4Pxe;
            ((NETWORK_STACK*)Temp8)->Ipv6Pxe = LEMSpecialItemBeforeF9->Ipv6Pxe;
        }
*/        
    }
#endif  //#if defined NetworkStackSetupScreen_SUPPORT && NetworkStackSetupScreen_SUPPORT == 1
    }  //end LEMSpecialItemBeforeF9 != NULL
//EIP573807 [USI][Lenovo-AIO][M90a-2][Internal] Keep special items' default on F9 & CMOS clear. <<
    
//NEED OEM+ODM Porting End
//#endif  //#if defined LEM_F9_KEEP_SETUP_LINKAGE_ITEM && LEM_F9_KEEP_SETUP_LINKAGE_ITEM == 1
    
    return;
}


/**
    Procedure:   GetLEMSpecialItemDatas
    Description: 
       
    @param void
    
    @retval void
    
**/
VOID 
GetLEMSpecialItemDatas
(
        VOID
)
{
    EFI_STATUS                  Status;
    UINT32                      Attr;
    UINTN                       VariableNameSize = LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH, OldVariableNameSize;
    NVAR                        *pDefaultsBuffer = NULL;
    NVRAM_STORE_INFO            NvStore;
    CHAR16*                     VariableName = NULL;
    EFI_GUID                    VendorGuid;
    UINT32                      Attributes = 0;
    UINTN                       DataSize = 0;
    VOID*                       DataBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetLEMSpecialItemDatas start \n" )) ;
    
    //Update variable Defaults data, use for load default.
    DataSize = 0;
    Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
    if(!EFI_ERROR(Status)) return;
    
    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, DataSize, &pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
        
        Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
    }
    
    NvStore.NvramAddress = (UINT8*)pDefaultsBuffer;
    NvStore.NvramSize = DataSize;
    NvInitInfoBuffer(
        &NvStore,
        0,
        NVRAM_STORE_FLAG_NON_VALATILE
        ,NULL
    );
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VariableNameSize, &VariableName);
    OldVariableNameSize = VariableNameSize;
    VariableName[0] = L'\0';
    
    do
    { 
        Status = NvGetNextVariableName2(
                     &VariableNameSize, 
                     VariableName, 
                     &VendorGuid,
                     1, 
                     &NvStore,
                     0,
                     FALSE
                 );
        if (EFI_NOT_FOUND == Status) break;
        else if (EFI_BUFFER_TOO_SMALL == Status)
        {
            CHAR16*     OldVariableName = VariableName;
            //allocate right pool for the variable name ,and ensure the VariableName is the current name .
            Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VariableNameSize, &VariableName);
            if(EFI_ERROR(Status)) break;
            MemCpy(VariableName, OldVariableName, OldVariableNameSize);
            pSmst->SmmFreePool(OldVariableName);
            OldVariableNameSize = VariableNameSize;
            continue;
        }
        else if(EFI_SUCCESS == Status)
        {
            DataSize = 0;
            Status = pRS->GetVariable(
                              VariableName,
                              &VendorGuid,
                              NULL,
                              &DataSize,
                              DataBuffer
                          );
            if (EFI_BUFFER_TOO_SMALL == Status)
            {
                Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, DataSize, &DataBuffer);
                if(EFI_ERROR(Status))
                {
                    LEM_DEBUG (( DEBUG_INFO , "  AllocatePool %r \n",Status )) ;
                    break;
                }
                
                Status = pRS->GetVariable(
                        VariableName,
                        &VendorGuid,
                        NULL,
                        &DataSize,
                        DataBuffer);
                LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] GetVariable %S %r \n",VariableName,Status));
                if(!EFI_ERROR(Status)){
                    StoreLEMF9LoadDefaultSpecialItems(VariableName, &VendorGuid, DataBuffer);
                }
                
                if(DataBuffer) pSmst->SmmFreePool(DataBuffer);
            }
            
            VariableNameSize = OldVariableNameSize;
            Status = EFI_SUCCESS;   //re-init
        }
        else break;
    }while (1);
    
    if(VariableName) pSmst->SmmFreePool(VariableName);
    if(pDefaultsBuffer) pSmst->SmmFreePool(pDefaultsBuffer);
}


/**
    Procedure:   SetVariableToStdDefaults
    Description: 
       
    @param VOID 
    
    @retval VOID
    
**/
VOID 
SetVariableToStdDefaults
(
        VOID
)
{
    EFI_STATUS                  Status;
    UINT32                      Attr;
    UINTN                       VariableNameSize = LNV_LDF_SPECIAL_VAR_NAME_MINIMUM_LENGTH, OldVariableNameSize;
    NVAR                        *pDefaultsBuffer = NULL;
    NVRAM_STORE_INFO            NvStore;
    CHAR16*                     VariableName = NULL;
    EFI_GUID                    VendorGuid;
    UINT32                      Attributes = 0;
    UINTN                       DataSize = 0;
    VOID*                       DataBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetVariableToStdDefaults start \n" )) ;
    
    //Update variable Defaults data, use for load default.
    DataSize = 0;
    Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
    if(!EFI_ERROR(Status)) return;
    
    if(Status == EFI_BUFFER_TOO_SMALL)
    {
        Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, DataSize, &pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
        
        Status = pRS->GetVariable(L"StdDefaults", &AmiDefaultsVariableGuid, &Attr, &DataSize, pDefaultsBuffer);
        if(EFI_ERROR(Status)) return;
    }
    
    NvStore.NvramAddress = (UINT8*)pDefaultsBuffer;
    NvStore.NvramSize = DataSize;
    NvInitInfoBuffer(
        &NvStore,
        0,
        NVRAM_STORE_FLAG_NON_VALATILE
        ,NULL
    );
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VariableNameSize, &VariableName);
    OldVariableNameSize = VariableNameSize;
    VariableName[0] = L'\0';
    
    do
    { 
        Status = NvGetNextVariableName2(
                     &VariableNameSize, 
                     VariableName, 
                     &VendorGuid,
                     1, 
                     &NvStore,
                     0,
                     FALSE
                 );
        
        if (EFI_BUFFER_TOO_SMALL == Status)
        {
            CHAR16*     OldVariableName = VariableName;
            
            Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, VariableNameSize, &VariableName);
            if(EFI_ERROR(Status))
            {
                LEM_DEBUG (( DEBUG_INFO , "  AllocatePool %r \n",Status )) ;
                break;
            }
            MemCpy(VariableName, OldVariableName, OldVariableNameSize);
            pSmst->SmmFreePool(OldVariableName);
            OldVariableNameSize = VariableNameSize;
            continue;
        }
        
        else if(!MemCmp(VariableName, L"AMITSESetup", Wcslen(L"AMITSESetup")*sizeof(CHAR16))) continue;
        else if(EFI_SUCCESS == Status)
        {
            DataSize = 0;
            Status = NvGetVariable2(
                    VariableName,
                    &VendorGuid,
                    &Attributes,
                    &DataSize,
                    DataBuffer,
                    1,
                    &NvStore
                    );
            if (EFI_BUFFER_TOO_SMALL == Status)
            {
                Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, DataSize, &DataBuffer);
                if(EFI_ERROR(Status))
                {
                    LEM_DEBUG (( DEBUG_INFO , "  AllocatePool %r \n",Status )) ;
                    break;
                }
                Status = NvGetVariable2(
                        VariableName,
                        &VendorGuid,
                        &Attributes,
                        &DataSize,
                        DataBuffer,
                        1,
                        &NvStore
                        );
                if(!EFI_ERROR(Status))
                {
                    RestoreLEMF9SpecialItems(VariableName, &VendorGuid, DataBuffer);
                    pRS->SetVariable(
                            VariableName,
                            &VendorGuid,
                            Attributes,
                            DataSize,
                            DataBuffer);
                    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetVariable %S %x %r \n",VariableName,Attributes,Status));
                }
                if(DataBuffer) pSmst->SmmFreePool(DataBuffer);
            }
            
            VariableNameSize = OldVariableNameSize;
        }
        else break;
    }while (EFI_NOT_FOUND != Status);
    
    if(VariableName) pSmst->SmmFreePool(VariableName);
    if(pDefaultsBuffer) pSmst->SmmFreePool(pDefaultsBuffer);
}


/**
    Procedure:   LEMBootSequenceLoadDefault
    Description: 
       
    @param VOID
    
    @retval VOID
    
**/
VOID 
LEMBootSequenceLoadDefault
(
        VOID
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    
#if defined OemExBootOrder_SUPPORT && OemExBootOrder_SUPPORT == 1
    CHAR16                      *OemExBootOrderItemVar[] = {ExPrimaryBootOrderVarName, ExErrorBootOrderVarName,ExAutoMaticBootOrderVarName,ExManufactureBootOrderVarName};
    CHAR16                      *DefaultOemExBootOrderItemVar[] = {ExDefaultPrimayBootSeqVarName, ExDefaultErrorBootSeqVarName,ExDefaultAutoMaticBootSeqVarName,ExDefaultManufactureBootSeqVarName};
    BOOT_ORDER_ITEM             *DefaultBootOrderBuffer = NULL;
    UINTN                       i = 0, DefaultExBootOrderSize=0;
    
    
    for (i = 0; i < OEM_EX_BOOT_ORDER_NUMBER; i++){
        DefaultExBootOrderSize = 0;
        Status = pRS->GetVariable(DefaultOemExBootOrderItemVar[i],
                        &gExBootManagerGuid,
                        NULL,
                        &DefaultExBootOrderSize,
                        NULL
                      );
        if(Status == EFI_BUFFER_TOO_SMALL){
            Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, DefaultExBootOrderSize, &DefaultBootOrderBuffer);
            if(!EFI_ERROR(Status)) {
                Status = pRS->GetVariable(DefaultOemExBootOrderItemVar[i],
                                &gExBootManagerGuid,
                                NULL,
                                &DefaultExBootOrderSize,
                                DefaultBootOrderBuffer
                            );
                if(!EFI_ERROR(Status)){
                    Status = pRS->SetVariable(OemExBootOrderItemVar[i],
                                    &gExBootManagerGuid,
                                    EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                                    DefaultExBootOrderSize,
                                    DefaultBootOrderBuffer
                                );
                }
            }
            pSmst->SmmFreePool(DefaultBootOrderBuffer);
        }
    }
#endif //OemExBootOrderModule_SUPPORT
    
    return;
}


/**
    Procedure:   LEMSrdosF9LoadSetupDefault
    Description: This function will load setup default setting with command srdos(srwin) /f9.
       
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
    
**/

EFI_STATUS
LEMSrdosF9LoadSetupDefault(
    IN OUT EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   VariableSize = 0;
    UINTN                   i = 0;
    UINTN                   ComputraceSize=0;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LEMSrdosF9LoadSetupDefault entry \n"));
    
//Lenovo BIOS Setup Layout Multi-Language V3.3_20190709.xls
//Table E-1 : WMI/SRDOS/SRWIN/SREFI Behavior
//SRDOS&SRWIN&SREFI /F9 + W/O PAP + MFG_Done set; NO -> YES
//    if(!CheckDeploymentMode()) {
//        Status = CheckPAPPresentWhenMFGDoneSet(pOemSwSmiCpuState);
//        if(EFI_ERROR(Status)) return Status;
//    }
    
    Status = pSmst->SmmAllocatePool(EfiRuntimeServicesData, sizeof(LEM_SPECIAL_ITEM_BEFORE_F9), &LEMSpecialItemBeforeF9);
    if(EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "  Error !!! AllocatePool LEMSpecialItemBeforeF9 %r \n",Status)) ;
        return Status;
    }
    
    VariableSize = sizeof(LNV_ANY_PASSWORD_PRESENT);
    LnvAnyPasswordPresent.Present = 0;
    Status = pRS->GetVariable( LnvAnyPasswordPresentVarName,
                      &gLenovoGlobalVariableGuid,
                      NULL,
                      &VariableSize,
                      &LnvAnyPasswordPresent );
    LEM_DEBUG (( DEBUG_VERBOSE , "  GetVariable %r LnvAnyPasswordPresent %x \n",Status, LnvAnyPasswordPresent.Present)) ;
    
#if defined Computrace_Version && Computrace_Version == 2
    ComputraceSize = sizeof(COMPUTRACE_DATA);
    Status = pRS->GetVariable(L"ComputraceDataFlag",
                                &ComputraceDataGuid,
                                NULL,
                                &ComputraceSize,
                                &ComputraceData);
    LEM_ABT_DEBUG((DEBUG_ERROR, "SR get ComputraceDataFlag %r,%x,%x\n", Status,ComputraceData.Flag,ComputraceData.OptionState));
    
    ComputraceSize = sizeof(COMPUTRACE_GET_STATE);
    Status = pRS->GetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              &CptGetStateAtt,
                              &ComputraceSize, 
                              &CptGetState);
    LEM_ABT_DEBUG((DEBUG_ERROR, "SR get CptGetState %r, %x\n", Status,CptGetState.GetOptionState));
    
   if((ComputraceData.Flag != 1)&&(ComputraceData.OptionState != 2)){// not Active && not Permanently disable 
    CptGetState.GetOptionState = LEM_SETUP_DEFAULT_COMPUTRACE_SET;
    ComputraceSize = sizeof(COMPUTRACE_GET_STATE);
    Status = pRS->SetVariable(L"CptGetState", 
                              &CptGetStateGuid, 
                              CptGetStateAtt,
                              ComputraceSize, 
                              &CptGetState);
    LEM_ABT_DEBUG ((DEBUG_VERBOSE, "Set CptGetState : %r\n",Status));
  } 
    
#endif 
    
    
    
    
    for (i = 0; BeforeSrToolF9LoadDefault[i] != NULL; BeforeSrToolF9LoadDefault[i++]()); 
    
#if LEM_DEBUG_ENABLE
    LEM_DEBUG (( DEBUG_VERBOSE , "  list F9LoadDefaultSpecialItems table \n")) ;
    for(i=0; F9LoadDefaultSpecialItems[i].Name; i++)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] F9LoadDefaultSpecialItems[%d] %S \n",i, F9LoadDefaultSpecialItems[i].Name));
    }
#endif
    
    GetLEMSpecialItemDatas();
    
#if LEM_DEBUG_ENABLE
    for(i=0; F9LoadDefaultSpecialItems[i].Name; i++)
    {
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] F9LoadDefaultSpecialItems[%d] %S,%x \n",i, F9LoadDefaultSpecialItems[i].Name,F9LoadDefaultSpecialItems[i].OriginalData));
    }
#endif
    
    SetVariableToStdDefaults();
    LEMBootSequenceLoadDefault();
    
    for (i = 0; AfterSrToolF9LoadDefault[i] != NULL; AfterSrToolF9LoadDefault[i++]()); 
    
    if (EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX = 0x80000000;
    
    return Status;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
