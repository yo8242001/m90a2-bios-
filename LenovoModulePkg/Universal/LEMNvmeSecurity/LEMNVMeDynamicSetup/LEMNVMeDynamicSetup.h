//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: /Alaska/Tools/template.h 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.h $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <LEMNVMeDynamicSetup.h>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef __LEM_NVME_DYNAMIC_SETUP_H__
#define __LEM_NVME_DYNAMIC_SETUP_H__
#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(push,1)

typedef struct _LEM_NVMESEC_SETUP{
    UINT8  SetupItem[MAX_SUPPORTED_NVME_NUMBER];
    UINT8  NvmeSlotSuppress[MAX_SUPPORTED_NVME_NUMBER];
    UINT8  NvmeSlotGrayOut[MAX_SUPPORTED_NVME_NUMBER];
    UINT8  NVMeEraseSuppress[MAX_SUPPORTED_NVME_NUMBER];
    UINT8  NVMeEraseGaryOut[MAX_SUPPORTED_NVME_NUMBER];
}LEM_NVMESEC_SETUP;

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
