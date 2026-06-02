//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file AmiCpuFeaturesDxe.c
    Creat Cpu features information for cpu setup use.

**/

#include "AmiCpuFeaturesDxe.h"
#include "CpuSetupFeature.h"

AMICPU_SETUP_FEATURES  gCpuSetupFeatures;

/**
    Fill in cpu features data. 
 
    @param VOID

    @retval VOID
**/

VOID InitCpuFeatures()
{
    
    EFI_STATUS  Status;
    UINT8 		PowerUnit;
    VOID		*FirstHob = NULL;
    AMI_CPU_INTERNAL_INFO_HOB *CpuInternalHob = NULL;

    gBS->SetMem(&gCpuSetupFeatures, sizeof(gCpuSetupFeatures), 0);     //Initialize features to 0.      
    //   
    //Init Cpu features for setup item usage
    //    
    gCpuSetupFeatures.XDBitAvailable = IsXDSupported();
    gCpuSetupFeatures.HTAvailable = NumSupportedThreadsPerCore() > 1;
    gCpuSetupFeatures.MultiCoreAvailable = NumSupportedCpuCores() > 1;
    gCpuSetupFeatures.VTAvailable = AmiIsVmxSupported();
    gCpuSetupFeatures.LimitCpuidAvailable = IsLimitCpuidSupported();
    gCpuSetupFeatures.MultiSocketAvailable = 0;
    gCpuSetupFeatures.MultiSocketPopulated = 0;
    gCpuSetupFeatures.LocalX2ApicAvailable = FALSE;
    gCpuSetupFeatures.NumCores = NumCpuCores();
    gCpuSetupFeatures.CpuGroup =  (UINT8)GetCpuGroup();   
    gCpuSetupFeatures.SmxAvailable = AmiIsSmxSupported();
    gCpuSetupFeatures.ChipsetTxtAvailable = FALSE;
    if (gCpuSetupFeatures.SmxAvailable == 1) {
        UINT32  Data32;

        Data32      = CheckSmxCapabilitiesOnChipset ();
        if ((Data32 & BIT0) != 0) {
            gCpuSetupFeatures.ChipsetTxtAvailable = TRUE;
        }
    }

    gCpuSetupFeatures.XECoreRatioLimitAvailable = IsXECoreRatioLimitSupported();
    gCpuSetupFeatures.CurrentLimitAvailable = FALSE;
    gCpuSetupFeatures.PwrLimitAvailable = IsXeTdpLimitSupported();
    gCpuSetupFeatures.TccActivationAvailable = IsTccActProgSupported();
    gCpuSetupFeatures.EistAvailable = IsEistSupported();
    gCpuSetupFeatures.TurboModeAvailable = AmiIsTurboModeSupported();
    gCpuSetupFeatures.C3Available = IsCxStateSupported(C3_STATE);
    gCpuSetupFeatures.C6Available = IsCxStateSupported(C6_STATE);
    gCpuSetupFeatures.C7Available = IsCxStateSupported(C7_STATE);   
    gCpuSetupFeatures.C8Available = IsCxStateSupported(C8_STATE);
    gCpuSetupFeatures.C9Available = IsCxStateSupported(C9_STATE);
    gCpuSetupFeatures.C10Available = IsCxStateSupported(C10_STATE);
    gCpuSetupFeatures.AesAvailable = AmiIsAesSupported();
    gCpuSetupFeatures.MaximumTurboFrequency = GetMaximumTurboFrequency();

    //Because Cpuid function 1 ecx[25] Aes feature will change with Aes disable/enable status, get Aes feature before RC override it.
    FirstHob = GetHobList ();
    if (FirstHob) {
        CpuInternalHob = GetNextGuidHob (&gAmiCpuInternalInfoHobGuid, FirstHob);
        if (CpuInternalHob != NULL) {
            gCpuSetupFeatures.AesAvailable = CpuInternalHob->AesAvailable;
        }
    }

    gCpuSetupFeatures.cTDPAvailable = IsCtdpSupported();
    gCpuSetupFeatures.PkgCStateDemotionAvailable = TRUE;
	gCpuSetupFeatures.FivrAvailable = FALSE;
	gCpuSetupFeatures.SgxSupported = AmiIsSgxSupported();
	gCpuSetupFeatures.PrmrrSupportSize = (UINT8)GetPrmrrSupportSize();
	gCpuSetupFeatures.HwpAvailable = AmiIsHwpSupported();
#ifdef BIOS_GUARD_SUPPORT_FLAG    
    if ( !((AsmReadMsr64 (MSR_PLATFORM_INFO) & B_MSR_PLATFORM_INFO_PFAT_ENABLE_MASK) &&
               (AsmReadMsr64 (MSR_PLAT_FRMW_PROT_CTRL) & B_MSR_PLAT_FRMW_PROT_CTRL_PFAT_ENABLE_MASK)) ) {
        gCpuSetupFeatures.DebugInterfaceSelection = TRUE;
    } else {
        gCpuSetupFeatures.DebugInterfaceSelection = FALSE;    
    }
#endif    
    gCpuSetupFeatures.TjMax = (UINT8)(AsmReadMsr64 (MSR_TEMPERATURE_TARGET) >> 16 & 0xff);
    
    PowerUnit=(UINT8)(AsmReadMsr64(MSR_PACKAGE_POWER_SKU_UNIT) & 0xf);    
    gCpuSetupFeatures.CpuTdp = (UINT16)((AsmReadMsr64 (MSR_PACKAGE_POWER_SKU) & 0x7fff) >> PowerUnit );

    Status = gRT->SetVariable(
                L"AmiCpuSetupFeatures",
                &gAmiSetupVariableGuid,
                EFI_VARIABLE_BOOTSERVICE_ACCESS,
                sizeof(gCpuSetupFeatures),
                &gCpuSetupFeatures
            );

	if( EFI_ERROR(Status) )
		DEBUG ((DEBUG_ERROR, "Set Ami Cpu feature error = %r\n", Status));
}    

/**
    DXE Entry Point for Ami CpuFeatures Driver.
 
    @param ImageHandle Image handle of the loaded driver
    @param EFI_SYSTEM_TABLE SystemTable - Pointer to the System Table 

    @retval EFI_STATUS Return EFI status
**/

EFI_STATUS EFIAPI AmiCpuFeaturesDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{ 
    InitCpuFeatures();
    return EFI_SUCCESS;
}
