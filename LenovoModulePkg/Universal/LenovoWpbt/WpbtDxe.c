//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file WpbtDxe.c
    Main WpbtDxe Driver File. It has WpbtDxe Driver entry point.

**/

#include <WpbtDxe.h>
#include <AmiProtocol.h>
#include <LEMAcpi.h>
#include <Library\LEMComputraceLib.h>


EFI_GUID UserModeApplicationBinaryGuid[] = {PE32_BINARY_GUID_LIST {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }};
TYPE1_COMMAND_ARGUMENTS CommandLineArguments[] = {TYPE1_COMMAND_LINE_ARGUMENTS_LIST NULL};

#define LEM_WPBT_OEM_CREATOR_ID 0x57544241  //"ABTW" "WTBA"
#define LEM_WPBT_OEM_CREATOR_REV 0x00010010

/**
  This function is used to initial the WPBT header.

  @param[in out]    Table      A point to the WPBT table.
  @param[in out]    Page       The size of the WPBT table.

**/
VOID WpbtTableHeaderInit(
  IN OUT ACPI_WINDOWS_PPLATFORM_BINARY_DESCRIPTION_TABLE *Table, 
  IN UINTN Page)
{
    UINT8 Index;
    UINT8 ACPI_OEM_ID[6]     = CONVERT_TO_STRING(LENOVO_ACPI_OEM_ID);   //LEM_WPBT_OEM_ID = "ABT-NT"
    UINT8 ACPI_OEM_TBL_ID[8] = CONVERT_TO_STRING(LENOVO_ACPI_OEM_TBL_ID);   //LEM_WPBT_OEM_TABLE_ID = "ABT-WPBT"
    
    
    Table->Header.Signature = EFI_ACPI_5_1_PLATFORM_BINARY_TABLE_SIGNATURE;

    Table->Header.Length = (UINT32)EFI_PAGES_TO_SIZE(Page);
    Table->Header.Revision = 0x1;
    Table->Header.Checksum = 0x0;
    
    for(Index = 0;Index < 6;Index++)
    {
        ((UINT8 *)(Table->Header.OemId))[Index] = ACPI_OEM_ID[Index];
    }
    
    for(Index = 0;Index < 8;Index++)
    {
        ((UINT8 *)(Table->Header.OemTblId))[Index] = ACPI_OEM_TBL_ID[Index];
    }
    
    Table->Header.OemRev = LEM_WPBT_OEM_REVISION;   //DO NOT MODIFY THE VALUE, OR WILL CAUSE SMART USB PROTECTION FUNCTION FAIL
    Table->Header.CreatorId = CREATOR_ID_AMI;   //LEM_WPBT_OEM_CREATOR_ID
    Table->Header.CreatorRev = CREATOR_REV_MS;  //LEM_WPBT_OEM_CREATOR_REV
    
    return;
}

/**
  This is function is used to get the binary command line arguments.

  @param[in out]    CommandArgements      A point to the binary command line arguments.
  @param[in out]    Length                The size of the command line arguments.

**/
VOID
CheckCommandLineArguments(
  IN CHAR16 **CommandArgements, 
  IN UINT16 *Length)
{
    UINT8   ArgumentsIndex = 0;
    UINT16  ArgumentsCount = 0;
    
    
    *Length = 0;
    
    for(ArgumentsIndex = 0;;ArgumentsIndex++)
    {
        if((CommandLineArguments[ArgumentsIndex].Arguments) == NULL) break;
    }
    ArgumentsCount = ArgumentsIndex;
    
    if(ArgumentsCount == 0) {
        return;
    }
    
    //TODO
    for(ArgumentsIndex = 0;ArgumentsIndex < ArgumentsCount-1;ArgumentsIndex++) {
        *CommandArgements = CommandLineArguments[ArgumentsIndex].Arguments;
        *Length = (UINT16)StrSize(CommandLineArguments[ArgumentsIndex].Arguments);
    }
    
    return;
}

