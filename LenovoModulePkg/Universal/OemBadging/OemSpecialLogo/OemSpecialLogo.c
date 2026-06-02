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
// $Header:LenovoPkg\Universal\OemBadging\OemSpecialLogo\OemSpecialLogo.c   2016/3/8 16:44:27    CliffZhu $
//
// $Revision: 1 $
//
// $Date:   2016/3/8 16:44:27  $
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Universal\OemBadging\OemSpecialLogo\OemSpecialLogo.c $
//
// 1.  2016/3/8 16:44:27   CliffZhu 
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: OemSpecialLogo.c
//
// Description: 
//		
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Efi.h>
#include <OemSpecialLogo.h>
#include <Include\OA2RomHoleData.h>
#include <Library/OEMEMLib.h>
#include <Protocol\RomHoleReplacementProtocol.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

EFI_STATUS
GetLogoInfo(
     IN   UINT8                                   *LogoIndex,
     IN OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
     IN OUT EFI_GUID                              *OemSpecialLogoGuid,
     IN OUT OEM_LOGO_FORMAT                       *FormatType
);

static  EFI_OEM_SPECIAL_LOGO_PROTOCOL gOemspecialLogoProtocol = { GetLogoInfo };

EFI_OEM_SPECIAL_LOGO_PROVIDE_DATA SpecialLogoData = {
#if MAX_SPECIAL_LOGO_SUPPORTED > 0	
    {
        ENERGY_STAR_GUID,
        EfiBadgingDisplayAttributeRightBottom,
        FormatBMP,
        0
    }, 
#endif    
#if MAX_SPECIAL_LOGO_SUPPORTED > 1	    
    {
        TCO_LOGO_GUID,
        EfiBadgingDisplayAttributeRightBottom,
        FormatBMP,
        1
    },
#endif      
#if MAX_SPECIAL_LOGO_SUPPORTED > 2	    
    {
        GIF_LOGO_GUID,
        EfiBadgingDisplayAttributeLeftBottom,
        AnimateFormatGIF,
        2
    },   
#endif      
};

/**
    CheckEnergyStarLogoSupport
        
    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
CheckEnergyStarLogoSupport( )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
  
#if (OA2RomHole_SUPPORT && OA2RomHole_SUPPORT ==1 )
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            if(!(SysManuSetting.ESSupport))
                return FALSE;
        }
    }
#endif
    
    return TRUE;
}

/**
    CheckEnergyStarLogoSupport
        
    @param 
    
    @retval BOOLEAN
    
**/
BOOLEAN
CheckTCOLogoSupport( )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
  
#if (OA2RomHole_SUPPORT && OA2RomHole_SUPPORT ==1 )
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementProtocol = NULL;
    SYSTEM_MANUFACTURER_SETTING     SysManuSetting;
    
    
    Status = pBS->LocateProtocol (&gRomHoleReplacementProtocolGuid, NULL, &gRomHoleReplacementProtocol);
    if(!EFI_ERROR(Status))
    {
        Status = gRomHoleReplacementProtocol->GetSysManuSetting(&SysManuSetting);
        if(!EFI_ERROR(Status))
        {
            if(!(SysManuSetting.TCOLogo))
                return FALSE;
        }
    }
#endif
    
    return TRUE;
}

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
BOOLEAN CheckLogoAllowed(UINT8* LogoIndex){

    
    switch (*LogoIndex ) {
           case 0:
               if(CheckEnergyStarLogoSupport()){   
        	       return TRUE;
               }
               break;
           case 1:  
               if(CheckTCOLogoSupport()){   
                   return TRUE;
               }
               break;
           default:
               break;
    }
     return FALSE;
}

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
EFI_STATUS
GetLogoInfo(
     IN   UINT8                                   *LogoIndex,
     IN OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
     IN OUT EFI_GUID                              *OemSpecialLogoGuid,
     IN OUT OEM_LOGO_FORMAT                       *FormatType
)
{   
   
    EFI_OEM_SPECIAL_LOGO_DATA     *logos;

    logos = (EFI_OEM_SPECIAL_LOGO_DATA*)&SpecialLogoData;
    if(CheckLogoAllowed(LogoIndex)){
        *Attribute = logos[*LogoIndex].Attribute;
        *FormatType = logos[*LogoIndex].Format;
        *OemSpecialLogoGuid = logos[*LogoIndex].FileName; 
        return EFI_SUCCESS;
    }
    return EFI_NOT_FOUND;
}

/**
    OemSpecialLogoEntry
        
    @param EFI_HANDLE         ImageHandle,
    @param EFI_SYSTEM_TABLE   *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
OemSpecialLogoEntry(
    IN EFI_HANDLE         ImageHandle,
    IN EFI_SYSTEM_TABLE   *SystemTable
)
{
    EFI_STATUS          Status;
    EFI_HANDLE          NewHandle = NULL; 
    EFI_GUID            gOEMSpecialLogoProtocolGuid = EFI_OEM_SPECIAL_LOGO_PROTOCOL_GUID;
    
    
    InitAmiLib(ImageHandle,SystemTable);  
    
    Status = pBS->InstallProtocolInterface (&NewHandle,
                                            &gOEMSpecialLogoProtocolGuid, 
                                            EFI_NATIVE_INTERFACE,
                                            &gOemspecialLogoProtocol
                                            );
    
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
