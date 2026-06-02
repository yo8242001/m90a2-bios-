-------------------------------------------------------
-------------------------------------------------------
---------------Setup Item Linkage ReadMe---------------
-------------------------------------------------------
-------------------------------------------------------


[Spec Version]  Lenovo Desktop Win8 BIOS Design v1.4.doc

1>  gSetupItemLinkageTseProtocolGuid for
        Setup Item Callback && Setup F9 function
    ELINK {
        DeviceGuard_Linkage_Tse_List
        CredentialGuard_Linkage_Tse_List
    }
    
    
    gSetupItemLinkageSmmProtocolGuid for SMM Item Callback function
    gSetupItemLinkageDxeProtocolGuid for POST Item Callback function
    ELINK {
        DeviceGuard_Linkage_Dxe_Smm_List
        CredentialGuard_Linkage_Dxe_Smm_List
    }
    
2>  
    
    
    