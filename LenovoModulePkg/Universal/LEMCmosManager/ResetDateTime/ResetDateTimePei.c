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
//
// $Header: $
//
//******************************************************************************

#include <EFI.h>
#include <PEI.h>
#include <Token.h>
#include <AmiLib.h>
#include <AmiPeiLib.h>
//#include <Library/AmiCmosLib.h>
#include <Library/LEMCSPLib.h>
#include <Ppi\MiscFunctionPortingPpi.h>

#define RST_CMOS_DATE_TIME_GUID \
    {0xac9b9ab6, 0xd41c, 0x4784, 0xb8, 0x48, 0xa7, 0x4e, 0x94, 0xf6, 0x93, 0x74}

typedef struct {
	EFI_HOB_GUID_TYPE Header;
	BOOLEAN	CMOS_BAD_FLAG;
} RST_CMOS_DATE_TIME_HOB;

//--------------------------------------------------------
//			RSTCMOSDateTimePEI Entry
//--------------------------------------------------------
EFI_STATUS ResetDateTimePeiEntryPoint(
    IN EFI_FFS_FILE_HEADER *FfsHeader,
    IN EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS Status = EFI_SUCCESS;
    RST_CMOS_DATE_TIME_HOB *pHob;
    EFI_GUID RstCmosDateTimeHobGuid = RST_CMOS_DATE_TIME_GUID;
    BOOLEAN CheckCMOSFlag = FALSE;
    MISC_FUNCTION_PORTING_PPI *pMiscFunctionPortingPpi;
    
    //Create a hob to store CMOS Bad Flag.
    Status=(*PeiServices)->CreateHob(PeiServices, EFI_HOB_TYPE_GUID_EXTENSION, sizeof(RST_CMOS_DATE_TIME_HOB), &pHob);
    if(!EFI_ERROR(Status)) {
        pHob->Header.Name = RstCmosDateTimeHobGuid;
        pHob->CMOS_BAD_FLAG = FALSE;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH]******RSTCMOSDateTimePEI_EntryPoint ******\n"));
    Status = (*PeiServices)->LocatePpi(PeiServices,
                                       &gMiscFunctionPortingPpiGuid,
                                       0,
                                       NULL,
                                       &pMiscFunctionPortingPpi);
    if(!EFI_ERROR(Status))
        Status = pMiscFunctionPortingPpi->EnhanceCheckCmos(&CheckCMOSFlag);
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] EnhanceCheckCmos Status = %r \n" ,Status ));
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH] CheckCMOSFlag = %x \n" ,CheckCMOSFlag));
    
    if( /*!SbIsRtcPwrValid() ||*/ CheckCMOSFlag) //AmiCmosLib
    {
#ifndef LENOVO_CMOS_ECMOS_DEFAULT_VALUE
#define LENOVO_CMOS_ECMOS_DEFAULT_VALUE   0xCE  //0xFF  //0xCE for test only, change to 0xFF as formal patch
#endif
#ifndef CMOS_IO_EXT_INDEX
#define CMOS_IO_EXT_INDEX 0x72
#endif
#ifndef CMOS_IO_EXT_DATA
#define CMOS_IO_EXT_DATA 0x73
#endif
        LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] RtcPwr Invalid, Cmos Bad \n"));
        
        //init CMOS/ECMOS
#if defined CMOS_LOAD_DEFAULT_FLAG && CMOS_LOAD_DEFAULT_FLAG
        IoWrite8(CMOS_IO_EXT_INDEX, CMOS_LOAD_DEFAULT_FLAG);
        IoWrite8(CMOS_IO_EXT_DATA, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
#endif
        
#if defined CMOS_POWER_LOSS_FLAG && CMOS_POWER_LOSS_FLAG
        IoWrite8(CMOS_IO_EXT_INDEX, CMOS_POWER_LOSS_FLAG);
        IoWrite8(CMOS_IO_EXT_DATA, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
#endif
        
#if defined CMOS_RNR_OFFSET && CMOS_RNR_OFFSET
        if(CMOS_RNR_OFFSET >= 0x80)
        {
            IoWrite8(CMOS_IO_EXT_INDEX, CMOS_RNR_OFFSET);
            IoWrite8(CMOS_IO_EXT_DATA, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
        }
        else
        {
            IoWrite8(CMOS_ADDR_PORT, CMOS_RNR_OFFSET);
            IoWrite8(CMOS_DATA_PORT, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
        }
#endif
        
#if defined CMOS_REST_TYPE_FLAG && CMOS_REST_TYPE_FLAG
        IoWrite8(CMOS_IO_EXT_INDEX, CMOS_REST_TYPE_FLAG);
        IoWrite8(CMOS_IO_EXT_DATA, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
#endif
        
#if defined CMOS_RECOVERY_0162_ERROR && CMOS_RECOVERY_0162_ERROR
        IoWrite8(CMOS_IO_EXT_INDEX, CMOS_RECOVERY_0162_ERROR);
        IoWrite8(CMOS_IO_EXT_DATA, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
#endif
        
#if defined CMOS_PARA_OFFSET && CMOS_PARA_OFFSET
        IoWrite8(CMOS_ADDR_PORT, CMOS_PARA_OFFSET);
        IoWrite8(CMOS_DATA_PORT, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
#endif
        
#if defined ASSETID_ON_RECOVERY_FLAG_REG && ASSETID_ON_RECOVERY_FLAG_REG
        if(ASSETID_ON_RECOVERY_FLAG_REG >= 0x80)
        {
            IoWrite8(CMOS_IO_EXT_INDEX, ASSETID_ON_RECOVERY_FLAG_REG);
            IoWrite8(CMOS_IO_EXT_DATA, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
        }
        else
        {
            IoWrite8(CMOS_ADDR_PORT, ASSETID_ON_RECOVERY_FLAG_REG);
            IoWrite8(CMOS_DATA_PORT, LENOVO_CMOS_ECMOS_DEFAULT_VALUE);
        }
#endif
        
        //Add other CMOS/ECMOS init here
        //...
    }
    
    if(CheckCMOSFlag) {
        pHob->CMOS_BAD_FLAG = TRUE;
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "[IH]******RSTCMOSDateTimePEI_EntryPoint End****** \n"));
    return EFI_SUCCESS;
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
