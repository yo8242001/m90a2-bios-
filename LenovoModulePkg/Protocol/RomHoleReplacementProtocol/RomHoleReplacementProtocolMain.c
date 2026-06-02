//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Setup.h>
#include <GenericVar.h>
#include <OA2RomHoleData.h>
#include <OA3RomHoleData.h>
#include <LogoRomHoleData.h>
#include <Protocol\RomHoleReplacementProtocol.h>
#include "RomHoleReplacement.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    GetRomHoleReplacement

    @param UINT32 RomHoleReplaceMentType
    @param UINTN  *RomHoleReplacementBufferSize
    @param VOID  **RomHoleReplacementBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetRomHoleReplacement (
  IN     UINT32 RomHoleReplaceMentType,
  IN OUT UINTN  *RomHoleReplacementBufferSize,
  IN OUT VOID  **RomHoleReplacementBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CHAR16                      *VariableName = NULL;
    VOID                        *VarData = NULL;
    
    
    switch(RomHoleReplaceMentType)
    {
        case RomHoleReplaceMentOA2:
            VariableName = RomHoleReplaceOA2VarName;
            *RomHoleReplacementBufferSize = sizeof(LE_SLP20_ROMHOLE_DATA);
            Status = RomHoleReplaceAllocatePool(sizeof(LE_SLP20_ROMHOLE_DATA), RomHoleReplacementBuffer);
            if(EFI_ERROR(Status)) return Status;
                
            break;
            
        case RomHoleReplaceMentOA2Backup:
            VariableName = RomHoleReplaceOA2BackupVarName;
            *RomHoleReplacementBufferSize = sizeof(LE_SLP20_ROMHOLE_DATA);
            Status = RomHoleReplaceAllocatePool(sizeof(LE_SLP20_ROMHOLE_DATA), RomHoleReplacementBuffer);
            if(EFI_ERROR(Status)) return Status;
                
            break;
        
        case RomHoleReplaceMentOA3:
            VariableName = RomHoleReplaceOA3VarName;
            *RomHoleReplacementBufferSize = sizeof(Digital_Marker);
            Status = RomHoleReplaceAllocatePool(sizeof(Digital_Marker), RomHoleReplacementBuffer);
            if(EFI_ERROR(Status)) return Status;
            
            break;
        
        case RomHoleReplaceMentLogo:
            VariableName = RomHoleReplaceLogoVarName;
            *RomHoleReplacementBufferSize = sizeof(OEM_LOGO_ROMHOLE_STRUCTURE);
            Status = RomHoleReplaceAllocatePool(sizeof(OEM_LOGO_ROMHOLE_STRUCTURE), RomHoleReplacementBuffer);
            if(EFI_ERROR(Status)) return Status;
            
            break;
            
        default:
            return EFI_INVALID_PARAMETER;
    }
    
    Status = pRS->GetVariable( VariableName,
                        &gLenovoGlobalVariableGuid,
                        NULL,
                        RomHoleReplacementBufferSize,
                        *RomHoleReplacementBuffer
                );
    
    return Status;
}

