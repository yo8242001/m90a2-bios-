//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
Scope(ASL_DGPUPCH_SCOPE)
{   
    
//<AMI_PHDR_START>
//------------------------------------------------------------------------
//
// Procedure:    _ON
//
// Description:  dGPU power ON control method
//
//-------------------------------------------------------------------------
//<AMI_PHDR_END>    
    Method(_ON,0,Serialized)
    {
        ASL_PCI_SCOPE.HGON()
        //Ask OS to do a PnP rescan
        Notify(ASL_SG_ULT_RP_NUM,0)                      
    }

//<AMI_PHDR_START>
//------------------------------------------------------------------------
//
// Procedure:    _OFF
//
// Description:  dGPU power OFF control method
//
//-------------------------------------------------------------------------
//<AMI_PHDR_END>    
    Method(_OFF,0,Serialized)
    {
        ASL_PCI_SCOPE.HGOF()

        //Ask OS to do a PnP rescan
        Notify(ASL_SG_ULT_RP_NUM,0)
    }

} // end Scope(ASL_DGPUPCH_SCOPE)

