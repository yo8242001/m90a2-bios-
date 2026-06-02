//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2014, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:		ESAHookanchor.h
//
// Description:	ESA hook functions
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _ESAHOOKANCHOR_H_
#define	_ESAHOOKANCHOR_H_

//ESA_HOOK_T1
void CreateNodeAttributesHookHook(void* GUIAttributeList, void* AttribTable);
//ESA_HOOK_T2
void CreateControlByTypeHookHook(void *CtrlNode, void *Parent, void** GUICtrl);
//ESA_HOOK_T3
void GetValueHookHook (void* ControlHandle,  void** Value, UINT32* ByteLength );
//ESA_HOOK_T4
void GetDataSrcHookHook (void* ControlHandle, void** DataSrcStruct);
//ESA_HOOK_T5
void GetStateHookHook (void* ControlHandle, UINT8* State);
//ESA_HOOK_T6
void GetFocusableHookHook(void* ControlHandle, BOOLEAN* Focusable);
//ESA_HOOK_T7
EFI_STATUS ControlCallbackHandlerHookHook (void* ControlHandle, void* Action, void* Value);
EFI_STATUS MsgBoxOkCallbackHook(VOID *ControlHandle);
EFI_STATUS MsgBoxCancelCallbackHook(VOID *ControlHandle);
EFI_STATUS MsgBoxEscCallbackHook(VOID *ControlHandle);
//ESA_HOOK
void ShowSetupStartingPageHook();
//ESA_HOOK
void InitNodesAndViewsHook();
//ESA_HOOK
void FreePageTreeNodesHook();
//ESA_HOOK
void ESADriverEntryHookHook();
VOID LastESAHook(VOID);


typedef void (ESA_HOOK) (VOID);
typedef void (ESA_HOOK_T1) (void* GUIAttributeList, void* AttribTable);
typedef void (ESA_HOOK_T2) (void* CtrlNode, void *Parent, void** GUICtrl);
typedef void (ESA_HOOK_T3) (void* ControlHandle,  void** Value, UINT32* ByteLength );
typedef void (ESA_HOOK_T4) (void* ControlHandle, void** DataSrcStruct);
typedef void (ESA_HOOK_T5) (void* ControlHandle, UINT8* State);
typedef void (ESA_HOOK_T6) (void* ControlHandle, BOOLEAN* Focusable);
typedef EFI_STATUS (ESA_HOOK_T7) (void* ControlHandle, void* Action, void* Value);
typedef EFI_STATUS (ESA_HOOK_T8) (void* ControlHandle);
typedef EFI_STATUS (ESA_HOOK_T9) (void* ControlHandle);
typedef EFI_STATUS (ESA_HOOK_T10) (void* ControlHandle);

//extern ESA_HOOK * ESA_HookList [];
extern ESA_HOOK * ESA_HookList [];
extern UINTN gESAHookBase;

#define ESAHOOKID0		(gESAHookBase)
#define ESAHOOKID1		(gESAHookBase+1)
#define ESAHOOKID2		(gESAHookBase+2)
#define ESAHOOKID3		(gESAHookBase+3)
#define ESAHOOKID4		(gESAHookBase+4)
#define ESAHOOKID5		(gESAHookBase+5)
#define ESAHOOKID6		(gESAHookBase+6)
#define ESAHOOKID7		(gESAHookBase+7)
#define ESAHOOKID8		(gESAHookBase+8)
#define ESAHOOKID9		(gESAHookBase+9)
#define ESAHOOKID10		(gESAHookBase+10)
#define ESAHOOKID11		(gESAHookBase+11)
#define ESAHOOKID12		(gESAHookBase+12)
#define ESAHOOKID13		(gESAHookBase+13)
#define ESAHOOKID14     (gESAHookBase+14)
#endif /* _ESAHOOKANCHOR_H_ */

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**         (C)Copyright 2014, American Megatrends, Inc.             **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093       **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
