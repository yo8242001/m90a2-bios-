//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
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
// $Header: $
//
// $Revision: $
//
// $Date: $
//**********************************************************************

/** @file OemBoardVerbTable.h
    Oem Board Verb Table header file.

**/
//*************************************************************************
///////////////////////////////////////////////M90A-2_dGPU_31B8//////////////////////////////////////////////////
UINT32 M90A_2_NormalOemVerb_dGPU[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================
//
//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31B817AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31B8
//The number of verb command block : 
//
//    NID 0x12 : 0x90A60140
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11030
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31B8
0x001720B8,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C40,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C30,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<
};

//Disable Internal Speaker
UINT32  M90A_2_DisIntSpkOemVerb_dGPU[] = {
	//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31B817AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31B8
//The number of verb command block : 

//    NID 0x12 : 0x90A60130
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11020
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31B8
0x001720B8,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C30,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C20,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};

//Disable MicroPhone
UINT32  M90A_2_DisIntMicOemVerb_dGPU[] = {
	//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31B817AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31B8
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31B8
0x001720B8,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<
};

//Disable Internal Speaker/MicroPhone
UINT32  M90A_2_DisIntSpkAndMicOemVerb_dGPU[] = {
	//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31B817AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31B8
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31B8
0x001720B8,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};

///////////////////////////////////////////////M90A_2_UMA_31BA//////////////////////////////////////////////////

UINT32 M90A_2_NormalOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================
//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31BA17AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31BA
//The number of verb command block : 

//    NID 0x12 : 0x90A60140
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11030
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31BA
0x001720BA,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C40,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C30,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<
};


//Disable Internal Speaker
UINT32  M90A_2_DisIntSpkOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31BA17AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31BA
//The number of verb command block : 

//    NID 0x12 : 0x90A60130
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11020
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31BA
0x001720BA,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C30,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C20,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};

//Disable MicroPhone
UINT32  M90A_2_DisIntMicOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31BA17AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31BA
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31BA
0x001720BA,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<
};

//Disable Internal Speaker/MicroPhone
UINT32  M90A_2_DisIntSpkAndMicOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_319317AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA3193
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31BA
0x001720BA,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};



///////////////////////////////////////////////M848Z_UMA_32C2//////////////////////////////////////////////////

UINT32 M848z_NormalOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31C217AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31C2
//The number of verb command block : 

//    NID 0x12 : 0x90A60140
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11030
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31C2
0x001720C2,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C40,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C30,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<
};

//Disable Internal Speaker
UINT32  M848Z_DisIntSpkOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31C217AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31C2
//The number of verb command block : 

//    NID 0x12 : 0x90A60130
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11020
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31C2
0x001720C2,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C30,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C20,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};

//Disable MicroPhone
UINT32  M848Z_DisIntMicOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31C217AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31C2
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31C2
0x001720C2,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<        
};


//Disable Internal Speaker/MicroPhone
UINT32  M848Z_DisIntSpkAndMicOemVerb_UMA[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31C217AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31C2
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31C2
0x001720C2,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};

///////////////////////////////////////////////M848Z_dGPU_32C1//////////////////////////////////////////////////
UINT32 M848z_NormalOemVerb_dGPU[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_32C117AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA32C1
//The number of verb command block : 

//    NID 0x12 : 0x90A60140
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11030
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA32C1
0x001720C1,
0x00172132,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C40,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C30,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. <<  
};

//Disable Internal Speaker
UINT32  M848Z_DisIntSpkOemVerb_dGPU[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_32C117AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA32C1
//The number of verb command block : 

//    NID 0x12 : 0x90A60130
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11020
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA32C1
0x001720C1,
0x00172132,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C30,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C20,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};
	
	
//Disable MicroPhone
UINT32  M848Z_DisIntMicOemVerb_dGPU[] = {	
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_32C117AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA32C1
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA32C1
0x001720C1,
0x00172132,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. << 
};
	
	
//Disable Internal Speaker/MicroPhone
UINT32  M848Z_DisIntSpkAndMicOemVerb_dGPU[] = {	

//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_32C117AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA32C1
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA32C1
0x001720C1,
0x00172132,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};

///////////////////////////////////////////////M940Z_dGPU_31B9//////////////////////////////////////////////////
UINT32 M940z_NormalOemVerb_dGPU[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31B917AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31B9
//The number of verb command block : 

//    NID 0x12 : 0x90A60140
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11030
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31B9
0x001720B9,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C40,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C30,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. << 
};
	
//Disable Internal Speaker
UINT32  M940Z_DisIntSpkOemVerb_dGPU[] = {
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31BA17AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31BA
//The number of verb command block : 

//    NID 0x12 : 0x90A60130
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x02A11020
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31BA
0x001720BA,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271C30,
0x01271D01,
0x01271EA6,
0x01271F90,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971C20,
0x01971D10,
0x01971EA1,
0x01971F02,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};
	
