//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file FvBb1Pei.c
    FV_BB1 PEIM implementation

*/

#include <PiPei.h>
#include <Token.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/FirmwareVolumeInfo.h>
#include <Library/DebugLib.h>
#include <Library/AmiCspFlashLib.h>
#include <Library/AmiRomLayoutLib.h>

/**
    Entry point of the ReportFv Module.
  
    This module provides the interfaces for reporting FVs in Pei.
  
    @param  FileHandle  Handle of the file being invoked.
    @param  PeiServices Describes the list of possible PEI Services.
  
    @retval EFI_SUCESS  The entry point of DXE IPL PEIM executes successfully.
    @retval Others      Some error occurs during the execution of this function.
**/
EFI_STATUS
EFIAPI
FvBb1PeiEntryPoint (
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
    )
{
    AMI_ROM_AREA                *Area;
    EFI_FIRMWARE_VOLUME_HEADER  *FvHeader;

    for(Area = AmiGetFirstRomArea(); Area != NULL; Area = AmiGetNextRomArea(Area))
    {
        if(!IsTopSwapOn()) {
            switch (Area->Address) {
                case (UINTN)FV_BB_BACKUP_BASE:
                case (UINTN)FV_FSP_T_BACKUP_ADDRESS:
                case (UINTN)FV_FSP_M_T_BACKUP_ADDRESS:
                case (UINTN)FV_FSP_S_BACKUP_ADDRESS:
                case (UINTN)FV_BB_AFTER_MEMORY_BACKUP_ADDRESS:
                    DEBUG((DEBUG_INFO, "Set ROM_AREA_FV_NON_CRITICAL attribute while Area->Address is 0x%x\n", Area->Address));
                    Area->Attributes |= (UINT32)(AMI_ROM_AREA_NON_CRITICAL);
                    break;
                default:
                    break;
            }
        } else {
            FvHeader = (EFI_FIRMWARE_VOLUME_HEADER*)FV_FSP_S_BACKUP_ADDRESS;
            if((FvHeader->Signature == EFI_FVH_SIGNATURE) && (FvHeader->FvLength == (UINT64)FV_FSP_S_BACKUP_SIZE)) {
                switch (Area->Address) {
                    case (UINTN)FV_BB_BASE:
                        DEBUG((DEBUG_INFO, "Clear ROM_AREA_FV_PEI attribute while Area->Address is 0x%x\n", Area->Address));
                        Area->Attributes &= (UINT32)~(AMI_ROM_AREA_FV_PEI);
                        break;
                    case (UINTN)FV_BB_BACKUP_BASE:
                        Area->Attributes |= (UINT32)(AMI_ROM_AREA_FV_PEI | AMI_ROM_AREA_FV_DXE | AMI_ROM_AREA_VITAL);
                        PcdSet32S(PcdFspmBaseAddress, FV_FSP_M_T_BACKUP_ADDRESS);
                        PcdSet32S(PcdFspsBaseAddress, FV_FSP_S_BACKUP_ADDRESS + 0x70);
                        break;
                    case (UINTN)FV_FSP_S_BACKUP_ADDRESS:
                        Area->Attributes |= (UINT32)(AMI_ROM_AREA_FV_DXE2);
                        break;
                    case (UINTN)FV_BB_AFTER_MEMORY_BACKUP_ADDRESS:
                        Area->Attributes |= (UINT32)(AMI_ROM_AREA_FV_DXE);
                        break;
                    case (UINTN)FV_FSP_S_BASE:
                        Area->Attributes &= (UINT32)~(AMI_ROM_AREA_FV_DXE2);
                        break;
                    case (UINTN)FV_BB_AFTER_MEMORY_BASE:
                        Area->Attributes &= (UINT32)~(AMI_ROM_AREA_FV_DXE);
                        break;
                    default:
                        break;
                }
            } else {
                switch (Area->Address) {
                    case (UINTN)FV_BB_BACKUP_BASE:
                    case (UINTN)FV_FSP_T_BACKUP_ADDRESS:
                    case (UINTN)FV_FSP_M_T_BACKUP_ADDRESS:
                    case (UINTN)FV_FSP_S_BACKUP_ADDRESS:
                    case (UINTN)FV_BB_AFTER_MEMORY_BACKUP_ADDRESS:
                        DEBUG((DEBUG_INFO, "Set ROM_AREA_FV_NON_CRITICAL attribute while Area->Address is 0x%x\n", Area->Address));
                        Area->Attributes |= (UINT32)(AMI_ROM_AREA_NON_CRITICAL);
                        break;
                    default:
                        break;
                }              
            }
        }
    }

    return EFI_SUCCESS;
}
