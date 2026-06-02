//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**   Room 2101, Building 1, No. 198, Changjiang Middle Road, Kunshan City,  **
//**                          Jiangsu, China 215301                           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************

/** @file
  Produce the AssetID protocol.

  @copyright
  Copyright(c) 2019 American Megatrends Software(KunShan) Co.,Ltd.

  The AMI(KunShan) is the acronym of American Megatrends Software(KunShan) Co.,Ltd.
  It will be used in following copyright statement.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by AMI(KunShan) or its suppliers or
  licensors. Title to the Material remains with AMI(KunShan) or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of AMI(KunShan) and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without AMI(KunShan)'s prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by AMI(KunShan) in writing.

  Unless otherwise agreed by AMI(KunShan) in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by AMI(KunShan) or
  AMI(KunShan)'s suppliers or licensors in any way.

  This file contains a ManufactureLib function declaration and is licensed 
  as such under the terms of your license agreement with AMI(KunShan) or your vendor.
  This file may be modified by the user, subject to the additional terms of the
  license agreement.

  @version 1
**/

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "token.h"
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <GenericVar.h>
#include <AssetIDLib.h>
#include <Protocol\AssetIDProtocol.h>
#include <Protocol\SmmSwDispatch2.h>
#include <Protocol\SmmCommunication.h>
#include "AssetIDSimulationLib.h"
#include <AssetIDProtocol.h>

#define ASSETID_SMM_COMMUNICATE_DATA_SIZE ( \
            OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data) + \
            sizeof(ASSETID_SMM_COMMUNICATE_DATA) )

#define ASSETID_SWSMI             0xe6

#define BDS_CONNECT_DRIVERS_PROTOCOL_GUID \
    { 0x3aa83745, 0x9454, 0x4f7a, { 0xa7, 0xc0, 0x90, 0xdb, 0xd0, 0x2f, 0xab, 0x8e } }

GLOBAL_REMOVE_IF_UNREFERENCED
    UINT8                           *gAssetIDExchageBuffer      = NULL ;
GLOBAL_REMOVE_IF_UNREFERENCED
    EFI_SMM_COMMUNICATION_PROTOCOL  *gSmmCommunication          = NULL ;
GLOBAL_REMOVE_IF_UNREFERENCED
    EFI_SMM_COMMUNICATE_HEADER      *SmmCommunicateHeader       = NULL ;
GLOBAL_REMOVE_IF_UNREFERENCED
    ASSETID_SMM_COMMUNICATE_DATA    *AssetIDSmmCommunicateData  = NULL ;
GLOBAL_REMOVE_IF_UNREFERENCED
    EFI_LENOVO_ASSETID_PROTOCOL     gAssetIDProtocol            =
        {
            CheckAssetIDStatus ,
            GetAssetIDAttribute ,
            SetAssetIDAttribute ,
            ReadAssetIDData ,
            WriteAssetIDData
        } ;
GLOBAL_REMOVE_IF_UNREFERENCED
    EFI_GUID                        BdsConnectDriversProtocolGuid =
        BDS_CONNECT_DRIVERS_PROTOCOL_GUID ;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern  UINT8   *gAssetIdSimulationAttribute ;
extern  UINT8   *gAssetIdSimulationData ;

EFI_STATUS
AssetIDSmmCommunicateInterface (
    IN  UINT8   FunctionNumber
    ) ;

/**
  Check the status about AssetID.
  It used the global variable gAssetIdSimulationAttribute and
  gAssetIdSimulationData.

  @return EFI_STATUS indicate the status about AssetID.
  @retval EFI_UNSUPPORTED if the gAssetIdSimulationAttribute or
            gAssetIdSimulationData is NULL.
  @retval EFI_SUCCESS if both gAssetIdSimulationAttribute or
            gAssetIdSimulationData is valid.

**/
EFI_STATUS
CheckAssetIDStatus (
    VOID
)
{
    if ( !gAssetIdSimulationAttribute ) return EFI_UNSUPPORTED ;
    
    if( !gAssetIdSimulationData ) return EFI_UNSUPPORTED ;

    return  EFI_SUCCESS ;
}