//Disable MicroPhone
UINT32  M940Z_DisIntMicOemVerb_dGPU[] = {	
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_31BA17AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA31BA
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x90170110
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211020
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31BA
0x001720BA,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471C10,
0x01471D01,
0x01471E17,
0x01471F90,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C20,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. >>
0x057486A6,
//==========Dos beep path -1:
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. >>*
//0x00B3F41F,  //EIP581731 [USI][Lenovo-AIO][M90a-2][0DA] Update Audio Table for Beep Sound.
0x00B3F409,
//EIP594519 [USI][Lenovo-AIO][M90a-2] The error message beep sound too loud. <<*
0x00C3F11F, 
0x00C3F001,
0x01470740,
//==========Dos beep path -2: 
0x01470740,
0x0143B000,
0x01470C02,
0x01470C02
//EIP575224 [USI][Lenovo-AIO][M90a-2] No Beep sound in clear CMOS or error during post. << 
};

//Disable Internal Speaker/MicroPhone
UINT32  M940Z_DisIntSpkAndMicOemVerb_dGPU[] = {		
//===================================================================================================
//
//                               Realtek Semiconductor Corp.
//
//===================================================================================================

//Realtek High Definition Audio Configuration - Version : 5.0.2.X
//Realtek HD Audio Codec : ALC235
//PCI PnP ID : PCI\VEN_8086&DEV_2668&SUBSYS_319317AA
//HDA Codec PnP ID : HDAUDIO\FUNC_01&VEN_10EC&DEV_0235&SUBSYS_17AA3193
//The number of verb command block : 

//    NID 0x12 : 0x411111F0
//    NID 0x14 : 0x411111F0
//    NID 0x17 : 0x40000000
//    NID 0x18 : 0x411111F0
//    NID 0x19 : 0x411111F0
//    NID 0x1A : 0x411111F0
//    NID 0x1B : 0x411111F0
//    NID 0x1D : 0x40F79A2D
//    NID 0x1E : 0x411111F0
//    NID 0x21 : 0x02211010
//    NID 0x20 : 0x0030FFFF


//===== HDA Codec Subsystem ID Verb-table =====
//HDA Codec Subsystem ID  : 0x17AA31BA
0x001720BA,
0x00172131,
0x001722AA,
0x00172317,


//===== Pin Widget Verb-table =====
//Widget node 0x01 :
0x0017FF00,
0x0017FF00,
0x0017FF00,
0x0017FF00,
//Pin widget 0x12 - DMIC
0x01271CF0,
0x01271D11,
0x01271E11,
0x01271F41,
//Pin widget 0x14 - FRONT (Port-D)
0x01471CF0,
0x01471D11,
0x01471E11,
0x01471F41,
//Pin widget 0x17 - MONO-OUT (Port-H)
0x01771C00,
0x01771D00,
0x01771E00,
0x01771F40,
//Pin widget 0x18 - NPC
0x01871CF0,
0x01871D11,
0x01871E11,
0x01871F41,
//Pin widget 0x19 - MIC2 (Port-F)
0x01971CF0,
0x01971D11,
0x01971E11,
0x01971F41,
//Pin widget 0x1A - LINE1 (Port-C)
0x01A71CF0,
0x01A71D11,
0x01A71E11,
0x01A71F41,
//Pin widget 0x1B - LINE2 (Port-E)
0x01B71CF0,
0x01B71D11,
0x01B71E11,
0x01B71F41,
//Pin widget 0x1D - BEEP-IN
0x01D71C2D,
0x01D71D9A,
0x01D71EF7,
0x01D71F40,
//Pin widget 0x1E - S/PDIF-OUT1
0x01E71CF0,
0x01E71D11,
0x01E71E11,
0x01E71F41,
//Pin widget 0x21 - HP-OUT (Port-I)
0x02171C10,
0x02171D10,
0x02171E21,
0x02171F02,


//==========Widget node 0x20 :  (JD1 Enable for 2 JD mode )
0x02050009,
0x0204E003,
0x02050004,
0x0204AA49,
//==========Widget node 0x20 - 1 for internal speaker 2W4ohm setting:
0x02050038,
0x02048901,
0x0205004B,
0x02045555,
//==========Widget node 0x20 - 2 :
0x0205004A,
0x02043FC0,
0x0205003D,
0x020482BA,
//==========Widget node 0x20 - 3 :
0x02050039,
0x0204110F,
0x02050031,
0x0204E000,
//==========Widget node 0x20 - 4 :
0x02050037,
0x02044A05,
0x0205001B,
0x02040A0B,
//==========Widget node 0x20 - 5 :
0x02050046,
0x02040004,
0x02050010,
0x02040020,
//==========Widget node 0x20 - 6 :
0x02050040,
0x02041800,
0x02050008,
0x02046A0C,
//==========Widget node 0x57 :
0x05750003,
0x057486A6,
0x05750003,
0x057486A6
};

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2014, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
