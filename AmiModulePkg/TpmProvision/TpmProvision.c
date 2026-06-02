//
// This file contains 'Framework Code' and is licensed as such
// under the terms of your license agreement with Intel or your
// vendor.  This file may not be modified, except as allowed by
// additional terms of your license agreement.
//
/** @file
  This file contains the TPM provisioning feature for TPM 1.2 or TPM 2.0

  Copyright (c) 2015, Intel Corporation. All rights reserved.<BR>
  This software and associated documentation (if any) is furnished
  under a license and may only be used or copied in accordance
  with the terms of the license. Except as permitted by such
  license, no part of this software or documentation may be
  reproduced, stored in a retrieval system, or transmitted in any
  form or by any means without the express written consent of
  Intel Corporation.

**/

#include <Token.h>
#include <PiDxe.h>
#include <Protocol/Tcg2Protocol.h>
#include <Protocol/TcgService.h>

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/DxeServicesLib.h>
#include <Library/Tpm2DeviceLib.h>
#include <Library/Tpm12DeviceLib.h>
#include <Library/Tpm2CommandLib.h>
#include <Library/Tpm12CommandLib.h>

#include "TpmProvision.h"

#define PROV_MAX_RESPONSE          250      //maximum size for a response (min = 30 +(2*MAX_DIGEST))

#pragma pack (1)

typedef struct {
  UINT16  Tag;
  UINT32  ResponseSize;
  UINT32  ResponseCode;
  UINT8   ResponseParams[PROV_MAX_RESPONSE-10];
} TPM_RESPONSE;

#pragma pack ()

GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTpm12ProvisionTableGuid = TPM12_PROVISION_TABLE_GUID;
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTpm20ProvisionTableGuid = TPM20_PROVISION_TABLE_GUID;

/**
  This function sends a command to a TPM 1.2

  @param[in]      InputParameterBlockSize  Size of the TPM12 input parameter block.
  @param[in]      InputParameterBlock      Pointer to the TPM12 input parameter block.
  @param[out]     ResponseCode             The response code returned from TPM12 device.

  @retval EFI_SUCCESS            The command byte stream was successfully sent to the device and a response was successfully received.
  @retval EFI_DEVICE_ERROR       The command was not successfully sent to the device or a response was not successfully received from the device.
**/
EFI_STATUS
Tpm12SendCommand (
  IN UINT32  InputParameterBlockSize,
  IN UINT8   *InputParameterBlock,
  OUT UINT32 *ResponseCode
  )
{
  EFI_STATUS    Status;
  UINT32        ResponseBufferSize;
  TPM_RESPONSE  ResponseBuffer;

  ResponseBufferSize = sizeof(ResponseBuffer);
  Status = Tpm12SubmitCommand (
             InputParameterBlockSize,
             InputParameterBlock,
             &ResponseBufferSize,
             (UINT8 *)&ResponseBuffer
             );
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_INFO, "Tpm12SubmitCommand - %r\n", Status));
    return EFI_DEVICE_ERROR;
  } else {
    *ResponseCode = SwapBytes32 (ResponseBuffer.ResponseCode);
    DEBUG ((EFI_D_INFO, "ResponseCode: 0x%04x \n", *ResponseCode));
    return EFI_SUCCESS;
  }
}

/**
  This function sends a command to a TPM 2.0

  @param[in]      InputParameterBlockSize  Size of the TPM2 input parameter block.
  @param[in]      InputParameterBlock      Pointer to the TPM2 input parameter block.
  @param[out]     ResponseCode             The response code returned from TPM2 device.

  @retval EFI_SUCCESS  Procedure returned successfully.
  @retval EFI_DEVICE_ERROR   Procedure failed.
**/
EFI_STATUS
Tpm20SendCommand (
  IN  UINT32  InputParameterBlockSize,
  IN  UINT8   *InputParameterBlock,
  OUT UINT32  *ResponseCode
  )
{
  EFI_STATUS    Status;
  UINT32        ResponseBufferSize;
  TPM_RESPONSE  ResponseBuffer;

  ResponseBufferSize = sizeof(ResponseBuffer);
  Status = Tpm2SubmitCommand (
             InputParameterBlockSize,
             InputParameterBlock,
             &ResponseBufferSize,
             (UINT8 *)&ResponseBuffer
             );
  if (EFI_ERROR (Status)) {
    *ResponseCode = SwapBytes32 (ResponseBuffer.ResponseCode);
    DEBUG ((EFI_D_INFO, "ResponseCode: 0x%04x \n", *ResponseCode));
    DEBUG ((EFI_D_INFO, "Tpm2SubmitCommand returned %r\n", Status));
    return EFI_DEVICE_ERROR;
  } else {
    *ResponseCode = SwapBytes32 (ResponseBuffer.ResponseCode);
    DEBUG ((EFI_D_INFO, "ResponseCode: 0x%04x \n", *ResponseCode));
    return EFI_SUCCESS;
  }
}

