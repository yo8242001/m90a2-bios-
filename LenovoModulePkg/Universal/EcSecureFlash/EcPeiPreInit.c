//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//**********************************************************************
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************
// Revision History
// ----------------
// $Log: $
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:    EcPeiPreInit.c
//
// Description: 
//
//<AMI_FHDR_END>
//**********************************************************************
#include <AmiCspLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol\EcSecureFlashProtocol.h>


EFI_STATUS AmiSioLibSetLpcGenericDecoding (
    IN VOID                    *LpcPciIo,
    IN UINT16                   Base,
    IN UINT16                   Length,
    IN BOOLEAN                  Enable );

EFI_STATUS AmiSioLibSetLpcDeviceDecoding(
    IN    VOID           *LpcPciIo,
    IN    UINT16         Base,
    IN    UINT8          DevUid,
    IN    SIO_DEV_TYPE   Type);


VOID IoDecode()
{
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    
#if defined ITEEcSecureFlash_SUPPORT && ITEEcSecureFlash_SUPPORT
    AmiSioLibSetLpcDeviceDecoding(NULL, PMC1_BASE1_ADDRESS, 0, 0xFF);   //decode 62/66
    AmiSioLibSetLpcGenericDecoding(NULL, PMC2_BASE1_ADDRESS, 8, TRUE);  //decode 68/6c
#endif
    
#if defined EcUpdateLibForNct668x_SUPPORT && EcUpdateLibForNct668x_SUPPORT
    AmiSioLibSetLpcDeviceDecoding(NULL, PMC1_BASE1_ADDRESS, 0, 0xFF);   //decode 62/66
    AmiSioLibSetLpcGenericDecoding(NULL, PMC2_BASE1_ADDRESS, 8, TRUE);  //decode 68/6c
#endif
    return;
}

#if defined ITEEcSecureFlash_SUPPORT && ITEEcSecureFlash_SUPPORT
 
/**
    Procedure:   PMC1_Init
    Description: This function Initialize the LDN 0x11 0f PMC1

    @param  
    
    @retval   
    
**/
VOID PMC1_Init()
{
    UINT8   Value8 = 0;
    UINT16  Base = PMC1_BASE1_ADDRESS;
        
    IoWrite8(CONFIG_INDEX, 0x07);
    IoWrite8(CONFIG_DATA, LDN_PMC1);

    IoWrite8(CONFIG_INDEX, 0x30);
    IoWrite8(CONFIG_DATA, 0x01);

    IoWrite8(CONFIG_INDEX, 0x60);
    IoWrite8(CONFIG_DATA, 0x00);

    Value8 = (UINT8)Base;
    IoWrite8(CONFIG_INDEX, 0x61);
    IoWrite8(CONFIG_DATA, Value8);

    IoWrite8(CONFIG_INDEX, 0x62);
    IoWrite8(CONFIG_DATA, 0x00);

    Value8 = (UINT8)Base + 4;
    IoWrite8(CONFIG_INDEX, 0x63);
    IoWrite8(CONFIG_DATA, Value8); 
}

/**
    Procedure:   PMC2_Init
    Description: This function Initialize the LDN 0x12 0f PMC2

    @param  
    
    @retval   
    
**/
VOID PMC2_Init()
{
    UINT8   Value8 = 0;
    UINT16  Base = PMC2_BASE1_ADDRESS;
        
    IoWrite8(CONFIG_INDEX, 0x07);
    IoWrite8(CONFIG_DATA, LDN_PMC2);

    IoWrite8(CONFIG_INDEX, 0x30);
    IoWrite8(CONFIG_DATA, 0x01);

    IoWrite8(CONFIG_INDEX, 0x60);
    IoWrite8(CONFIG_DATA, 0x00);

    Value8 = (UINT8)Base;
    IoWrite8(CONFIG_INDEX, 0x61);
    IoWrite8(CONFIG_DATA, Value8);

    IoWrite8(CONFIG_INDEX, 0x62);
    IoWrite8(CONFIG_DATA, 0x00);

    Value8 = (UINT8)Base + 4;
    IoWrite8(CONFIG_INDEX, 0x63);
    IoWrite8(CONFIG_DATA, Value8); 
}
#endif

VOID LogicDeviceInit()
{
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
#if defined ITEEcSecureFlash_SUPPORT && ITEEcSecureFlash_SUPPORT
    PMC1_Init();
    PMC2_Init();
#endif
    
#if defined EcUpdateLibForNct668x_SUPPORT && EcUpdateLibForNct668x_SUPPORT
#endif
}
VOID EcPeiPreInit()
{
    IoDecode();
    SioConfigMode(TRUE);    //enter SIO config mode
    LogicDeviceInit();
    SioConfigMode(FALSE);   //exit SIO config mode

    return;
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
