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

//******************************************************************************
// $Header:\LenovoPkg\Universal\FingerPrint\ComponentName.c   2013/02/07 13:23:16 lucifer $
//
// $Revision: 1 $
//
// $Date: 2013/02/07 13:23:16
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\FingerPrint\ComponentName.c $
//
// 1. 2013/02/07 13:23:16    lucifer
//   Initial Version.
//
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ComponentName.c
//
// Description: 
//        
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include "Efi.h"
#include <DXE.h>
#include <token.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Protocol\ComponentName2.h>

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
EFI_STATUS
FingerPrintGetDriverName(
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                         *Language,
    OUT CHAR16                        **DriverName
);

EFI_STATUS
FingerPrintGetControllerName(
    IN EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN EFI_HANDLE                    Controller,
    IN EFI_HANDLE                    ChildHandle        OPTIONAL,
    IN CHAR8                         *Language,
    OUT CHAR16                       **ControllerName
);

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
CHAR16 *gLenovoFingerPrintDriverName = L"LENOVO Finger Print Driver";

EFI_COMPONENT_NAME2_PROTOCOL gFingerPrintDriverName = {
    FingerPrintGetDriverName,
    FingerPrintGetControllerName,  
    LANGUAGE_CODE_ENGLISH
};

/**
    Procedure:  FingerPrintGetDriverName
    Description: Retrieves a Unicode string that is the user readable name of 
                 the EFI Driver.
    
    @param[in] EFI_COMPONENT_NAME2_PROTOCOL  *This - A pointer to the EFI_COMPONENT_NAME_PROTOCOL instance.
    
    @param[in] CHAR8                         *Language - A pointer to a three character ISO 639-2 language identifier.
                                                        This is the language of the driver name that that the caller
                                                        is requesting, and it must match one of the languages specified
                                                        in SupportedLanguages.  The number of languages supported by a
                                                        driver is up to the driver writer.
                                                        
    @param[out] CHAR16                        **DriverName - A pointer to the Unicode string to return.  This Unicode string
                                                             is the name of the driver specified by This in the language
                                                             specified by Language.
    
    @retval EFI_SUCCES            - The Unicode string for the Driver specified by This
                                    and the language specified by Language was returned
                                    in DriverName.
            EFI_INVALID_PARAMETER - Language is NULL.
            EFI_INVALID_PARAMETER - DriverName is NULL.
            EFI_UNSUPPORTED       - The driver specified by This does not support the
                                    language specified by Language.
**/
EFI_STATUS
FingerPrintGetDriverName(
    IN  EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN  CHAR8                         *Language,
    OUT CHAR16                        **DriverName
)
{
    //
    //Supports only English
    //
    if(!Language || !DriverName) return EFI_INVALID_PARAMETER;
    if (!LanguageCodesEqual( Language, LANGUAGE_CODE_ENGLISH)) return EFI_UNSUPPORTED;
    *DriverName = gLenovoFingerPrintDriverName;
    return EFI_SUCCESS;
}
 
/**
    Procedure:  FingerPrintGetControllerName
    Description: Retrieves a Unicode string that is the user readable name of
                 the controller that is being managed by an EFI Driver.
    
    @param[in]  EFI_COMPONENT_NAME2_PROTOCOL  *This,- A pointer to the EFI_COMPONENT_NAME_PROTOCOL instance.
    
    @param[in]  EFI_HANDLE   Controller,- The handle of a controller that the driver specified by
                                          This is managing.  This handle specifies the controller
                                          whose name is to be returned.
  
    @param[in]  EFI_HANDLE   ChildHandle   - The handle of the child controller to retrieve the name
                                            of.  This is an optional parameter that may be NULL.  It
                                            will be NULL for device drivers.  It will also be NULL
                                            for a bus drivers that wish to retrieve the name of the
                                            bus controller.  It will not be NULL for a bus driver
                                            that wishes to retrieve the name of a child controller.
 
    @param[in]  CHAR8        *Language,- A pointer to a three character ISO 639-2 language
                                        identifier.  This is the language of the controller name
                                        that that the caller is requesting, and it must match one
                                        of the languages specified in SupportedLanguages.  The
                                        number of languages supported by a driver is up to the
                                        driver writer.
                                        
    @param[out] CHAR16       **ControllerName - A pointer to the Unicode string to return.  This Unicode
                                                string is the name of the controller specified by
                                                ControllerHandle and ChildHandle in the language
                                                specified by Language from the point of view of the
                                                driver specified by This.
    
    @retval  EFI_SUCCESS    - The Unicode string for the user readable name in the
                              language specified by Language for the driver
                              specified by This was returned in DriverName.
      EFI_INVALID_PARAMETER - ControllerHandle is not a valid EFI_HANDLE.
      EFI_INVALID_PARAMETER - ChildHandle is not NULL and it is not a valid
                              EFI_HANDLE.
      EFI_INVALID_PARAMETER - Language is NULL.
      EFI_INVALID_PARAMETER - ControllerName is NULL.
      EFI_UNSUPPORTED       - The driver specified by This is not currently
                              managing the controller specified by
                              ControllerHandle and ChildHandle.
      EFI_UNSUPPORTED       - The driver specified by This does not support the
                              language specified by Language.
 
**/
EFI_STATUS
FingerPrintGetControllerName(
    IN EFI_COMPONENT_NAME2_PROTOCOL  *This,
    IN EFI_HANDLE                    Controller,
    IN EFI_HANDLE                    ChildHandle        OPTIONAL,
    IN CHAR8                         *Language,
    OUT CHAR16                       **ControllerName
)
{
    return EFI_UNSUPPORTED;    
}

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