/**
  Function to Detect if TPM2 Index already Exists

  It performs this operation by sending the read public command with the index value.

  @param[in]        NvIndex          Value of the NV index.

  @retval TRUE      Index exists.
  @retval FALSE     Index does not exist.
**/
BOOLEAN
Tpm2IndexExist (
  IN UINT32 NvIndex
  )
{
  EFI_STATUS                Status;
  TPM2B_NV_PUBLIC           NvPublic;
  TPM2B_NAME                NvName;

  ZeroMem (&NvPublic, sizeof(NvPublic));
  ZeroMem (&NvName, sizeof(NvName));

  Status = Tpm2NvReadPublic (NvIndex, &NvPublic, &NvName);
  if (EFI_ERROR (Status) && (Status != EFI_NOT_FOUND)) {
    DEBUG ((EFI_D_ERROR, "ReadPublic - TPM NvIndex(0x%08x) device error\n", NvIndex));
    return FALSE;
  }
  if (Status == EFI_NOT_FOUND) {
    //
    // TPM NvIndex not found
    //
    DEBUG ((EFI_D_ERROR, "ReadPublic - TPM NvIndex(0x%08x) not found\n", NvIndex));
    return FALSE;
  } else {
    //
    // TPM NvIndex found
    //
    DEBUG ((EFI_D_ERROR, "ReadPublic - TPM NvIndex(0x%08x) found\n", NvIndex));
    return TRUE;
  }
}

/**
  The function writelocks an index.

  It performs this operation by sending the writelock command with the index value

  @param[in]        NvIndex          Value of the NV index.

  @retval TRUE      Command returned successfully.
  @retval FALSE     Command failed.
**/
BOOLEAN
Tpm2WriteLock (
  IN UINT32 NvIndex
  )
{
  EFI_STATUS                Status;

  Status = Tpm2NvWriteLock (NvIndex, NvIndex, NULL);
  if (Status == EFI_SUCCESS) {
    return TRUE;
  } else {
    return FALSE;
  }
}

