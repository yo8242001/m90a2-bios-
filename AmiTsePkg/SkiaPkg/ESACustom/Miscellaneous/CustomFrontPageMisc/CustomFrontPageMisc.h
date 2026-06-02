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
// Name:		ESACustomMisc.h
//
// Description:	
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>
#ifndef __CUSTOMFRONTPAGEMISC_H__
#define __CUSTOMFRONTPAGEMISC_H__



#if defined(__cplusplus)
extern "C"
{
#endif

EFI_STATUS CustomFrontPage_GetBiosInfoByType(UINT8 Type, CHAR16 **TitleStr, CHAR16 **InfoStr);
EFI_STATUS CustomFrontPage_GetPerformanceMode(UINT8 *Mode);
EFI_STATUS CustomFrontPage_SetPerformanceMode(VOID);
UINT16 *CustomFrontPage_GetCPUValue(VOID);
UINT16 *CustomFrontPage_GetRAMValue(VOID);
UINT16 *CustomFrontPage_GetLEDValue(VOID);
VOID *CustomFrontPage_GetCPUDataSrcStruct(VOID);
VOID *CustomFrontPage_GetRAMDataSrcStruct(VOID);
VOID *CustomFrontPage_GetLEDDataSrcStruct(VOID);
EFI_STATUS CustomFrontPage_SetCPUValue(UINT16 Value);
EFI_STATUS CustomFrontPage_SetRAMValue(UINT16 Value);
EFI_STATUS CustomFrontPage_SetLEDValue(UINT16 Value);
EFI_STATUS CustomFrontPage_GetGamingBootDeviceType(UINT8 *Value);

#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif //__ESACUSTOMMISC_H__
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

