//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSetupValueHookPeiLib.c
    AmiSetupValueHookPeiLib library to update Setup Value during Pei.

**/

#include <Token.h>
#include <Pei.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Library/DebugLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/AmiOemSetupValueHookPeiLib.h>
#include <Setup.h>
#include <CachedVariableLib.h>
#include <AmiCspVariables.h>
#include <AmiFlashRestorePolicyData.h>
#if PLATFORM_DEBUG_CONSENT_DEFAULT != 0
#include <TraceHubConfig.h>
#include <ConfigBlock/SiPreMemConfig.h>
#include <DciConfig.h>
#endif

#if defined(FlashRestorePeiPolicyData_SUPPORT) && FlashRestorePeiPolicyData_SUPPORT == 1    
/**
    Update Setup value to keep specific bios setting after flash bios.

    @param  VOID
    @retval EFI_SUCCESS Update complete.
                     
**/
EFI_STATUS
EFIAPI
AmiRestoreSetupValuePei(
    VOID
)
{
    EFI_GUID                        AmiSbSetupGuid = AMI_SB_SETUP_GUID;
    AMI_SB_SETUP                    AmiSbSetupPtrHob;
    EFI_STATUS                      Status;
    UINTN                           VariableSize;
    UINT32                          Counter;  
    FLASH_RESTORE_SETUP_POLICY      FlashRestoreSetupPolicy;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *VariableServices;
	UINT32      					Index;
      
    Status = PeiServicesLocatePpi(
                 &gEfiPeiReadOnlyVariable2PpiGuid, // GUID
                 0,                                // INSTANCE
                 NULL,                             // EFI_PEI_PPI_DESCRIPTOR
                 (VOID **)&VariableServices        // PPI
                 );
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    VariableSize= sizeof(AMI_SB_SETUP);
    
    Status = GetCachedVariable(AMI_SB_SETUP_NAME, &AmiSbSetupGuid, &VariableSize, &AmiSbSetupPtrHob);
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    VariableSize = sizeof(UINT32);
    Status = VariableServices->GetVariable (
                                   VariableServices,
                                   Monotonic,
                                   &gAmiGlobalVariableGuid,
                                   NULL,
                                   &VariableSize,
                                   &Counter
                                   ); 
    if (EFI_ERROR(Status) && Status == EFI_NOT_FOUND) {
        VariableSize = sizeof(FLASH_RESTORE_SETUP_POLICY);
        Status = VariableServices->GetVariable (
                                       VariableServices,
                                       FlashRestoreSetupPolicyName,
                                       &gFlashRestoreSetupPolicyGuid,
                                       NULL,
                                       &VariableSize,
                                       &FlashRestoreSetupPolicy
                                       );  
        if (!EFI_ERROR(Status)) {
#if Restore_SATA_MODE_SUPPORT            
            AmiSbSetupPtrHob.SataInterfaceMode = FlashRestoreSetupPolicy.SataInterfaceMode;
			for(Index = 0; Index < PCH_MAX_PCIE_ROOT_PORTS; Index++)
			{
			    AmiSbSetupPtrHob.RstPcieRemapEnabled[Index] = FlashRestoreSetupPolicy.RstPcieRemapEnabled[Index];
			}
			AmiSbSetupPtrHob.HybridStorageMode = FlashRestoreSetupPolicy.HybridStorageMode;
#endif              
            //
            // Update Setup values
            //
            VariableSize = sizeof(AMI_SB_SETUP); 
            Status = SetCachedVariable(AMI_SB_SETUP_NAME, &AmiSbSetupGuid, VariableSize, &AmiSbSetupPtrHob);
        }
    }
   
    return EFI_SUCCESS;;
}
#endif

