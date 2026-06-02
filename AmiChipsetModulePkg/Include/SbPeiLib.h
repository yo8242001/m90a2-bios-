//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbPeiLib.h
    South Bridge PEI Library header file, define all the South
    Bridge Function prototype in this file. 

**/

#ifndef __SB_PEI_LIB_H__ // To Avoid this header get compiled twice
#define __SB_PEI_LIB_H__

#ifdef __cplusplus
extern "C" {
#endif

BOOLEAN AmiIsCmosBad (
    IN EFI_PEI_SERVICES         **PeiServices,
    IN EFI_PEI_CPU_IO_PPI       *CpuIo 
);

EFI_STATUS AmiSbUpdateBootMode (
    IN CONST EFI_PEI_SERVICES   **PeiServices
);


VOID ProgramSbSubId(
    IN EFI_PEI_SERVICES         **PeiServices,
    IN EFI_PEI_PCI_CFG2_PPI     *PciCfg
);

VOID ProgramMeSubId (
  IN EFI_PEI_SERVICES         **PeiServices,
  IN EFI_PEI_PCI_CFG2_PPI     *PciCfg        
);


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 