/**
  This function provisions a TPM 1.2

  The function opens the TPM 1.2 provisioning table, reads and sends
  the provisioning commands to create the Platform Supplier, Aux, and
  SGX indexes. The algorithm also checks and writes the NV data for each
  index that requires it.
**/
VOID
EFIAPI
Tpm1Provision (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
  UINT8           Index;
  PROV1_TABLE     *Prov1Table;
  UINT32          RespCode;
  EFI_STATUS      Status;
  VOID            *ProvisionBuffer;
  UINTN           ProvisionBufferSize;

  DEBUG ((EFI_D_INFO, "TPM 1.2 Provisioning \n"));

  if ( Event != NULL ) {
	gBS->CloseEvent (Event);
  }

  //
  // Get provision table
  //
  Status = GetSectionFromAnyFv (
               &gTpm12ProvisionTableGuid,
               EFI_SECTION_RAW,
               0,
               &ProvisionBuffer,
               &ProvisionBufferSize
               );
  if (EFI_ERROR (Status)) {
	DEBUG ((EFI_D_INFO, "TPM 1.2 FromAnyFv Status = %r\n", Status));
    return ;
  }

  Prov1Table = ProvisionBuffer;
/*  DEBUG ((EFI_D_INFO, "Tpm1Provision() Table Header\n"));
  DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->Major:       0x%x\n", Prov1Table->Major));
  DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->Minor:       0x%x\n", Prov1Table->Minor));
  DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->Reserved[0]: 0x%x\n", Prov1Table->Reserved[0]));
  DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->Reserved[1]: 0x%x\n", Prov1Table->Reserved[1]));
  DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->Reserved[2]: 0x%x\n", Prov1Table->Reserved[2]));
  DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->NumIndexes:  0x%x\n", Prov1Table->NumIndexes));
  DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->NvInfoSize:  0x%x\n", Prov1Table->NvInfoSize));*/

  if (Prov1Table->Major != 1) {
    DEBUG ((EFI_D_INFO, "Tpm1Provision() TPM1.2 Provision Table version incorrect.\n"));
    return;
  }
  
// AMI_OVERRIDE_START if NV is locked or defined
  {
	TPM_GetCapabilities_Input       cmdGetCap;
	TPM_Capabilities_PermanentFlag  cap;
	UINT8 							LastNumIndexes;
	UINT8							Data[0x400], *DataPtr;
	UINT32							DataSize;
	
    cmdGetCap.Tag         = TPM_H2NS( TPM_TAG_RQU_COMMAND );
    cmdGetCap.ParamSize   = TPM_H2NL( sizeof (cmdGetCap));

	cmdGetCap.CommandCode = TPM_H2NL( TPM_ORD_GetCapability );
	cmdGetCap.CommandCode = TPM_H2NL( TPM_ORD_GetCapability );
	cmdGetCap.caparea     = TPM_H2NL( TPM_CAP_FLAG );

    cmdGetCap.subCapSize  = TPM_H2NL( 4 ); // subCap is always 32bit long
    cmdGetCap.subCap      = TPM_H2NL( TPM_CAP_FLAG_PERMANENT );
    
    DataSize = sizeof (TPM_Capabilities_PermanentFlag);
	
    Status = Tpm12SubmitCommand (
    		   sizeof (cmdGetCap),
    		   (UINT8*)&cmdGetCap,
    		   &DataSize,
			   (UINT8*)&cap
			 );

	if( (EFI_ERROR(Status)) ||  (SwapBytes32 (cap.RetCode) != 0) ) {
	  DEBUG ((EFI_D_INFO, "Tpm1Provision() Get capabilities fail\n"));
	  return ;
	}
	
	if ( cap.nvLocked == 1 ) {
	  //NV locked
	  DEBUG ((EFI_D_INFO, "Tpm1Provision() Tpm NV locked\n"));
	  return ;
	}
	
	LastNumIndexes = Prov1Table->NumIndexes - 1;
	
	if ( Prov1Table->Params[LastNumIndexes].NvIndex == 0xFFFFFFFF) {
		LastNumIndexes = Prov1Table->NumIndexes - 2;
	}
	
	DataPtr = &Data[0];
	DataSize = 1;
	
	Status = Tpm12NvReadValue(
			 Prov1Table->Params[LastNumIndexes].NvIndex,
			 0,
			 &DataSize,
			 DataPtr
			 );
	if( !(EFI_ERROR(Status)) ) {
	  DEBUG ((EFI_D_INFO, "Tpm1Provision() already define, return directly\n"));
	  return ;
	}
  }
// AMI_OVERRIDE_END

  for (Index = 0; Index < Prov1Table->NumIndexes; Index++)  {
//	DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->Params[%x].NvIndex:         0x%x\n", Index, Prov1Table->Params[Index].NvIndex));
//	DEBUG ((EFI_D_INFO, "Tpm1Provision() Prov1Table->Params[%x].WriteProtect:	 0x%x\n", Index, Prov1Table->Params[Index].WriteProtect));
    Status = EFI_INVALID_PARAMETER;
	//
    // Verify that this is a create command
    //
    if (TPM_ORD_NV_DefineSpace == *((UINT8 *)ProvisionBuffer + Prov1Table->Params[Index].CreateCmdOffset + 0x9) ) {
      Status = Tpm12SendCommand (
                 Prov1Table->Params[Index].CreateCmdSize,
                 (UINT8 *)ProvisionBuffer + Prov1Table->Params[Index].CreateCmdOffset,
                 &RespCode
                 );
    }
    //
    // check response code, skip write if error
    //
    if( (EFI_ERROR(Status)) ||  (RespCode != 0) ) {
	  DEBUG ((EFI_D_INFO, "Tpm1Provision() NV_DefineSpace Status = %r\n", Status));
	  continue;
	}

    //
    // check write index value match the create index value.
    //
    if (Prov1Table->Params[Index].Write) {
      //
      // verify this is a write command
      //
      if ( (TPM_ORD_NV_WriteValue == *(UINT8 *)((UINTN)ProvisionBuffer + Prov1Table->Params[Index].WriteCmdOffset + 0x9)) &&
           (0x00000150 != *((UINT32 *)((UINTN)ProvisionBuffer + Prov1Table->Params[Index].WriteCmdOffset + sizeof(TPM_RQU_COMMAND_HDR)))) ) {
        Status = Tpm12SendCommand (
                   Prov1Table->Params[Index].WriteCmdSize,
                   (UINT8 *)ProvisionBuffer + Prov1Table->Params[Index].WriteCmdOffset,
                   &RespCode
                   );
		if( (EFI_ERROR(Status)) ) {
		  DEBUG ((EFI_D_INFO, "Tpm1Provision() NV_WriteValue Status = %r\n", Status));
	    }
      }
      if (Prov1Table->Params[Index].WriteProtect) {
        Status = Tpm12NvWriteValue (Prov1Table->Params[Index].NvIndex, 0, 0, NULL);
		if( (EFI_ERROR(Status)) ) {
		  DEBUG ((EFI_D_INFO, "Tpm1Provision() NV_WriteValue Status = %r\n", Status));
	    }
      }
    }
  }
  return;
}