/**
    SetRomHoleReplacement

    @param UINT32 RomHoleReplaceMentType
    @param UINTN  *RomHoleReplacementBufferSize
    @param VOID  **RomHoleReplacementBuffer
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SetRomHoleReplacement (
  IN     UINT32 RomHoleReplaceMentType,
  IN OUT UINTN  RomHoleReplacementBufferSize,
  IN OUT VOID  *RomHoleReplacementBuffer
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CHAR16                      *VariableName = NULL;
    VOID                        *VarData = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]SetRomHoleReplacement \n"));
    
    switch(RomHoleReplaceMentType)
    {
        case RomHoleReplaceMentOA2:
            VariableName = RomHoleReplaceOA2VarName;
            if(RomHoleReplacementBufferSize != sizeof(LE_SLP20_ROMHOLE_DATA))
                return EFI_INVALID_PARAMETER;
            
            break;
        
        case RomHoleReplaceMentOA2Backup:
            VariableName = RomHoleReplaceOA2BackupVarName;
            if(RomHoleReplacementBufferSize != sizeof(LE_SLP20_ROMHOLE_DATA))
                return EFI_INVALID_PARAMETER;
            
            break;
            
        case RomHoleReplaceMentOA3:
            LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]RomHoleReplaceMentOA3 \n"));
            VariableName = RomHoleReplaceOA3VarName;
            if(RomHoleReplacementBufferSize != sizeof(Digital_Marker))
                return EFI_INVALID_PARAMETER;
            
            break;
        
        case RomHoleReplaceMentLogo:
            VariableName = RomHoleReplaceLogoVarName;
            if(RomHoleReplacementBufferSize != sizeof(OEM_LOGO_ROMHOLE_STRUCTURE))
                return EFI_INVALID_PARAMETER;
            
            break;
            
        default:
            return EFI_INVALID_PARAMETER;
    }
    
    Status = pRS->SetVariable( VariableName,
                        &gLenovoGlobalVariableGuid,
                        VARATTRIBUTES_NV_BS_RS,
                        RomHoleReplacementBufferSize,
                        RomHoleReplacementBuffer
                );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] SetVariable = %r \n",Status));
    
    return Status;
}

/**
    ResetRomHoleReplacement

    @param UINT32 RomHoleReplaceMentType
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ResetRomHoleReplacement (
  IN     UINT32 RomHoleReplaceMentType
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    CHAR16                      *VariableName = NULL;
    UINTN                       RomHoleReplacementBufferSize;
    UINTN                       RandomNumberSize;
    VOID                        *RomHoleReplacementBuffer = NULL;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]ResetRomHoleReplacement \n"));
    
    switch(RomHoleReplaceMentType)
    {
        case RomHoleReplaceMentOA2:
            VariableName = RomHoleReplaceOA2VarName;
            RomHoleReplacementBufferSize = sizeof(LE_SLP20_ROMHOLE_DATA);
            Status = RomHoleReplaceAllocatePool(RomHoleReplacementBufferSize, &RomHoleReplacementBuffer);
            if(EFI_ERROR(Status)) return Status;
            
            Status = pRS->GetVariable( RomHoleReplaceOA2BackupVarName,
                    &gLenovoGlobalVariableGuid,
                    NULL,
                    &RomHoleReplacementBufferSize,
                    RomHoleReplacementBuffer
            );
            if(EFI_ERROR(Status)) return Status;
            
            RandomNumberSize = sizeof(LEM_RANDOM_NUMBER);
            Status = pRS->GetVariable( RandomNumberVarName,
                    &gLenovoGlobalSmiFlashSaveVarGuid,
                    NULL,
                    &RandomNumberSize,
                    &((LE_SLP20_ROMHOLE_DATA *)RomHoleReplacementBuffer)->Random_Number[0]
                );
            
            break;
        
        case RomHoleReplaceMentOA3:
            VariableName = RomHoleReplaceOA3VarName;
            RomHoleReplacementBufferSize = sizeof(Digital_Marker);
            Status = RomHoleReplaceAllocatePool(RomHoleReplacementBufferSize, &RomHoleReplacementBuffer);
            if(EFI_ERROR(Status)) return Status;
            MemSet(RomHoleReplacementBuffer, RomHoleReplacementBufferSize, 0xFF);
            
            break;
        
        case RomHoleReplaceMentLogo:
            VariableName = RomHoleReplaceLogoVarName;
            RomHoleReplacementBufferSize = sizeof(OEM_LOGO_ROMHOLE_STRUCTURE);
            Status = RomHoleReplaceAllocatePool(RomHoleReplacementBufferSize, &RomHoleReplacementBuffer);
            if(EFI_ERROR(Status)) return Status;
            MemSet(RomHoleReplacementBuffer, RomHoleReplacementBufferSize, 0xFF);
            
            break;
            
        default:
            return EFI_INVALID_PARAMETER;
    }
    
    Status = pRS->SetVariable( VariableName,
                        &gLenovoGlobalVariableGuid,
                        VARATTRIBUTES_NV_BS_RS,
                        RomHoleReplacementBufferSize,
                        RomHoleReplacementBuffer
                );
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM]SetVariable = %r \n",Status));
    
    if(RomHoleReplacementBuffer) RomHoleReplaceFreePool(RomHoleReplacementBuffer);
    
    return Status;
}

/**
    GetSysManuSetting

    @param SYSTEM_MANUFACTURER_SETTING  *SysManuSetting
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
GetSysManuSetting (
  IN OUT SYSTEM_MANUFACTURER_SETTING  *SysManuSetting
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    LE_SLP20_ROMHOLE_DATA       *RomHoleReplaceBuff = NULL;
    UINTN                       RomHoleReplaceSize = 0;
    
    
    Status = GetRomHoleReplacement(RomHoleReplaceMentOA2, &RomHoleReplaceSize, &RomHoleReplaceBuff);
    if(EFI_ERROR(Status)) return EFI_NOT_FOUND;
    
    MemCpy(SysManuSetting,
            &RomHoleReplaceBuff->SysManuSettingWord,
            sizeof(SYSTEM_MANUFACTURER_SETTING)
        );
    
    if(RomHoleReplaceBuff) RomHoleReplaceFreePool(RomHoleReplaceBuff);
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
