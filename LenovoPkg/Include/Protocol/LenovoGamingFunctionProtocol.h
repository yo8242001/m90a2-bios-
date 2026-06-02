//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//

#ifndef _LENOVO_GAMING_FUNCTION_H_
#define _LENOVO_GAMING_FUNCTION_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------ 
#pragma pack(push,1)

// {DF147568-6DF9-45fd-8036-8971DC5AF2B5}
//0xdf147568, 0x6df9, 0x45fd, 0x80, 0x36, 0x89, 0x71, 0xdc, 0x5a, 0xf2, 0xb5);
#define LENOVO_GAMING_FUNCTION_PROTOCOL_GUID    {0xdf147568, 0x6df9, 0x45fd, 0x80, 0x36, 0x89, 0x71, 0xdc, 0x5a, 0xf2, 0xb5}

#define LenovoGamingStrMaxSize 200

//**********************************************************************//
// Lenovo Smbios Protocol
//**********************************************************************//
typedef struct _LENOVO_GAMING_FUNCTION_PROTOCOL LENOVO_GAMING_FUNCTION_PROTOCOL;

/**
 Procedure:   GetBiosInfoCPUInfo/GetBiosInfoGPUInfo/GetBiosInfoBiosVersionInfo/GetBiosInfoSNInfo
    
 Description: Get the title string and value string of 4 BIOS info items to be displayed on CustomFrontPage.
          
 @param   CHAR16 **TitleStr   ---- For passing the address of title string. For example: CPU
 @param   CHAR16 **InfoStr   ---- For passing the address of info content string. For example: CLCN12WW.dgpu
    
          For example:    *TitleStr = HiiGetString(INVALID_HANDLE, STR_CUSTOMFRONTPAGE_BIOSINFO_GPU_TEXT);
                          *InfoStr = (CHAR16 *)L"CLCN12WW.dgpuGPU";
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or either one of strings can't be provided. 
                          EFI_SUCCESS if both strings are obtained successfully.
**/

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_BIOS_INFO_CPU_INFO)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_BIOS_INFO_GPU_INFO)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_BIOS_VERSION_INFO)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_BIOS_INFO_SN_INFO)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT CHAR16 **TitleStr,
    IN OUT CHAR16 **InfoStr
);


#define GAMING_PERORMANCE_MODE_PERFORMANCE  1
#define GAMING_PERORMANCE_MODE_BALANCE      2
#define GAMING_PERORMANCE_MODE_QUIET        3
#define GAMING_PERORMANCE_MODE_FULLSPEED    4

/**
 Procedure:   GetPerformanceMode

 Description: Get the value of current performance mode
          
 @param   UINT16 *Val   ---- For passing the address of performance mode value. Value range: 1 to 4 as the following defines:
                              #define GAMING_PERORMANCE_MODE_PERFORMANCE     1
                              #define GAMING_PERORMANCE_MODE_BALANCE         2
                              #define GAMING_PERORMANCE_MODE_QUIET           3
                              #define GAMING_PERORMANCE_MODE_FULLSPEED       4
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided. Val would keep as 0.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_PERFORMANCE_MODE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT8 *Val
);

/**
 Procedure:   SetPerformanceMode

 Description: Set the value of current performance mode .
              Add one to the current Performance Mode value each time this 
              function is called . 
              If 4 is the current mode value ,  1 will be the next value 
              once SetPerformanceMode is called.
              
              Value range: 1 to 4 as the following defines:
                           #define GAMING_PERORMANCE_MODE_PERFORMANCE     1
                           #define GAMING_PERORMANCE_MODE_BALANCE         2
                           #define GAMING_PERORMANCE_MODE_QUIET           3
                           #define GAMING_PERORMANCE_MODE_FULLSPEED       4
          
 @param   * This
    
 @return  EFI_STATUS    EFI_UNSUPPORTED  if failed or the value can't be provided. 
                        EFI_SUCCESS      if both strings are obtained successfully.
**/
typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_SET_PERFORMANCE_MODE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This
);

