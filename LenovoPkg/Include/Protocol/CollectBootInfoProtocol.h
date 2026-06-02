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
// $Header:LenovoPkg\Include\Protocol\CollectBootInfoProtocol.h   2015/11/17 16:53:15 IvanHu $
//
// $Revision: 1 $
//
// $Date: 2015/11/17 16:53:15 
//******************************************************************************
// Revision History
// ----------------
// $Log:LenovoPkg\Include\Protocol\CollectBootInfoProtocol.h  $
//
// 1. 2015/11/17 16:53:15 IvanHu
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  CollectBootInfoProtocol.h
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _COLLECT_BOOT_INFO_PROTOCOL_H_
#define _COLLECT_BOOT_INFO_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
#pragma pack(1)

//Base struct
typedef struct _LEM_BOOT_INFO_STRUCT{
	DLINK 				             Link;	
	UINT16                           Type;
	UINT16                           Index;
	VOID                             *Data; 
}LEM_BOOT_INFO_STRUCT;

typedef struct _LEM_BOOT_INFO_STRUCT_NODE  LEM_BOOT_INFO_STRUCT_NODE;
typedef struct _LEM_BOOT_INFO_STRUCT_NODE{
	UINT16                           Index;
	VOID                             *Data; 
	LEM_BOOT_INFO_STRUCT_NODE        *Next;
}LEM_BOOT_INFO_STRUCT_NODE;

#define COLLECT_BOOT_INFO_PROTOCOL_GUID \
		{ 0x91267ce5, 0x68ce, 0x4d6d, 0xb3, 0x28, 0xf5, 0x0, 0x5d, 0xba, 0xbb, 0x4f }

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gCollectBootInfoProtocolGuid;

//===================================================================================
//  LEM BOOT FLOW INFO PROTOCOL
//===================================================================================
typedef EFI_STATUS (EFIAPI * LEM_ADD_BOOT_INFO)(   
    IN    UINT16   Type,
    IN    UINT16   Index,
    IN    VOID     *Node
);

typedef EFI_STATUS (EFIAPI * LEM_GET_BOOT_INFO)(   
    IN    UINT16   Type,
    IN    UINT16   Index,
    OUT   VOID     **Node
);

typedef EFI_STATUS (EFIAPI * LEM_UPDATE_DATA_BY_TYPE)(   
    IN    UINT16   Type,
    IN    UINT16   Index,
    IN    VOID     *Node
);

typedef EFI_STATUS (EFIAPI * LEM_GET_BOOT_INFO_BY_TYPE)(
	IN    UINT16   Type,
	IN    UINT16   Index,
	OUT   VOID     **Node
);

typedef EFI_STATUS (EFIAPI * LEM_GET_MAX_INDEX_NUM_BY_TYPE)(
    IN    UINT16   Type,
    OUT   UINT16   *MaxIndex
);

typedef EFI_STATUS (EFIAPI * LEM_GET_BOOT_INFO_BY_BO)(
	IN    UINT16   BootNumber,
	OUT   VOID     **Node
);

typedef EFI_STATUS (EFIAPI * LEM_DELET_BOOT_INFO_BY_BO)(
    IN    UINT16   BootNumber
);

typedef EFI_STATUS (EFIAPI * LEM_LIST_ALL_INFO_BY_TYPE)(
);

typedef BOOLEAN (EFIAPI * LEM_CHECK_BOOT_INFO)(
	IN    UINT16   Type,
	IN    UINT16   Index
);

typedef EFI_STATUS (EFIAPI * LEM_RETURN_BOOT_OPTION_TYPE)(
    IN    UINT16   BootNumber,
    OUT   UINT16   *Type,
    OUT   UINT16   *Index
);

typedef EFI_STATUS (EFIAPI * LEM_UPDATE_INDEX_BY_BO)(
	IN    UINT16   BootNumber,
	IN    UINT16   Index
);

typedef void (EFIAPI * LEM_BOOT_INFO_SORT_NETWORK_LIST)(
);

typedef struct _COLLECT_BOOT_INFO_PROTOCOL{
	LEM_ADD_BOOT_INFO            		AddBootInfo;
	LEM_GET_BOOT_INFO                   GetBootInfo;
	LEM_UPDATE_DATA_BY_TYPE             UpdateDataByType;
	LEM_GET_BOOT_INFO_BY_TYPE           GetBootInfoByType;
	LEM_GET_MAX_INDEX_NUM_BY_TYPE       GetMaxIndexNumByType;       //Index always from 0
	LEM_GET_BOOT_INFO_BY_BO		        GetBootInfoByBootOption;
	LEM_DELET_BOOT_INFO_BY_BO           DeletBootInfoByBootOption;
	LEM_GET_BOOT_INFO_BY_BO             GetBootInfoHeadByBootOption;
	LEM_CHECK_BOOT_INFO                 CheckBootInfo;
	LEM_RETURN_BOOT_OPTION_TYPE         RetrunBootOptionType;
	LEM_LIST_ALL_INFO_BY_TYPE           ListAllInfoByType;
	LEM_UPDATE_INDEX_BY_BO              UpdateIndexByBootNumber;
	LEM_BOOT_INFO_SORT_NETWORK_LIST     SortNetworkList;
}COLLECT_BOOT_INFO_PROTOCOL; 

#pragma pack()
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
