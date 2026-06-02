//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file CpuPei.c
    This file is the main CPU PEI component file. This component utilizes
    CPU I/O & PCI CFG PPI to publish early CPU Init PPI which can be used
    by NB PEI to load itself.  Also this file contains a CPU init routine
    to be executed in permanent memory present environment. This is handled
    by issuing a notifyPPI on permanent memory PPI.

**/

#include "CpuPei.h"
#include "CpuPeiInterface.h"

typedef struct _CPU_BIST_HOB {
    EFI_HOB_GENERIC_HEADER   Header;
    EFI_GUID                 Name;
    UINT32                   ApicId;
    UINT32                   BIST;    
} CPU_BIST_HOB;

// Setup GUID variables for installing, locating and notifying PPIs
EFI_GUID gAmiCpuinfoHobGuid             = AMI_CPUINFO_HOB_GUID;
EFI_GUID gAmiStatusCodeCpuBistDataGuid  = AMI_STATUS_CODE_CPU_BIST_DATA_GUID;

/**
    Report the BIST Status Code.

    @param PeiServices pointer to PEI services.
    @param CpuinfoHob A pointer to cpu information HOB.
    @param NumCpus Number of cpu.

    @retval VOID
**/

VOID ReportBistStatusCodes(IN CONST EFI_PEI_SERVICES **PeiServices, IN CPUINFO_HOB *CpuInfoHob, IN UINT32 NumCpus)
{
    UINT32 i;
    AMI_STATUS_CODE_CPU_BIST_DATA BistData;

    BistData.DataHeader.HeaderSize = sizeof(EFI_STATUS_CODE_DATA);
    BistData.DataHeader.Size = sizeof(UINT32);
    CopyMem(&BistData.DataHeader.Type, &gAmiStatusCodeCpuBistDataGuid, sizeof(EFI_GUID));

    for (i = 0; i < NumCpus; ++i) {        
        if ( CpuInfoHob->Cpuinfo[i].BIST != 0 ) {
            DEBUG ((DEBUG_INFO, "CpuInfo[%x].BIST = %x \n", i, CpuInfoHob->Cpuinfo[i].BIST));
            BistData.Bist = CpuInfoHob->Cpuinfo[i].BIST;

            (*PeiServices)->ReportStatusCode(
                PeiServices,
                EFI_ERROR_CODE| EFI_ERROR_MAJOR,
                PEI_CPU_SELF_TEST_FAILED,
                CpuInfoHob->Cpuinfo[i].ApicId,
                NULL,
                (EFI_STATUS_CODE_DATA*)&BistData
            );
        }
    }
}

/**
    Create CPU Hob and fill in default data.

    @param PeiServices pointer to PEI services.
    @param NumCpus Number of cpu.

    @retval CPUINFO_HOB Cpu information hob.
**/

CPUINFO_HOB * CreateCpuHobWithDefaults(IN CONST EFI_PEI_SERVICES **PeiServices, IN UINT8 NumCpus)
{
    CPUINFO_HOB *CpuinfoHob;
    EFI_STATUS  Status;
    UINT32      RegEax;
    UINT32      RegEbx;
    UINT32      RegEcx;
    UINT32      RegEdx;
    UINT8       i;
    VOID        *FirstHob;
    CPU_BIST_HOB *SecBistHob = NULL;

    //Create hob for storing Cpu Data
    Status = (**PeiServices).CreateHob(PeiServices,
        EFI_HOB_TYPE_GUID_EXTENSION,
        //NOTE: sizeof(CPUINFO_HOB) already includes size of one CPUINFO structure
        sizeof(CPUINFO_HOB) + (NumCpus - 1) * sizeof(CPUINFO),
        (VOID**)&CpuinfoHob
    );
    ASSERT_EFI_ERROR (Status);

    CpuinfoHob->EfiHobGuidType.Name = gAmiCpuinfoHobGuid;
    CpuinfoHob->CpuCount = NumCpus;
    CpuinfoHob->NodeCount = NUMBER_CPU_SOCKETS;
    CpuinfoHob->CacheLineSize = 64;
    
    CpuinfoHob->TsegAddress = NBGetTsegBase();
    CpuinfoHob->TsegSize = TSEG_SIZE;

    for(i = 0; i < NumCpus; ++i) {
        CpuinfoHob->Cpuinfo[i].Valid    = FALSE;
        CpuinfoHob->Cpuinfo[i].Disabled = FALSE;
        CpuinfoHob->Cpuinfo[i].BIST     = 0;
		CpuinfoHob->Cpuinfo[i].ApicVer = MmioRead8((UINTN)(LOCAL_APIC_BASE + APIC_VERSION_REGISTER));
    }
//Save BSP features to CpuinfoHob
    AsmCpuid(0x01, &RegEax, &RegEbx, &RegEcx, &RegEdx);
    CpuinfoHob->CpuFeatures.FeatureEcx = RegEcx;
    CpuinfoHob->CpuFeatures.FeatureEdx = RegEdx;

    AsmCpuid(0x80000001, &RegEax, &RegEbx, &RegEcx, &RegEdx);
    CpuinfoHob->CpuFeatures.ExtFeatureEax = RegEax;
    CpuinfoHob->CpuFeatures.ExtFeatureEbx = RegEbx;
    CpuinfoHob->CpuFeatures.ExtFeatureEcx = RegEcx;
    CpuinfoHob->CpuFeatures.ExtFeatureEdx = RegEdx;

    (*PeiServices)->GetHobList(PeiServices, (VOID**)&FirstHob);
    if (!FirstHob) ASSERT_EFI_ERROR (EFI_NOT_FOUND);
    
    SecBistHob = GetNextGuidHob (&gEfiHtBistHobGuid, FirstHob);
    if (SecBistHob != NULL) {
        CpuinfoHob->Cpuinfo[SecBistHob->ApicId].BIST = SecBistHob->BIST;       
    }
    
    return CpuinfoHob;
}

/**
    AMI CPU PEI driver entry

    @param FfsHeader pointer to image FFS file
    @param PeiServices pointer to PEI services

    @retval EFI_STATUS Return EFI status.
**/

EFI_STATUS EFIAPI CpuPeiEntry(
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    CPUINFO_HOB         *CpuinfoHob;
    UINT32              NumCpus; 


	NumCpus = (UINT32)((UINT8)AsmReadMsr64(MSR_CORE_THREAD_COUNT));	
	
    CpuinfoHob = CreateCpuHobWithDefaults(PeiServices, (UINT8)NumCpus);

    CpuinfoHob->BspNo = 0;

    ReportBistStatusCodes(PeiServices, CpuinfoHob, NumCpus);
 
    return EFI_SUCCESS;
}