/**
  Get attribute for block, it cover the block 6 and block 7.
  Use the global variable gAssetIdSimulationAttribute.

  @param[in]  BlockNumber Specify the block number, only support 6 and 7
                          currently.
  @param[out] Attribute   Get the block attribute and save it to the buffer
                          pointed by the parameter.

  @return EFI_STATUS return EFI_UNSUPPORTED if the gAssetIdSimulationAttribute,
                     return EFI_SUCCESS otherwise.
**/
EFI_STATUS
GetAssetIDAttribute (
    IN  UINT8   Block ,
    OUT UINT8   *Attribute
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;

    Status = AssetIDSimulationGetAttribute ( Block , Attribute ) ;

    return  Status ;
}

/**
  Set attribute for block, it cover the block 6 and block 7.
  Use the global variable gAssetIdSimulationAttribute.

  @param[in]  BlockNumber Specify the block number, only support 6 and 7
                          currently.
  @param[in]  Attribute   Set the block attribute according the parameter.

  @return EFI_STATUS return EFI_UNSUPPORTED if the gAssetIdSimulationAttribute,
                     return EFI_SUCCESS otherwise.
**/
EFI_STATUS
SetAssetIDAttribute (
    IN  UINT8   Block ,
    OUT UINT8   *Attribute
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;

    Status = AssetIDSimulationSetAttribute ( Block , Attribute ) ;

    return  Status ;
}

/**
  Read the data for block, it cover the block 6 and block 7.
  Use the global variable gAssetIdSimulationData.

  @param[in]  BlockNumber    Specify the block number, only support 6 and 7
                             currently.
  @param[in]  RegisterOffset Specify the offset reside in the block.
  @param[out] ReadValue      Point to the buffer which store the read value.

  @return EFI_STATUS return EFI_UNSUPPORTED if the gAssetIdSimulatoinData,
                     return EFI_SUCCESS otherwise.
**/
EFI_STATUS
ReadAssetIDData (
    IN  UINT8   Block ,
    IN  UINT8   Offset ,
    IN  UINT8   Length ,
    OUT UINT8   *Data
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    UINT8       Index ;

    for ( Index = 0 ; Index < Length ; Index++ )
    {
        Status = AssetIDSimulationRead ( Block , Offset+Index ,
                    ((UINT8*)Data + Index) ) ;
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE , "AssetID read block %d return %r\n" , Block , Status )) ;
    return  Status;
}

/**
  Write the data for block, it cover the block 6 and block 7.
  Use the global variable gAssetIdSimulationData.

  @param[in]  BlockNumber    Specify the block number, only support 6 and 7
                             currently.
  @param[in]  RegisterOffset Specify the offset reside in the block.
  @param[out] WriteValue     Point to the buffer which write the value to 
                             the AssetID.

  @return EFI_STATUS return EFI_UNSUPPORTED if the gAssetIdSimulatoinData,
                     return EFI_SUCCESS otherwise.
**/
EFI_STATUS
WriteAssetIDData (
    IN  UINT8   Block ,
    IN  UINT8   Offset ,
    IN  UINT8   Length ,
    IN  UINT8   *Data
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    UINT8       Index ;

    for ( Index = 0 ; Index < Length ; Index++ )
    {
        Status = AssetIDSimulationWrite ( Block , Offset+Index ,
                    ((UINT8*)Data + Index) ) ;
    }
    LEM_DEBUG (( DEBUG_VERBOSE , "AssetID write block %d return %r\n" , Block , Status )) ;
    if(EFI_ERROR(Status)) return Status;

    Status = AssetIDSimulationSetVariable ( Block ) ;
    LEM_DEBUG (( DEBUG_VERBOSE , "AssetID write block %d set variable return %r \n" ,
            Block , Status )) ;
    
    RegisterPasswordUpdateProtocolNotify(Block, Offset, Length, Data);
    
    return  Status ;
}

