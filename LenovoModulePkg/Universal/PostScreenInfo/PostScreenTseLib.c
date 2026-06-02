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
// $Header:\Universal\PostScreenInfo\PostScreenTseLib.c   2013/6/15 16:38:03    DerekLun $
//
// $Revision: 1 $
//
// $Date:2013/6/15 16:38:12  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\Universal\PostScreenInfo\PostScreenTseLib.c $
//
// 1. 2013/6/15 16:38:27	DerekLun
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: PostScreenTseLib.c
//
// Description: 
//		Create a PostScreenTseLib for TSE Module Link.
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "EFI.h"
#include <AmiDxeLib.h>
#include "PostScreenInfo.h"

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_STATUS PostManagerDisplayPostMessage( CHAR16 *message );

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    Procedure:  ShowPostScreenInfo
    Description:  This function will show lenovo post screen text.
        
    @param[in]
    
    @retval 
    
**/
void ShowPostScreenInfo(void)
{
    EFI_STATUS          Status;
    EFI_GUID            gEfiPostScreenInfoProtocolGuid = EFI_POST_SCREEN_INFO_PROTOCOL_GUID;
    EFI_POST_SCREEN_INFO_PROTOCOL  *mPostScreenInfoProtocol;
    POST_SCREEN_INFO    *PostScreenInfoPoint;
    BOOLEAN             Block1DisplayBlankLine = TRUE;
    BOOLEAN             Block2DisplayBlankLine = TRUE;

    Status = pBS->LocateProtocol(
            &gEfiPostScreenInfoProtocolGuid,
            NULL,
            &mPostScreenInfoProtocol
            );
    if (EFI_ERROR(Status)) return;

    //Block1
    PostScreenInfoPoint = mPostScreenInfoProtocol->PostScreenInfoHeader;
    while(PostScreenInfoPoint->NextPSInfo != NULL) {
        if((PostScreenInfoPoint->PSInfoBlockNum == 1) && 
            (PostScreenInfoPoint->PSInfoString != NULL)) {
                if(Block1DisplayBlankLine) {
                    Status = PostManagerDisplayPostMessage(L"                    ");
                    Block1DisplayBlankLine = FALSE;
                }
                Status = PostManagerDisplayPostMessage(PostScreenInfoPoint->PSInfoString);
        }
        PostScreenInfoPoint = PostScreenInfoPoint->NextPSInfo;
    }

    //Block2
    PostScreenInfoPoint = mPostScreenInfoProtocol->PostScreenInfoHeader;
    while(PostScreenInfoPoint->NextPSInfo != NULL) {
        if((PostScreenInfoPoint->PSInfoBlockNum == 2) && 
            (PostScreenInfoPoint->PSInfoString != NULL)) {
                if(Block2DisplayBlankLine) {
                    Status = PostManagerDisplayPostMessage(L"                    ");
                    Block2DisplayBlankLine = FALSE;
                }
                Status = PostManagerDisplayPostMessage(PostScreenInfoPoint->PSInfoString);
        }
        PostScreenInfoPoint = PostScreenInfoPoint->NextPSInfo;
    }

    return ;
}

/*
void PostBIOSVersionMessage(void)
{
    EFI_STATUS  Status;
    UINTN       size;
    CHAR16      sBIOSVer[32];

    size = sizeof(sBIOSVer);
	Status = gRT->GetVariable(
			L"BIOSVer",
			&gEfiGlobalVariableGuid,
			NULL,
			&size,
			sBIOSVer);

    if(!EFI_ERROR(Status))
        PostManagerDisplayPostMessage(sBIOSVer);

    return ;
}
*/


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
