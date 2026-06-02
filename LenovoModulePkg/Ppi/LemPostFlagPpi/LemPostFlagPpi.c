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
// $Header:\LenovoPkg\Ppi\LemPostFlagPpi\LemPostFlagPpi.c  2013/8/26 15:18:28    DerekLun $
//
// $Revision: 1 $
//
// $Date: 2013/8/26 15:18:33 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Ppi\LemPostFlagPpi\LemPostFlagPpi.c $
//
// 1. 2013/8/26 15:18:39	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: LemPostFlagPpi.c
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include "token.h"
#include <AmiLib.h>
#include <AmiPeiLib.h>
#include <Library\HobLib.h>
#include <Library\LEMBSPLib.h>
#include <Library\LEMBoardIdsLib.h>
#include "Ppi\LEMPostFlagPpi.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS ReadPostFlag(
  IN       UINTN     Name,
  IN       UINTN     Length ,
  IN  OUT  void   *  OutPutData
);

EFI_STATUS    WritePostFlag(
  IN    UINTN     Name,
  IN    UINTN     Length,
  IN    void   *  InputData 
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
static LEM_POST_FLAG_PPI PostFlagPpi = {
    0x55AA,
    ReadPostFlag,
    WritePostFlag
};

static EFI_PEI_PPI_DESCRIPTOR PostFlagPpiDescriptor[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gEfiLemPostFlagPpiGuid, &PostFlagPpi },
};

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    ReadPostFlag
        This function will output a postflag.
    
    @param UINTN     Name,
    @param UINTN     Length ,
    @param void   *  OutPutData
    
    @retval EFI_STATUS
    
**/
EFI_STATUS ReadPostFlag(
  IN       UINTN     Name,
  IN       UINTN     Length ,
  IN  OUT  void   *  OutPutData
)
{
    POST_FLAG_HOB  * pHob = NULL;
    LEM_POSTFLAG * PostFlagBuffer = NULL;
    UINTN    Index;
    UINT8    * DataBuffer=NULL;


    pHob = GetFirstGuidHob (&gEfiLemPostFlagHobGuid);
    if(pHob == NULL)    return  EFI_NOT_FOUND;
    
    PostFlagBuffer = GET_GUID_HOB_DATA(pHob);

    Index = (UINTN)Name;
    
    if(Index > sizeof(LEM_POSTFLAG))    return  EFI_NOT_FOUND;
    DataBuffer = (UINT8*)PostFlagBuffer;
    DataBuffer += Index;
    
    //Copy the data to output buffer;
    MemCpy((UINT8*)OutPutData, (UINT8*)DataBuffer,Length);
    
    DataBuffer =NULL;
    
    return  EFI_SUCCESS;
}

/**
    WritePostFlag
        This function will write a postflag to buffer.
    
    @param UINTN     Name,
    @param UINTN     Length ,
    @param void   *  InputData 
    
    @retval EFI_STATUS
    
**/
EFI_STATUS    WritePostFlag(
  IN    UINTN     Name,
  IN    UINTN     Length,
  IN    void   *  InputData 
)
{
    POST_FLAG_HOB  * pHob = NULL;
    LEM_POSTFLAG * PostFlagBuffer = NULL;
    UINTN    Index;
    UINT8    * DataBuffer=NULL;


    pHob = GetFirstGuidHob (&gEfiLemPostFlagHobGuid);
    if(pHob == NULL)    return  EFI_NOT_FOUND;
    
    PostFlagBuffer = GET_GUID_HOB_DATA(pHob);

    Index = (UINTN)Name;
    
    if(Index > sizeof(LEM_POSTFLAG))    return  EFI_NOT_FOUND;
    DataBuffer = (UINT8*)PostFlagBuffer;
    DataBuffer += Index;
    
    //Copy the data to output buffer;
    MemCpy((UINT8*)DataBuffer,(UINT8*)InputData, Length);
    
    DataBuffer =NULL;
    
    return  EFI_SUCCESS;   
}

/**
    LemPostFlagPeiEntryPoint
        This Function will allocate the hob , this hob will store the post flag to post.
    
    @param EFI_FFS_FILE_HEADER       *FfsHeader,
    @param EFI_PEI_SERVICES          **PeiServices
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LemPostFlagPeiEntryPoint(
  IN EFI_FFS_FILE_HEADER       *FfsHeader,
  IN EFI_PEI_SERVICES          **PeiServices
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    POST_FLAG_HOB * pHob = NULL;
    
    
    Status=(*PeiServices)->CreateHob(PeiServices, EFI_HOB_TYPE_GUID_EXTENSION, sizeof(POST_FLAG_HOB),&pHob);
    if(EFI_ERROR(Status))   return  Status;
    
    MemCpy(&pHob->Header.Name,&gEfiLemPostFlagHobGuid, sizeof(EFI_GUID));
    MemSet(&pHob->PostFlagBuffer, sizeof(LEM_POSTFLAG), POST_FLAG_DEFAULT_VALUE);
    
    //init
    pHob->PostFlagBuffer.LEMBoardId = LEMGetBoardIDLib();
    pHob->PostFlagBuffer.LEMAfudosCommandFlag = 0;
#if defined LEM_WITHOUT_CDROM_PRINTEDPORT && LEM_WITHOUT_CDROM_PRINTEDPORT == 1
    pHob->PostFlagBuffer.CdromPrintedPortExist = 0;
#endif
    pHob->PostFlagBuffer.LEMBootOnSccmPhyRestart = 0;
    pHob->PostFlagBuffer.LnvPasswordCheckBeforeF12List = 0;
    Status = (*PeiServices)->InstallPpi( PeiServices, PostFlagPpiDescriptor );

    return  Status;
}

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
