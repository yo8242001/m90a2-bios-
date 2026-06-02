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
#include "AESEncryptionLib.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
UINT8 *gAssetIdSimulationData = NULL;
UINT8 *gAssetIdSimulationAttribute = NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    EncryptSecurityBlockMemoryData
        
    @param UINT8    *Buffer,
    @param UINT32   Length
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
EncryptSecurityBlockMemoryData(
    IN    UINT8    *Buffer,
    IN    UINT32   Length
) 
{
    UINT8          Key[32] = {0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
                              0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11};
    AES_KEY        KeyTemp;
    UINT8          OutBuffer[ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE]={0};
    UINT8          Iv[32] = {0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,
                             0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22};
    UINT8          i;
       
    LenovoAesSetEncryptKey(&Key[0], AES_LENGTH16*16, &KeyTemp);
    
    LenovoAesCbcEncrypt(&Buffer[0], &OutBuffer[0], Length,&KeyTemp, &Iv[0], AES_ENCRYPT);
    
    for(i = 0; i < Length; i++)
    {
        Buffer[i] = OutBuffer[i];
    }
 
    return EFI_SUCCESS;
}

/**
    EncryptMailboxBlockMemoryData
        
    @param UINT8    *Buffer,
    @param UINT32   Length
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
EncryptMailboxBlockMemoryData(
    IN    UINT8    *Buffer,
    IN    UINT32   Length
) 
{
    UINT8          Key[32] = {0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,
                              0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11};
    AES_KEY        KeyTemp;
    UINT8          OutBuffer[ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE]={0};
    UINT8          Iv[32] = {0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,
                             0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22};
    UINT8          i;
       
    LenovoAesSetEncryptKey(&Key[0], AES_LENGTH16*16, &KeyTemp);
    
    LenovoAesCbcEncrypt(&Buffer[0], &OutBuffer[0], Length,&KeyTemp, &Iv[0], AES_ENCRYPT);
    
    for(i = 0; i < Length; i++)
    {
        Buffer[i] = OutBuffer[i];
    }
 
    return EFI_SUCCESS;
}

/**
    DecryptSecurityBlockMemoryData
        
    @param UINT8    *Buffer,
    @param UINT32   Length
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
DecryptSecurityBlockMemoryData(
    IN    UINT8    *Buffer,
    IN    UINT32   Length
) 
{
    UINT8         i;
    UINT8         OutBuffer[ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE] = {0};
    UINT8         Key[32] = {0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,\
    		                 0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11};  
    AES_KEY       TempKey;
    UINT8         Iv[32] = {0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,\
    		                0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22};
    
    LenovoAesSetDecryptKey(&Key[0], AES_LENGTH16*16, &TempKey);
        
    LenovoAesCbcEncrypt(&Buffer[0], &OutBuffer[0], Length, &TempKey, &Iv[0], AES_DECRYPT);
    
    for(i = 0; i < Length; i++)
    {
        Buffer[i] = OutBuffer[i];
    }

    return EFI_SUCCESS;
}

/**
    DecryptMailboxBlockMemoryData
        
    @param UINT8    *Buffer,
    @param UINT32   Length
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
DecryptMailboxBlockMemoryData(
    IN    UINT8    *Buffer,
    IN    UINT32   Length
) 
{
    UINT8         i;
    UINT8         OutBuffer[ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE] = {0};
    UINT8         Key[32] = {0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,\
                             0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11,0x11};  
    AES_KEY       TempKey;
    UINT8         Iv[32] = {0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,\
                            0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22,0x22};
    
    LenovoAesSetDecryptKey(&Key[0], AES_LENGTH16*16, &TempKey);
        
    LenovoAesCbcEncrypt(&Buffer[0], &OutBuffer[0], Length, &TempKey, &Iv[0], AES_DECRYPT);
    
    for(i = 0; i < Length; i++)
    {
        Buffer[i] = OutBuffer[i];
    }

    return EFI_SUCCESS;
}

/**
    AssetIDSimulationSetVariable
        
    @param UINT8    BlockNumber
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
AssetIDSimulationSetVariable(
    IN    UINT8    BlockNumber
)
{    
    EFI_STATUS    Status = EFI_SUCCESS;
    MEMORY_ASSETID_DATA    *Buffer = NULL; 
    UINT8         Buffer1[ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE] = {0};
    UINT8         Buffer2[ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE] = {0};
    UINT8         i;
    
    if(!gAssetIdSimulationData) return EFI_UNSUPPORTED;
    
    Buffer = (MEMORY_ASSETID_DATA *)gAssetIdSimulationData;

    if(BlockNumber == ASSETID_BLOCK_6)
    {   
        for(i = 0; i < (ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE); i++)
            Buffer1[i] = Buffer->Block6Buffer[i];

    #if DO_NOT_USE_AES_ENCRYPTION_SUPPORT
    #else
        Status = EncryptSecurityBlockMemoryData(&Buffer1[0], ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE);
    #endif
        Status = pRS->SetVariable(AssetIDBloc6DataVarName,
                    			  &gAssetIDBlock6DataGuid,
                    			  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS,
                    			  ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE,
                    			  &Buffer1[0]);
    }
    
    if(BlockNumber == ASSETID_BLOCK_7)
    {   
        for(i = 0; i < ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE; i++)
            Buffer2[i] = Buffer->Block7Buffer[i];
        
#if DO_NOT_USE_AES_ENCRYPTION_SUPPORT
        
#else
        Status = EncryptMailboxBlockMemoryData(&Buffer2[0], ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE);
#endif           
        Status = pRS->SetVariable(AssetIDBloc7DataVarName,
                    			  &gAssetIDBlock7DataGuid,
                    			  EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                    			  ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE,
                    			  &Buffer2[0]);
    }   
    
    return Status;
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
AssetIDSimulationGetAttribute (
    IN  UINT8   BlockNumber ,
    OUT UINT8   *Attribute
)
{    
    MEMORY_ASSETID_ATTRIBUTE    *Buffer = NULL ;
    
    if ( !gAssetIdSimulationAttribute ) return EFI_UNSUPPORTED ;

    Buffer = (MEMORY_ASSETID_ATTRIBUTE *)gAssetIdSimulationAttribute ;

    switch ( BlockNumber )
    {
    case ASSETID_BLOCK_6 :
        *Attribute = Buffer->Block6Attribute ;
        break ;
    case ASSETID_BLOCK_7 :
        *Attribute = Buffer->Block7Attribute ;
        break ;
    default :
        break ;
    }

    return EFI_SUCCESS ;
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
AssetIDSimulationSetAttribute (
    IN  UINT8   BlockNumber ,
    IN  UINT8   *Attribute
)
{
    EFI_STATUS    Status = EFI_SUCCESS ;
    MEMORY_ASSETID_ATTRIBUTE    *Buffer = NULL ;

    if ( !gAssetIdSimulationAttribute ) return EFI_UNSUPPORTED ;

    Buffer = (MEMORY_ASSETID_ATTRIBUTE*)gAssetIdSimulationAttribute ;

    switch ( BlockNumber )
    {
    case ASSETID_BLOCK_6 :
        Buffer->Block6Attribute = *Attribute ;
        break ;
    case ASSETID_BLOCK_7 :
        Buffer->Block7Attribute = *Attribute ;
        break ;
    default :
        break ;
    }

    return Status ;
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
AssetIDSimulationWrite (
    IN    UINT8    BlockNumber ,
    IN    UINT8    RegisterOffset ,
    IN    UINT8    *WriteValue
)
{
    MEMORY_ASSETID_DATA    *Buffer = NULL ;

    if ( !gAssetIdSimulationData ) return EFI_UNSUPPORTED ;

    Buffer = (MEMORY_ASSETID_DATA*)gAssetIdSimulationData ;

    switch ( BlockNumber )
    {
    case ASSETID_BLOCK_6 :
        if(RegisterOffset >= ASSETID_SECURITY_BLOCK_SIZE) return EFI_INVALID_PARAMETER;
        
        Buffer->Block6Buffer[RegisterOffset] = *WriteValue ;
        break ;
        
    case ASSETID_BLOCK_7 :
        if(RegisterOffset >= ASSETID_MAILBOX_BLOCK_SIZE) return EFI_INVALID_PARAMETER;
        
        Buffer->Block7Buffer[RegisterOffset] = *WriteValue ;
        break ;
        
    default :
        break ;
    }

    return EFI_SUCCESS ;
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
AssetIDSimulationRead (
    IN  UINT8    BlockNumber ,
    IN  UINT8    RegisterOffset ,
    OUT UINT8    *ReadValue
)
{
    MEMORY_ASSETID_DATA     *Buffer = NULL ;

    if( !gAssetIdSimulationData ) return EFI_UNSUPPORTED ;

    Buffer = (MEMORY_ASSETID_DATA *)gAssetIdSimulationData ;

    switch ( BlockNumber )
    {
    case ASSETID_BLOCK_6 :
        if(RegisterOffset >= ASSETID_SECURITY_BLOCK_SIZE) return EFI_INVALID_PARAMETER;
        
        *ReadValue = Buffer->Block6Buffer[RegisterOffset] ;
        break ;
        
    case ASSETID_BLOCK_7 :
        if(RegisterOffset >= ASSETID_MAILBOX_BLOCK_SIZE) return EFI_INVALID_PARAMETER;
        
        *ReadValue = Buffer->Block7Buffer[RegisterOffset] ;
        break ;
        
    default :
        break ;
    }

    return EFI_SUCCESS ;
}

/**
    InitAssetIDSimulationDataBuffer
        
    @param 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS 
InitAssetIDSimulationDataBuffer()
{    
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       *Block6Buffer = NULL, *Block7Buffer = NULL;
    UINTN       Block6Size = ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE, Block7Size = ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE;   
    UINT8       i;
    MEMORY_ASSETID_DATA    *Buffer = NULL; 
        
    // Init buffer 
    Status = pBS->AllocatePool(EfiRuntimeServicesData, sizeof(MEMORY_ASSETID_DATA), (void **)&gAssetIdSimulationData);
    if(EFI_ERROR(Status))  return Status;
    
    Status = pBS->AllocatePool(EfiRuntimeServicesData, ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE, (void **)&Block6Buffer);
    if(EFI_ERROR(Status))  return Status;

    Status = pBS->AllocatePool(EfiRuntimeServicesData, ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE, (void **)&Block7Buffer);
    if(EFI_ERROR(Status))  return Status;
  
    Buffer = (MEMORY_ASSETID_DATA *)gAssetIdSimulationData;
    
    MemSet((UINT8 *)Buffer, sizeof(MEMORY_ASSETID_DATA), 0x0);  //all data init to 0x00

    MemSet((UINT8 *)Block6Buffer, ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE, 0x0);  //all data init to 0x00

    MemSet((UINT8 *)Block7Buffer, ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE, 0x0);  //all data init to 0x00

    // Get Block6 data
    Status = pRS->GetVariable(AssetIDBloc6DataVarName, \
                              &gAssetIDBlock6DataGuid, \
                              NULL, \
                              &Block6Size, \
                              Block6Buffer);
    if(EFI_ERROR(Status))
    {
        for(i = 0;i < ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE; i++)
        {
            Buffer->Block6Buffer[i] = 0x0;
        }                   
    }
    else
    {
        
#if DO_NOT_USE_AES_ENCRYPTION_SUPPORT
        
#else
        //If need decrypt data
        if((Block6Buffer[ASSETID_SECURITY_BLOCK_SIZE-2] != 0) || (Block6Buffer[ASSETID_SECURITY_BLOCK_SIZE-1] != 0))
            DecryptSecurityBlockMemoryData(Block6Buffer, ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE);
#endif
        for(i = 0; i < ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE; i++)
        {
            Buffer->Block6Buffer[i] = Block6Buffer[i];
        }
    }

    Status = pRS->GetVariable(AssetIDBloc7DataVarName, \
                              &gAssetIDBlock7DataGuid, \
                              NULL, 
                              &Block7Size,
                              Block7Buffer);
    
    if(EFI_ERROR(Status))
    {        
        for(i = 0; i < ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE; i++)
        {
            Buffer->Block7Buffer[i] = 0x0;
        }                   
    }
    else
    {
#if DO_NOT_USE_AES_ENCRYPTION_SUPPORT
        
#else
        if((Block7Buffer[ASSETID_MAILBOX_BLOCK_SIZE-1] != 0) || (Block7Buffer[ASSETID_MAILBOX_BLOCK_SIZE-2] != 0) )
            DecryptMailboxBlockMemoryData(Block7Buffer, ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE);
#endif
        for(i = 0; i < ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE; i++)
        {
            Buffer->Block7Buffer[i] = Block7Buffer[i];
        }
    }

    Status = pBS->FreePool(Block6Buffer);
    Status = pBS->FreePool(Block7Buffer);
    return Status;
}

/**
  Initialize AssetID, it initialize the global variable
  gAssetIdSimulationAttribute.
  Use global variable pBS.

  @return EFI_STATUS Return EFI_SUCCESS if work fine, return the corresponding
                     status according the AllocatePool services.

**/
EFI_STATUS
InitAssetIDSimulationAttributeBuffer (
    VOID
)
{
    EFI_STATUS                  Status  = EFI_SUCCESS ;
    MEMORY_ASSETID_ATTRIBUTE    *Buffer = NULL ;

    Status = pBS->AllocatePool ( EfiRuntimeServicesData , sizeof(MEMORY_ASSETID_ATTRIBUTE) ,
                    (void**)&gAssetIdSimulationAttribute ) ;
    if ( EFI_ERROR(Status) )  return Status ;

    Buffer = (MEMORY_ASSETID_ATTRIBUTE*)gAssetIdSimulationAttribute ;
    MemSet ( (UINT8*)Buffer , sizeof(MEMORY_ASSETID_ATTRIBUTE) , 0xff ) ;

    Buffer->Block6Attribute = ASSETID_ATTRIBUTE_RW ;
    Buffer->Block7Attribute = ASSETID_ATTRIBUTE_RW ;

    return Status ;
}

