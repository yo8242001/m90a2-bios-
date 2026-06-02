//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\Universal\SwSmi\BiosSwSmi\534D0840\LogoRomholeSwSmi.c   2013/11/8 17:35:29    DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/11/8 17:35:29  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SwSmi\BiosSwSmi\534D0840\LogoRomholeSwSmi.c $
//
// 1. 2013/11/8 17:34:48	DerekLun
// 
//******************************************************************************

/**
    Name: LogoRomholeSwSmi.c
    Description: lenovo flash2.exe will generate this smi ,
                 sub function 01 :bios will return logo rom hole size (decrease checksum value size)
                 sub function 02 :bios will update rom hole logo and change tool logo checksum 
    
    @param[in] EFI_HANDLE       ImageHandle,
    @param[in] EFI_SYSTEM_TABLE *SystemTable

    @retval EFI_STATUS    
                   
    
**/
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Token.h>
#include <AmiSmm.h>
#include <Flash.h>
#include <GenericVar.h>
#include <SwSmi534D0840.h>
#include <LogoRomHoleData.h>
#include <Library\OEMEMLib.h>
#include <Protocol\SmmBase.h>
#include <Protocol\SmmSwDispatch.h>
#include <Protocol\OemSwSmiDispatchProtocol.h>
#include <Protocol\RomHoleReplacementProtocol.h>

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
    Procedure:   RecordSuccessfulFlag
    Description: This routine will update the flag to identify logo rom is updated successfully.
    
    @param None

    @retval EFI_STATUS    
                   
    
**/
EFI_STATUS
RecordSuccessfulFlag(
)
{
    EFI_STATUS  Status;
    UINT8  RomHoleFlag = 0xaa;
    UINTN   DataSize;

    DataSize = sizeof(UINT8);
    Status = pRS->SetVariable(LogoUpdateSuccessfullyVarName, \
                              &gLenovoGlobalVariableGuid, \
                              VARATTRIBUTES_NV_BS_RS, \
                              DataSize,\
                              &RomHoleFlag);
	                          
    return  Status;
}

/**
    Procedure:   CalculateChangeLogoChecksum
    Description: This routine will return the checksum of change logo ffs
    
    @param None

    @retval UINT8    
                   
    
**/
UINT8
CalculateChangeLogoChecksum(
)
{
	EFI_STATUS	Status;
	UINT8	CLogoCheckSum=0;
	EFI_GUID	ChangelogoGuid=EFI_DEFAULT_BMP_LOGO_GUID;
//LEM_D20140804_FL_EIP175100 -	UINTN	FFSADD=0,FFSSIZE=0;
	UINTN	FFSADD=0,FFSSIZE=0;
	    
    Status=GetFFSDataAddress(ChangelogoGuid,FV_MAIN_BASE,&FFSADD,&FFSSIZE);
    if(EFI_ERROR(Status)) return CLogoCheckSum;
	
	FFSADD -= sizeof(EFI_FFS_FILE_HEADER);
	    
	CLogoCheckSum=~((EFI_FFS_FILE_HEADER*)FFSADD)->IntegrityCheck.Checksum.File;
	return	CLogoCheckSum;
}

/**
    Procedure:   WriteToFlash
    Description: this routine will update the checksum value to romhole
    
    @param UINT8   *pData,
    @param UINT32  StartOfBlock,
    @param UINT32  EndOfBlock

    @retval EFI_STATUS    
                   
    
**/
EFI_STATUS
WriteToFlash(
	UINT8	*pData,
	UINT32	StartOfBlock,
	UINT32	EndOfBlock
)
{
	EFI_STATUS	Status=EFI_SUCCESS;
	UINT8	Count=(EndOfBlock-StartOfBlock)/FLASH_BLOCK_SIZE+1;
	UINT8*  pAddress = (UINT8*)StartOfBlock;

	  // Erase all blocks that are affected
    FlashDeviceWriteEnable();
  
    do {
    
	    FlashBlockWriteEnable(pAddress);

	// Erase Block
	    if (!(FlashEraseBlock(pAddress)))  IoWrite32(0x300,0x1111);

	// If First Block being Written and info needed to be written back, write back now
	    FlashProgram( pAddress, 
                    pData, 
                    FLASH_BLOCK_SIZE );
	    

	    FlashBlockWriteDisable(pAddress);
	    Count--;
	    pAddress += FLASH_BLOCK_SIZE;
        pData+=FLASH_BLOCK_SIZE;
    }while(Count>0);

    FlashDeviceWriteDisable();

	return	Status;
}

