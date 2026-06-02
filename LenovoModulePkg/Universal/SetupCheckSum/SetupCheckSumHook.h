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

//******************************************************************************
// $Header:\Universal\SetupCheckSum\SetupCheckSumHook.h   2013/8/16 15:38:35    DerekLun$
//
// $Revision:x $
//
// $Date: 2012/8/31 10:34:01 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\SetupCheckSum\SetupCheckSumHook.h $
//
// 1. 2013/8/16 15:38:20	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  SetupCheckSumHook.h
//
// Description:	
//		This file include the temp definiton of VAR, we need sync this structure 
// when core update.
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef  _LEM_SETUP_CHECKSEM_H_
#define  _LEM_SETUP_CHECKSEM_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
//#include <AmiModulePkg\NVRAM\NVRAM.h>
//#include <Library/AmiCriticalSectionLib.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
//#pragma pack(push,1)

//typedef BOOLEAN (*NVRAM_UPDATE_ROUTINE)(IN VOID *Address, UINTN Size);
//typedef BOOLEAN (*NVRAM_PROGRAM_ROUTINE)(IN VOID *Address, UINTN Size, VOID *Data);


//typedef struct
//{
//    NVRAM_UPDATE_ROUTINE EnableUpdate;
//    NVRAM_UPDATE_ROUTINE DisableUpdate;
//    NVRAM_UPDATE_ROUTINE EraseBytes;
//    NVRAM_PROGRAM_ROUTINE WriteBytes;
//} VARIABLE_INTERFACE;

//typedef struct
//{
//    UINT32 Mode;
//    UINT32 HeaderLength;
//    UINT32 NvramMode;
//    UINT32 InfoCount, LastInfoIndex;
//    NVRAM_STORE_INFO NvramInfo[10];
//    NVRAM_STORE_INFO *NvInfo, *MemInfo;
//    VARIABLE_INTERFACE *NvInterface, *MemInterface;
//    UINT8 *BackupAddress;
//#ifdef HYBRID_NV_INTERFACE
//    UINTN AddressDelta;
//    UINT8* NvramFlashAddress;
//#endif
//} VARSTORE_INFO;

//typedef struct
//{
//    DLIST LetterIndex['z'-'a'+1];
//    DLIST OtherIndex;
//    DLIST Blanks;
//    UINT8 *Buffer;
//    UINTN UsedSize;
//    UINTN BufferSize;
//} VAR_INDEX;

//when this type is changed, initialization of the NvRamMailboxBuffer variable must also be changed.
//typedef struct
//{
//TODO: StopRtDataAccess - must be the first field; NvramSmi driver is using it
//    BOOLEAN StopRtDataAccess;
//    VARSTORE_INFO *VarStoreInfoPtr;
//    VAR_INDEX *VarIndexPtr;
//    BOOLEAN SwitchToRuntime;
//    CRITICAL_SECTION NvramCs;
//    EFI_PHYSICAL_ADDRESS NvramDriverBuffer;
//    UINT32 NvramBuffSize;
//} NVRAM_MAILBOX;

//#pragma pack(pop)

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

EFI_STATUS DxeSetVariable(
    IN CHAR16 *VariableName, IN EFI_GUID *VendorGuid,
    IN UINT32 Attributes, IN UINTN DataSize, IN VOID *Data
);


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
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