/**
  This function provisions a TPM 2.0

  The function opens the TPM 2.0 provisioning table, reads and sends
  the provisioning commands to create the Platform Supplier, Aux, and
  SGX indexes. The algorithm also checks and writes the NV data for each
  index that requires it.
**/

VOID
EFIAPI
Tpm2Provision (
  IN EFI_EVENT    Event,
  IN VOID         *Context
  )
{
  EFI_STATUS      Status;
  UINT32          RespCode;
  UINT8           AlgIndex;
  UINT8           Index;
  BOOLEAN         Found;
  NV_INFO         *IndexInfo;
  PROV2_TABLE     *Prov2Table;
  UINT32          NvInfoOffset;
  VOID            *ProvisionBuffer;
  UINTN           ProvisionBufferSize;

  DEBUG ((EFI_D_INFO, "TPM 2.0 Provisioning \n"));
  
  if ( Event != NULL ) {
  	gBS->CloseEvent (Event);
  }

  //
  // Get provision table
  //
  Status = GetSectionFromAnyFv (
               &gTpm20ProvisionTableGuid,
               EFI_SECTION_RAW,
               0,
               &ProvisionBuffer,
               &ProvisionBufferSize
               );
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_INFO, "Can't get TPM2.0 Provision Table\n"));
    return ;
  }

  Prov2Table = ProvisionBuffer;

/*  DEBUG ((EFI_D_INFO, "Tpm2Provision() Table Header\n"));
  DEBUG ((EFI_D_INFO, "Tpm2Provision() Prov2Table->Major:       0x%x\n", Prov2Table->Major));
  DEBUG ((EFI_D_INFO, "Tpm2Provision() Prov2Table->Minor:       0x%x\n", Prov2Table->Minor));
  DEBUG ((EFI_D_INFO, "Tpm2Provision() Prov2Table->NumAlgs:     0x%x\n", Prov2Table->NumAlgs));*/

  if (Prov2Table->NumAlgs == 0) {
	  DEBUG ((EFI_D_INFO, "TPM2.0 Provision Table empty, exit\n"));
    return;
  }

  //
  // find an algorithm on disc and check to see if the TPM2 supports it
  //
  Found = FALSE;
  for (AlgIndex = 0; (!Found && AlgIndex < Prov2Table->NumAlgs); AlgIndex++) {
    DEBUG ((EFI_D_INFO, "Tpm2Provision() Set Platform Policy\n"));

    Status = Tpm20SendCommand (
               Prov2Table->AlgParams[AlgIndex].SetPhPolSize,
               (UINT8 *)ProvisionBuffer + Prov2Table->AlgParams[AlgIndex].SetPhPolOffset,
               &RespCode
               );
    if ((Status == EFI_SUCCESS) && ((RespCode == 0) || (RespCode == 4))) {
      //
      // then stop looking and use this algorithm
      //
      DEBUG ((EFI_D_INFO, "Algorithm found\n"));
      Found = TRUE;
      break;
    }
    DEBUG ((EFI_D_INFO, "AlgIndex: %d\n", AlgIndex));
  }

  if (AlgIndex == Prov2Table->NumAlgs) {
    return;
  }

  DEBUG ((EFI_D_INFO, "AlgIndex: %d\n", AlgIndex));
  if (Prov2Table->AlgParams[AlgIndex].NumIndexes == 0) {
    DEBUG ((EFI_D_INFO, "NumIndexes: %d\n", Prov2Table->AlgParams[AlgIndex].NumIndexes));
    return;
  }

  //
  // Get a pointer to the begining of the Nv Info structures
  //
  NvInfoOffset = Prov2Table->AlgParams[AlgIndex].ParamsOffset;

  DEBUG ((EFI_D_INFO, "Tpm2Provision() Create + Write Indexes\n"));

  for (Index = 0; Index < Prov2Table->AlgParams[AlgIndex].NumIndexes; Index++) {
    IndexInfo = (VOID *)((UINT8 *)ProvisionBuffer + NvInfoOffset);
//	DEBUG ((EFI_D_INFO, "Tpm2Provision() IndexInfo->NvIndex:     0x%x\n", IndexInfo->NvIndex));
    if (!Tpm2IndexExist (IndexInfo->NvIndex)) {
      DEBUG ((EFI_D_INFO, "Tpm2Provision() Create Command\n"));

      Status = Tpm20SendCommand (
                 IndexInfo->CreateCmdSize,
                 (UINT8 *)ProvisionBuffer + IndexInfo->CreateCmdOffset,
                 &RespCode
                 );

      if (IndexInfo->Write) {
        DEBUG ((EFI_D_INFO, "Tpm2Provision() Write Command\n"));
        Status = Tpm20SendCommand (
                   IndexInfo->WriteCmdSize,
                   (UINT8 *)ProvisionBuffer + IndexInfo->WriteCmdOffset,
                   &RespCode
                   );
        //
        // Write-Protect the index if required, but only if write was successful
        //
        if ((Status == EFI_SUCCESS) && (RespCode == 0) && (IndexInfo->WriteProtect)) {
          Tpm2WriteLock (IndexInfo->NvIndex);
        }
      }
    }
    NvInfoOffset += Prov2Table->AlgParams[AlgIndex].NvInfoSize;
  }

  return;
}

