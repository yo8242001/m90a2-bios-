//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
/** @file 
ShellApp.c

This file is the sample file for how to use the AmiAfuProtocol module.

*/
#include <Uefi.h>
#include <Library/UefiApplicationEntryPoint.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/ShellLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Protocol/LoadedImage.h>// to get parms
#include <Protocol/EfiShellInterface.h> //Shell 1.0
#include <Protocol/EfiShellParameters.h>//Shell 2.0
#include <Library/PrintLib.h>


#include <Protocol/AmiAfuProtocol.h>
#include <Protocol/SmiFlash.h>
#include <AmiLib.h>



#define VALIDATE 0x00000020

AMI_AFU_PROTOCOL            *AFUFlash = NULL;
FLASH_POLICY_INFO_BLOCK     gFlashPolicy ;
FUNC_BLOCK                  *pFuncBlock = NULL;
FUNC_FLASH_SESSION_BLOCK    gFlashSessionBlock ;
    
extern EFI_SHELL_PROTOCOL   *gEfiShellProtocol;

BOOLEAN IsSecureFlashSupported(UINT8  Policy)
{ 
    if (0 == (gFlashPolicy.FlUpdPolicy.FlashUpdate & Policy))
            return FALSE;
    
    if (0 == (gFlashPolicy.FlUpdPolicy.BBUpdate & Policy))
        return FALSE;
    
    return TRUE;
}


