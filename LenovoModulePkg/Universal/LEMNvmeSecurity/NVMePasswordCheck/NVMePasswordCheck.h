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
// Name:  <NVMePasswordCheck.h>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef __NVME_PASSWORD_CHECK_H__
#define __NVME_PASSWORD_CHECK_H__
#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include "Token.h"
#include <Protocol\LEMHddPasswordStringProtocol.h>
#include <Protocol\LEMPasswordStoreProtocol.h>
#include <Protocol\AmiKeycode.h>
#include <Protocol\PciIo.h>
#include <protocol\BlockIo.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include "MdePkg\Include\Library\UefiLib.h"
//#include "AmiModulePkg\Nvme\NvmeController.h"
//#include "AmiModulePkg\Include\Protocol\AmiNvmeController.h"
//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 



//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern LEM_PASSWORD_STORE_PROTOCOL    	*LemPasswordStoreProtocol;
extern AMI_EFIKEYCODE_PROTOCOL  	    *pKeyCodeProtocol;


#pragma pack(push,1)

#ifndef LEM_NVMESLOT_INDEX
typedef struct _LEM_NVMESLOT_INDEX{
    UINT8  				NVMeSlotIndex[MAX_SUPPORTED_NVME_NUMBER];
    EFI_HANDLE  		NVMeSlotHandle[MAX_SUPPORTED_NVME_NUMBER];
    UINT16      		NVMeSecurityStatus[MAX_SUPPORTED_NVME_NUMBER];
    UINT32      		NVMePasswordFlags[MAX_SUPPORTED_NVME_NUMBER];
    UINT16				MasterPwdIdentifier[MAX_SUPPORTED_NVME_NUMBER];
    IDENTIFY_CONTROLLER_DATA    *NVMeIdentifyData[MAX_SUPPORTED_NVME_NUMBER];
    UINT8				NVMeSlotNumber[MAX_SUPPORTED_NVME_NUMBER];
}LEM_NVMESLOT_INDEX;
#endif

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
