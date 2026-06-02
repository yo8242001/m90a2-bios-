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

#ifndef _LEM_VROC_MAP_TO_PCIE_SLOT_TABLE_H_
#define _LEM_VROC_MAP_TO_PCIE_SLOT_TABLE_H_
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include "Protocol\LEMSataPortOverrideProtocol.h"
#include <Protocol\VmdDeviceInfoProtocol.h>


//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard0VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    { (UINT32)-1,                       0x8086,          0x2032,           3,                   2,},
#else
//    {                                   0x8086,          0x2032,           3,                   2,},
#endif
        
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    { (UINT32)-1,                       0x8086,          0x2033,           3,                   3,},
#else
//    {                                   0x8086,          0x2033,           3,                   3,},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard1VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard2VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard3VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard4VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard5VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard6VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard7VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard8VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard9VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard10VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard11VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard12VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard13VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard14VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

//--Need ODM Porting
VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE  gBoard15VrocDeviceMapToPcieSlotTable[] = {
        //PCIeSlotBusDevFun (OPTIONAL) //PCIeSlotVID  //PCIeSlotDID  //RootPortNumber  //RootPortOffset
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    { (UINT32)-1,                      (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#else
    {                                  (UINT16)-1,      (UINT16)-1,      (UINTN)-1,           (UINT16)-1}    //end
#endif
};

VROC_DEVICE_MAP_TO_PCIE_SLOT_TABLE *gBoardVrocDeviceMapToPcieSlotTableList[] = {
        gBoard0VrocDeviceMapToPcieSlotTable,
        gBoard1VrocDeviceMapToPcieSlotTable,
        gBoard2VrocDeviceMapToPcieSlotTable,
        gBoard3VrocDeviceMapToPcieSlotTable,
        gBoard4VrocDeviceMapToPcieSlotTable,
        gBoard5VrocDeviceMapToPcieSlotTable,
        gBoard6VrocDeviceMapToPcieSlotTable,
        gBoard7VrocDeviceMapToPcieSlotTable,
        gBoard8VrocDeviceMapToPcieSlotTable,
        gBoard9VrocDeviceMapToPcieSlotTable,
        gBoard10VrocDeviceMapToPcieSlotTable,
        gBoard11VrocDeviceMapToPcieSlotTable,
        gBoard12VrocDeviceMapToPcieSlotTable,
        gBoard13VrocDeviceMapToPcieSlotTable,
        gBoard14VrocDeviceMapToPcieSlotTable,
        gBoard15VrocDeviceMapToPcieSlotTable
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