/**
  Main entry for this driver.

  @param ImageHandle     Image handle this driver.
  @param SystemTable     Pointer to SystemTable.

  @retval EFI_SUCESS     This function completes successfully.

**/
EFI_STATUS
EFIAPI
TPMProvisionMain (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
#if Tpm12_Provision_Support || Tpm20_Provision_Support
  EFI_STATUS                  Status;
  VOID                        *Interface;
#endif
#if Tpm12_Provision_Support
  EFI_EVENT           		  Tpm1CallbackEvent;
  VOID       				  *Tpm1Registration;
#endif
#if Tpm20_Provision_Support
  EFI_EVENT           		  Tpm2CallbackEvent;
  VOID       				  *Tpm2Registration;
#endif

#if Tpm12_Provision_Support
  Status = gBS->LocateProtocol (&gEfiTcgProtocolGuid, NULL, (VOID **) &Interface);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_INFO, "TCG Protocol - %r\n", Status));
    //
    // Try TPM2.0
    //
  } else {
    Tpm1Provision (NULL,NULL);
    return EFI_SUCCESS;
  }
#endif

#if Tpm20_Provision_Support
  //Same gEfiTrEEProtocolGuid
  Status = gBS->LocateProtocol (&gEfiTcg2ProtocolGuid, NULL, (VOID **) &Interface);
  if (EFI_ERROR (Status)) {
    DEBUG ((EFI_D_INFO, "TCG2 Protocol - %r\n", Status));
  } else {
    Tpm2Provision (NULL,NULL);
    return EFI_SUCCESS;
  }
#endif

#if Tpm12_Provision_Support
  //Didn't get protocol, register protocol callback
  Status = gBS->CreateEvent (
				EVT_NOTIFY_SIGNAL,
				TPL_CALLBACK,
				Tpm1Provision,
				NULL,
				&Tpm1CallbackEvent
				);
  ASSERT_EFI_ERROR (Status);

  Status = gBS->RegisterProtocolNotify (
				&gEfiTcgProtocolGuid,
				Tpm1CallbackEvent,
				&Tpm1Registration
				);
  ASSERT_EFI_ERROR (Status);
#endif

#if Tpm20_Provision_Support
  Status = gBS->CreateEvent (
				EVT_NOTIFY_SIGNAL,
				TPL_CALLBACK,
				Tpm2Provision,
				NULL,
				&Tpm2CallbackEvent
				);
  ASSERT_EFI_ERROR (Status);

  Status = gBS->RegisterProtocolNotify (
				&gEfiTcg2ProtocolGuid,
				Tpm2CallbackEvent,
				&Tpm2Registration
				);
  ASSERT_EFI_ERROR (Status);
#endif

  return EFI_SUCCESS;
}
