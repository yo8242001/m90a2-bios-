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

#ifndef _LEM_SATA_PORT_MAPPING_TABLE_H_
#define _LEM_SATA_PORT_MAPPING_TABLE_H_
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

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard0SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
//EIP568742 [USI][Lenovo-AIO][M90a-2]M90a-2 need to support RAID Mode. >>*        
    //{0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x4D32, 0x8086, 0x2822}, //EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot++
           
    {0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822},
//EIP568742 [USI][Lenovo-AIO][M90a-2]M90a-2 need to support RAID Mode. <<* 
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. >>
    {0x02, 0xFF, 0x01, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822}, 
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. <<
//    {0x02, 0xFF, 0x01, 0xffff, 0xffff, 0x8086, 0xA352, 0x8086, 0x2822},
//    {0x03, 0xFF, 0x02, 0xffff, 0xffff, 0x8086, 0xA352, 0x8086, 0x2822},
//    {0x04, 0xFF, 0x03, 0xffff, 0xffff, 0x8086, 0xA352, 0x8086, 0x2822},
//    {0x05, 0xFF, 0x04, 0xffff, 0xffff, 0x8086, 0xA352, 0x8086, 0x2822},
//    {0x06, 0xFF, 0x05, 0xffff, 0xffff, 0x8086, 0xA352, 0x8086, 0x2822},
//    {0x07, 0xFF, 0x06, 0xffff, 0xffff, 0x8086, 0xA352, 0x8086, 0x2822},
//    {0x08, 0xFF, 0x07, 0xffff, 0xffff, 0x8086, 0xA352, 0x8086, 0x2822},
    
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard1SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
        //EIP568742 [USI][Lenovo-AIO][M90a-2]M90a-2 need to support RAID Mode. >>*            
        //{0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x4D32, 0x8086, 0x2822},//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot++
        {0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822},
        //EIP568742 [USI][Lenovo-AIO][M90a-2]M90a-2 need to support RAID Mode. <<*
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. >>
        {0x02, 0xFF, 0x01, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822}, 
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. <<		
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard2SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
        //EIP568742 [USI][Lenovo-AIO][M90a-2]M90a-2 need to support RAID Mode. >>*            
        //{0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x4D32, 0x8086, 0x2822},//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot++
        {0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822},
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. >>
        {0x02, 0xFF, 0x01, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822}, 
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. <<		
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard3SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
        //EIP568742 [USI][Lenovo-AIO][M90a-2]M90a-2 need to support RAID Mode. >>*            
        //{0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x4D32, 0x8086, 0x2822},//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot++
        {0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822},
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. >>
        {0x02, 0xFF, 0x01, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822}, 
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. <<
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard4SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
        //EIP568742 [USI][Lenovo-AIO][M90a-2]M90a-2 need to support RAID Mode. >>*            
        //{0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x4D32, 0x8086, 0x2822},//EIP564186[USI][Lenovo-AIO][M90a-2] Can't detect M.2 Boot device after warm boot++
        {0x01, 0xFF, 0x00, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822},
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. >>
        {0x02, 0xFF, 0x01, 0xffff, 0xffff, 0x8086, 0x43D2, 0x8086, 0x2822}, 
//EIP569645 [USI][Lenovo-AIO][M90a-2] The information of SATA1 and SATA2 could not be shown in system summary. <<
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard5SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard6SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard7SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard8SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard9SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard10SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard11SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard12SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard13SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard14SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};

LEM_SATA_PORT_MAPPING_STRUCTURE gBoard15SataPortOverrideTable[]={
    //Printed Port, Actual Port--Need ODM Porting,0xff meaning printed port number same as actual port number.
    {0xff, 0xff, 0xff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff}   //end flag format :{0xff,MaxPortNum}
};


LEM_SATA_PORT_MAPPING_STRUCTURE *gSataPortOverrideTableList[] = { \
    gBoard0SataPortOverrideTable,
    gBoard1SataPortOverrideTable,
    gBoard2SataPortOverrideTable,
    gBoard3SataPortOverrideTable,
    gBoard4SataPortOverrideTable,
    gBoard5SataPortOverrideTable,
    gBoard6SataPortOverrideTable,
    gBoard7SataPortOverrideTable,
    gBoard8SataPortOverrideTable,
    gBoard9SataPortOverrideTable,
    gBoard10SataPortOverrideTable,
    gBoard11SataPortOverrideTable,
    gBoard12SataPortOverrideTable,
    gBoard13SataPortOverrideTable,
    gBoard14SataPortOverrideTable,
    gBoard15SataPortOverrideTable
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

