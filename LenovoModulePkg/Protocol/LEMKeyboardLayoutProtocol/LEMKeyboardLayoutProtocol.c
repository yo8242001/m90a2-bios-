//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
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
//**                     (C)Copyright 1984-2019  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

/** @file LEMKeyboardLayoutProtocol.c
    Provides LEM keyboard layout protocol.

**/

//---------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------

#include "Token.h"
#include <AmiLib.h>
#include <Uefi/UefiSpec.h>
#include <Uefi/UefiBaseType.h> 
#include <Setup.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/HiiDatabase.h>
#include <Protocol/LEMKeyboardLayoutProtocol.h>
#include <Guid\EventGroup.h>
#include <Protocol\LEMPostFlagProtocol.h>


#ifndef MAX_KEYBOARD_LAYOUTS
#define MAX_KEYBOARD_LAYOUTS 20
#endif

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
//Pointer to the UEFI HII Database Protocol
static EFI_HII_DATABASE_PROTOCOL  *gHiiDatabase = NULL;
static EFI_GUID                   *gKeyboardLayoutGuidBuffer = NULL;
EFI_HII_KEYBOARD_LAYOUT           *gKeyboardLayout = NULL;
UINT16                             gKeyboardLayoutLen = 0;
UINT16                             gSetupKeyboardSelected = 0;
UINT16                             gTotalNumberofKeyboardLayouts = 0;
BOOLEAN                            gKeyboardsPresent[MAX_KEYBOARD_LAYOUTS];
//------------------------------------------------------------------------------
// Function Declaration
//------------------------------------------------------------------------------

/**
  Check if Keyboard Layout Supported

  @param[in]      VOID
  
  @retval         BOOLEAN

**/
BOOLEAN
LenovoKeyboardLayoutSupported(
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               PcdLnvKeyboardLayoutSupported = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE , "  LenovoKeyboardLayoutSupported start \n" )) ;
    
    //SS: AptioV;$/AptioV/Source/Modules/KeyboardLayouts;KeyboardLayouts
    //not present or disabled
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT
#else
    return FALSE;
#endif
    
    PcdLnvKeyboardLayoutSupported = PcdGet8(LnvKeyboardLayoutSupported);
    LEM_DEBUG (( DEBUG_VERBOSE , "  project PCD LnvKeyboardLayoutSupported = %x \n",PcdLnvKeyboardLayoutSupported )) ;
    if(PcdLnvKeyboardLayoutSupported) return TRUE;
    
    return FALSE;   //default
}

