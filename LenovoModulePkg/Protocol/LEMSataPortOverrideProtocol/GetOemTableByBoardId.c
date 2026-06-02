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

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>
#include <EFI.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Dxe.h>
#include "LEMSataPortMappingTable.h"
#include "LEMPcieSlotPrintedTable.h"
#include <GenericVar.h>
#include <Protocol/LEMSataPortOverrideProtocol.h>
#include <Library/LEMBSPLib.h>
#include <Library/LEMBoardIdsLib.h>
#include <Library/CpuPlatformLib.h> //EIP580228++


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
    GetBoardID
    
    @param 
    
    @retval UINT8
    
**/
UINT8
GetBoardID()
{
    UINT8   BoardID = 0;
    
    
    BoardID = LEMGetBoardIDLib();
    
    return BoardID;
}

/**
    GetSataPortOverrideTable
    
    @param 
    
    @retval LEM_SATA_PORT_MAPPING_STRUCTURE*
    
**/
LEM_SATA_PORT_MAPPING_STRUCTURE*
GetSataPortOverrideTable()
{
    UINT8                               BoardID = 0;
    LEM_SATA_PORT_MAPPING_STRUCTURE     *mSataPortMapping = NULL;
    
    
    BoardID = GetBoardID();
    mSataPortMapping = gSataPortOverrideTableList[BoardID];
    
    return mSataPortMapping;
}

/**
    GetPcieSlotPrintedTable
    
    @param 
    
    @retval LEM_PCIE_SLOT_PRINTED_TABLE*
    
**/
LEM_PCIE_SLOT_PRINTED_TABLE*
GetPcieSlotPrintedTable()
{
    UINT8                           BoardID = 0;
    LEM_PCIE_SLOT_PRINTED_TABLE     *mBoardPcieSlotPrintedTable = NULL;
    
    
    BoardID = GetBoardID();
    mBoardPcieSlotPrintedTable = gBoardPcieSlotPrintedTableList[BoardID];
    //EIP580228>>++
    if(IsCmlCpu()&& (BoardID == 0 || BoardID == 1 || BoardID == 3) ){
        mBoardPcieSlotPrintedTable = gBoardPcieSlotPrintedTableList[5] ; //override pcie bridege Did to CML  
    }
    //EIP580228<<++

    return mBoardPcieSlotPrintedTable;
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
