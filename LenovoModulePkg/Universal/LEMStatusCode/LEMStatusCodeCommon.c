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

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <LEMStatusCode.h>
#include <Pei.h>	//LEM_D20140723_FL_EIP176109
#include <Library\OEMEMLib.h>
#include <Library\LnvBeepLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
STATUS_CODE_TO_BYTE_MAP* LEMBeepStatusCodes[] =
{
    //#define EFI_PROGRESS_CODE 0x00000001
    BEEP_PROGRESS_CODES_MAP,
    //#define EFI_ERROR_CODE 0x00000002
    BEEP_ERROR_CODES_MAP
    //#define EFI_DEBUG_CODE 0x00000003
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Simple Status Code handler that generates beep codes for a certain types of
    progress and error codes defined by the BEEP_PROGRESS_CODES_MAP and BEEP_ERROR_CODES_MAP mapping tables.

    @param VOID *PeiServices,
    @param EFI_STATUS_CODE_TYPE Type,
        the type and severity of the error that occurred
    @param EFI_STATUS_CODE_VALUE Value
        the Class, subclass and Operation that caused the error
    
    @retval EFI_STATUS
    TRUE - boot option will be removed from boot list
    FALSE - boot option won't be removed from boot list
    
**/
EFI_STATUS LEMBeepStatus(
    IN VOID *PeiServices,
    IN EFI_STATUS_CODE_TYPE Type,
    IN EFI_STATUS_CODE_VALUE Value
)
{
    UINT32 CodeTypeIndex = STATUS_CODE_TYPE(Type) - 1;
    UINT8 i,n, bnum, btype;
    
    if (CodeTypeIndex >= sizeof(LEMBeepStatusCodes)/sizeof(STATUS_CODE_TO_BYTE_MAP*) ) return EFI_SUCCESS;
        
    n = FindByteCode(LEMBeepStatusCodes[CodeTypeIndex],Value);
//LEM_D20140723_FL_EIP176109 -s
    //use ECMOS CMOS_RECOVERY_0162_ERROR indicate recovery fail
    if(PeiServices){
        EFI_BOOT_MODE   BootMode = 0xff;
        EFI_PEI_SERVICES **gPeiServices = (EFI_PEI_SERVICES **)PeiServices;

        (*gPeiServices)->GetBootMode (gPeiServices, &BootMode);
        if(BootMode == BOOT_IN_RECOVERY_MODE){
            if(Value == PEI_RECOVERY_FAILED || Value == PEI_RECOVERY_NO_CAPSULE){
                //check sum bad
                IoWrite8(0x72,CMOS_RECOVERY_0162_ERROR);IoWrite8(0x73,CMOS_RECOVERY_0162_ERROR);
            }
        }
    }
//LEM_D20140723_FL_EIP176109 -e
/*    
    if (n>0)
    {
        for (i=0; i<n; i++)
        {
            LemBeep(PeiServices,1,2,400000);
            LemDelay(PeiServices,100000);
        }
    }
*/
    bnum= n&0x0f;
    btype= n&0xf0;
    btype>>=4;
    switch(btype)
    {
        case 0://long
            for(i=0;i<bnum;i++){
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
            }
            break;
        case 1:  //short
            for(i=0;i<bnum;i++){
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            }
            break;
        case 2:  //1 long 1short
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            break;
        case 3:
                //1 long 1 long 1 short
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            break;
        case 4:
                //1 long 1 long 1 long 1 short
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            break;
        case 5:
                //1 long 1 long 1 short 1 short
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            break;
        case 6:
                //1 long 1 long 1 short 1 short 1 short
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            break;
        case 7:
                //1 long 1 short 1 short
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            break;
        case 8:
                //1 long 1 short 1 short 1 short
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
            break;
        case 9:
            do {
                //1 short 1 short 1 short 1 long
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,4,2,400000);
                LemDelay(PeiServices,100000);
                LemBeep(PeiServices,1,2,900000);
            } while(Value == PEI_MEMORY_NOT_INSTALLED);
            break;
        default:   
            break;             
    }
    
    return EFI_SUCCESS;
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
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