/**
  Helper routine which gets the latest keyboard layout and updates it globally
  in gKeyboardLayout reference.

  @param[in]      VOID
  
  @retval         none

**/
EFI_STATUS
UpdateCurrentKeyboardLayout(
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This
)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT16              LayoutGuidBufferLength = 0;
    static BOOLEAN      DefaultKeyboardLayoutSet = FALSE;
    EFI_GUID            SetupGuid  = SETUP_GUID;
    UINTN               KeyboardsPresentSize = sizeof(gKeyboardsPresent);
    
    
    if(This == NULL) return EFI_INVALID_PARAMETER;
    if(!LenovoKeyboardLayoutSupported(This)) return EFI_UNSUPPORTED;
    
    // Initialize the KeyboardLayoutGuidBuffer Keyboards present variables
    if(gKeyboardLayoutGuidBuffer == NULL) {
        Status = gHiiDatabase->FindKeyboardLayouts(gHiiDatabase, \
                                    &LayoutGuidBufferLength, \
                                    gKeyboardLayoutGuidBuffer);
        if (Status == EFI_BUFFER_TOO_SMALL) {
            Status = gBS->AllocatePool(EfiBootServicesData, \
                                    LayoutGuidBufferLength, 
                                    (VOID**)&gKeyboardLayoutGuidBuffer);
            ASSERT_EFI_ERROR(Status);
            if (EFI_ERROR(Status)) {
                return Status;
            }
            Status = gHiiDatabase->FindKeyboardLayouts(gHiiDatabase,\
                                &LayoutGuidBufferLength,\
                                gKeyboardLayoutGuidBuffer);
            if (EFI_ERROR(Status)) {
                gBS->FreePool(gKeyboardLayoutGuidBuffer);
                gKeyboardLayoutGuidBuffer = NULL;
                return Status;
            }
        }
        gTotalNumberofKeyboardLayouts = LayoutGuidBufferLength/sizeof(EFI_GUID);
        LEM_DEBUG((DEBUG_VERBOSE,"\n Total number of keyboardLayouts:%x", gTotalNumberofKeyboardLayouts));
        // Load the gKeyboardPresent buffer which will list the current Keyboard 
        // displayed in the setup
        Status = gRT->GetVariable((CHAR16 *)L"KeyboardsPresent", \
                                       &SetupGuid, \
                                       NULL, \
                                       &KeyboardsPresentSize, \
                                       &gKeyboardsPresent);
        if(EFI_ERROR(Status)) {
            return Status;
        }
    }
    
    Status = gHiiDatabase->GetKeyboardLayout(gHiiDatabase, \
                                NULL,\
                                &gKeyboardLayoutLen,\
                                gKeyboardLayout);
    LEM_DEBUG((DEBUG_VERBOSE,"UpdateCurrentKeyboardLayout::GetKeyboardLayout Status:%r\n",Status));
    if (Status == EFI_BUFFER_TOO_SMALL) {
        if(gKeyboardLayout != NULL)
            gBS->FreePool(gKeyboardLayout);

        Status = gBS->AllocatePool(EfiBootServicesData,\
                                 gKeyboardLayoutLen,\
                                (VOID**)&gKeyboardLayout);
        ASSERT_EFI_ERROR(Status);
        if(EFI_ERROR(Status)) {
            gKeyboardLayout = NULL;
            gKeyboardLayoutLen = 0;
            return Status;
        }
        Status = gHiiDatabase->GetKeyboardLayout(gHiiDatabase,\
                                NULL, \
                                &gKeyboardLayoutLen, \
                                gKeyboardLayout);

    } else if(Status == EFI_NOT_FOUND && (!DefaultKeyboardLayoutSet && gKeyboardsPresent[gSetupKeyboardSelected])) {
        
        // In the first boot Keyboard layout driver not setting the default Keyboard layout.
        // The first layout in HII database will be the first keyboard layout,
        // which will be set in the next boot by Keyboard layout driver.
        // Now set the first keyboard layout.
        Status = gHiiDatabase->SetKeyboardLayout(gHiiDatabase,\
                               &(gKeyboardLayoutGuidBuffer[gSetupKeyboardSelected]));
        LEM_DEBUG((DEBUG_VERBOSE,"UpdateCurrentKeyboardLayout:: SetKeyboardLayout Status:%r\n",Status));
        if(EFI_ERROR(Status)) {
            return Status;
        }
        DefaultKeyboardLayoutSet = TRUE;
        Status = UpdateCurrentKeyboardLayout(This);
    } else if(Status == EFI_NOT_FOUND) {
        if(gKeyboardLayout != NULL) {
            gBS->FreePool(gKeyboardLayout);
            gKeyboardLayout = NULL;
            gKeyboardLayoutLen = 0;
        }
    }
    
    return Status;
}