VOID DisplayCommonProgress (UINT64 CurLoc , UINT64 MaxLoc , UINT64 Size ,UINTN Flag)
{

    UINT64 Progress;

    UINTN Action = 0;
    
    Action = (Flag & 0xF000000000000000);

    if (Action == ERASE_BLOCK)
    {
        switch (CurLoc) 
        {
        case 0xffffffff:                        // End
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rErasing Boot Block ...Done              \n");
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rErasing Main Block ..Done             \n");
            if(Flag & FLASH_NVRAM)
                Print(L"\rErasing NVRAM .....Done             \n");
            if(Flag & FLASH_FULL_ME)
                Print(L"\rErasing ME ..............Done             \n");
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rErasing OA Block ....Done             \n");
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rErasing Non-Critical Block ....Done             \n");
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rErasing RomHole Block ....Done             \n");
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rErasing entire image ....Done             \n");
            break;
        default: 
            Progress = (((MaxLoc - CurLoc)*100)/Size);
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rErasing Boot Block ...0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rErasing Main Block ..0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NVRAM)
                Print(L"\rErasing NVRAM .....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_FULL_ME)
                Print(L"\rErasing ME ..............0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rErasing OA Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rErasing Non-Critical Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rErasing RomHole Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rErasing entire image ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            break;
        }
    }
    else if (Action == READ_BLOCK) 
    {
        switch (CurLoc) 
        {
        case 0xffffffff:                        // End
            if(Flag == READ_BLOCK)
                Print(L"\rreading flash ...Done             \n");
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rreading Boot Block ...Done             \n");
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rreading Main Block ..Done             \n");
            if(Flag & FLASH_NVRAM)
                Print(L"\rreading NVRAM .....Done             \n");
            if(Flag & FLASH_FULL_ME)
                Print(L"\rreading ME ..............Done             \n");
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rreading OA Block ....Done             \n");
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rreading Non-Critical Block ....Done             \n");
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rreading RomHole Block ....Done             \n");
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rreading entire image ....Done             \n");
            break;
        default: 
            Progress = (((MaxLoc - CurLoc)*100)/Size);
            if(Flag == READ_BLOCK)
                Print(L"\rreading flash ...0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rreading Boot Block ...0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rreading Main Block ..0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NVRAM)
                Print(L"\rreading NVRAM .....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_FULL_ME)
                Print(L"\rreading ME ..............0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rreading OA Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rreading Non-Critical Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rreading RomHole Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rreading entire image ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            
            break;
        }
    }
    else if (Action == WRITE_BLOCK)
    {
        switch (CurLoc) 
        {
        case 0xffffffff:                        // End
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rFlashing Boot Block ...Done             \n");
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rFlashing Main Block ..Done             \n");
            if(Flag & FLASH_NVRAM)
                Print(L"\rFlashing NVRAM .....Done             \n");
            if(Flag & FLASH_FULL_ME)
                Print(L"\rFlashing ME ..............Done             \n");
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rFlashing OA Block ....Done             \n");
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rFlashing Non-Critical Block ....Done             \n");
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rFlashing RomHole Block ....Done             \n");
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rFlashing entire image ....Done             \n");
            break;
        default: 
            Progress = (((MaxLoc - CurLoc)*100)/Size);
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rFlashing Boot Block ...0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rFlashing Main Block ..0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NVRAM)
                Print(L"\rFlashing NVRAM .....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_FULL_ME)
                Print(L"\rFlashing ME ..............0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rFlashing OA Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rFlashing Non-Critical Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rFlashing RomHole Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rFlashing entire image ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            break;
        }
    }
    else if (Action == VERIFY_BLOCK)
    {
        switch (CurLoc) 
        {
        case 0xffffffff:                        // End
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rVerifying Boot Block ...Done             \n");
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rVerifying Main Block ..Done             \n");
            if(Flag & FLASH_NVRAM)
                Print(L"\rVerifying NVRAM .....Done             \n");
            if(Flag & FLASH_FULL_ME)
                Print(L"\rVerifying ME ..............Done             \n");
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rVerifying OA Block ....Done             \n");
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rVerifying Non-Critical Block ....Done             \n");
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rVerifying RomHole Block ....Done             \n");
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rVerifying entire image ....Done             \n");
            break;
        default: 
            Progress = (((MaxLoc - CurLoc)*100)/Size);
            if(Flag & FLASH_BOOT_BLOCK)
                Print(L"\rVerifying Boot Block ...0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_MAIN_BLOCK)
                Print(L"\rVerifying Main Block ..0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NVRAM)
                Print(L"\rVerifying NVRAM .....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_FULL_ME)
                Print(L"\rVerifying ME ..............0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_OA3_BLOCK)
                Print(L"\rVerifying OA Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_NON_CRITICAL_BLOCK)
                Print(L"\rVerifying Non-Critical Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ROM_HOLE)
                Print(L"\rVerifying RomHole Block ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            if(Flag & FLASH_ENTIRE_IMAGE)
                Print(L"\rVerifying entire image ....0x%08lX (%d%%) ", CurLoc,(100 - Progress));
            break;
        }
    }
        return;
}

EFI_STATUS SECURE_FLASH_CAPSULE ( VOID *FileBuffer  ,UINT32 FileSize)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    //pFuncBlock = NULL;
    

    Print(L"SECURE_FLASH_CAPSULE, FileSize:%x\n",FileSize);
    
    //Validate  
    Status = AFUFlash->ValidateRomFile((UINTN)(VOID *)FileBuffer,(UINT32)FileSize  );     
    Print(L"ValidateRomFile Status: 0x%x \n", Status);
    
    /* Load ROM image data block into BIOS. */  
    pFuncBlock->BufAddr = (UINTN)FileBuffer;
    pFuncBlock->BlockAddr = 0 ;
    pFuncBlock->BlockSize = FileSize ;
    pFuncBlock->ErrorCode = 1;
    Status = AFUFlash->LoadFirmwareImage(  pFuncBlock );        
        
    /* Inform BIOS which flash method will be taken. */
    /* Capsule  Flash*/     
    gFlashSessionBlock.FlUpdBlock.FlashOpType = FlCapsule ;
    gFlashSessionBlock.FlUpdBlock.ROMSection |= ((1 << BOOT_BLOCK ) | (1 <<  MAIN_BLOCK) |  (1 << NV_BLOCK));
    gFlashSessionBlock.FlUpdBlock.ImageSize =  FileSize ;
    gFlashSessionBlock.ErrorCode = 2;
    Status = AFUFlash->SetFlashMethod(  &gFlashSessionBlock );
    if(gFlashSessionBlock.ErrorCode == 1)
        Print(L" Error: Secure Flash Rom Verify fail.  \n");    
    else
    {
        Print(L" Please reset system \n");
        //gRT->ResetSystem(EfiResetShutdown, EFI_SUCCESS, 0,  0);
    }

    return Status;
}

EFI_STATUS SECURE_FLASH_CAPSULE_AFRI ( VOID *FileBuffer  ,UINT32 FileSize)
{
    EFI_STATUS  Status = EFI_SUCCESS;

    /* Inform BIOS which flash method will be taken. */
    /* Capsule  Flash*/     
    gFlashSessionBlock.FlUpdBlock.FlashOpType = FlCapsule ;

    Status = AFUFlash->SetFlashMethod(  &gFlashSessionBlock );
    
    if (EFI_SUCCESS != Status)
    {
        Print(L"AfriCapsule not supported\n");
        return Status;
    }
    
    /* Load ROM image data block into BIOS. */  
    pFuncBlock->BufAddr = (UINTN)FileBuffer;
    pFuncBlock->BlockAddr = 0 ;
    pFuncBlock->BlockSize = FileSize ;
    pFuncBlock->ErrorCode = 1;
    Status = AFUFlash->LoadFirmwareImage(  pFuncBlock );        
        
    if (EFI_SUCCESS != Status)
        Print(L" Runtime Service returned an error. Capsule is not set. \n");
    else
        Print(L" The Capsule has been set. Please reset system to update BIOS. \n");
    
    return Status;
}

EFI_STATUS SECURE_FLASH_RECOVERY ( CHAR16 *FileName  ,UINT32 FileSize)
{
    EFI_STATUS  Status = EFI_SUCCESS;       
    CHAR8 *RomFileName = NULL;
    /* Inform BIOS which flash method will be taken. */
    /*UnicodeToAsciii*/
    RomFileName = (CHAR8 *) AllocateZeroPool ((StrLen (FileName) + 1) * sizeof (CHAR8));    
    UnicodeStrToAsciiStr(FileName , RomFileName );          
    
    /* Recovery  Flash*/        
    CopyMem( &(gFlashSessionBlock.FlUpdBlock.FwImage.AmiRomFileName[0]) , RomFileName, 16);
    
    gFlashSessionBlock.FlUpdBlock.FlashOpType = FlRecovery ;
    gFlashSessionBlock.FlUpdBlock.ROMSection |= ((1 << BOOT_BLOCK ) | (1 <<  MAIN_BLOCK) |  (1 << NV_BLOCK));
    gFlashSessionBlock.FlUpdBlock.ImageSize =  FileSize ;
    gFlashSessionBlock.ErrorCode = 1;
    Status = AFUFlash->SetFlashMethod(  &gFlashSessionBlock );
    
    if(gFlashSessionBlock.ErrorCode == 1)
        Print(L" Error: Secure Flash Rom Verify fail.  \n");    
    else
    {
        Print(L" Please reset system \n");  
        //gRT->ResetSystem(EfiResetCold, EFI_SUCCESS, 0,  0);
    }
    return Status;
}

EFI_STATUS SECURE_FLASH_RUNTIME  ( VOID *FileBuffer  ,UINT32 FileSize, UINTN RomSection, UINTN Selection, UINT32 UpdateFlag)
{
    EFI_STATUS  Status = EFI_SUCCESS;       
    pFuncBlock = NULL;
    
    Print(L"SECURE_FLASH_RUNTIME\n");
    
    //Validate  
    Status = AFUFlash->ValidateRomFile((UINTN)(VOID *)FileBuffer,(UINT32)FileSize  );     
    Print(L"ValidateRomFile Status: 0x%x \n", Status);
    
    /* Load ROM image data block into BIOS. */  
    pFuncBlock->BufAddr = (UINTN)FileBuffer;
    pFuncBlock->BlockAddr = 0 ;
    pFuncBlock->BlockSize = FileSize ;
    pFuncBlock->ErrorCode = 1;
    
    //AFUFlash->SetNonBootUpdateCmd("NONBOOT16M"); // AFU /ATR /SSB:{NONBOOT16M}
    
    Status = AFUFlash->LoadFirmwareImage(  pFuncBlock );
    Print(L"SECURE_FLASH_RUNTIME LoadFirmwareImage: %r\n",Status);
        
    /* Inform BIOS which flash method will be taken. */
    /*  Runtime  Flash */   
    gFlashSessionBlock.FlUpdBlock.FlashOpType = FlRuntime ;
    
    gFlashSessionBlock.FlUpdBlock.ROMSection = 0;
    if (RomSection & FLASH_MAIN_BLOCK)
        gFlashSessionBlock.FlUpdBlock.ROMSection |= (1 <<  MAIN_BLOCK);
    if (RomSection & FLASH_BOOT_BLOCK)
        gFlashSessionBlock.FlUpdBlock.ROMSection |= (1 <<  BOOT_BLOCK);
    if (RomSection & FLASH_NVRAM)
        gFlashSessionBlock.FlUpdBlock.ROMSection |= (1 <<  NV_BLOCK);
    
    gFlashSessionBlock.FlUpdBlock.ImageSize =  FileSize ;
    gFlashSessionBlock.ErrorCode = 1;
    Status = AFUFlash->SetFlashMethod(  &gFlashSessionBlock );

    if(gFlashSessionBlock.ErrorCode == 1)
        Print(L" Error: Secure Flash Rom Verify fail.  \n");    
    else
    {                       
        
        
        //Validate  
        //Status = AFUFlash->ValidateRomFileWithParameters((UINTN)(VOID *)FileBuffer,(UINT32)FileSize, 0, 0, UpdateFlag  );     
        //Print(L"ValidateRomFileWithParameters Status: 0x%x \n", Status);
                
        //BIOS update       
        Status = AFUFlash->BiosUpdate((UINTN)(VOID *)FileBuffer,(UINT32)FileSize,RomSection, Selection ,DisplayCommonProgress,0,UpdateFlag);
        Print(L"Secure Flash Status: 0x%x \n", Status);
    }

    return Status;
}

EFI_STATUS Read_Rom(CHAR16 *FileName)
{
    EFI_STATUS  Status = EFI_SUCCESS;      
    
    VOID *FileBuffer = NULL;
    UINTN FileSize = 0;
    SHELL_FILE_HANDLE   FileHandle  = NULL;
    
    //Read BIOS       
    Status = AFUFlash->ReadBiosRom((VOID **)&FileBuffer,&FileSize ,DisplayCommonProgress,0);
    Print(L"FileBuffer:%x, FileSize:%d\n",FileBuffer,FileSize);
    Print(L"Read Rom Status: 0x%x \n", Status);

    if (!EFI_ERROR(Status)) 
    {
        Status = ShellOpenFileByName(FileName, &FileHandle, EFI_FILE_MODE_READ | EFI_FILE_MODE_WRITE | EFI_FILE_MODE_CREATE, 0);
        if (EFI_ERROR(Status)) 
        {
            Print(L"Error: Can't open input file.\n");
            return (Status);
        }     

        Status = ShellWriteFile(FileHandle,&FileSize,FileBuffer);
        if (EFI_ERROR(Status)) 
        {
            Print(L"Error:Can't write a file.\n");       
            return (Status);
        }
        
        /*
        FileSize = (UINT32)Temp;
        
        FileBuffer = AllocateZeroPool((UINTN)FileSize);  
    
        Status = ShellReadFile(FileHandle,&Temp ,FileBuffer);
        
        if (EFI_ERROR(Status)) 
        {
            Print(L"Error:Can't read file to buffer.\n");       
            return (Status);
        }
        */
        ShellCloseFile(&FileHandle);
    }
            
    return Status;
}

EFI_STATUS NON_SECURE_FLASH_BIOS  ( VOID *FileBuffer  ,UINT32 FileSize, UINTN RomSection, UINTN Selection, UINT32 UpdateFlag)
{
    
    EFI_STATUS  Status = EFI_SUCCESS;       

    Print(L"NON_SECURE_FLASH_BIOS\n");

    //Validate
    //Status = AFUFlash->ValidateRomFile((UINTN)(VOID *)FileBuffer,(UINT32)FileSize  );       
    //Print(L"ValidateRomFile Status: 0x%x \n", Status);
      
    //Validate  
    Status = AFUFlash->ValidateRomFileWithParameters((UINTN)(VOID *)FileBuffer,(UINT32)FileSize, 0, 0, UpdateFlag  );     
    Print(L"ValidateRomFileWithParameters Status: 0x%x \n", Status);
        
    //BIOS update
    Status = AFUFlash->BiosUpdate((UINTN)(VOID *)FileBuffer,(UINT32)FileSize,RomSection, Selection,DisplayCommonProgress,0,UpdateFlag);
    Print(L"BiosUpdate Status(ALL): 0x%x \n", Status);
    
    return Status;
}

EFI_STATUS NON_SECURE_FLASH_OA3 ( VOID *FileBuffer  ,UINT32 FileSize)
{
    
    EFI_STATUS  Status = EFI_SUCCESS;       
        
    //OA update             
    Status = AFUFlash->OA3Update((UINTN)(VOID *)FileBuffer,(UINT32)FileSize,DisplayCommonProgress,0);
    
    return Status;
}

EFI_STATUS NON_SECURE_DELETE_OA3 ()
{
    
    EFI_STATUS  Status = EFI_SUCCESS;       
        
    //OA update             
    Status = AFUFlash->OA3Delete(DisplayCommonProgress,0);
    
    return Status;
}

EFI_STATUS NON_SECURE_FLASH_ME ( VOID *FileBuffer  ,UINT32 FileSize)
{
    
    EFI_STATUS  Status = EFI_SUCCESS;       

    //ME update 
    Status = AFUFlash->BiosUpdate((UINTN)(VOID *)FileBuffer,(UINT32)FileSize,FLASH_FULL_ME, 0,DisplayCommonProgress,0,0);

    return Status;
}

// Main using Argc&// Argv
EFI_STATUS EFIAPI SampleMain(
IN UINTN Argc,
IN CHAR16 **Argv
)
{   
    EFI_STATUS  Status;
    EFI_GUID gAFUProtocolGuid = AMI_AFU_PROTOCOL_GUID;
    CHAR16 *FileName = NULL;
    
    SHELL_FILE_HANDLE   FileHandle  = NULL;
    VOID *FileBuffer = NULL;
    UINT32 FileSize = 0;
    UINTN Temp;
    
    UINTN SelectedMethod;
    UINTN   RomSection = 0;
    UINTN   Selection = 0;
    UINT32  UpdateFlag = 0;
    CHAR8   AsciiBuffer[32];
    

    
    if( Argv[2][0] == '/' &&(  Argv[2][1] == 'C' || Argv[2][1] == 'c' ))
        SelectedMethod = 1;
    else if ( Argv[2][0] == '/' &&(  Argv[2][1] == 'R' || Argv[2][1] == 'r' ))
        SelectedMethod = 2;
    else if ( Argv[2][0] == '/' &&(  Argv[2][1] == 'U' || Argv[2][1] == 'u' ))
        SelectedMethod = 3;
    else if ( Argv[2][0] == '/' &&(  Argv[2][1] == 'O' || Argv[2][1] == 'o' ))
        SelectedMethod = 4;
    else if ( Argv[2][0] == '/' &&(  Argv[2][1] == 'D' || Argv[2][1] == 'd' ))
        SelectedMethod = 5;
    else if ( Argv[2][0] == '/' &&(  Argv[2][1] == 'M' || Argv[2][1] == 'm' ))
        SelectedMethod = 6;
    else if ( Argv[2][0] == '/' &&(  Argv[2][1] == 'S' || Argv[2][1] == 's' ))
        SelectedMethod = 7;
    else
    {
        Print(L"Error: Unknown command. \n");
        return EFI_UNSUPPORTED;
    }
    

    if (Argc >= 4)
    {
        UnicodeStrToAsciiStr(Argv[3],AsciiBuffer);
        if ((AsciiBuffer[0] == '0') && (AsciiBuffer[1] == 'x') || (AsciiBuffer[1] == 'X'))
            RomSection = AsciiStrHexToUintn(AsciiBuffer);
        else
            RomSection = AsciiStrDecimalToUint64(AsciiBuffer);
    }

    if (Argc >= 5)
    {
        UnicodeStrToAsciiStr(Argv[4],AsciiBuffer);
        if ((AsciiBuffer[0] == '0') && (AsciiBuffer[1] == 'x') || (AsciiBuffer[1] == 'X'))
            Selection = AsciiStrHexToUintn(AsciiBuffer);
        else
            Selection = AsciiStrDecimalToUint64(AsciiBuffer);
    }
    
    if (Argc >= 6)
    {
        UnicodeStrToAsciiStr(Argv[5],AsciiBuffer);
        if ((AsciiBuffer[0] == '0') && (AsciiBuffer[1] == 'x') || (AsciiBuffer[1] == 'X'))
            UpdateFlag = (UINT32)AsciiStrHexToUintn(AsciiBuffer);
        else
            UpdateFlag = (UINT32)AsciiStrDecimalToUint64(AsciiBuffer);
    }

    //Print(L"RomSection:0x%llx Selection:0x%llx UpdateFlag:0x%llx\n",RomSection,Selection,UpdateFlag);
    
    
    FileName = Argv[1];
        
    if (SelectedMethod != 7)
    {
        
#if AFU_PROTOCOL_ARCH == 1
    Status = ShellInitialize();

    if (NULL == gEfiShellProtocol)
    {
        Print(L"gEfiShellProtocol NULL\n");
        return EFI_SUCCESS;
    }
#endif

    
    
        Status = ShellOpenFileByName(FileName, &FileHandle, EFI_FILE_MODE_READ, 0);
        if (EFI_ERROR(Status)) 
        {
            Print(L"Error: Can't open input file.\n");
            return (Status);
        }     
    
        Status = ShellGetFileSize(FileHandle, &Temp);
        
        if (EFI_ERROR(Status)) 
        {
            ShellCloseFile(&FileHandle);
            Print(L"Error: Can't open input file.\n");
            return (Status);
        }
      
        FileSize = (UINT32)Temp;
        
        FileBuffer = AllocateZeroPool((UINTN)FileSize);  
    
        Status = ShellReadFile(FileHandle,&Temp ,FileBuffer);
        
        if (EFI_ERROR(Status)) 
        {
            Print(L"Error:Can't read file to buffer.\n");       
            return (Status);
        }
        
        ShellCloseFile(&FileHandle);
    }

    Status = gBS->LocateProtocol (&gAFUProtocolGuid,NULL, (VOID **)&AFUFlash);
    
    if (EFI_ERROR(Status)) 
    {
        Print(L"Error:Can't found Afu protocol.\n");        
        return (Status);
    }

    
    /* Ask BIOS which policy is supported for secure flash. */
    
    Status = AFUFlash->GetFlashPolicy( &gFlashPolicy );
    
    Print(L"gFlashPolicy.FlUpdPolicy.FlashUpdate: %x\n",gFlashPolicy.FlUpdPolicy.FlashUpdate);
    Print(L"gFlashPolicy.FlUpdPolicy.BBUpdate: %x\n",gFlashPolicy.FlUpdPolicy.BBUpdate);
  
    Status = gBS->AllocatePool(EfiBootServicesData, sizeof(FUNC_BLOCK), (VOID**)&pFuncBlock);
    Print(L"AllocatePool for pFuncBlock Status:%d\n",Status);
    
    switch(SelectedMethod)
    {
        case 1:
#if FLASH_INTERFACE_TYPE == 7
            Status = SECURE_FLASH_CAPSULE_AFRI(FileBuffer ,FileSize );
            break;
#else
            
            if( FALSE == IsSecureFlashSupported (FlCapsule ) )
                Print(L"Error: Capsule  is not supported on this platform.\n"); 
            else
                Status = SECURE_FLASH_CAPSULE(FileBuffer ,FileSize );
            break;
            
            //Status = SECURE_FLASH_CAPSULE(FileBuffer ,FileSize );
            break;
#endif
        case 2:
            if( FALSE == IsSecureFlashSupported (FlRecovery ) )
                Print(L"Error: Recovery  is not supported on this platform.\n");    
            else
                Status = SECURE_FLASH_RECOVERY(FileName ,FileSize );
            break;
        case 3:
            if( FALSE == IsSecureFlashSupported (FlRuntime ) )
                Status = NON_SECURE_FLASH_BIOS (FileBuffer ,FileSize, RomSection, Selection, UpdateFlag);
            else
                Status = SECURE_FLASH_RUNTIME (FileBuffer ,FileSize, RomSection, Selection, UpdateFlag);
            break;
        case 4:
            Status = NON_SECURE_FLASH_OA3 (FileBuffer ,FileSize );
            Print(L"NON_SECURE_FLASH_OA3: %r %d\n",Status,Status);
            break;
        case 5:
            Status = NON_SECURE_DELETE_OA3 ();
            Print(L"NON_SECURE_DELETE_OA3: %r %d\n",Status,Status);
            break;
        case 6:
            Status = NON_SECURE_FLASH_ME (FileBuffer ,FileSize );
            Print(L"NON_SECURE_FLASH_ME: %r\n",Status);
            break;
        case 7:
            Status = Read_Rom (FileName);
            Print(L"NON_SECURE_FLASH_ME: %r\n",Status);
            break;
        default:
            return EFI_UNSUPPORTED;
            
    }

    return Status;
}

EFI_STATUS
EFIAPI
UefiMain(
IN EFI_HANDLE ImageHandle,
IN EFI_SYSTEM_TABLE *SystemTable
)
{ // Local vars
    EFI_STATUS Status;
    EFI_SHELL_PARAMETERS_PROTOCOL *EfiShellParametersProtocol;
    EFI_SHELL_INTERFACE *EfiShellInterface;
    
    UINTN Argc;
    CHAR16** Argv;
    EFI_GUID mEfiShellParametersProtocolGuid = EFI_SHELL_PARAMETERS_PROTOCOL_GUID;
    EFI_GUID mEfiShellInterfaceGuid =   SHELL_INTERFACE_PROTOCOL_GUID;
    
    //Initialize local protocol pointers
    EfiShellParametersProtocol= NULL;
    EfiShellInterface= NULL;
    
    // check input parameters from command line using UEFI Shell 2.0
    Status = gBS->OpenProtocol(ImageHandle,&mEfiShellParametersProtocolGuid,
                                                            (VOID **)&EfiShellParametersProtocol,
                                                            ImageHandle,
                                                            NULL,
                                                            EFI_OPEN_PROTOCOL_GET_PROTOCOL
                                                            );
    if (!EFI_ERROR(Status)) 
    {
        // use shell 2.0 interface
//      Print(L"UsingUEFI Shell 2.0 Parameter Protocol\n");
        Argc= EfiShellParametersProtocol->Argc;
        Argv= EfiShellParametersProtocol->Argv;
        // Call our main with Argc/ Argvparameters
        SampleMain( Argc, Argv);
    }
    else    //check if EFI Shell 1.0
    {// else check if EFI Shell 1.0
        Status = gBS->OpenProtocol(ImageHandle,
                                                            &mEfiShellInterfaceGuid,
                                                            (VOID **)&EfiShellInterface,
                                                            ImageHandle,
                                                            NULL,
                                                            EFI_OPEN_PROTOCOL_GET_PROTOCOL
                                                            );
    
        if (!EFI_ERROR(Status))
        {
//          Print(L"UsingEFI Shell 1.0 Interface Protocol\n");
            Argc= EfiShellInterface->Argc;
            Argv= EfiShellInterface->Argv;
            SampleMain( Argc, Argv);
        }else 
        {
            Print(L"\nGettingShell paramsdid NOT work: \n");
        }
    } //End else for UEFI Shell 2.0
    
    return EFI_SUCCESS;
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
