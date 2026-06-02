/**
    The function is used to update the policy for tiny5

    @param PeiServices  An indirect pointer to the PEI Services Table published by the PEI Foundation.
    @param PchPolicy    The SI PreMem Policy instance
    @param BoardId      An unsigned integer represent the board id.
    @retval EFI_SUCCESS Update complete.
                     
**/

///////////////////////////////////////////////////////////////////////////////
/// Include(s)

#include <Ppi/SiPolicy.h>
#include <Library/DebugLib.h>
#include <Token.h>
#include <Library/PchInfoLib.h>
#include <Library/SataLib.h>
#include <Library/PchPolicyLib.h>
#include <ConfigBlock/HsioPcieConfig.h>

/**
    The function is used to configure pch policy for tiny5

    @param PeiServices  An indirect pointer to the PEI Services Table published by the PEI Foundation.
    @param PchPolicy    The SI PreMem Policy instance
    @param BoardId      An unsigned integer represent the board id.
    @retval EFI_SUCCESS Update complete.
                     
**/
EFI_STATUS
EFIAPI
AmiOemUpdatePeiPchPolicyPreMem( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_PREMEM_POLICY_PPI *SiPreMemPolicy,
    IN UINT16                   BoardId
)
{
/*
    PCH_HSIO_SATA_PREMEM_CONFIG *HsioSataPreMemConfig;
    PCH_HSIO_PCIE_PREMEM_CONFIG *HsioPciePreMemConfig;
    UINTN                       PortIndex = 0;
    UINT32                      SataCtrlIndex;
    UINT8                       MaxSataPorts;
    UINT8                       MaxPciePorts;
    EFI_STATUS                  Status;
    
    Status = GetConfigBlock ((VOID *) SiPreMemPolicy, &gHsioPciePreMemConfigGuid, (VOID *) &HsioPciePreMemConfig);
    ASSERT_EFI_ERROR (Status);
    
    MaxPciePorts = GetPchMaxPciePortNum ();
    for (PortIndex = 0; PortIndex < MaxPciePorts; PortIndex++) {
        if ( PortIndex == 6) {
            HsioPciePreMemConfig->Lane[PortIndex].HsioTxGen2DeEmph3p5Enable = TRUE;
            HsioPciePreMemConfig->Lane[PortIndex].HsioTxGen2DeEmph3p5 = 1;
        }
    }   
    
    for (SataCtrlIndex = 0; SataCtrlIndex < GetPchMaxSataControllerNum (); SataCtrlIndex++) {
        HsioSataPreMemConfig = GetPchHsioSataPreMemConfig (SiPreMemPolicy, SataCtrlIndex);
        MaxSataPorts = GetPchMaxSataPortNum (SataCtrlIndex);
        for (PortIndex = 0; PortIndex < MaxSataPorts; PortIndex++) {
            if( PortIndex == 2 ){
                HsioSataPreMemConfig->PortLane[PortIndex].HsioRxGen2EqBoostMagEnable = TRUE;
                HsioSataPreMemConfig->PortLane[PortIndex].HsioRxGen2EqBoostMag = 3;
            }            
        }
    }
*/
    return EFI_SUCCESS;
}

/**
    The function is used to configure pch policy for tiny5

    @param PeiServices  An indirect pointer to the PEI Services Table published by the PEI Foundation.
    @param PchPolicy    The SI PreMem Policy instance
    @param BoardId      An unsigned integer represent the board id.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdatePeiPchPolicy( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_POLICY_PPI        *SiPolicy,
    IN UINT16                   BoardId
)
{
/*
    EFI_STATUS                  Status;
    PCH_PM_CONFIG               *PmConfig;
    USB_CONFIG                  *PchUsbConfig;    
    UINTN                       PortIndex = 0;

    Status = GetConfigBlock((VOID *) SiPolicy, &gPmConfigGuid, (VOID *) &PmConfig);
    ASSERT_EFI_ERROR(Status);
    Status = GetConfigBlock ((VOID *)SiPolicy, &gUsbConfigGuid, (VOID *)&PchUsbConfig);
    ASSERT_EFI_ERROR (Status);
    
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_INFO, "Fail to get PchUsbConfig, Skip updating PchUsbConfig\n"));
        return Status;
    }
    
    for (PortIndex = 0; PortIndex < GetPchXhciMaxUsb3PortNum (); PortIndex++) {
        PchUsbConfig->PortUsb30[PortIndex].HsioTxDeEmphEnable = TRUE;
        PchUsbConfig->PortUsb30[PortIndex].HsioTxDeEmph = 1;
    }
    
    for (PortIndex = 0; PortIndex < GetPchXhciMaxUsb2PortNum (); PortIndex++) {
        if( PortIndex == 0 || PortIndex == 6 ) {
            PchUsbConfig->PortUsb20[PortIndex].Afe.Pehalfbit = 0 ;
            PchUsbConfig->PortUsb20[PortIndex].Afe.Petxiset = 4 ;
            PchUsbConfig->PortUsb20[PortIndex].Afe.Txiset = 0 ;  
        }
        else if( PortIndex == 1 || PortIndex == 5 ) {
            PchUsbConfig->PortUsb20[PortIndex].Afe.Pehalfbit = 0 ;
            PchUsbConfig->PortUsb20[PortIndex].Afe.Petxiset = 5 ;
            PchUsbConfig->PortUsb20[PortIndex].Afe.Txiset = 0 ;  
        }
        else if( PortIndex == 2 || PortIndex == 3 || PortIndex == 4 || PortIndex == 7 || PortIndex == 8 ) {
            PchUsbConfig->PortUsb20[PortIndex].Afe.Pehalfbit = 0 ;
            PchUsbConfig->PortUsb20[PortIndex].Afe.Petxiset = 3 ;
            PchUsbConfig->PortUsb20[PortIndex].Afe.Txiset = 2 ;  
        }
    }
 */
    return EFI_SUCCESS;
}