/**
  This routine return the keyboard layout to the one referenced by Setup KeyboardSelection.
  Additionally this routine will check if the Setup keyboard layout and current keyboard
  layout does not match sets the Setup keyboard selection as system's keyboard layout.
  
  @param[in] [out]  SetupKeyboardLayout       On return this pointer location will be filled 
                                              with the Setup keyboard layout.

  @retval EFI_SUCCESS             The current keyboard layout was successfully set.
  @retval EFI_NOT_FOUND           The Setup referenced keyboard layout was not found.

**/
EFI_STATUS
EFIAPI
LenovoGetSetupKeyboardLayout (
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This,
    IN OUT  UINT16                       *SetupKeyboardLayout
)
{
    EFI_STATUS               Status = EFI_SUCCESS;
    UINT16                   Index = 0;
    
    
    if(This == NULL) return EFI_INVALID_PARAMETER;
    
    // Get the current Keyboard layout.
    Status = UpdateCurrentKeyboardLayout(This);
    if (EFI_ERROR(Status)) {
       return Status;
    }
    *SetupKeyboardLayout = 0;
    
    // Check whether Setup data Keyboard list is filled by Keyboard layout driver.
    if(gKeyboardsPresent[gSetupKeyboardSelected] != TRUE) {
        return EFI_NOT_FOUND;
    }
    
    // Check whether the keyboard layout selected in setup is set 
    // as systems keyboard layout.
    for(Index = 0; Index < gTotalNumberofKeyboardLayouts;Index++) {
       if(CompareGuid(&gKeyboardLayout->Guid, &(gKeyboardLayoutGuidBuffer[Index])) ) {
           break;
        }
    }
    
    if( Index != gSetupKeyboardSelected ) {
        // Set the current keyboard as selected in Setup.
        // Need to set the new Keyboard layout
        Status = gHiiDatabase->SetKeyboardLayout(gHiiDatabase,\
                                &gKeyboardLayoutGuidBuffer[gSetupKeyboardSelected]);
        LEM_DEBUG((DEBUG_VERBOSE,"\n LenovoSetKeyboardLayout Status:%r",Status));
        if(EFI_ERROR(Status)) {
            return Status;
        }
    } 
    
    *SetupKeyboardLayout = gSetupKeyboardSelected;
    
    return EFI_SUCCESS;
}

/**
  Returns the Language Name to show Keyboard layout language information in POST.
  
  @param[in]      VOID
  
  @retval EFI_STRING              If no error DeviceName is returned otherwise 
                                  NULL string will be returned.

**/
EFI_STRING
EFIAPI
LenovoGetCurrentKeyboardLayoutLang (
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    EFI_DESCRIPTION_STRING_BUNDLE   *DescriptorStringBundle;
    UINTN                           NumStrings;
    UINT8                           LayoutStrSize =0;
    UINT8                           Index = 0;
    CHAR16                          *LayoutLanguage = NULL;
    CHAR16                          *DescriptionString = NULL;
    
    
    if(This == NULL) return NULL;
    
    // Get the current Keyboard layout.
    Status = UpdateCurrentKeyboardLayout(This);
    if (EFI_ERROR(Status)) {
       return NULL;
    }
    
    // Get the Keyboard language from the layout defined.
    // DescriptionStringBundle contains the String description of Keyboard layout
    DescriptorStringBundle = (EFI_DESCRIPTION_STRING_BUNDLE*)((UINT8*)gKeyboardLayout + \
                                    gKeyboardLayout->LayoutDescriptorStringOffset);
    
    // get count of strings  and loop through them
    NumStrings = DescriptorStringBundle->DescriptionCount;
    DescriptionString = (CHAR16*)(&DescriptorStringBundle->DescriptionString);
    // Currently Descriptor string is added in English format.
    for (Index = 0; Index < NumStrings; Index++)
    {
        // Descriptor String will be stored in the format "en-US; English"
        // Skip the language string ( for Ex: Skip till en - US ;)
        while ((*DescriptionString) != L';') DescriptionString++;
        
        // Now get the descriptor String
        // Skip over the ';' and space.  This now points to the NULL Terminated 
        // Descriptor String for this Language.
        DescriptionString += 2;
        while (*DescriptionString != 0) {
            DescriptionString++;
            LayoutStrSize ++;
        }
        break;
    }
    
    // Go to the Layout name start.
    DescriptionString -= LayoutStrSize;
    //Plus one to store Null character.
    LayoutStrSize= (++LayoutStrSize) * sizeof(CHAR16);
    if(LayoutStrSize) {
        Status = gBS->AllocatePool(EfiBootServicesData, \
                                LayoutStrSize, 
                                (VOID**)&LayoutLanguage);
        ASSERT_EFI_ERROR(Status);
        if (EFI_ERROR(Status)) {
            return NULL;
        }
        gBS->SetMem(LayoutLanguage,LayoutStrSize,0);
        gBS->CopyMem(LayoutLanguage,DescriptionString, LayoutStrSize);
        LEM_DEBUG((DEBUG_VERBOSE,"\n Current keyboard layout language :%s", LayoutLanguage));
        return LayoutLanguage;
    }
    
    return NULL;
}

