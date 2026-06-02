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

#ifndef _LEM_PCIE_SLOT_PRINTED_TABLE_H_
#define _LEM_PCIE_SLOT_PRINTED_TABLE_H_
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

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard0PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x02, 0xFFFFFFFF, 0x8086, 0x1901, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), FALSE},
#else
//    {0x02,             0x8086, 0x1901, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), FALSE},
#endif
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot>>++
        {0x01,             0x8086, 0x4C05, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP576359*
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot++    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x01, 0x00001B00, 0x8086, 0xA32C, 0xffff, TRUE},
#else
//    {0x01,             0x8086, 0xA32C, 0xffff, TRUE},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0x05, 0xFFFFFFFF, 0x8086, 0xA330, STRING_TOKEN(PCIE_DRIVER_05_SAMPLE), FALSE},
#else
//    {0x05,             0x8086, 0xA330, STRING_TOKEN(PCIE_DRIVER_05_SAMPLE), FALSE},
#endif
    
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
//    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
//    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
    
    {0xff, 0xffff, 0xffff, 0xffff, FALSE}    //end
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard1PcieSlotPrintedTable[] = {
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot>>++
       {0x01,             0x8086, 0x4C05, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP576359*
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot<<++
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard2PcieSlotPrintedTable[] = {
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot>>++
        {0x01,             0x8086, 0x43C4, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP576359*
//EIP680906-        {0x02,             0x8086, 0x43C6, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP617874+
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot<<++
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard3PcieSlotPrintedTable[] = {
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot>>++
        {0x01,             0x8086, 0x4C05, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP576359*//EIP576598*
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot<<++
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard4PcieSlotPrintedTable[] = {
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot>>++
       {0x01,             0x8086, 0x43C4, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP576359*
//EIP680906-       {0x02,             0x8086, 0x43C6, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP617874+
//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot<<++
       
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard5PcieSlotPrintedTable[] = {
        {0x01,             0x8086, 0x1905, STRING_TOKEN(PCIE_DRIVER_02_SAMPLE), TRUE}, //EIP580228++
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard6PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard7PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard8PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard9PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard10PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard11PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard12PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard13PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard14PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

//--Need ODM Porting
LEM_PCIE_SLOT_PRINTED_TABLE  gBoard15PcieSlotPrintedTable[] = {
#if defined MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN && MATCH_PCIE_SLOT_PRINTED_TABLE_BY_BUSDEVFUN
    {0xff, 0xFFFFFFFF, 0xffff, 0xffff, 0xffff, FALSE}    //end
#else
    {0xff,             0xffff, 0xffff, 0xffff, FALSE}    //end
#endif
};

LEM_PCIE_SLOT_PRINTED_TABLE *gBoardPcieSlotPrintedTableList[] = {
        gBoard0PcieSlotPrintedTable,
        gBoard1PcieSlotPrintedTable,
        gBoard2PcieSlotPrintedTable,
        gBoard3PcieSlotPrintedTable,
        gBoard4PcieSlotPrintedTable,
        gBoard5PcieSlotPrintedTable,
        gBoard6PcieSlotPrintedTable,
        gBoard7PcieSlotPrintedTable,
        gBoard8PcieSlotPrintedTable,
        gBoard9PcieSlotPrintedTable,
        gBoard10PcieSlotPrintedTable,
        gBoard11PcieSlotPrintedTable,
        gBoard12PcieSlotPrintedTable,
        gBoard13PcieSlotPrintedTable,
        gBoard14PcieSlotPrintedTable,
        gBoard15PcieSlotPrintedTable
};

//---------------------------------------------------------------------------------------- 
//--------------------- Pcie slot default string ----------------------------------------- 
//---------------------------------------------------------------------------------------- 
//if LEM_PCIE_SLOT_PRINTED_TABLE.StrName is invalid (0xffff), use following default string 

STRING_REF  gPcieSlotDefaultStrName[] = {
        STRING_TOKEN(STR_PCIE_SLOT_00),
        STRING_TOKEN(STR_PCIE_SLOT_01),
        STRING_TOKEN(STR_PCIE_SLOT_02),
        STRING_TOKEN(STR_PCIE_SLOT_03),
        STRING_TOKEN(STR_PCIE_SLOT_04),
        STRING_TOKEN(STR_PCIE_SLOT_05),
        STRING_TOKEN(STR_PCIE_SLOT_06),
        STRING_TOKEN(STR_PCIE_SLOT_07),
        STRING_TOKEN(STR_PCIE_SLOT_08),
        STRING_TOKEN(STR_PCIE_SLOT_09),
        STRING_TOKEN(STR_PCIE_SLOT_10),
        STRING_TOKEN(STR_PCIE_SLOT_11),
        STRING_TOKEN(STR_PCIE_SLOT_12),
        STRING_TOKEN(STR_PCIE_SLOT_13),
        STRING_TOKEN(STR_PCIE_SLOT_14),
        STRING_TOKEN(STR_PCIE_SLOT_15),
        
        STRING_TOKEN(STR_PCIE_SLOT_16),
        STRING_TOKEN(STR_PCIE_SLOT_17),
        STRING_TOKEN(STR_PCIE_SLOT_18),
        STRING_TOKEN(STR_PCIE_SLOT_19),
        STRING_TOKEN(STR_PCIE_SLOT_20),
        STRING_TOKEN(STR_PCIE_SLOT_21),
        STRING_TOKEN(STR_PCIE_SLOT_22),
        STRING_TOKEN(STR_PCIE_SLOT_23),
        STRING_TOKEN(STR_PCIE_SLOT_24),
        STRING_TOKEN(STR_PCIE_SLOT_25),
        STRING_TOKEN(STR_PCIE_SLOT_26),
        STRING_TOKEN(STR_PCIE_SLOT_27),
        STRING_TOKEN(STR_PCIE_SLOT_28),
        STRING_TOKEN(STR_PCIE_SLOT_29),
        STRING_TOKEN(STR_PCIE_SLOT_30),
        STRING_TOKEN(STR_PCIE_SLOT_31)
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