/**
  Initialize AssetID, it initialize the global variable
  gAssetIdSimulationAttribute.
  Use global variable pSmst.

  @return EFI_STATUS Return EFI_SUCCESS if work fine, return the corresponding
                     status according the AllocatePool services.

**/
EFI_STATUS 
InitAssetIDSmmSimulationAttributeBuffer (
    VOID
)
{
    EFI_STATUS                  Status  = EFI_SUCCESS ;
    MEMORY_ASSETID_ATTRIBUTE    *Buffer = NULL ;

    if ( gAssetIdSimulationAttribute != NULL ) return Status ;
    Status = pSmst->SmmAllocatePool ( EfiRuntimeServicesData ,
                                sizeof(MEMORY_ASSETID_ATTRIBUTE) ,
                                (void **)&gAssetIdSimulationAttribute ) ;
    if ( EFI_ERROR(Status) ) return Status ;
        
    Buffer = (MEMORY_ASSETID_ATTRIBUTE *)gAssetIdSimulationAttribute ;
    MemSet( (UINT8*)Buffer , sizeof(MEMORY_ASSETID_ATTRIBUTE) , 0xff ) ;

    Buffer->Block6Attribute = ASSETID_ATTRIBUTE_RO ;
    Buffer->Block7Attribute = ASSETID_ATTRIBUTE_RW ;

    return Status ;
}