/**
  This routine sets the keyboard layout to the one referenced by NewKeyboardLayout.
  Additionally this routine returns the Old Keyboard layout before setting.
  This routine will set the keyboard layout only when the current and input 
  NewKeyboardLayout are different.

  @param[in]  NewKeyboardLayout       A pointer to the unique ID associated with a
                                  given keyboard layout.
  @param[in] [out]  OldKeyboardLayout       On return this pointer location will be filled 
                                  with the old keyboard layout before setting.

  @retval EFI_SUCCESS             The current keyboard layout was successfully set.
  @retval EFI_NOT_FOUND           The referenced keyboard layout was not found, so
                                  action was not taken.

**/
EFI_STATUS
EFIAPI
LenovoSetKeyboardLayout (
    IN LEM_KEYBOARD_LAYOUT_PROTOCOL      *This,
    IN      UINT16                       NewKeyboardLayout,
    IN OUT  UINT16                       *OldKeyboardLayout
)
{
    EFI_STATUS                         Status = EFI_SUCCESS;
    UINT16                             Index;
    
    
    if(This == NULL) return EFI_INVALID_PARAMETER;
    
    // Get the current Keyboard layout.
    Status = UpdateCurrentKeyboardLayout(This);
    if (EFI_ERROR(Status)) {
       return Status;
    }
    
    if(NewKeyboardLayout >= gTotalNumberofKeyboardLayouts || \
            (gKeyboardsPresent[NewKeyboardLayout] != TRUE) ) {
        return EFI_NOT_FOUND;
    }
    
    // Check if the current Keyboard layout is same as the input new required KeyboardLayout.
    if(CompareGuid(&gKeyboardLayout->Guid, &(gKeyboardLayoutGuidBuffer[NewKeyboardLayout])) ) {
        *OldKeyboardLayout = NewKeyboardLayout;
        return EFI_SUCCESS;
    }
    
    // Load the current Keyboard layout before changing the NewLayout
    for(Index = 0; Index < gTotalNumberofKeyboardLayouts; Index++) {
       if(CompareGuid(&gKeyboardLayout->Guid, &(gKeyboardLayoutGuidBuffer[Index])) ) {
            *OldKeyboardLayout = Index;
            break;
        }
    }
    
    // Need to set the new Keyboard layout
    // Set the new Keyboard layout using GUID.
    Status = gHiiDatabase->SetKeyboardLayout(gHiiDatabase,\
                            &gKeyboardLayoutGuidBuffer[NewKeyboardLayout]);
    
    LEM_DEBUG((DEBUG_VERBOSE,"\n LenovoSetKeyboardLayout Status:%r",Status));
    
    return Status;
}

/**
    Update PostFlag LnvKbdLayoutSupported
    
    @param EFI_EVENT        Event
    @param VOID             *Context
    
    @retval
    
**/
VOID
UpdPostFlagLnvKbdLayoutSupported(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS              Status = EFI_SUCCESS;
    LEM_KEYBOARD_LAYOUT_PROTOCOL    *LenovoKeyboardLayoutProtocol = NULL;
    LEM_POST_FLAG_PROTOCOL  *PostFlagProtocol = NULL;
//# 0 - not support
//# 1 - support
//# default(0xFF) - not define
    UINT8                   LnvKbdLayoutSupported = 0;
    UINT16                  NewKeyboardLayout = 0, OldKeyboardLayout = 0;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"  UpdPostFlagLnvKbdLayoutSupported start \n"));
    
    if(Event) gBS->CloseEvent(Event);
    
    Status = gBS->LocateProtocol(&gLenovoKeyboardLayoutProtocolGuid, NULL, &LenovoKeyboardLayoutProtocol);
    if(EFI_ERROR(Status)) return;
    
    Status = gBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) return;
    
    if(LenovoKeyboardLayoutProtocol->LenovoKeyboardLayoutSupported(LenovoKeyboardLayoutProtocol))
        LnvKbdLayoutSupported = 1;
    
    LEM_DEBUG((DEBUG_VERBOSE,"  LnvKbdLayoutSupported %x \n",LnvKbdLayoutSupported));
    POST_FLAG_WRITE_MARCO(PostFlagProtocol, LnvKbdLayoutSupported, sizeof(UINT8), &LnvKbdLayoutSupported);
    
    return;
}

