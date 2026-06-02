//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <This File's Name>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************

#include <Efi.h>
#include <Uefi.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DxeServicesLib.h>


#define LEM_COMPUTRACE10_ROM_SECTION_GUID \
    {0x31e5caf3, 0xa471, 0x4e73, 0x9f, 0x93, 0x6f, 0x59, 0xdd, 0x44, 0x24, 0xf1}


/**
  Application entry point.

  Arguments:
    ImageHandle    The image handle.
    SystemTable    The system table.

  Retruns:
    EFI_OUT_OF_RESOURCES   There is not enough pool memory to allocate.
    EFI_INVALID_PARAMETER  One of the parameters passed to EFI
                           functions has invalid value.
    EFI_NOT_FOUND          
    EFI_SUCCESS            
**/
EFI_STATUS
EFIAPI
ChkPerdiscptEntry(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    UINT8                   *Data = NULL;
    UINTN                   DataSize = 0;
    EFI_GUID                gComputrace10ROMSection = LEM_COMPUTRACE10_ROM_SECTION_GUID;
    
    
    Print(L"Check Computrace permanently disabled v2.0 \n");
    Print(L"Notice: if srefi.efi /perdiscpt runned this power cycle, reset system and check again \n\n");
    
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >>*   
//-    Status = GetSectionFromAnyFv (&gComputrace10ROMSection, EFI_SECTION_RAW, 0, &Data, (UINTN*)&DataSize);
    Status = GetSectionFromAnyFv (&gComputrace10ROMSection, EFI_SECTION_PE32, 0, &Data, (UINTN*)&DataSize);
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. <<*
    if(!EFI_ERROR(Status))
    {
        //Print(L"  Computrace efiinstnats.efi present in rom \n");
        
        if(Data[0] == 0xFF && Data[1] == 0xFF && Data[2] == 0xFF && Data[3] == 0xFF &&
           Data[4] == 0xFF && Data[5] == 0xFF && Data[6] == 0xFF && Data[7] == 0xFF)
        {
            Print(L"  Success: Computrace had been permanently disabled! \n");
        }
        else
        {
            
            Print(L"  Error: Computrace was not permanently disabled! \n");
        }
    }
    else
    {
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. >>*   
        //- Print(L"  Success: Computrace had been permanently disabled! \n");
        Print(L"  Error occured when get computrace section from any FV ! \n");
        //- Print(L"  Computrace efiinstnats.efi not present in rom \n");
//EIP588117	[USI][Lenovo-AIO][M90a-2]LEM/ESA/Innovation Minimum Patch List - 0105. <<*
        Print(L"  please check if Computrace module be removed when build bios \n");
    }
    
    return EFI_SUCCESS;
}