/**
    AssetIDSmmCommunicateInterface
        
    @param UINT8  FunctionNumber
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AssetIDSmmCommunicateInterface(
  IN     UINT8  FunctionNumber
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       CommunicateBufferSize = sizeof(MEMORY_ASSETID_DATA);
    
    
    SmmCommunicateHeader->MessageLength  = sizeof(ASSETID_SMM_COMMUNICATE_DATA);
    pBS->CopyMem(&SmmCommunicateHeader->HeaderGuid, &gAssetIDSmmCommunicationGuid, sizeof(EFI_GUID));
    
    AssetIDSmmCommunicateData->Signature = '$AID';
    AssetIDSmmCommunicateData->FunctionNumber = FunctionNumber;
    
    Status = gSmmCommunication->Communicate(gSmmCommunication, gAssetIDExchageBuffer, &CommunicateBufferSize);
    Status = AssetIDSmmCommunicateData->Status;
    
    return Status;
}

/**
    StoreAssetIDToSmm
        
    @param EFI_EVENT    Event,
    @param VOID         *Context
    
    @retval VOID
    
**/
VOID StoreAssetIDToSmm(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    MEMORY_ASSETID_DATA         *Buffer = NULL; 
    
    Status = pBS->LocateProtocol(&gEfiSmmCommunicationProtocolGuid, NULL, (VOID **)&gSmmCommunication);
    
    if(EFI_ERROR(Status))
	{
        gSmmCommunication = NULL;
        return;
    }
    
    Buffer = (MEMORY_ASSETID_DATA *)gAssetIdSimulationData;

    pBS->CopyMem((UINT8 *)&AssetIDSmmCommunicateData->Buffer, (UINT8 *)gAssetIdSimulationData, sizeof(MEMORY_ASSETID_DATA));
    
    AssetIDSmmCommunicateInterface(DXE_TO_SMM_FUN);
    
    return;
}

/**
    RegisterProtocolNotify
        
    @param EFI_GUID    pProtocol
    
    @retval void
    
**/
void
RegisterProtocolNotify(
    EFI_GUID    pProtocol
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_EVENT                   Event;
    VOID                        *Registration;
    
    Status = RegisterProtocolCallback(&pProtocol,
                                      StoreAssetIDToSmm,
                                      NULL, 
                                      &Event, 
                                      &Registration);
    
    return;
}

