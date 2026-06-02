//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file MemoryErrorReportPpi.h
    This header file contains the PPI definition for the NB.

**/

#ifndef _PEI_MEMORY_ERROR_REPORT_PPI_H_
#define _PEI_MEMORY_ERROR_REPORT_PPI_H_

//85226559-0def-48d8-a8c9-b746d6a4df01
#define AMI_MEMORY_ERROR_REPORT_PPI_GUID \
  { 0x85226559, 0x0def, 0x48d8, 0xa8, 0xc9, 0xb7, 0x46, 0xd6, 0xa4, 0xdf, 0x01 }

typedef struct _PEI_MEMORY_ERROR_REPORT_PPI  PEI_MEMORY_ERROR_REPORT_PPI;

typedef
EFI_STATUS
(EFIAPI *PEI_AMI_MEMORY_ERROR_READ) (
  IN      EFI_PEI_SERVICES              **PeiServices,  ///< Pointer to PeiServices
  IN      PEI_MEMORY_ERROR_REPORT_PPI   *This,          ///< Pointer to the PPI structure
  IN OUT  UINT32                        MemErrData      ///< Memory Error Data Buffer
);

struct _PEI_MEMORY_ERROR_REPORT_PPI {
    PEI_AMI_MEMORY_ERROR_READ           AmiMemoryErrorRead;
};

extern EFI_GUID gAmiMemoryErrorReportPpiGuid;
#endif