/**
  This is function is to use Firmware Volume protocol to find the binary image. 

  @param[in out]    Ptr      A point to the binary.
  @param[in out]    Size     The size of the binary.

**/
EFI_STATUS
CheckPe32Binary(
  IN OUT VOID **Ptr,
  IN OUT UINTN *Size
)
{
    EFI_STATUS                      Status;
    EFI_HANDLE                      *HandleBuffer;
    UINTN                           HandleCount;
    UINT8                           HandleIndex;
    UINT8                           BinaryIndex;
    UINT32                          AuthStatus;
    UINT16                          BinaryCount = sizeof(UserModeApplicationBinaryGuid) / sizeof (EFI_GUID);
    EFI_FIRMWARE_VOLUME2_PROTOCOL   *FvProtocol;
    VOID                            *Buffer = 0;
    UINTN                           BufferSize = 0;

    if(BinaryCount <= 1) {
        *Size = 0;
        return EFI_NOT_FOUND;
    }

    Status = gBS->LocateHandleBuffer(
            ByProtocol,
            &gEfiFirmwareVolume2ProtocolGuid,
            NULL,
            &HandleCount,
            &HandleBuffer
            );
    if(EFI_ERROR(Status)) {
        return Status;
    }

    for(HandleIndex = 0;HandleIndex < HandleCount;HandleIndex++){
        Status = gBS->HandleProtocol(
                HandleBuffer[HandleIndex],
                &gEfiFirmwareVolume2ProtocolGuid,
                (VOID **)&FvProtocol
                );
        if(EFI_ERROR(Status)) {
        } else {
            for(BinaryIndex = 0;BinaryIndex < BinaryCount-1;BinaryIndex++) {
                Status = FvProtocol->ReadSection(
                        FvProtocol,
                        &UserModeApplicationBinaryGuid[BinaryIndex],
                        EFI_SECTION_PE32,
                        0x0,
                        &Buffer,
                        &BufferSize,
                        &AuthStatus
                        );
                if (!EFI_ERROR (Status)) {
                    break;
                }
            }
        }
    }
    
    *Ptr = Buffer;
    *Size = BufferSize;
    
    return Status;
}

