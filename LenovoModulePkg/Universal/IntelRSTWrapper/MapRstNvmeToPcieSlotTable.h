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
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

#ifndef _LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE_H_
#define _LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include "Protocol/LEMSataPortOverrideProtocol.h"


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 

//NOTICE: PLEASE DO NOT ADD TG (Teton Glacier) here

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard0RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0x8086,       0xA330,       0x100,          0x09},
#else
//    {0x8086,        0x2822,                                            0x8086,       0xA330,       0x100,          0x09},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0x8086,       0xA32C,       0x200,          0x0a},
#else
//    {0x8086,        0x2822,                                            0x8086,       0xA32C,       0x200,          0x0a},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0x8086,       0xA340,       0x400,          0x0b},
#else
//    {0x8086,        0x2822,                                            0x8086,       0xA340,       0x400,          0x0b},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0x8086,       0x1901,       0x800,          0x0c},
#else
//    {0x8086,        0x2822,                                            0x8086,       0x1901,       0x800,          0x0c},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0xFFFF,       0xFFFF,       0x1000,          0x0d},
#else
//    {0x8086,        0x2822,                                            0xFFFF,       0xFFFF,       0x1000,          0x0d},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0xFFFF,       0xFFFF,       0x2000,          0x0e},
#else
//    {0x8086,        0x2822,                                            0xFFFF,       0xFFFF,       0x2000,          0x0e},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0xFFFF,       0xFFFF,       0x4000,          0x0f},
#else
//    {0x8086,        0x2822,                                            0xFFFF,       0xFFFF,       0x4000,          0x0f},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x8086,        0x2822,             0xFFFFFFFF,                    0xFFFF,       0xFFFF,       0x8000,          0x10},
#else
//    {0x8086,        0x2822,                                            0xFFFF,       0xFFFF,       0x8000,          0x10},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard1RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard2RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
//EIP617874 [USI][Lenovo-AIO][M90a-2] M838z-2 Add Optane support >>+     
    {0x8086,        0x2822,                                              0x8086,        0x43C4,      0x800,          0x0c},
//EIP680906-    {0x8086,        0x2822,                                              0x8086,        0x43C6,      0x1000,          0x0d},
//EIP617874 [USI][Lenovo-AIO][M90a-2] M838z-2 Add Optane support <<+     
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard3RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard4RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
//EIP617874 [USI][Lenovo-AIO][M90a-2] M838z-2 Add Optane support >>+    
    {0x8086,        0x2822,                                              0x8086,        0x43C4,      0x800,          0x0c},
//EIP680906-    {0x8086,        0x2822,                                              0x8086,        0x43C6,      0x1000,          0x0d},
//EIP617874 [USI][Lenovo-AIO][M90a-2] M838z-2 Add Optane support <<+     
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard5RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard6RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard7RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard8RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard9RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard10RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard11RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard12RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard13RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard14RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

//--Need ODM Porting
LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE  gBoard15RstNvmeMapToPcieSlotTable[] = {
//RAIDControllerVID //RAIDControllerDID //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID //PCIeSlotDID //HBAPortNumber //NamespaceId
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xFFFF,        0xFFFF,              0xFFFFFFFF,                     0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#else
    {0xFFFF,        0xFFFF,                                              0xFFFF,        0xFFFF,      0xFFFF,         0xFFFF}    //end
#endif
};

LEM_RST_NVME_MAP_TO_PCIE_SLOT_TABLE *gBoardRstNvmeMapToPcieSlotTableList[] = {
        gBoard0RstNvmeMapToPcieSlotTable,
        gBoard1RstNvmeMapToPcieSlotTable,
        gBoard2RstNvmeMapToPcieSlotTable,
        gBoard3RstNvmeMapToPcieSlotTable,
        gBoard4RstNvmeMapToPcieSlotTable,
        gBoard5RstNvmeMapToPcieSlotTable,
        gBoard6RstNvmeMapToPcieSlotTable,
        gBoard7RstNvmeMapToPcieSlotTable,
        gBoard8RstNvmeMapToPcieSlotTable,
        gBoard9RstNvmeMapToPcieSlotTable,
        gBoard10RstNvmeMapToPcieSlotTable,
        gBoard11RstNvmeMapToPcieSlotTable,
        gBoard12RstNvmeMapToPcieSlotTable,
        gBoard13RstNvmeMapToPcieSlotTable,
        gBoard14RstNvmeMapToPcieSlotTable,
        gBoard15RstNvmeMapToPcieSlotTable
};

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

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

