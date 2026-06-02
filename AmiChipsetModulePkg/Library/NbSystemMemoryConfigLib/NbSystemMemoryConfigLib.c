//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbSystemMemoryConfigLib.c
    This header file define North bridge System Memory Interface Override
    function and the necessary structures

*/

// Module specific Includes
#include <Efi.h>
#include <Token.h>
#include <Include/ConfigBlock.h>
#include <MemoryConfig.h>
#include <ConfigBlock/SaMiscPeiPreMemConfig.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PcdLib.h>
#include <Library/NbSystemMemoryConfigLib.h>
#include <Library/DebugLib.h>
#include <PolicyUpdateMacro.h>
#include <MemoryConfig.h>
#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspmUpd.h>
#endif

BOOLEAN
SaMemoryDownInfoOverride (
  VOID
  );

EFI_STATUS
NbMemoryConfigurationUpdate (
    IN OUT VOID       *pMiscConfig,
    IN OUT VOID       *pMemConfigNoCrc,
    IN OUT VOID       *FspmUpd
)
{
#if defined(MRC_MEMORY_DOWN_SUPPORT) && (MRC_MEMORY_DOWN_SUPPORT == 1)
  SA_MISC_PEI_PREMEM_CONFIG   *MiscPeiPreMemConfig = (SA_MISC_PEI_PREMEM_CONFIG*) pMiscConfig;
  MEMORY_CONFIG_NO_CRC        *MemConfigNoCrc = (MEMORY_CONFIG_NO_CRC*) pMemConfigNoCrc;
  SA_MEMORY_RCOMP             *RcompData;
  UINTN                       Index;
  UINT16                      MemorySpdDataLen;
  
  RcompData = NULL;

#if (FixedPcdGetBool(PcdFspModeSelection) == 0) || (FSP_WRAPPER_ENABLE == 0)
  RcompData = MemConfigNoCrc->RcompData;
#endif

  DEBUG ((DEBUG_INFO, "NbMemoryConfigurationUpdate - START\n"));
  
  /************************************************************************************/
  /** Customers can override this function to pass their System Memory Configuration **/
  /************************************************************************************/
  if (SaMemoryDownInfoOverride()) {
    DEBUG ((DEBUG_INFO, "MemoryDownInfoOverride() Success!\n"));
  }
  
  //
  // DDR RCOMP resistors and target values
  // - RCOMP target values for DqOdt, DqDrv, CmdDrv, CtlDrv, ClkDrv
  //
  if (PcdGet32 (PcdMrcRcompTarget)) {
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.RcompTarget, (VOID *)RcompData->RcompTarget, (VOID *)(UINTN)PcdGet32 (PcdMrcRcompTarget), sizeof (UINT16) * SA_MRC_MAX_RCOMP_TARGETS);
  }

  //
  // DQS byte swizzling between CPU and DRAM.
  //
  if (PcdGet32 (PcdMrcDqsMapCpu2Dram)) {
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.DqsMapCpu2DramCh0, (VOID *)MemConfigNoCrc->DqsMap, (VOID *)(UINTN)PcdGet32 (PcdMrcDqsMapCpu2Dram), sizeof (UINT8) * SA_MC_MAX_CHANNELS * SA_MC_MAX_BYTES_NO_ECC);
  }
  
  if (PcdGet32 (PcdMrcDqByteMap)) {
    COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.DqByteMapCh0, (VOID *)MemConfigNoCrc->DqByteMap, (VOID *)(UINTN)PcdGet32 (PcdMrcDqByteMap), sizeof (UINT8) * SA_MC_MAX_CHANNELS * SA_MRC_ITERATION_MAX * 2);
  }

  DEBUG ((DEBUG_INFO, "PcdSpdPresent is %x\n", PcdGetBool (PcdSpdPresent)));
  if (!PcdGetBool (PcdSpdPresent)) {
    for (Index = 0 ; Index < MEM_CFG_MAX_SOCKETS; Index++) {
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.SpdAddressTable[Index], MiscPeiPreMemConfig->SpdAddressTable[Index], 0x0);
    }
    
    if (PcdGet32 (PcdMrcSpdData)) {
      MemorySpdDataLen = PcdGet16 (PcdMrcSpdDataSize);
      COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr00, (VOID *)MemConfigNoCrc->SpdData->SpdData[0][0], (VOID *)(UINTN)PcdGet32 (PcdMrcSpdData), MemorySpdDataLen);
      COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr01, (VOID *)MemConfigNoCrc->SpdData->SpdData[0][1], (VOID *)(UINTN)PcdGet32 (PcdMrcSpdData), MemorySpdDataLen);
      COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr10, (VOID *)MemConfigNoCrc->SpdData->SpdData[1][0], (VOID *)(UINTN)PcdGet32 (PcdMrcSpdData), MemorySpdDataLen);
      COPY_POLICY ((VOID *)((FSPM_UPD *) FspmUpd)->FspmConfig.MemorySpdPtr11, (VOID *)MemConfigNoCrc->SpdData->SpdData[1][1], (VOID *)(UINTN)PcdGet32 (PcdMrcSpdData), MemorySpdDataLen);
    }
  }

  DEBUG ((DEBUG_INFO, "NbMemoryConfigurationUpdate - END\n"));

#endif // MRC_MEMORY_DOWN_SUPPORT

  return EFI_SUCCESS;
}