/**
    Install Acpi Wpbt Table
    
    @param EFI_EVENT Event
    @param VOID *Context
    
    @retval VOID

**/
VOID InstallAcpiWpbtTable(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
    EFI_ACPI_TABLE_PROTOCOL                         *AcpiTablleProtocol = NULL;
    EFI_ACPI_SUPPORT_PROTOCOL                       *gEfiAcpiSupport = 0;
    UINTN                                           TableHandle = 0;
    EFI_STATUS                                      Status = EFI_SUCCESS;
    EFI_PHYSICAL_ADDRESS                            Memory;
    ACPI_WINDOWS_PPLATFORM_BINARY_DESCRIPTION_TABLE *Wpbt = NULL;
    UINTN                                           Page;
    UINTN                                           TableKey = 0;
    VOID                                            *Buffer = NULL;
    UINTN                                           BufferSize = 0;
    UINT8                                           *BinaryData = NULL;
    CHAR16                                          *StringBuffer = NULL;
    CHAR8                                           *Para = NULL;
    UINT16                                          CommandLength = 0;
    TYPE1_COMMAND_LINE_ARGUMENTS                    *Type1Arguments = NULL;
    UINT64                                          ValueUint64;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] InstallAcpiWpbtTable entry \n"));
    
    if(Event) pBS->CloseEvent (Event);
    
    if(!GetPerDisCptInRom())
    {
#if defined(Computrace_Version) && (Computrace_Version == 2)
        LEM_DEBUG (( DEBUG_VERBOSE, "  computrace 2.0, need this module install Wpbt for smart usb \n"));
        return;
#else
        LEM_DEBUG (( DEBUG_VERBOSE, "  lenovo computrace 1.0 will install the WPBT \n"));
        return;
#endif
    }
    
    Status = pBS->LocateProtocol(&gEfiAcpiSupportGuid, NULL, &gEfiAcpiSupport);
    if(EFI_ERROR(Status)) return;
    
    Status = pBS->LocateProtocol (
            &gEfiAcpiTableProtocolGuid,
            NULL, 
            &AcpiTablleProtocol
            );
    if (EFI_ERROR (Status))
        return;
    
    //
    // Check the Binary image and make a copy to WPBT table.
    //
    CheckPe32Binary(&Buffer, &BufferSize);
    
    //
    // Check the command line arguments of Binary image.
    //
    CheckCommandLineArguments(&StringBuffer, &CommandLength);
    
    Page = EFI_SIZE_TO_PAGES(sizeof(ACPI_WINDOWS_PPLATFORM_BINARY_DESCRIPTION_TABLE) + sizeof(TYPE1_COMMAND_LINE_ARGUMENTS)+CommandLength+BufferSize);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] CommandLength %x BufferSize %x \n",CommandLength,BufferSize));
    Status = pBS->AllocatePages(
            AllocateAnyPages,
            EfiACPIReclaimMemory,
            Page,
            &Memory
            );
    if (EFI_ERROR (Status))
        return;
    
    Wpbt = (ACPI_WINDOWS_PPLATFORM_BINARY_DESCRIPTION_TABLE *)Memory;
    
    pBS->SetMem(Wpbt, EFI_PAGES_TO_SIZE(Page), 0);
    
    //
    // Initial WPBT header description.
    //
    WpbtTableHeaderInit(Wpbt, Page);
    
    //
    // command line arguments copy.
    //
    Type1Arguments = (TYPE1_COMMAND_LINE_ARGUMENTS *)(Wpbt + 1);
    Type1Arguments->ArgumentsLength = CommandLength;
    
    Para = (CHAR8 *)(Type1Arguments + 1);
    if(CommandLength && (StringBuffer != NULL))
    {
        UnicodeStrToAsciiStr(StringBuffer, Para);
        
        ValueUint64 = StrHexToUint64(StringBuffer);
        *Para = (CHAR8)ValueUint64;
    }
    //
    // Binary data copy.
    //
    BinaryData = (UINT8 *)((UINT8 *)Type1Arguments + sizeof(TYPE1_COMMAND_LINE_ARGUMENTS) + CommandLength);
    pBS->CopyMem(BinaryData, (UINT8 *)Buffer, BufferSize);

    Wpbt->HandoffMemorySize = (UINT32)BufferSize;
    Wpbt->HandoffMemoryLocation = (UINT64)BinaryData;   //the memory address location in Memory (AllocatePages EfiACPIReclaimMemory) range, means the Allocate Memory can't be free
    Wpbt->CurrentType = 1;
    Wpbt->CurrentLayout = 1;
    
    Wpbt->Header.Length = sizeof(ACPI_WINDOWS_PPLATFORM_BINARY_DESCRIPTION_TABLE)+sizeof(TYPE1_COMMAND_LINE_ARGUMENTS)+CommandLength;
    
    Status = gEfiAcpiSupport->SetAcpiTable( gEfiAcpiSupport,
                                           Wpbt,
                                           TRUE,
                                           EFI_ACPI_TABLE_VERSION_ALL,
                                           &TableHandle);
    LEM_DEBUG (( DEBUG_VERBOSE , "[wpbt] SetAcpiTable Status = %r.\n",Status));
    
    Status = gEfiAcpiSupport->PublishTables( gEfiAcpiSupport,
                                           EFI_ACPI_TABLE_VERSION_ALL);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[wpbt] PublishTables Status = %r.\n",Status));
    
    //Status = AcpiTablleProtocol->InstallAcpiTable (
    //        AcpiTablleProtocol, 
    //        Wpbt, 
    //        Wpbt->Header.Length,
    //        &TableKey
    //        );
    //LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] InstallAcpiTable Wpbt %r \n",Status));
    
    return;
}

/**
    This function is WpbtDxe driver entry point
        NOTE1: enable this module && remove EfiBootServicesCode, EfiBootServicesData from DefaultMemoryTypeInformation[] (AmiDxeIpl.c)
        may cause HLK S4 issue

    @param ImageHandle Image handle
    @param SystemTable pointer to system table

    @retval EFI_SUCCESS      Function executed successfully, MAC address has been changed

**/
//EFI_STATUS 
//WpbtInitialEntry (
//  IN EFI_HANDLE ImageHandle,
//  IN EFI_SYSTEM_TABLE *SystemTable
//  )
void
WpbtInitialEntry()

{
//    EFI_STATUS      Status = EFI_SUCCESS;
//    EFI_EVENT       Event = NULL;
//    VOID            *Reg = NULL;
    
//    InitAmiLib(ImageHandle,SystemTable);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] WpbtInitialEntry \n"));
    
//    Status = RegisterProtocolCallback(&gLenovoUltraFunctionTableInstalledGuid, InstallAcpiWpbtTable, NULL, &Event, &Reg);
    
    InstallAcpiWpbtTable(NULL, NULL);
    
//    return Status;
    return;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
