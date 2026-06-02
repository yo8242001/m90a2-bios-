//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>


EFI_STATUS
AmiGetBoardInfo (
  OUT UINT16          *BoardId
  )
{
  *BoardId = PcdGet16(PcdBoardId);

  DEBUG ((DEBUG_ERROR, "AmiGetBoardInfo:: Got Board ID: 0x%x  \n", *BoardId));
  return EFI_SUCCESS;
}

EFI_STATUS
AmiSetBoardInfo (
  IN UINT16          BoardId
  )
{
  PcdSet16(PcdBoardId, BoardId);

  DEBUG ((DEBUG_ERROR, "AmiSetBoardInfo:: Set Board ID: 0x%x  \n", BoardId));
  return EFI_SUCCESS;
}
