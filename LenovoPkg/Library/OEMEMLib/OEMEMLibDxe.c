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
// $Header:\LenovoPkg\Library\OEMEMLib\OEMEMLibDxe.c
//
// $Revision: 1 $
//
// $Date:2015/06/15 10:04:58     $
//*************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Library\OEMEMLib\OEMEMLibDxe.c $
//
// 1. 2015/06/15 10:04:58	
//   Common Library for Lenovo/Think pkg&module
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: OEMEMLibDxe.c
//
// Description: 
//   This file include some library which are common for Lenovo/Think Pkg&modules
//
//<AMI_FHDR_END>
//************************************************************************


//------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------
#include <Efi.h>
#include <token.h>
#include <Dxe.h>
#include <Hob.h>
#include <AmiDxeLib.h>
#include <FFS.h>
#include <Library/OEMEMLib.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include <GenericVar.h>

//------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------
//#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

#define CAPSULE_ON_DISK_CAPSULE_UPDATE_HOB_GUID \
    { 0x8303c8e6, 0xd583, 0x452a, 0xa2, 0x49, 0x14, 0xba, 0xc2, 0xe7, 0x73, 0x9a  }

#ifndef HOB_LIST_GUID
#define HOB_LIST_GUID \
  { \
    0x7739f24c, 0x93d7, 0x11d4, {0x9a, 0x3a, 0x0, 0x90, 0x27, 0x3f, 0xc1, 0x4d } \
  }
#endif

//#endif    //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT
//------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------

//------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------

/**
    Procedure:   IsNeedInvaldBgrtStatus
    Description: This function will set a flag to indicate invalid bgrt status.
     
    @param[in]LEM_POST_FLAG_PROTOCOL * PostFlagProtocol

    @retval BOOLEAN

**/
BOOLEAN
IsNeedInvaldBgrtStatus(
  IN    LEM_POST_FLAG_PROTOCOL * PostFlagProtocol
  )
{
    BOOLEAN Flag =FALSE;

    //Set the invalid flag of BGRT table.
    POST_FLAG_READ_MARCO(PostFlagProtocol, BGRTFlag, sizeof(BOOLEAN),&Flag);

    return  (Flag == 0xff)? FALSE : Flag;
}


/**
    Procedure:   SetInvaldBgrtStatusFlag
    Description: This function will set a flag to indicate invalid bgrt status.
     
    @param[in]LEM_POST_FLAG_PROTOCOL * PostFlagProtocol

    @retval EFI_STATUS

**/
EFI_STATUS
SetInvaldBgrtStatusFlag(
  IN    LEM_POST_FLAG_PROTOCOL * PostFlagProtocol
  )
{
    BOOLEAN Flag;

    if(PostFlagProtocol ==NULL) return  EFI_NOT_FOUND;
    Flag =TRUE;
    
    LEM_DEBUG (( DEBUG_INFO, "[BGRT] SetInvaldBgrtStatusFlag \n"));
    //Set the invalid flag of BGRT table.
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, BGRTFlag, sizeof(BOOLEAN),&Flag);

    return  EFI_SUCCESS;
}


/**
    Procedure:   ClearInvaldBgrtStatusFlag
    Description: This function will clear the flag.
     
    @param[in]LEM_POST_FLAG_PROTOCOL * PostFlagProtocol

    @retval EFI_STATUS

**/
EFI_STATUS
ClearInvaldBgrtStatusFlag(
  IN    LEM_POST_FLAG_PROTOCOL * PostFlagProtocol
  )
{
    BOOLEAN Flag;
  
    if(PostFlagProtocol ==NULL) return  EFI_NOT_FOUND;

    Flag=FALSE;
    LEM_DEBUG (( DEBUG_INFO, "[BGRT] ClearInvaldBgrtStatusFlag \n"));
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, BGRTFlag, sizeof(BOOLEAN),&Flag);
 
    return  EFI_SUCCESS;
}


/**
    Procedure:   LEMHotKeyActive
    Description: 
     
    @param[in]LEM_POST_FLAG_PROTOCOL * PostFlagProtocol

    @retval EFI_STATUS

**/
EFI_STATUS
LEMHotKeyActive(
  IN LEM_POST_FLAG_PROTOCOL *PostFlagProtocol,
  IN UINT16 ActiveHotKey
)
{
    if(PostFlagProtocol == NULL) return EFI_NOT_FOUND;
    
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, LEMHotKeyActive, sizeof(UINT16), &ActiveHotKey);
    
    return EFI_SUCCESS;
}


/**
    Procedure:   LEMHotKeyInactive
    Description: 
     
    @param[in]LEM_POST_FLAG_PROTOCOL * PostFlagProtocol

    @retval EFI_STATUS

**/
EFI_STATUS
LEMHotKeyInactive(
  IN LEM_POST_FLAG_PROTOCOL *PostFlagProtocol
)
{
    UINT16 InactiveHotKey = 0;
    
    if(PostFlagProtocol == NULL) return EFI_NOT_FOUND;
    
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, LEMHotKeyActive, sizeof(UINT16), &InactiveHotKey);
    
    return EFI_SUCCESS;
}


