//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**  (C)Copyright 2019, american megatrends international llc   **//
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

#include <Uefi/UefiBaseType.h>

//<AMI_PHDR_START>
//--------------------------------------------------------------------
// Procedure:	GetXHCIMMIOBaseAddress
//
// Description:	get the XHCI MMIO Base address. if return EFI_ABORTED,  
//              will not use the MMIO address. if return EFI_SUCCESS,  
//				will use the MMIO address.
//
// Output:		MMIO Base Address
//
//--------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS GetXHCIMMIOBaseAddress(UINTN OUT *XHCIMMIOBaseAddress)
{	
	return EFI_ABORTED;
}


//<AMI_PHDR_START>
//--------------------------------------------------------------------
// Procedure:	NeedToSuspendDbg
//
// Description:	Tell the debugger to Suspend debugger function. target will
//              will boot normal, even if encounter debugger function. 
//				if return EFI_ABORTED, debugger will ignore the Context
//              if return EFI_SUCCESS, will respect the Context value.
//
// Output:		BOOLEAN	(1 = Need Suspend, 0 = No need Suspend)
//
//--------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS NeedToSuspendDbg(UINTN OUT *Context)
{
	return EFI_ABORTED;
}

//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**  (C)Copyright 2019, american megatrends international llc   **//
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
