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
// Name:    EcSecureRW.c
//
// Description: 
//
//<AMI_FHDR_END>
//**********************************************************************
#include <AmiCspLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol\EcSecureFlashProtocol.h>
 
/**
    Procedure:   SioConfigMode
    Description: This function will enter the SIO config mode

    @param   BOOLEAN ENTERCFG TRUE: Enter config mode
                              FALSE: Exit config mode
    
    @retval  EFI_STATUS
    
**/
VOID SioConfigMode(BOOLEAN ENTERCFG)
{
    //NEED OEM+ODM Porting!!!
    //"OEM need to update them according to different platform."
    if(ENTERCFG)
    {
#if defined ITEEcSecureFlash_SUPPORT && ITEEcSecureFlash_SUPPORT
        IoWrite8(CONFIG_INDEX, 0x87);
        IoWrite8(CONFIG_INDEX, 0x01);
        IoWrite8(CONFIG_INDEX, 0x55);
        IoWrite8(CONFIG_INDEX, 0x55);
#endif

#if defined EcUpdateLibForNct668x_SUPPORT && EcUpdateLibForNct668x_SUPPORT
        IoWrite8(CONFIG_INDEX, 0x87);
        IoWrite8(CONFIG_INDEX, 0x87);
#endif    
    }
    else
    {
#if defined ITEEcSecureFlash_SUPPORT && ITEEcSecureFlash_SUPPORT
        IoWrite8(CONFIG_INDEX, 0x02);
        IoWrite8(CONFIG_DATA, 0x02);
#endif

#if defined EcUpdateLibForNct668x_SUPPORT && EcUpdateLibForNct668x_SUPPORT
        IoWrite8(CONFIG_INDEX, 0xaa);
#endif
    }
}
 
/**
    Procedure:   EcSecureObFullRead
    Description: Waits for Output Buffer Full and then reads the data port

    @param   
    
    @retval   
    
**/
UINT8 EcSecureObFullRead()
{
    UINTN   i = 0;
    for (i=0; i<EcSecureFlash_TimeOut; i++) {
        if (IoRead8(EC_SF_CMD_STS_PORT) & OBF) {
            return IoRead8(EC_SF_DATA_PORT);
        }
        IoWrite8(0x80,IoRead8(0x80));
    }
    return 0xFF;
}

/**
    Procedure:   EcSecureIbFree
    Description: Waits for Iutput Buffer to be empty

    @param   
    
    @retval   
    
**/
VOID EcSecureIbFree()
{
    UINTN   i = 0;
    for (i=0; i<EcSecureFlash_TimeOut; i++) {
        if (!(IoRead8(EC_SF_CMD_STS_PORT) & IBF)) {
            break;
        }
        IoWrite8(0x80,IoRead8(0x80));
    }
}

/**
    Procedure:   EcSecureWriteCommand
    Description: Writes command

    @param   UINT8 bCmd
    
    @retval   
    
**/
void EcSecureWriteCommand(UINT8 bCmd)
{
    EcSecureIbFree();
    IoWrite8(EC_SF_CMD_STS_PORT, bCmd);
    EcSecureIbFree();
}
    
/**
    Procedure:   EcSecureWriteData
    Description: Writes data

    @param    Data to send
    
    @retval   
    
**/
void EcSecureWriteData(UINT8 bData)
{
    EcSecureIbFree();
    IoWrite8(EC_SF_DATA_PORT, bData);
    EcSecureIbFree();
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