/**
    Procedure:   EfiLibNamedEventSignal
    Description: Signal Special Event, Avoid redefinition error, only for LEM use.
     
    @param[in]EFI_GUID            *Name

    @retval EFI_STATUS

**/
EFI_STATUS
LEMEfiLibNamedEventSignal (
  IN EFI_GUID            *Name
  )
/*++

Routine Description:
  Signals a named event. All registered listeners will run.
  The listeners should register using EfiLibNamedEventListen() function.

  NOTE: For now, the named listening/signalling is implemented
  on a protocol interface being installed and uninstalled.
  In the future, this maybe implemented based on a dedicated mechanism.

Arguments:
  Name - Name to perform the signaling on. The name is a GUID.

Returns:
  EFI_SUCCESS if successfull.

--*/
{
  EFI_STATUS  Status;
  EFI_HANDLE  Handle;

  if(Name == NULL)  return  EFI_UNSUPPORTED;
  
  Handle = NULL;
  Status = pBS->InstallProtocolInterface (
                  &Handle,
                  Name,
                  EFI_NATIVE_INTERFACE,
                  NULL
                  );
  if(EFI_ERROR(Status)) return  Status;
//  ASSERT_EFI_ERROR (Status);

  Status = pBS->UninstallProtocolInterface (
                  Handle,
                  Name,
                  NULL
                  );
//  ASSERT_EFI_ERROR (Status);

  return EFI_SUCCESS;
}

/**
    Stalls execution for a passed in number of microseconds

        
    @param PeiServices not used
    @param Microseconds the number of microseconds to stall execution

         
    @retval VOID

**/
//VOID LemDelay(VOID **PeiServices, UINT32 Microseconds)
//{
//    pBS->Stall(Microseconds);
//}

/**
    Procedure:   GetRomholeLogoTpye
    Description:  get the romhole logo type
     
    @param[in]UINT8            *LogoType

    @retval EFI_STATUS

**/
EFI_STATUS
GetRomholeLogoTpye (
  IN OUT UINT8          *LogoType
  )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ROM_HOLE_LOGO_STYLE             RomholeLogoStruc;
    UINTN                           VariableSize = sizeof(ROM_HOLE_LOGO_STYLE);
    
    Status = pRS->GetVariable (L"RomholeLogoStyle",&gLenovoGlobalVariableGuid,NULL,&VariableSize,&RomholeLogoStruc);
    if (EFI_ERROR(Status)){
		*LogoType = 0;
		return Status;
	}
    
    *LogoType = RomholeLogoStruc.CNRomholeLogoType;
    
    return Status;
}

/**
    Procedure:   SetRomholeLogoTpye
    Description:  set the romhole logo type
     
    @param[in]UINT8            *LogoType

    @retval EFI_STATUS

**/
EFI_STATUS
SetRomholeLogoTpye (
  IN UINT8            *LogoType
  )
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    ROM_HOLE_LOGO_STYLE             RomholeLogoStruc;
    UINTN                           VariableSize = sizeof(ROM_HOLE_LOGO_STYLE);
    UINT32                          Attribute = 0;
    
    Status = pRS->GetVariable (L"RomholeLogoStyle",&gLenovoGlobalVariableGuid,&Attribute,&VariableSize,&RomholeLogoStruc);
    if (Status == EFI_NOT_FOUND)
    {
        Attribute = VARATTRIBUTES_BS_RS;
    }
    else
    {
        if(EFI_ERROR(Status)) return Status;
    }
    
    RomholeLogoStruc.CNRomholeLogoType = *LogoType;
    
    Status = pRS->SetVariable (L"RomholeLogoStyle", &gLenovoGlobalVariableGuid,Attribute,VariableSize,&RomholeLogoStruc);
    
    return Status;
}

//#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

/**
    Procedure:   IsAmiCapsuleOnDiskUpdate
    Description:  
     
    @param[in]VOID **PeiServices

    @retval BOOLEAN

**/
BOOLEAN
IsAmiCapsuleOnDiskUpdate(
  IN VOID **PeiServices
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_HOB_GUID_TYPE               *AfuCapsuleOnDiskHob = NULL;
    EFI_GUID                        gAmiCapsuleOnDiskHobGuid = CAPSULE_ON_DISK_CAPSULE_UPDATE_HOB_GUID;
    EFI_GUID                        TempHobListGuid = HOB_LIST_GUID;
    
    
    if(pST == NULL) return FALSE;
    
    AfuCapsuleOnDiskHob = GetEfiConfigurationTable(pST, &TempHobListGuid);
    if(AfuCapsuleOnDiskHob == NULL) return FALSE;
    
    Status = FindNextHobByGuid(&gAmiCapsuleOnDiskHobGuid, &AfuCapsuleOnDiskHob);
    if(EFI_ERROR(Status)) return FALSE;
    
    LEM_DEBUG (( DEBUG_INFO, "[Afu Capsule on disk] Is Ami Capsule On Disk Update \n"));
    return TRUE;
}

//#endif  //#if defined AFU_CAPSULE_ON_DISK_SUPPORT && AFU_CAPSULE_ON_DISK_SUPPORT

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