/**
  Initialize AssetID, it initialize the global variable
  gAssetIdSimulationData.
  Use the global variable pSmst.

  @return EFI_STATUS Return EFI_SUCCESS if work fine, return the corresponding
                     status according the AllocatePool services.

**/
EFI_STATUS
InitAssetIDSmmSimulationDataBuffer (
    VOID
)
{    
    EFI_STATUS          Status = EFI_SUCCESS ;
    UINT8               *Block6Buffer = NULL ,
                        *Block7Buffer = NULL ;
    UINTN               Block6Size = ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ,
                        Block7Size = ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ;
    UINT8               i ;
    MEMORY_ASSETID_DATA *Buffer = NULL ;

    Status = pSmst->SmmAllocatePool ( EfiRuntimeServicesData ,
                                sizeof(MEMORY_ASSETID_DATA) ,
                                (VOID**)&gAssetIdSimulationData ) ;
    if ( EFI_ERROR(Status) ) return Status ;

    Status = pSmst->SmmAllocatePool ( EfiRuntimeServicesData ,
                                ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ,
                                (VOID**)&Block6Buffer ) ;
    if ( EFI_ERROR(Status) ) return Status ;

    Status = pSmst->SmmAllocatePool ( EfiRuntimeServicesData ,
                                ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ,
                                (VOID**)&Block7Buffer ) ;
    if ( EFI_ERROR(Status) ) return Status ;

    Buffer = (MEMORY_ASSETID_DATA *)gAssetIdSimulationData ;
    MemSet ( (UINT8*)Buffer , sizeof(MEMORY_ASSETID_DATA), 0x0 ) ;

    MemSet ( (UINT8*)Block6Buffer , ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE , 0x0 ) ;

    MemSet ( (UINT8*)Block7Buffer , ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE , 0x0 ) ;

    // Get Block6 data
    Status = pRS->GetVariable ( AssetIDBloc6DataVarName ,
                            &gAssetIDBlock6DataGuid ,
                            NULL ,
                            &Block6Size ,
                            Block6Buffer ) ;
    if ( EFI_ERROR(Status) )
    {
        for ( i = 0 ; i < ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ; i++ )
            Buffer->Block6Buffer[i] = 0x0 ;
    }
    else
    {
    #if DO_NOT_USE_AES_ENCRYPTION_SUPPORT
    #else
        if ( ( Block6Buffer[ASSETID_SECURITY_BLOCK_SIZE-2] != 0 )
                || ( Block6Buffer[ASSETID_SECURITY_BLOCK_SIZE-1] != 0 ) )
            DecryptSecurityBlockMemoryData ( Block6Buffer , ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ) ;
    #endif
        for ( i = 0 ; i < ASSETID_SECURITY_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ; i++ )
            Buffer->Block6Buffer[i] = Block6Buffer[i];
    }

    Status = pRS->GetVariable ( AssetIDBloc7DataVarName ,
                            &gAssetIDBlock7DataGuid ,
                            NULL ,
                            &Block7Size ,
                            Block7Buffer ) ;
    if ( EFI_ERROR(Status) )
    {
        for ( i = 0 ; i < ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ; i++ )
            Buffer->Block7Buffer[i] = 0x0;
    }
    else
    {
    #if DO_NOT_USE_AES_ENCRYPTION_SUPPORT
    #else
        if ( ( Block7Buffer[ASSETID_MAILBOX_BLOCK_SIZE-1] != 0 ) ||
                ( Block7Buffer[ASSETID_MAILBOX_BLOCK_SIZE-2] != 0 ) )
            DecryptMailboxBlockMemoryData ( Block7Buffer , ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ) ;
    #endif
        for ( i = 0 ; i < ASSETID_MAILBOX_BLOCK_SIZE + LEM_AES_BLOCK_SIZE ; i++ )
            Buffer->Block7Buffer[i] = Block7Buffer[i] ;
    }
    Status = pSmst->SmmFreePool ( Block6Buffer ) ;
    Status = pSmst->SmmFreePool ( Block7Buffer ) ;

    return Status ;
}

/**
  Initialize the AssetID.

  @return EFI_STATUS Return EFI_SUCCESS if work fine, return the corresponding
                     status according the AllocatePool services.
**/
EFI_STATUS
InitAssetidSmmSimulationLib (
    VOID
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    //1. Init simulation attribute buffer
    Status = InitAssetIDSmmSimulationAttributeBuffer () ;
    
    //2. Transfer data from hardware(variable) to memory
    Status = InitAssetIDSmmSimulationDataBuffer () ;

    return Status ;
}

/**
  Initialize the AssetID.

  @return EFI_STATUS Return EFI_SUCCESS if work fine, return the corresponding
                     status according the AllocatePool services.
**/
EFI_STATUS
InitAssetidSimulationLib (
    VOID
)
{
    EFI_STATUS  Status = EFI_SUCCESS ;
    
    //1. Init simulation attribute buffer
    Status = InitAssetIDSimulationAttributeBuffer () ;

    //2. Transfer data from hardware(variable) to memory
    Status = InitAssetIDSimulationDataBuffer();

    return Status ;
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