/**
    Ami hook library to update Setup values during PreMem

    @param  VOID
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiUpdateSetupValuePreMem(
    VOID
)
{
    EFI_STATUS                         Status;
#if PLATFORM_DEBUG_CONSENT_DEFAULT != 0
    CONST EFI_PEI_SERVICES             **PeiServices;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI    *VariableServices;
    EFI_GUID                           EfiSetupGuid = SETUP_GUID;
    UINTN                              Size;
    UINT8                              InitSetupFlag;
    AMI_CPU_SETUP                      CpuDataHob;
    EFI_GUID                           CpuSetupGuid = AMI_CPU_SETUP_GUID;
    UINTN                              CpuVariableSize = sizeof(AMI_CPU_SETUP);
    AMI_NB_SETUP                       SaDataHob;
    EFI_GUID                           SaSetupGuid = AMI_NB_SETUP_GUID;
    UINTN                              SaVariableSize = sizeof(AMI_NB_SETUP);
    AMI_SB_SETUP                       PchDataHob;
    EFI_GUID                           PchSetupGuid = AMI_SB_SETUP_GUID;
    UINTN                              PchVariableSize = sizeof(AMI_SB_SETUP);
    BOOLEAN                            SkitInitDebugConsent = FALSE;
    
    PeiServices = GetPeiServicesTablePointer ();
    
    Status = PeiServicesLocatePpi (
                        &gEfiPeiReadOnlyVariable2PpiGuid,
                        0,
                        NULL,
                        (VOID **) &VariableServices
                        );
    if(!(EFI_ERROR(Status))){
        // Check whether first boot
        Size = sizeof (InitSetupFlag);
        Status = VariableServices->GetVariable(
                                    VariableServices,
                                    L"InitSetupVariable",
                                    &EfiSetupGuid,
                                    NULL,
                                    &Size,
                                    &InitSetupFlag
                                    );
    }

    if(Status == EFI_NOT_FOUND){
        Status = GetCachedVariable(AMI_SB_SETUP_NAME, &PchSetupGuid, &PchVariableSize, &PchDataHob);
        if((EFI_ERROR(Status))){
            DEBUG ((DEBUG_ERROR, "Get PchSetup Fail. Status = %r\n", Status));
            SkitInitDebugConsent = TRUE;
        }

        Status = GetCachedVariable(AMI_NB_SETUP_NAME, &SaSetupGuid, &SaVariableSize, &SaDataHob);
        if((EFI_ERROR(Status))){
            DEBUG ((DEBUG_ERROR, "Get SaSetup Fail. Status = %r\n", Status));
            SkitInitDebugConsent = TRUE;
        }

        Status = GetCachedVariable(AMI_CPU_SETUP_NAME, &CpuSetupGuid, &CpuVariableSize, &CpuDataHob);
        if((EFI_ERROR(Status))){
            DEBUG ((DEBUG_ERROR, "Get CpuSetup Fail. Status = %r\n", Status));
            SkitInitDebugConsent = TRUE;
        }
        if (!SkitInitDebugConsent) {
            //
            // Common settings for PDC enabled/disabled
            //
            SaDataHob.CpuTraceHubMemReg0Size      = TraceBuffer8M;
            SaDataHob.CpuTraceHubMemReg1Size      = TraceBuffer8M;
            PchDataHob.PchTraceHubMemReg0Size     = TraceBuffer8M;
            PchDataHob.PchTraceHubMemReg1Size     = TraceBuffer8M;
            //
            // Common settings for PDC enabled
            //
            PchDataHob.DciEn                      = TRUE;
            PchDataHob.DciModphyPg                = TRUE;
            PchDataHob.DciDbcMode                 = DciDbcNoChange;
            SaDataHob.CpuTraceHubMode             = TraceHubModeHostDebugger;
            PchDataHob.PchTraceHubMode            = TraceHubModeHostDebugger;
            //
            // Enabeld DebugInterface
            //
            CpuDataHob.DebugInterfaceEnable       = TRUE;

            switch (PLATFORM_DEBUG_CONSENT_DEFAULT) {
                case ProbeTypeUsb2Dbc:
                    PchDataHob.DciDbcMode      = DciDbcBoth;
                    break;

                case ProbeTypeUsb3Dbc:
                    PchDataHob.DciDbcMode      = DciDbcUsb3;
                    break;
    
                case ProbeType2WireDciOob:
                    SaDataHob.CpuTraceHubMode  = TraceHubModeDisabled;
                    PchDataHob.PchTraceHubMode = TraceHubModeDisabled;
                    break;

                case ProbeTypeDciOob:
                    PchDataHob.DciModphyPg    = FALSE;
                    break;

                default:
                    break;
            }

            Status = SetCachedVariable(AMI_SB_SETUP_NAME, &PchSetupGuid, PchVariableSize, &PchDataHob);
            if((EFI_ERROR(Status))){
                DEBUG ((DEBUG_ERROR, "Set PchSetup Fail. Status = %r\n", Status));
            }

            Status = SetCachedVariable(AMI_NB_SETUP_NAME, &SaSetupGuid, SaVariableSize, &SaDataHob);
            if((EFI_ERROR(Status))){
                DEBUG ((DEBUG_ERROR, "Set SaSetup Fail. Status = %r\n", Status));
            }

            Status = SetCachedVariable(AMI_CPU_SETUP_NAME, &CpuSetupGuid, CpuVariableSize, &CpuDataHob);
            if((EFI_ERROR(Status))){
                DEBUG ((DEBUG_ERROR, "Set CpuSetup Fail. Status = %r\n", Status));
            }
        }
    }
#endif
/*
    EFI_GUID    EfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupDataPtrHob;
    UINTN       VariableSize= sizeof(SETUP_DATA);
        
    Status = GetCachedVariable(L"Setup", &EfiSetupGuid, &VariableSize, &SetupDataPtrHob);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
       
    Status = SetCachedVariable(L"Setup", &EfiSetupGuid, VariableSize, &SetupDataPtrHob);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
*/
    
    Status = AmiOemUpdateSetupValuePreMem();
    
    return Status;
}

/**
    Ami hook library to update Setup values during Pei

    @param  VOID
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiUpdateSetupValuePei(
    VOID
)
{
    EFI_STATUS  Status;
/*
    EFI_GUID    EfiSetupGuid = SETUP_GUID;
    SETUP_DATA  SetupDataPtrHob;
    UINTN       VariableSize= sizeof(SETUP_DATA);
    
    Status = GetCachedVariable(L"Setup", &EfiSetupGuid, &VariableSize, &SetupDataPtrHob);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
      
    Status = SetCachedVariable(L"Setup", &EfiSetupGuid, VariableSize, &SetupDataPtrHob);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
*/
#if defined(FlashRestorePeiPolicyData_SUPPORT) && FlashRestorePeiPolicyData_SUPPORT == 1    
    Status = AmiRestoreSetupValuePei();
#endif    
    Status = AmiOemUpdateSetupValuePei();
    
    return Status;
}

