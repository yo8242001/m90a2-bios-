//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <This File's Name>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#include "VmdVrocVolumeInfo.h"

/**
  The user Entry Point for Application.

  @param[in] ImageHandle    The firmware allocated handle for the EFI image.
  @param[in] SystemTable    A pointer to the EFI System Table.

  @retval    EFI_SUCCESS    The entry point is executed successfully.
  @retval    other          Some error occurs when executing this entry point.

**/
EFI_STATUS EFIAPI VmdVrocVolumeInfo(
    IN EFI_HANDLE          ImageHandle,
    IN EFI_SYSTEM_TABLE  * SystemTable
)
{
    EFI_HANDLE                  *pHandleBuf = NULL;
    UINTN                       nHandles = 0;
    UINTN                       nIdx = 0;
    EFI_STATUS                  nStatus = EFI_SUCCESS;
    VROC_VOLUME_INFO_PROTOCOL   *result = NULL;
    
    Print(L"\nIntel(R) VROC Volume Info Protocol Example.\n\n");
    
    Print(L"Searching for RSTE_VOLUME_INFO_PROTOCOL instances...\n");
    
    nStatus = gBS->LocateHandleBuffer(
                            ByProtocol,
                            &gEfiVROCVolumeInfoProtocolGuid,
                            NULL,
                            &nHandles,
                            &pHandleBuf);
    
    if (nStatus == EFI_OUT_OF_RESOURCES)
    {
        Print(L"ERROR: There is not enough pool memory to store the matching results.\n");
        return nStatus;
    }
    
    if (nStatus == EFI_INVALID_PARAMETER)
    {
        Print(L"ERROR: One of the parameters has an invalid value.\n");
        return nStatus;
    }
    
    if (nStatus == EFI_NOT_FOUND)
    {
        Print(L"No instance of VROC volume info protocol was found.\n");
        return nStatus;
    }
    
    Print(L"Found %d instances.\n\n", nHandles);
    for (nIdx = 0; nIdx < nHandles; nIdx++)
    {
        if (pHandleBuf[nIdx])
        {
            Print(L"[%d] Opening RSTE_VOLUME_INFO_PROTOCOL.\n", nIdx);
            
            nStatus = gBS->OpenProtocol(
                            pHandleBuf[nIdx],
                            &gEfiVROCVolumeInfoProtocolGuid,
                            (void**)&result,
                            ImageHandle,
                            NULL,
                            EFI_OPEN_PROTOCOL_BY_HANDLE_PROTOCOL);
            
            if (nStatus == EFI_INVALID_PARAMETER)
            {
                Print(L"[%d] ERROR: One of the parameters has an invalid value.\n", nIdx);
                continue;
            }
            
            if (nStatus == EFI_ACCESS_DENIED || nStatus == EFI_ALREADY_STARTED)
            {
                Print(L"[%d] ERROR: Already opened with BY_DRIVER or EXCLUSIVE attribute.\n", nIdx);
                continue;
            }
            
            if (result)
            {
                UINT64 sizeInBytes = result->TotalBlocks * result->BlockSize;
                
                Print(L"[%d] \n",nIdx);
                Print(L"%s \n",result->VendorID);
                Print(L"%s \n",result->ProductID);
                Print(L"(%s) \n",result->VolumeName);

                Print(L"      Total blocks: %ld\n", result->TotalBlocks);
                Print(L"        Block size: %d\n",  result->BlockSize);
                Print(L"     Size in bytes: %ld\n", sizeInBytes);
                Print(L"        Raid Level: %d\n",  result->RaidLevel);
             
                switch (result->VolumeType)
                {
                    case VROC_VOLUME_SATA:
                        Print(L"       Volume Type: SATA\n");
                        break;
                    case VROC_VOLUME_sSATA:
                        Print(L"       Volume Type: SSATA\n");
                        break;
                    default:
                        Print(L"       Volume Type: VROC\n");
                        break;
                }
            } else {
                Print(L"[%d] ERROR: No interface returned.\n", nIdx);
            }
            
            Print(L"[%d] Closing VROC_VOLUME_INFO_PROTOCOL.\n\n", nIdx);
            
            gBS->CloseProtocol(
                    pHandleBuf[nIdx],
                    &gEfiVROCVolumeInfoProtocolGuid,
                    ImageHandle,
                    NULL);
        }
    }
    
    gBS->FreePool(pHandleBuf);
    
    return EFI_SUCCESS;
}
