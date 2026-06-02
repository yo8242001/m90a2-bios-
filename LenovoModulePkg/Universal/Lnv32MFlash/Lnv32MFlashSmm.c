//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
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

Lnv32MFlashSmm.c main file

**/

#include "Lnv32MFlashSmm.h"
//[EIP533132] Lenovo security risk review for AMDFlashx64, need block AMDFlash support after ship support++>>>
//[EIP542141] amdflash hang after add LEM patch c31ad96++>>>
#include <Protocol\RomHoleReplacementProtocol.h>
//[EIP542141] amdflash hang after add LEM patch c31ad96++<<<
//[EIP533132] Lenovo security risk review for AMDFlashx64, need block AMDFlash support after ship support++<<<
EFI_SMM_CPU_PROTOCOL    *gSmmCpu;

VOID
SwitchAreaByResult(
    IN  UINT32  FlashOffset,
    IN  BOOLEAN Result
)
{
    BOOLEAN Area;

    if( FlashOffset >= LENOVO_16MB_LENGTH )
        Area = TOP_AREA;
    else
        Area = BOTTOM_AREA;

    if( Result == TRUE )
        SwitchFlashArea( Area );
    else
        SwitchFlashArea( !Area );
}

EFI_STATUS
UpdateFlashPart(
    IN  UINT32  FlashOffset,
    IN  UINT64  BufferAddr,
    IN  UINT32  BufferSize
)
{
    VOID    *FlashAddress;
    VOID    *BufferAddress;
    BOOLEAN Result;
    UINTN   ValidateBufferSize;
    VOID    *ValidateBuffer;
    
//[EIP494113] AMDFlashx64.exe dose not flash full SPI Rom with Pinnacle CPU ++>>>
    //Skip PSP NVRAM
    if( (FlashOffset >= (UINT32)PSP_NVRAM_OFFSET) &&
        (FlashOffset < (UINT32)(PSP_NVRAM_OFFSET + PSP_NVRAM_SIZE)) )
        return EFI_SUCCESS;
    else if( (FlashOffset >= (UINT32)(PSP_NVRAM_OFFSET + LENOVO_16MB_LENGTH)) &&
             (FlashOffset < (UINT32)(PSP_NVRAM_OFFSET + LENOVO_16MB_LENGTH + PSP_NVRAM_SIZE)) )
        return EFI_SUCCESS;
//[EIP494113] AMDFlashx64.exe dose not flash full SPI Rom with Pinnacle CPU ++<<<

    if( FlashOffset >= LENOVO_16MB_LENGTH )
        FlashAddress = (VOID*)(UINTN)(LENOVO_16MB_FLASH_BASE + (FlashOffset - LENOVO_16MB_LENGTH));
    else
        FlashAddress = (VOID*)(UINTN)(LENOVO_16MB_FLASH_BASE + FlashOffset);

    BufferAddress = (VOID*)(UINTN)BufferAddr;

    AmiFlashDeviceWriteEnable();

    SwitchAreaByResult( FlashOffset, TRUE );

    Result = LENOVO_32M_FLASH_ERASE( FlashAddress, BufferSize, TRUE );
    if( Result == FALSE )
    {
        SwitchAreaByResult( FlashOffset, Result );
        return EFI_DEVICE_ERROR;
    }

    Result = AmiFlashProgram( FlashAddress, BufferAddress, BufferSize );
    if( Result == FALSE )
    {
        SwitchAreaByResult( FlashOffset, Result );
        return EFI_DEVICE_ERROR;
    }

    ValidateBufferSize = (UINTN)BufferSize;
    ValidateBuffer = NULL;
    ValidateBuffer = AllocatePool( ValidateBufferSize );
    if( ValidateBuffer == NULL )
    {
        SwitchAreaByResult( FlashOffset, FALSE );
        return EFI_OUT_OF_RESOURCES;
    }

    Result = AmiFlashRead( FlashAddress, ValidateBuffer, BufferSize );
    if( Result == FALSE )
    {
        SwitchAreaByResult( FlashOffset, Result );
        FreePool( ValidateBuffer );
        return EFI_DEVICE_ERROR;
    }

    SwitchAreaByResult( FlashOffset, FALSE );

    AmiFlashDeviceWriteDisable();

    if( CompareMem( BufferAddress, ValidateBuffer, ValidateBufferSize ) == 0x00 )
    {
        FreePool( ValidateBuffer );
        return EFI_SUCCESS;
    }
    else
    {
        FreePool( ValidateBuffer );
        return EFI_DEVICE_ERROR;
    }

    return EFI_SUCCESS;
}
/**
    This constructor will create callback event of gEfiVariableWriteArchProtocolGuid.

    @param ImageHandle The firmware allocated handle for the EFI image.
    @param SystemTable A pointer to the EFI System Table.

    @retval EFI_SUCCESS The constructor executed correctly.

**/
EFI_STATUS
EFIAPI
Lnv32MHandler(
    IN      EFI_HANDLE  DispatchHandle,
    IN      CONST VOID  *Context OPTIONAL,
    IN  OUT VOID        *CommBuffer OPTIONAL,
    IN  OUT UINTN       *CommBufferSize OPTIONAL
)
{
    UINT8                       SmiNumber;
    UINTN                       CpuIndex;
    EFI_STATUS                  Status;
    UINT32                      Ebx;
    AMD_32M_FLASH_FUNC_BLOCK    *AmdFunc;
    UINT32                      Sum32;
//[EIP533132] Lenovo security risk review for AMDFlashx64, need block AMDFlash support after ship support++>>>
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
//[EIP533132] Lenovo security risk review for AMDFlashx64, need block AMDFlash support after ship support++<<<
    SmiNumber = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->CommandPort;
    if( SmiNumber != LENOVO_32M_FLASH_TOOL_SMI_NUMBER )
        return EFI_SUCCESS;

    CpuIndex = ((EFI_SMM_SW_CONTEXT*)CommBuffer)->SwSmiCpuIndex;
    if( CpuIndex == (UINTN)-1 )
        return EFI_SUCCESS;

    Status = gSmmCpu->ReadSaveState(
                        gSmmCpu,
                        4,
                        EFI_SMM_SAVE_STATE_REGISTER_RBX,
                        CpuIndex,
                        &Ebx );
    if( EFI_ERROR(Status) )
        return EFI_SUCCESS;

    Status = AmiValidateMemoryBuffer( (UINT8*)(UINTN)Ebx, sizeof(AMD_32M_FLASH_FUNC_BLOCK) );
    if( EFI_ERROR(Status) )
        return EFI_SUCCESS;

    AmdFunc = (AMD_32M_FLASH_FUNC_BLOCK*)(UINTN)Ebx;
//[EIP533132] Lenovo security risk review for AMDFlashx64, need block AMDFlash support after ship support++>>>
//[EIP542141] amdflash hang after add LEM patch c31ad96++>>>
    Status = gSmst->SmmLocateProtocol ( &gRomHoleReplacementSmmProtocolGuid,
                                        NULL ,
                                        &gRomHoleReplacementProtocol ) ;

    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
       if(!EFI_ERROR(Status))
       {
           if(SysManuSetting.MFGDone == 1){
               AmdFunc->ErrorCode = 0xFF;
               return EFI_SUCCESS;
           } 
       }
    }