/**
    SmmCommunicateSmmToDxe
        
    @param UINT8 *CommunicateData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmCommunicateSmmToDxe(
  IN OUT UINT8 *CommunicateData
)
{
    if(gAssetIdSimulationData == NULL) return EFI_NOT_FOUND;
    
    MemCpy((UINT8*)CommunicateData, (UINT8*)gAssetIdSimulationData, sizeof(MEMORY_ASSETID_DATA));
    
    return EFI_SUCCESS;
}

/**
    SmmCommunicateDxeToSmm
        
    @param UINT8 *CommunicateData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
SmmCommunicateDxeToSmm(
  IN OUT UINT8 *CommunicateData
)
{
    MEMORY_ASSETID_DATA         *Buffer = NULL; 
    
    if(gAssetIdSimulationData == NULL) return EFI_NOT_FOUND;
    
    Buffer = (MEMORY_ASSETID_DATA *)gAssetIdSimulationData;
    
    MemCpy((UINT8*)gAssetIdSimulationData, (UINT8*)CommunicateData, sizeof(MEMORY_ASSETID_DATA));
    
    Buffer = (MEMORY_ASSETID_DATA *)gAssetIdSimulationData;
    
    return EFI_SUCCESS;
}

/**
    AssetIDSmmCommunicationHandler
        
    @param EFI_HANDLE  DispatchHandle, 
    @param CONST VOID  *Context,
    @param VOID        *CommBuffer, 
    @param UINTN       *CommBufferSize
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
AssetIDSmmCommunicationHandler(
  IN       EFI_HANDLE  DispatchHandle, 
  IN       CONST VOID  *Context,
  IN OUT   VOID        *CommBuffer, 
  IN OUT   UINTN       *CommBufferSize
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    ASSETID_SMM_COMMUNICATE_DATA    *AssetIDSmmCommunicateData = (ASSETID_SMM_COMMUNICATE_DATA *)CommBuffer;
    
    if(AssetIDSmmCommunicateData->Signature != '$AID') return EFI_UNSUPPORTED;
    
    switch(AssetIDSmmCommunicateData->FunctionNumber)
    {
        case SMM_TO_DXE_FUN:
            Status = SmmCommunicateSmmToDxe((UINT8 *)&AssetIDSmmCommunicateData->Buffer);
            break;
            
        case DXE_TO_SMM_FUN:
            Status = SmmCommunicateDxeToSmm((UINT8 *)&AssetIDSmmCommunicateData->Buffer);
            break;
            
        default:
            Status = EFI_INVALID_PARAMETER;
            break;
    }
    
    AssetIDSmmCommunicateData->Status = Status;
    
    return Status;
}

/**
    InSmmFunction
        
    @param EFI_HANDLE          ImageHandle,
    @param EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
InSmmFunction(
    IN    EFI_HANDLE          ImageHandle,
    IN    EFI_SYSTEM_TABLE    *SystemTable
)
{    
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_HANDLE  Handle = NULL;
    EFI_HANDLE  AssetIDSmiHandle = NULL;
    
    Status = InitAmiSmmLib(ImageHandle,SystemTable);
    
    InitAssetidSmmSimulationLib();
    
    Status = pSmst->SmmInstallProtocolInterface(&Handle,
                                                &gAssetIDSmmProtocolGuid, 
                                                EFI_NATIVE_INTERFACE,
                                                &gAssetIDProtocol);
    
    Status = pSmst->SmiHandlerRegister(AssetIDSmmCommunicationHandler, &gAssetIDSmmCommunicationGuid, &AssetIDSmiHandle);
    
    return Status;
}

/**
    NotInSmmFunction
        
    @param EFI_HANDLE          ImageHandle,
    @param EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
NotInSmmFunction(
    IN    EFI_HANDLE          ImageHandle,
    IN    EFI_SYSTEM_TABLE    *SystemTable
)
{    
    EFI_STATUS  Status = EFI_SUCCESS;
    UINTN       BufferSize = 0;
    EFI_HANDLE  Handle = NULL;
    
    Status = InitAssetidSimulationLib();  
     
    Status = pBS->InstallProtocolInterface(&Handle,
                                           &gAssetIDProtocolGuid, 
                                           EFI_NATIVE_INTERFACE,
                                           &gAssetIDProtocol);
    
    BufferSize = ASSETID_SMM_COMMUNICATE_DATA_SIZE;
    
    Status = pBS->AllocatePool(EfiRuntimeServicesData,
                               BufferSize,
                               &gAssetIDExchageBuffer);
    
    MemSet(gAssetIDExchageBuffer, BufferSize, 0 );
    
    SmmCommunicateHeader = (EFI_SMM_COMMUNICATE_HEADER *)gAssetIDExchageBuffer;
    AssetIDSmmCommunicateData = (ASSETID_SMM_COMMUNICATE_DATA *)SmmCommunicateHeader->Data;

    RegisterProtocolNotify(BdsConnectDriversProtocolGuid);
	
    return Status;
}

/**
    AssetIDProtocolEntry
        
    @param EFI_HANDLE          ImageHandle,
    @param EFI_SYSTEM_TABLE    *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS AssetIDProtocolEntry(
    IN    EFI_HANDLE       ImageHandle,
    IN    EFI_SYSTEM_TABLE *SystemTable
)
{    
    EFI_STATUS  Status = EFI_SUCCESS;
    
    InitAmiLib(ImageHandle, SystemTable);
   
    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NotInSmmFunction);   
}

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
