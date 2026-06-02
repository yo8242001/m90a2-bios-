//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Efi.h>
#include <token.h>
#include <AmiDxeLib.h>
#include <Library\PciLib.h>
#include <Protocol\PciIo.h>
#include<Include\Pci.h>
#include <Library\LEMPOSTFlagLib.h>
#include <Library\LEMBoardIdsLib.h>
#include <LEMNECWlanDidvidElink.h>

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)
UINT32 NECWlanDidvidList[] =
{
    NEC_WLAN_DIDVID_LIST
    //must item, end
    0xffffffff
};

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

/**
    IsNECWlanVidDid

    @param UINT32 WirelessVidDid

    @retval void

**/
void
IsNECWlanVidDid(
    IN UINT32 WirelessVidDid
)
{
    UINTN                       i = 0;
    
    
    for(i=0; ; i++)
    {
        if(NECWlanDidvidList[i] == 0xffffffff)  break;  //end
        
        if(NECWlanDidvidList[i] == WirelessVidDid)
        { 
            LEM_DEBUG (( DEBUG_VERBOSE, "  NECWlan found \n"));
            SetLEMNECWlanPresent(1);
        }
    }
    
    return;
}

/**
    This function is the entry point for this DXE. This function
    initializes the CRB

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

**/
EFI_STATUS EFIAPI OemDetectWLAN (
        IN EFI_HANDLE       ImageHandle,
        IN EFI_SYSTEM_TABLE *SystemTable )
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINTN                   HandleCount;
    EFI_HANDLE              *Handles;
    EFI_PCI_IO_PROTOCOL     *PciIo;
    UINTN                   Index;
    UINT32                  WirelessVidDid = 0;
    
    
    InitAmiLib(ImageHandle, SystemTable);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM][NECWlanInfo] OemDetectWLAN entry \n"));
    
    //init, can't skip or return before here. or Setup\Devices\"WireLess Lan" will show up
    SetLEMNECWlanPresent(0);
    
    //if not NEC, skip here
    if(!IsNecBoardId()) return Status;
    
    Status = pBS->LocateHandleBuffer (
                      ByProtocol,
                      &gEfiPciIoProtocolGuid,
                      NULL,
                      &HandleCount,
                      &Handles
                  );
    if (EFI_ERROR(Status))
    {
        return Status;
    }
    
    for(Index = 0; Index < HandleCount; Index ++)
    {
        Status = pBS->HandleProtocol (
                          Handles[Index],
                          &gEfiPciIoProtocolGuid,
                          (VOID **) &PciIo
                          );
        if (EFI_ERROR(Status))
        {
            continue;
        }
        
        Status = PciIo->Pci.Read (PciIo, EfiPciIoWidthUint32, 0, 1, &WirelessVidDid);
        if(!EFI_ERROR(Status))
        {
            IsNECWlanVidDid(WirelessVidDid);
        }
    }
    
    return Status;
}


//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