//[EIP542141] amdflash hang after add LEM patch c31ad96++<<<	
//[EIP533132] Lenovo security risk review for AMDFlashx64, need block AMDFlash support after ship support++>>>	
    if( AmdFunc->Signature != LENOVO_32M_FLASH_SIGN )
        return EFI_SUCCESS;

    Status = AmiValidateMemoryBuffer( (UINT8*)AmdFunc->BufAddr, (UINTN)AmdFunc->BlockSize );
    if( EFI_ERROR(Status) )
    {
        AmdFunc->ErrorCode = LENOVO_32M_FLASH_FAIL;
        return EFI_SUCCESS;
    }

    Sum32 = CalculateSum32( (UINT32*)AmdFunc->BufAddr, (UINTN)AmdFunc->BlockSize);
    if( Sum32 != AmdFunc->Checksum )
    {
        AmdFunc->ErrorCode = LENOVO_32M_FLASH_FAIL;
        return EFI_SUCCESS;
    }

    Status = UpdateFlashPart( AmdFunc->BlockAddr, AmdFunc->BufAddr, AmdFunc->BlockSize );
    if( !EFI_ERROR(Status) )
        AmdFunc->ErrorCode = LENOVO_32M_FLASH_SUCCESS;
    else
        AmdFunc->ErrorCode = LENOVO_32M_FLASH_FAIL;

    return EFI_SUCCESS;
}
/**
    This constructor will create callback event of gEfiVariableWriteArchProtocolGuid.

    @param ImageHandle The firmware allocated handle for the EFI image.
    @param SystemTable A pointer to the EFI System Table.

    @retval EFI_SUCCESS The constructor executed correctly.

**/
EFI_STATUS
EFIAPI
Lnv32MFlashSmmEntry(
    IN  EFI_HANDLE          ImageHandle,
    IN  EFI_SYSTEM_TABLE    *SystemTable
)
{
    EFI_STATUS                      Status;
    EFI_SMM_SW_DISPATCH2_PROTOCOL   *SwDispatch2;
    EFI_SMM_SW_REGISTER_CONTEXT     SwRegisterContext;
    EFI_HANDLE                      Handle;

    Status = gSmst->SmmLocateProtocol(
                        &gEfiSmmCpuProtocolGuid,
                        NULL,
                        &gSmmCpu );
    if( EFI_ERROR(Status) )
        return Status;

    Status = gSmst->SmmLocateProtocol(
                        &gEfiSmmSwDispatch2ProtocolGuid,
                        NULL,
                        &SwDispatch2 );
    if( EFI_ERROR(Status) )
        return Status;

    SwRegisterContext.SwSmiInputValue = LENOVO_32M_FLASH_TOOL_SMI_NUMBER;
    Handle = NULL;
    Status = SwDispatch2->Register(
                            SwDispatch2,
                            Lnv32MHandler,
                            &SwRegisterContext,
                            &Handle );

    return EFI_SUCCESS;
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
