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
// $Header: \LenovoPkg\Universal\UltraFunction\UltraFunctionTable\UltraFunctionTable.h $
//
// $Revision: 1 $
//
// $Date: $
//**********************************************************************

#ifndef __ULTRA_FUNCTION_TABLE_HEADER__
#define __ULTRA_FUNCTION_TABLE_HEADER__
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <Dxe.h>
#include <AmiDxeLib.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#define  LUFT_SIG 0x5446554c     //LUFT 
#define  USBF_SIG 0x46425355     //USBF: 0x46425355

UINT8    T_ACPI_LUFT_OEM_ID[6];
UINT8    T_ACPI_LUFT_OEM_TBL_ID[8];

EFI_GUID OEMLuftSys32Guid       = { 0x522a3fbc, 0xe2ed, 0x4625, 0xa6, 0x3a, 0x6d, 0x13, 0x03, 0x98, 0xf0, 0xc0 };
EFI_GUID OEMLuftSys64Guid       = { 0xecfbc2b4, 0xc905, 0x4b2b, 0x81, 0xcd, 0xfb, 0xc5, 0x8b, 0x2c, 0xb5, 0xd6 };   

#pragma pack(1)
// Struct Definitions
typedef struct {
    UINT32      VluNameOff;         //Value Name Offset;
    UINT32      VluNameSize;        //Value Name Size;
    UINT32      Type;               //Item Type;
    UINT32      Value;              //Item Value;
    UINT32      ValueSize;          //Valude string size.
    UINT32      Action;             //Item Action;
} OEM_LUFT_ITEM;

typedef struct {
    UINT32          KeyNameOff;     //Key Name Offset;
    UINT32          KeyNameSize;    //Key Name Size;
    UINT32          ItemNum;        //Item Number;
    UINT32          ItemOff1;       //Item 1 offset;
    UINT32          ItemOff2;       //Item 2 offset;
    UINT32          ItemOff3;       //Item 3 offset;
    UINT32          ItemOff4;       //Item 4 offset;
    UINT32          ItemOff5;       //Item 5 offset;
    UINT32          ItemOff6;       //Item 6 offset;
    OEM_LUFT_ITEM   Item1;          //Item 1 ;
    OEM_LUFT_ITEM   Item2;          //Item 2 ;
    OEM_LUFT_ITEM   Item3;          //Item 3 ;
    OEM_LUFT_ITEM   Item4;          //Item 4 ;
    OEM_LUFT_ITEM   Item5;          //Item 5 ;
    OEM_LUFT_ITEM   Item6;          //Item 6 ;
} OEM_LUFT_KEY;

typedef struct {
    UINT32          KeyNum;             //Item Number;
    UINT32          KeyOff1;            //Registry Key 1 Offset;
    UINT32          KeyOff2;            //Registry Key 2 Offset;
    UINT32          KeyOff3;            //Registry Key 3 Offset;
    UINT32	        KeyOff4;		    //Registry Key 4 Offset;
    OEM_LUFT_KEY    Key1;               //Registry Key 1;
    OEM_LUFT_KEY    Key2;               //Registry Key 2;
    OEM_LUFT_KEY    Key3;               //Registry Key 3;  //lisa_dd
    OEM_LUFT_KEY    Key4;		        //Registry Key 4;  //Rongzq
} OEM_LUFT_REGISTRY;

typedef struct {
    UINT32      FuncName;               //Function name;
    UINT32      Switch;                 //Enable or Disable this function;
    UINT32      LastRun;                //Last Running status;
    UINT32      BinSize32;              //Binary size for 32 bit OS;
    UINT32      BinOff32;               //Binary offset for 32 bit OS;
    UINT32      BinSize64;              //Binary size for 64 bit OS;
    UINT32      BinOff64;               //Binary offset for 64 bit OS;
    UINT32      RegOffset;              //Registry offset for this function;
    UINT64      Reserved1;              //Reserved;
    UINT64      Reserved2;              //Reserved;
    UINT64      Reserved3;              //Reserved;
    UINT64      Reserved4;              //Reserved; 
    OEM_LUFT_REGISTRY       RegKey;     //Registry Key;
} OEM_LUFT_FUNCTION;

typedef struct {
    UINT8       CmpSts;                 //Get the Computrace Variable. 00 - Computrace disable; 01 - Computrace enable
    UINT8       LuftSwitch;             //Get the Policy. 00 - LUFT function disable; 01 - LUFT function enable
    UINT8       LastStatus;             //The Last Status. 00 - not running at last boot; 01 - running at last boot
    UINT8       DebugFlag;              //debug flag status. 
    UINT16      FuncNum;                //define the supported function number
    UINT32      FuncOff1;               //Function 1 offset in this ACPI table.
    UINT32      FuncOff2;               //Function 2 offset in this ACPI table.
    UINT32      FuncOff3;               //Function 3 offset in this ACPI table.
    UINT32      ResvOff;                //The Reserved Function offset in this ACPI table.
    OEM_LUFT_FUNCTION   Function1;      //Function1 Fields.
    OEM_LUFT_FUNCTION   Function2;      //Function2 Fields.
    OEM_LUFT_FUNCTION   Function3;      //Function3 Fields.
    OEM_LUFT_FUNCTION   FuncRevd;       //FuncRevd  Fields.
    UINT8       Luft[204056];           //Store the system file.204240
	UINT8       StrDb[0x2000];    
}OEM_LUFT_SPECIFIC_FIELDS;

typedef struct {
  ACPI_HDR                  Header;
  OEM_LUFT_SPECIFIC_FIELDS  SpecificFields;
} EFI_ACPI_LUFT;

typedef struct {
    UINT8   LuftSwitchFlag;
    UINT8   LastRunFlag;
    UINT8   Sub1LastRunStatus;
}ULTRA_LAST_STATUS;

#pragma pack()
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
