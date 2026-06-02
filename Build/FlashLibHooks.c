#include <Efi.h>
#include <Protocol/AmiAfuProtocol.h>

/**
 *	The prototype of the hook function of Flash library. These hooks can be added
 *	by SDL's e-Link. The hook will be triggered before and after flash operations,
 *	eg, EnableFlashIfc(), CleanFlashIfc(), FLASH_EraseBlock(), FLASH_WriteBlock(),
 *	FLASH_ReadBlock(), GetFlashInfo()
 *
 *	@param[in] Operation	Flash Operation Code (Software SMI Code)
 *	@param[in] Offset		Block address in ROM file
 *	@param[in] Size			Block size
 *	@param[in] Data			Data buffer
 *	@param[in] CallBack		Callback function
 *
 *	@return				The failure ID.
 */
typedef EFI_STATUS (*GdkFlashLibHook) (
	UINT32			Operation,
	UINT32			Offset,
	UINT32			Size,
	VOID			*Data,
	CallBackFn_T	CallBack);

// Flash Library Helper
extern EFI_STATUS Flash_PhysicalMemorySave(UINT32, VOID *);
extern EFI_STATUS Flash_PhysicalMemoryLoad(UINT32, VOID *);

// Before Enable Flash Interface
extern EFI_STATUS FlashLibHookNull (
	UINT32,
	UINT32,
	UINT32,
	VOID *,
	CallBackFn_T);

EFI_STATUS FlashLibBeforeOperation (
	UINT32			Operation,
	UINT32			Offset,
	UINT32			Size,
	VOID			*Data,
	CallBackFn_T	CallBack)
{
	UINT32	i;
	EFI_STATUS status = EFI_SUCCESS;
	GdkFlashLibHook hookList[] = {
						FlashLibHookNull
						};
	Flash_PhysicalMemorySave(Operation, (VOID *)Data);
	for (i = 0; i < sizeof(hookList) / sizeof(GdkFlashLibHook); i++) {
		status = hookList[i](Operation, Offset, Size, Data, CallBack);
		if (EFI_SUCCESS != status) break;
	}
	Flash_PhysicalMemoryLoad(Operation, (VOID *)Data);
	return status;
}

// After Enable Flash Interface
extern EFI_STATUS FlashLibHookNull (
	UINT32,
	UINT32,
	UINT32,
	VOID *,
	CallBackFn_T);

EFI_STATUS FlashLibAfterOperation (
	UINT32			Operation,
	UINT32			Offset,
	UINT32			Size,
	VOID			*Data,
	CallBackFn_T	CallBack)
{
	UINT32 i;
	EFI_STATUS status;
	GdkFlashLibHook hookList[] = {
						FlashLibHookNull
						};
	Flash_PhysicalMemorySave(Operation, (VOID *)Data);
	for (i = 0; i < sizeof(hookList) / sizeof(GdkFlashLibHook); i++) {
		status = hookList[i](Operation, Offset, Size, Data, CallBack);
		if (EFI_SUCCESS != status) break;
	}
	Flash_PhysicalMemoryLoad(Operation, (VOID *)Data);
	return status;
}
