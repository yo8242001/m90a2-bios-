//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
DefinitionBlock (
        "Amd.aml",
        "SSDT",
        1,
        "AmdRef",
        "AmdTabl",
        0x1000
        ){       

External(P8XH, MethodObj) 
#if defined(ASL_SGTPV_ASL_DEBUG) && (ASL_SGTPV_ASL_DEBUG ==1)
#define P8DB(arg0, arg1, arg2) P8XH (0, arg1) P8XH (1, arg0) sleep(arg2)
#else
#define P8DB(arg0, arg1, arg2) 
#endif

External(ASL_PCI_SCOPE, DeviceObj)
External(ASL_SG_ULT_RP_NUM, DeviceObj)
External(ASL_IGPU_SCOPE, DeviceObj)
External(ASL_PCI_SCOPE.HGON, MethodObj)
External(ASL_PCI_SCOPE.HGOF, MethodObj)
External(ASL_PCI_SCOPE.HGPI, MethodObj)
External(ASL_PCI_SCOPE.HGPO, MethodObj)
External(ASL_DGPUPCH_SCOPE, DeviceObj)
//External(\DSEL)
//External(\ESEL)
//External(\SSEL)

#define NV_OP_SUPPORT 0
Include("PchSsdtElink.asl")

} // end SSDT       

