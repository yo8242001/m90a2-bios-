//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file CpuCspLib.h
    Header file for Cpu Csp Lib.

**/

#ifndef __CPULIB_H__
#define __CPULIB_H__


#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    EFI_STATUS_CODE_DATA    DataHeader;
    UINT32                  Bist;
} AMI_STATUS_CODE_CPU_BIST_DATA;

#pragma pack(push, 1)

typedef struct {
    UINT32 HeaderVersion;
    UINT32 UpdateRevision;
    UINT32 Date;
    UINT32 CpuSignature;
    UINT32 Checksum;
    UINT32 LoaderRevison;
    UINT32 Flags:8;
    UINT32 RV3:24;
    UINT32 DataSize;
    UINT32 TotalSize;
    UINT32 RV4[3];
} MICROCODE_HEADER;

typedef struct {
    UINT32  CpuSignature;
    UINT32  Flags;
    UINT32  Checksum;
} PROC_SIG;

typedef struct {
    UINT32      Count;
    UINT32      Checksum;
    UINT8       Rsv[12];
    PROC_SIG    ProcSig[1];
} MICROCODE_EXT_PROC_SIG_TABLE;

#pragma pack(pop)

// {CD541D77-6699-4b36-A31E-1AA4C5D5B946}
#define AMI_STATUS_CODE_CPU_BIST_DATA_GUID \
    {0xcd541d77, 0x6699, 0x4b36, 0xa3, 0x1e, 0x1a, 0xa4, 0xc5, 0xd5, 0xb9, 0x46}

#define AMI_INT_MICROCODE_VAR_DATA_GUID \
    {0xeda41d22, 0x7729, 0x5b91, 0xb3, 0xee, 0xba, 0x61, 0x99, 0x21, 0xce, 0xfa}

#define AMI_INT_MICROCODE_ADDR_VARIABLE L"IntUcode"

typedef struct {
    UINT32      Version;
    UINT32      UcodeAddr;
    UINT32      Rsv0;
    UINT32      Rsv1;
} AMI_INT_MICROCODE_DATA;

UINT64  ReadMsr (UINT32 Msr);
VOID    ReadWriteMsr(UINT32 Msr, UINT64 Value, UINT64 Mask);
VOID    CPULib_CpuID(UINT32 CpuIDIndex, UINT32 * RegEAX, UINT32 * RegEBX,
                UINT32 * RegECX, UINT32 * RegEDX);
UINT32  GetCpuSignature();
UINT32  AmiGetCpuFamily(UINT32 CpuSignature);
UINT32  GetCpuModel(UINT32 CpuSignature);
UINT32  GetCpuPlatformId();
UINT32  GetCpuGroup();
UINT32  GetSmrrBaseMsr();
UINT8   GetCacheSharedThreads(IN UINT8 Level);
UINT8   NumSupportedCpuThreads();
UINT8   NumSupportedThreadsPerCore();
UINT8   NumSupportedCpuCores();
UINT8   NumCpuCores();
UINT8   NumLogicalCpus();
UINT32  GetMaximumTurboFrequency();
BOOLEAN AmiIsHtEnabled();
BOOLEAN IsHt0();
BOOLEAN IsCore0();
BOOLEAN IsXDSupported();
BOOLEAN IsEistSupported();
BOOLEAN AmiIsTurboModeSupported();
BOOLEAN IsFullUnlockCpuSuuported();
BOOLEAN IsXeTdpLimitSupported();
BOOLEAN IsXECoreRatioLimitSupported();
BOOLEAN IsLimitCpuidSupported();
BOOLEAN IsMachineCheckSupported();
BOOLEAN IsEnergyPerfBiasSupported();
BOOLEAN IsCxInterruptFilteringSupported();
BOOLEAN IsCxStateSupported(UINT8 CstateIndex);
BOOLEAN AmiIsVmxSupported();
BOOLEAN AmiIsSmxSupported();
BOOLEAN IsSmrrSupported();
BOOLEAN IsX64Supported();
BOOLEAN AmiIsAesSupported();
BOOLEAN IsCtdpSupported();
BOOLEAN IsTccActProgSupported();
BOOLEAN AmiIsHwpSupported ();
UINT8 	AmiIsTimedMwaitSupported ();
BOOLEAN AmiIsSgxSupported();
UINT32  GetPrmrrSupportSize();

BOOLEAN CPULib_IsVmxEnabled();
BOOLEAN CPULib_IsSmxEnabled();
BOOLEAN CPULib_IsSmrrEnabled();
BOOLEAN CPULib_IsLocalApicEnabled();
BOOLEAN CPULib_IsLocalX2ApicEnabled();
BOOLEAN CPULib_IsFeatureControlLocked();
UINT32  NumberOfCpuSocketsPopulated();
VOID    CPULib_DisableInterrupt();
VOID    CPULib_EnableInterrupt();
BOOLEAN CPULib_GetInterruptState();
UINT64  ReadRtdsc();
VOID*   CPULib_FindMicrocode();
UINT32  CPULib_GetMicrocodeVer();

/**
  Get Microcode Information.

  @param[in]  Fv                         The address of FV that include microcode
  @param[out] MicrocodePatchAddress      The address of Microcode
  @param[out] MicrocodeFfsAddress        The address of Microcode FFs
  @param[out] MicrocodePatchRegionSize   The region size of Microcode

  @retval TRUE   The Microcode region is returned.
  @retval FALSE  No Microcode region.
**/
BOOLEAN
GetMicrocodeInformation (
  IN VOID   *Fv,
  OUT VOID  **MicrocodePatchAddress,
  OUT VOID  **MicrocodeFfsAddress,
  OUT UINTN *MicrocodePatchRegionSize
  );

/**
    Get Microcode patch size

    @param Address  Point to microcode address

    @retval UINT32  Microcode size

**/
UINT32
EFIAPI
GetMicrocodeSize(
    IN MICROCODE_HEADER *MicrocodeAddress
);

#ifdef __cplusplus
}
#endif
#endif

