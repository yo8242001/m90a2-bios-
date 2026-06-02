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

//******************************************************************************
// $Header:\LenovoPkg\Universal\OemExBootOrder\CreatExBootOrderNewUni.c    2015/12/24 17:32:07 ivanhu $
//
// $Revision: 1 $
//
// $Date:2015/12/24 17:32:07   $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\OemExBootOrder\CreatExBootOrderNewUni.c $
//
// 1. 2015/12/24 17:32:07 ivanhu $
//   Initial Version.
// 

/**
     Name: CreatExBootOrderNewUni.c
     
     Description:
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include "token.h"
#include "minisetup.h"
#include <EFI.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <CollectBootInfo.h>
#include <Protocol\CollectBootInfoProtocol.h>
//----------------------------------------------------------------------
// External Function/Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Internal Function Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Global Variable Declaration
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
 
/**
     Procedure:   CreatExBootOrderNewUniHook
     Description:  
     
     @param  
     
     @retval  
**/
VOID CreatExBootOrderNewUniHook(void)
{	
	EFI_STATUS 					    Status;
	UINT8                           index;
	COLLECT_BOOT_INFO_PROTOCOL      *gCollectBootInfoProtocol =NULL;
	LEM_PCIE_NAME_STRUCT            *Temp = NULL;
	
    Status = pBS->LocateProtocol(&gCollectBootInfoProtocolGuid, NULL, &gCollectBootInfoProtocol);
    if(EFI_ERROR(Status)) return;

    for(index=0;;index++)
    {
    	Status = gCollectBootInfoProtocol->GetBootInfoByType(LEM_SlotName,index,&Temp);  	
    	if(EFI_ERROR(Status)) return;
    	
    	switch(Temp->Slot)
    	{
    	case 0:
    	    if(Temp->Name != NULL)
    	        HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_00), Temp->Name);
    		break;
    	case 1:
    	    if(Temp->Name != NULL)
    	        HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_01), Temp->Name);
    		break;
    	case 2:
    	    if(Temp->Name != NULL)
    	        HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_02), Temp->Name);
    	    break;
    	case 3:
    	    if(Temp->Name != NULL)
    	        HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_03), Temp->Name);
    	    break;
    	case 4:
    	    if(Temp->Name != NULL)
    	        HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_04), Temp->Name);
    	    break; 
    	case 5:
    	    if(Temp->Name != NULL)
    	        HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_05), Temp->Name);
    	    break;    	
    	case 6:
    	    if(Temp->Name != NULL)
    	        HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_06), Temp->Name);
    	    break;
    	case 7:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_07), Temp->Name);
            break;
        case 8:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_08), Temp->Name);
            break;
        case 9:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_09), Temp->Name);
            break;
        case 10:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_10), Temp->Name);
            break;
        case 11:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_11), Temp->Name);
            break;
        case 12:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_12), Temp->Name);
            break;
        case 13:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_13), Temp->Name);
            break;
        case 14:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_14), Temp->Name);
            break; 
        case 15:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_15), Temp->Name);
            break;
            
        case 16:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_16), Temp->Name);
            break;
        case 17:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_17), Temp->Name);
            break;
        case 18:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_18), Temp->Name);
            break;
        case 19:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_19), Temp->Name);
            break;
        case 20:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_20), Temp->Name);
            break;
        case 21:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_21), Temp->Name);
            break;
        case 22:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_22), Temp->Name);
            break;
        case 23:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_23), Temp->Name);
            break;
        case 24:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_24), Temp->Name);
            break; 
        case 25:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_25), Temp->Name);
            break;      
        case 26:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_26), Temp->Name);
            break;
        case 27:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_27), Temp->Name);
            break;
        case 28:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_28), Temp->Name);
            break;
        case 29:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_29), Temp->Name);
            break;
        case 30:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_30), Temp->Name);
            break;
        case 31:
            if(Temp->Name != NULL)
                HiiLibSetString(gHiiHandle, STRING_TOKEN(STR_PCIE_SLOT_31), Temp->Name);
            break;
            
    	default:
    		break;
    	}  	
    }
 
	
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