/**
    Procedure:   UpdateChecksumToFlash
    Description: This routine will update the checksum value to romhole
    
    @param UINT8   CLogoCheckSum
    @param UINT8   RLogoCheckSum

    @retval EFI_STATUS    
                   
    
**/
EFI_STATUS
UpdateChecksumToFlash(
	UINT8	CLogoCheckSum,
	UINT8	RLogoCheckSum
)
{
	EFI_STATUS	Status=EFI_SUCCESS;
    UINTN                           DataSize = 0;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementSmmProtocol = NULL;  
    OEM_LOGO_ROMHOLE_STRUCTURE      *LogoDataAddr = NULL;
	
	Status = pSmst->SmmLocateProtocol(&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementSmmProtocol);
	if(EFI_ERROR(Status))   return  Status;
	 
	Status = gRomHoleReplacementSmmProtocol->GetRomHoleReplacement(RomHoleReplaceMentLogo, &DataSize, &LogoDataAddr);
    if(EFI_ERROR(Status))   return  Status;
    
	LogoDataAddr->OemLogoRomHoleCheckSum.CCheckSum = CLogoCheckSum;
	
    Status = gRomHoleReplacementSmmProtocol->SetRomHoleReplacement(RomHoleReplaceMentLogo, DataSize, LogoDataAddr);  
    if(EFI_ERROR(Status)) return Status;

    if(LogoDataAddr) pSmst->SmmFreePool(LogoDataAddr);

	return	Status;
}

/**
    Procedure:   UpdateLogoCheckSum
    Description: This function will update the checksum of change logo.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS    
                   
    
**/
EFI_STATUS
UpdateChangeLogoCheckSum(
    IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{ 
    EFI_STATUS  Status=EFI_SUCCESS;  
	UINT8	LogoCheckSum=0;
  
//1.Calculate change logo checksum
	LogoCheckSum=CalculateChangeLogoChecksum();

//3.Update their checksum to rom hole
	Status=UpdateChecksumToFlash(LogoCheckSum,0);
    if(EFI_ERROR(Status))  goto _Update_Checksum_exit;
//Update successful flag.        
    Status = RecordSuccessfulFlag();
    
_Update_Checksum_exit:
	if(EFI_ERROR(Status))  pOemSwSmiCpuState->RegEAX |= 0x80000000;
	
    return  Status; 
}

/**
    Procedure:   ReturnRomHoleLogoSize
    Description: This function will return the logo rom hole size. lenovo tool will use it.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS    
                   
    
**/
EFI_STATUS
ReturnLogoRomHoleSize(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
	)
{
    EFI_STATUS                  Status=EFI_SUCCESS;
    ROMHOLE_REPLACEMENT_PROTOCOL    *gRomHoleReplacementSmmProtocol = NULL;
    
    
    Status = pSmst->SmmLocateProtocol(&gRomHoleReplacementSmmProtocolGuid, NULL, &gRomHoleReplacementSmmProtocol);
    if(!EFI_ERROR(Status)){
        pOemSwSmiCpuState->RegEAX |= BIT31; //SMI unsupported
        //pOemSwSmiCpuState->RegECX = LOGO_ROM_HOLE_SIZE;
        
        return Status;
    }
    
    pOemSwSmiCpuState->RegECX = LOGO_ROM_HOLE_SIZE;  //8k-8
    
    return  EFI_SUCCESS;
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

