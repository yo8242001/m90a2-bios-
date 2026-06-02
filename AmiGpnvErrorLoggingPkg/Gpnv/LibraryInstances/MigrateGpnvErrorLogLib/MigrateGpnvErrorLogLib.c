//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************


/** @file MigrateGpnvErrorLogLib.c
    Function to Disable the GPNV error logging

**/

//---------------------------------------------------------------------------

#include <Library/SmmServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Protocol/GpnvRedirProtocol.h>
#include <Protocol/FlashProtocol.h>
#include <Protocol/SmiFlash.h>
#include <Library/BaseMemoryLib.h>
#include <SmbiosElog.h>
#include <AmiRomLayout.h>
#include <Token.h>

#define ROM_LAYOUT_SIGNATURE SIGNATURE_32('R', 'O', 'M', 'L')

EFI_SMBIOS_ELOG_INSTANCE_DATA   *gSmbiosElogPrivateData = NULL;

/** Section added for locating out GPNV protocol
  
    @param  VOID
    
    @return EFI_STATUS
    @retval EFI_SUCCESS   - If protocol is found
    @retval Status        - Error status if protocol not found
 **/

EFI_STATUS LocateGpnvProtocol (VOID)
{
    EFI_STATUS                  Status;
    UINTN                       HandleBufferSize = 0;
    EFI_SM_ELOG_REDIR_PROTOCOL  *RedirectProtocol;
    EFI_HANDLE                  *HandleBuffer = NULL;
    UINTN                       HandleCount = 0;
    
    //
    // Get all Redir Elog handles.
    //
    Status = gSmst->SmmLocateHandle (
                    ByProtocol,
                    &gEfiRedirElogProtocolGuid,
                    NULL,
                    &HandleBufferSize,
                    HandleBuffer );
    if (EFI_ERROR(Status)) {
        if (Status == EFI_BUFFER_TOO_SMALL) {
            //
            // Allocate memory for Handle buffer
            //
            HandleBuffer = AllocatePool (HandleBufferSize);
            if (HandleBuffer == NULL) {
                return EFI_OUT_OF_RESOURCES;
            }
            Status = gSmst->SmmLocateHandle (
                        ByProtocol,
                        &gEfiRedirElogProtocolGuid,
                        NULL,
                        &HandleBufferSize,
                        HandleBuffer );
            if (EFI_ERROR(Status)) {
                if (HandleBuffer != NULL) {
                    FreePool (HandleBuffer);
                }
                return Status;
            }
        }
        else 
            return Status;
    }
    HandleCount = HandleBufferSize/sizeof(EFI_HANDLE);
    while (HandleCount > 0) {
        Status = gSmst->SmmHandleProtocol (
                    (EFI_SM_ELOG_REDIR_PROTOCOL*)(HandleBuffer[HandleCount-1]),
                    &gEfiRedirElogProtocolGuid,
                    (VOID **)&RedirectProtocol );
        //
        // Check for the GPNV interface and disable the GPNV error logging support
        //
        if ( (!EFI_ERROR(Status)) && (RedirectProtocol != NULL) ) {
            gSmbiosElogPrivateData = (EFI_SMBIOS_ELOG_INSTANCE_DATA *)RedirectProtocol;
            if (gSmbiosElogPrivateData->StartAddress == (UINT8 *)LOCAL_EVENT_LOG_PHY_ADDR) {
                return EFI_SUCCESS;
            }
        }
        HandleCount--;
    }
    return EFI_NOT_FOUND;
}

/** It is end of flash update handler. It updates Old log from RAM to Flash area.
    It gets control when flashing is completed through AFU

    @param  VOID

    @return VOID
 **/

VOID MigrateGpnvFlashArea (VOID)
{
	EFI_STATUS                      Status;

    if (gSmbiosElogPrivateData == NULL) {
        DEBUG((DEBUG_ERROR,"%a Failed due to Invalid pointers\n",__FUNCTION__));
        return;
    }
    
    if (gSmbiosElogPrivateData->IsGPNVAreaFlashed == TRUE) {
        Status = RecordMemoryCopyDifferencesToFlash( gSmbiosElogPrivateData, 0,(UINT32)(gSmbiosElogPrivateData->EndAddress - gSmbiosElogPrivateData->StartAddress));
        DEBUG((DEBUG_INFO, "\n MigrateGpnvFlashArea %r \n",Status));
    }
}

/** It is end handler. It updates SmbiosElogPrivateData with new Rom layout if it is flashed during
    Flash update. It gets control on each SMI genrated by AFU tool.
    
    @param  VOID

    @return VOID
 **/
 
VOID MigrateRomLayout (
  UINT8 Data,
  UINT64 pInfoBlock
  )
{
	EFI_STATUS                      Status = EFI_SUCCESS;
    AMI_ROM_LAYOUT_HEADER           *RomLayoutHdr;
    AMI_ROM_AREA                    *RomLayout ;
    EFI_GUID                        GpnvGuid = gAmiGpnvRomLayoutGuid;
    UINTN                           Index;

    if (Data != 0x25)
        return;
    
    RomLayoutHdr = (AMI_ROM_LAYOUT_HEADER*)&((INFO_BLOCK *)pInfoBlock)->Blocks[1];

    if (RomLayoutHdr->Signature != ROM_LAYOUT_SIGNATURE) {
        return;
    }

    Status = LocateGpnvProtocol();
    if (EFI_ERROR(Status))
        return;
    
    RomLayout = (AMI_ROM_AREA*)((UINT8*)RomLayoutHdr + sizeof(AMI_ROM_LAYOUT_HEADER)); 

    // Reduce number of bytes used for header information
    for (Index = 0; Index < RomLayoutHdr->NumberOfDescriptors; Index++, RomLayout++) {
         if (CompareGuid(&RomLayout->Guid, &GpnvGuid)) {
             if (gSmbiosElogPrivateData->StartAddress != (UINT8 *)RomLayout->Address) {
                 gSmbiosElogPrivateData->NextAddress = (UINT8 *)(RomLayout->Address + gSmbiosElogPrivateData->NextAddress - gSmbiosElogPrivateData->StartAddress);
                 gSmbiosElogPrivateData->StartAddress = (UINT8 *)RomLayout->Address;
             }
             if (gSmbiosElogPrivateData->EndAddress != ((UINT8 *)RomLayout->Address + RomLayout->Size - 1)) {
                 gSmbiosElogPrivateData->EndAddress = (UINT8 *)RomLayout->Address + RomLayout->Size - 1;
             }
             gSmbiosElogPrivateData->IsGPNVAreaFlashed = TRUE;
         }
     }
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