/**
 Procedure:   GetCPUValue/GetRAMValue/GetLEDValue
    
 Description: Get the value of 3 radio items CPU, RAM and LED.
          
 @param   UINT16 *Val   ---- For passing the value of the specified radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_CPU_VALUE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *Val
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_RAM_VALUE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *Val
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_LED_VALUE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *Val
);

/**
 Procedure:   GetCPUDataSrcStruct/GetRAMDataSrcStruct/GetLEDDataSrcStruct
    
 Description: Get the data for setting the radio items' data structure. What it needs is the option count and the
              text description of each option.
          
 @param   UINT16 *OptionCount ---- Option count. For example, 2:  *OptionCount = 2;
          UINT16 **OptionStrToken ---- The string token of each option's description. For example:
                                      UINT16 *OptionStr = (UINT16*)AllocateZeroPool(2 *sizeof(UINT16));
                                      OptionStr[0] = STRING_TOKEN(STR_000);
                                      OptionStr[1] = STRING_TOKEN(STR_111);
                                      *OptionStrToken = OptionStr;
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_CPU_DATA_SRC_STRUCT)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *OptionCount,
    IN OUT UINT16 **OptionStrToken
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_RAM_DATA_SRC_STRUCT)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *OptionCount,
    IN OUT UINT16 **OptionStrToken
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_LED_DATA_SRC_STRUCT)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT16 *OptionCount,
    IN OUT UINT16 **OptionStrToken
);

/**
 Procedure:   SetCPUValue/SetRAMValue/SetLEDValue

 Description: Set the selection of 3 radio items CPU, RAM and LED chosen by user.
          
 @param   UINT16 Val   ---- For passing the value of the selected radio item. 
                              Value starts from 0. 
                              If radio item count is 2, value of each option would be 0 or 1. 
                              If radio item count is 5, option values would be 0 1 2 3 or 4.
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_SET_CPU_VALUE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN UINT16 Value
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_SET_RAM_VALUE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN UINT16 Value
);

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_SET_LED_VALUE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN UINT16 Value
);


#define GAMING_BOOTDEVICE_PRIMARY       0x90
#define GAMING_BOOTDEVICE_MANUFACTURE   0x91

/**
 Procedure:   Get Lenovo Boot Device Type
 
 @param   UINT8 *BootDeviceType
    
 @return  EFI_STATUS ---- EFI_UNSUPPORTED if failed or the value can't be provided.
                          EFI_SUCCESS if both strings are obtained successfully.
**/

typedef
EFI_STATUS
(EFIAPI *LENOVO_GAMING_GET_BOOT_DEVICE_TYPE)(
    IN LENOVO_GAMING_FUNCTION_PROTOCOL      *This,
    IN OUT UINT8 *BootDeviceType
);

#define LENOVO_GAMING_PROTOCOL_SIGNATURE   SIGNATURE_32 ('L', 'G', 'M', 'P')

typedef struct _LENOVO_GAMING_FUNCTION_PROTOCOL{
    UINT32                                  Signature;
    UINT8                                   GamingProduct;
    LENOVO_GAMING_GET_BIOS_INFO_CPU_INFO    GetBiosInfoCPUInfo;
    LENOVO_GAMING_GET_CPU_DATA_SRC_STRUCT   GetCPUDataSrcStruct;
    LENOVO_GAMING_GET_CPU_VALUE             GetCPUValue;
    LENOVO_GAMING_SET_CPU_VALUE             SetCPUValue;
    
    LENOVO_GAMING_GET_BIOS_INFO_GPU_INFO    GetBiosInfoGPUInfo;
    LENOVO_GAMING_GET_BIOS_VERSION_INFO     GetBiosInfoBiosVersionInfo;
    LENOVO_GAMING_GET_BIOS_INFO_SN_INFO     GetBiosInfoSNInfo;
    
    LENOVO_GAMING_GET_RAM_DATA_SRC_STRUCT   GetRAMDataSrcStruct;
    LENOVO_GAMING_GET_RAM_VALUE             GetRAMValue;
    LENOVO_GAMING_SET_RAM_VALUE             SetRAMValue;
    
    LENOVO_GAMING_GET_LED_DATA_SRC_STRUCT   GetLEDDataSrcStruct;
    LENOVO_GAMING_GET_LED_VALUE             GetLEDValue;
    LENOVO_GAMING_SET_LED_VALUE             SetLEDValue;
    
    LENOVO_GAMING_GET_PERFORMANCE_MODE      GetPerformanceMode;
    LENOVO_GAMING_SET_PERFORMANCE_MODE      SetPerformanceMode;
    LENOVO_GAMING_GET_BOOT_DEVICE_TYPE      GetBootDeviceType;
};

#pragma pack(pop)

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLenovoGamingFunctionProtocolGuid;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2017, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093         **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
