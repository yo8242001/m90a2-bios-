//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, 	             **//
//**					Georgia 30093  					         **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		ESACustom.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __ESACUSTOM_H__
#define __ESACUSTOM_H__



#if defined(__cplusplus)
extern "C"
{
#endif

//[EIP552424] Lenovo request of performance mode change:
//Extreme Performance -> Performance Mode
//Intelligent Cooling -> Balance Mode
//Battery Saving -> Quiet Mode
//Full speed -> Full speed
#define GAMING_PERORMANCE_MODE_PERFORMANCE      1
#define GAMING_PERORMANCE_MODE_BALANCE          2
#define GAMING_PERORMANCE_MODE_QUIET            3
#define GAMING_PERORMANCE_MODE_FULLSPEED        4

#define GAMING_BOOTDEVICE_PRIMARY       0x90
#define GAMING_BOOTDEVICE_MANUFACTURE   0x91

//Max Keyboard Layouts
#ifdef MAX_KEYBOARD_LAYOUTS
#define ESACUSTOM_MAX_KEYBOARD_LAYOUTS MAX_KEYBOARD_LAYOUTS
#else
#define ESACUSTOM_MAX_KEYBOARD_LAYOUTS 20
#endif

typedef struct _THREEBLOCKS_STRINGINFO {
    CHAR16 *Block1String;
    CHAR16 *Block2String;
    CHAR16 *Block3String;
}THREEBLOCKS_STRINGINFO;

#pragma pack(1)

typedef struct _CUSTOM_ORDERED_LIST_ITEM
{
    UINT16 iIndex;                  //original index in the BOOT_ORDER_ITEM
    UINT16 Token;   //String 
    UINT16 PrimaryOptionIndex;      // initial order of the primary options - all options and suboptions should have this set
    UINT16 GroupCount;              // how many items in the group -> 0 for stand alones
    UINT16 SecondaryOptionIndex;    // indexes for suboptions ( 0 for root item, non 0 for the rest;
    UINT8 ControlStatus;            // Normal:0, Excluded:1, Hidden: 2
    BOOLEAN bNotAdjustable;         // TYPE_DEVICE_ITEM item will be unadjustable
}CUSTOM_ORDERED_LIST_ITEM;

typedef struct _DS_CUSTOM_ORDERED_LIST
{
    UINT32 NumOptions;
    UINT8 Status;
    CUSTOM_ORDERED_LIST_ITEM* Options;
    CHAR16 *Title;
}DS_CUSTOM_ORDERED_LIST;

typedef struct _CUSTOM_GAMING_ORDERED_LIST_ITEM
{
    UINT16 iIndex;                  //original index in the BOOT_ORDER_ITEM
    UINT16 Token;   //String 
    UINT16 PrimaryOptionIndex;      // initial order of the primary options - all options and suboptions should have this set
    UINT16 GroupCount;              // how many items in the group -> 0 for stand alones
    UINT16 SecondaryOptionIndex;    // indexes for suboptions ( 0 for root item, non 0 for the rest;
    UINT8 ControlStatus;            // Normal:0, Excluded:1, Hidden: 2
    BOOLEAN bPrimaryNotAdjustable;         // TYPE_DEVICE_ITEM item will be unadjustable
    BOOLEAN bSecondaryNotAdjustable;         // TYPE_DEVICE_ITEM item will be unadjustable
}CUSTOM_GAMING_ORDERED_LIST_ITEM;

typedef struct _DS_CUSTOM_GAMING_ORDERED_LIST
{
    UINTN NumOptions;
    UINT8 Status;
    CUSTOM_GAMING_ORDERED_LIST_ITEM* Options;
    BOOLEAN Flag;
}DS_CUSTOM_GAMING_ORDERED_LIST;

#pragma pack()

// Custom hook implementation/placeholders
void CustomCreateNodeAttributes(void* GUIAttributeList, void* AttributeTable);
void CustomCreateControl(void *CtrlInfoNode, void *ParentCtrl, void** GUICtrl);
void CustomGetValue (void* ControlHandle,  void** Value, UINT32* ByteLength );
void CustomGetDataSrc (void* ControlHandle, void** DataSrcStruct);
void CustomGetState (void* ControlHandle, UINT8* State);
void CustomGetFocusable(void* ControlHandle, BOOLEAN* Focusable);
EFI_STATUS CustomControlCallbackHandler (void* ControlHandle, void* Action, void* Value);
#if OemExBootOrder_SUPPORT | ExBootSequence_SUPPORT
VOID EsaOemExBootOrderSavedConfigChanges(VOID);
VOID EsaOemExBootOrderLoadedConfigDefaults(VOID);
VOID EsaOemExBootOrderLoadPreviousValue(VOID);
VOID EsaOemExBootOrderLoadedConfigDefaultsForGaming(UINTN Type);
#endif

#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif //__ESACUSTOM_H__
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2018, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, 	             **//
//**					Georgia 30093  					         **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