/**
    Installs gLenovoKeyboardLayoutProtocolGuid protocol

        
    @param ImageHandle 
    @param SystemTable 

    @retval 
        EFI_STATUS

    @note  
  Here is the control flow of this function:
  1. Installs gLenovoKeyboardLayoutProtocolGuid
  2. Return EFI_SUCCESS if protocol installed successfully.

**/
EFI_STATUS
EFIAPI
LEMKeyboardLayoutProtocolEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status = EFI_SUCCESS;
    LEM_KEYBOARD_LAYOUT_PROTOCOL    *LenovoKeyboardLayoutProtocol = NULL;
    EFI_HANDLE                      Handle = NULL;
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT
    SETUP_DATA                      SetupData;
    EFI_GUID                        SetupGuid  = SETUP_GUID;
    UINTN                           VariableSize = sizeof(SETUP_DATA);
#endif
    EFI_EVENT                       gEvent = NULL;
    
    
    LEM_DEBUG((DEBUG_VERBOSE,"[LEM] LEMKeyboardLayoutProtocolEntry \n"));
    
    if(gHiiDatabase == NULL) {
        Status = gBS->LocateProtocol(&gEfiHiiDatabaseProtocolGuid, \
                                    NULL, \
                                    (VOID**)&gHiiDatabase);
        if (EFI_ERROR(Status)) {
            return Status;
        }
    }
    
    Status = gBS->AllocatePool(EfiBootServicesData, \
                    sizeof(LEM_KEYBOARD_LAYOUT_PROTOCOL),
                    (VOID**)&LenovoKeyboardLayoutProtocol);
    if(EFI_ERROR(Status)) {
        return Status;
    }
    LenovoKeyboardLayoutProtocol->LenovoKeyboardLayoutSupported = LenovoKeyboardLayoutSupported;
    LenovoKeyboardLayoutProtocol->LenovoGetKeyboardLayoutLang = LenovoGetCurrentKeyboardLayoutLang;
    LenovoKeyboardLayoutProtocol->LenovoGetSetupKeyboardLayout = LenovoGetSetupKeyboardLayout;
    LenovoKeyboardLayoutProtocol->LenovoSetKeyboardLayout = LenovoSetKeyboardLayout;
    
    // Install protocol
    Status = gBS->InstallProtocolInterface (
                        &Handle,
                        &gLenovoKeyboardLayoutProtocolGuid, 
                        EFI_NATIVE_INTERFACE,
                        LenovoKeyboardLayoutProtocol
                        );
    LEM_DEBUG((DEBUG_VERBOSE,"  Install gLenovoKeyboardLayoutProtocolGuid %r \n ",Status));
    
#if defined KeyboardLayouts_SUPPORT && KeyboardLayouts_SUPPORT
    // Get the latest setup data SetStrongPassword & SetupDataMinPasswordLength values
    Status = gRT->GetVariable( L"Setup",
                      &SetupGuid,
                      NULL,
                      &VariableSize,
                      &SetupData );
    ASSERT_EFI_ERROR(Status);
    if(!EFI_ERROR(Status)) {
        // Load the Setup Keyboard selection globally
        gSetupKeyboardSelected =  SetupData.KeyboardSelection;
    }
#endif
    
    Status = gBS->CreateEventEx(
                      EVT_NOTIFY_SIGNAL, 
                      TPL_CALLBACK, 
                      UpdPostFlagLnvKbdLayoutSupported,
                      NULL, 
                      &gEfiEndOfDxeEventGroupGuid,
                      &gEvent);
    LEM_DEBUG((DEBUG_VERBOSE,"  CreateEventEx gEfiEndOfDxeEventGroupGuid %r \n ",Status));
    if(EFI_ERROR(Status))
    {
        UpdPostFlagLnvKbdLayoutSupported(NULL, NULL);
    }
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2019  Lenovo Group                  **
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
//**  (C)Copyright 1985-2019, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
