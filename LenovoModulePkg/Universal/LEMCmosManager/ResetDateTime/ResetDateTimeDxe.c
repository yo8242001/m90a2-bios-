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
//
// $Header: Lenovo\OEMEM\RSTCMOSDateTime\RSTCMOSDateTime.c
//
//******************************************************************************
// Revision History
// ----------------
//
// 1     12/26/2011 1:34p Jakesen Wang
// Fix issue that three Boot sequence can not be changed by SMI interface on some boards.
//
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <HOB.h>
#include <Library/LEMCSPLib.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define RST_CMOS_DATE_TIME_GUID \
    {0xac9b9ab6, 0xd41c, 0x4784, 0xb8, 0x48, 0xa7, 0x4e, 0x94, 0xf6, 0x93, 0x74}

typedef struct {
	EFI_HOB_GUID_TYPE Header;
	UINT8	CMOS_BAD_FLAG;
} RST_CMOS_DATE_TIME_HOB;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    ResetDateTimeDxeEntryPoint
        
    @param EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
ResetDateTimeDxeEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    BOOLEAN                     CheckCMOSFlag = FALSE;
    EFI_TIME                    Time;
    EFI_HANDLE                  Handle = NULL;
    VOID                        *pHobList = NULL;
    RST_CMOS_DATE_TIME_HOB      *pHob;
    EFI_GUID                    RstCmosDateTimeHobGuid = RST_CMOS_DATE_TIME_GUID;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    // Get Hob List
    pHobList = GetEfiConfigurationTable(pST, &gEfiHobListGuid);
    
    if(pHobList) {
        // Find CMOS Bad Hob.
        pHob = (RST_CMOS_DATE_TIME_HOB*)pHobList;

        while (!EFI_ERROR(Status = FindNextHobByType(EFI_HOB_TYPE_GUID_EXTENSION, &pHob)))
        {
            if (guidcmp(&pHob->Header.Name, &RstCmosDateTimeHobGuid)==0) {
                if (pHob->CMOS_BAD_FLAG){
                    Status=pRS->GetTime(&Time, NULL);
                    if (!EFI_ERROR(Status)){	
                        Time.Hour = 0;
                        Time.Minute = 0;
                        Time.Second = 0;
                        Time.Month = DEFAULT_MONTH;
                        Time.Day = DEFAULT_DAY;
                        Time.Year = DEFAULT_YEAR;
                        pRS->SetTime(&Time);
                    }
                }
                break;
            }
        }
    }
    
    return Status;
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
