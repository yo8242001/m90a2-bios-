#line 1 "c:\\m90a2_2fa\\AmiCompatibilityPkg\\Smbios\\SmbiosBoard\\SmbiosStaticData\\SmbiosStaticData.asm16"
#line 1 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\AmiCompatibilityPkg\\Smbios\\SmbiosBoard\\SmbiosStaticData\\SmbiosStaticData\\DEBUG\\AutoGen.h"















#line 1 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"





















#line 1 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"




















#pragma pack()
#line 23 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"













#line 37 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"


























#line 64 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"












#pragma warning ( disable : 4214 )




#pragma warning ( disable : 4100 )





#pragma warning ( disable : 4057 )




#pragma warning ( disable : 4127 )




#pragma warning ( disable : 4505 )




#pragma warning ( disable : 4206 )











#pragma warning ( disable : 4701 )





#pragma warning ( disable : 4703 )

#line 123 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"

#line 125 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"



  
  
  

  
  
  
  typedef unsigned __int64    UINT64;
  
  
  
  typedef __int64             INT64;
  
  
  
  typedef unsigned __int32    UINT32;
  
  
  
  typedef __int32             INT32;
  
  
  
  typedef unsigned short      UINT16;
  
  
  
  
  typedef unsigned short      CHAR16;
  
  
  
  typedef short               INT16;
  
  
  
  
  typedef unsigned char       BOOLEAN;
  
  
  
  typedef unsigned char       UINT8;
  
  
  
  typedef char                CHAR8;
  
  
  
  typedef signed char         INT8;















































#line 226 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"





typedef UINT64  UINTN;




typedef INT64   INTN;

























































  
  
  
  
















#line 315 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"







#line 323 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"















#line 339 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"

#line 341 "c:\\m90a2_2fa\\MdePkg\\Include\\X64\\ProcessorBind.h"

#line 23 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"





#pragma warning ( disable : 4200 )
#line 30 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"













#line 44 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
  
  
  
  
  
  
#line 51 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






  













#line 72 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"

  
    
    
    
    
    
  #line 80 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 81 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"







  






#line 96 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
    
    
    
    
    
    
  






#line 110 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 111 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






  









  
    
    
    
    
    
  #line 134 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 135 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"








  









  
    
    
    
    
    
  #line 160 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 161 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






  





#line 174 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
    
    
    
    
    
  #line 180 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
#line 181 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"
























  
#line 207 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"








  
#line 217 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"





typedef struct {
  UINT32  Data1;
  UINT16  Data2;
  UINT16  Data3;
  UINT8   Data4[8];
} GUID;




typedef struct {
  UINT8 Addr[4];
} IPv4_ADDRESS;




typedef struct {
  UINT8 Addr[16];
} IPv6_ADDRESS;




typedef UINT64 PHYSICAL_ADDRESS;




typedef struct _LIST_ENTRY LIST_ENTRY;




struct _LIST_ENTRY {
  LIST_ENTRY  *ForwardLink;
  LIST_ENTRY  *BackLink;
};
































































































































































































































































































































































#line 613 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"











#line 625 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"












































#line 670 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"




typedef CHAR8 *VA_LIST;






























































#line 738 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"




typedef UINTN  *BASE_LIST;











































#line 787 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"



#line 791 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"












  


#line 807 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"






static_assert (sizeof (BOOLEAN) == 1, "sizeof (BOOLEAN) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT8)    == 1, "sizeof (INT8) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT8)   == 1, "sizeof (UINT8) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT16)   == 2, "sizeof (INT16) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT16)  == 2, "sizeof (UINT16) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT32)   == 4, "sizeof (INT32) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT32)  == 4, "sizeof (UINT32) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (INT64)   == 8, "sizeof (INT64) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (UINT64)  == 8, "sizeof (UINT64) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (CHAR8)   == 1, "sizeof (CHAR8) does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (CHAR16)  == 2, "sizeof (CHAR16) does not meet UEFI Specification Data Type requirements");








typedef enum {
  __VerifyUint8EnumValue = 0xff
} __VERIFY_UINT8_ENUM_SIZE;

typedef enum {
  __VerifyUint16EnumValue = 0xffff
} __VERIFY_UINT16_ENUM_SIZE;

typedef enum {
  __VerifyUint32EnumValue = 0xffffffff
} __VERIFY_UINT32_ENUM_SIZE;

static_assert (sizeof (__VERIFY_UINT8_ENUM_SIZE) == 4, "Size of enum does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (__VERIFY_UINT16_ENUM_SIZE) == 4, "Size of enum does not meet UEFI Specification Data Type requirements");
static_assert (sizeof (__VERIFY_UINT32_ENUM_SIZE) == 4, "Size of enum does not meet UEFI Specification Data Type requirements");

















































































































typedef UINTN RETURN_STATUS;















































































































































































































































































































  void * _ReturnAddress(void);
  #pragma intrinsic(_ReturnAddress)
  











  
























#line 1304 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"














#line 1319 "c:\\m90a2_2fa\\MdePkg\\Include\\Base.h"


#line 17 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\AmiCompatibilityPkg\\Smbios\\SmbiosBoard\\SmbiosStaticData\\SmbiosStaticData\\DEBUG\\AutoGen.h"

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;





extern UINT64 _gPcd_SkuId_Array[];






#line 33 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\AmiCompatibilityPkg\\Smbios\\SmbiosBoard\\SmbiosStaticData\\SmbiosStaticData\\DEBUG\\AutoGen.h"
#line 1 "c:\\m90a2_2fa\\AmiCompatibilityPkg\\Smbios\\SmbiosBoard\\SmbiosStaticData\\SmbiosStaticData.asm16"
;
;
;
;
;
;
;


;****************************************************************************
; $Header: /Alaska/BIN/Modules/SMBIOS/SmbiosStaticData/SmbiosStaticData.asm 10    3/26/12 12:02p Davidd $
;
; $Revision: 10 $
;
; $Date: 3/26/12 12:02p $
;****************************************************************************

;----------------------------------------------------------------------------

        INCLUDE Token.equ
        INCLUDE SmbHdr.equ
        INCLUDE SmbMacro.aid
        INCLUDE SmbStruc.def
        INCLUDE Smb.equ
        INCLUDE SmbData.mac
        INCLUDE SmbDesc.def

;----------------------------------------------------------------------------

SMBIOS_DSEG SEGMENT BYTE    PUBLIC  'DATA'
        ASSUME  cs: SMBIOS_DSEG
.586p

;----------------------------------------------------------------------------

;----------------------------------------------------------------------------
        PUBLIC  _SMBDATA_STARTS
_smbdata_starts         LABEL   BYTE    ; Marks start of module
;----------------------------------------------------------------------------

;----------------------------------------------------------------------------
;   SMBIOS DATA STRUCTURES
;----------------------------------------------------------------------------

;SMBDataModuleHeaderSTRUC   {'_AMIDMI_',0203h,0101h,00h,offset smbios_structures_end,00h}

;----------------------------------------------------------------------------
        PUBLIC  smbios_structures_start
smbios_structures_start LABEL   BYTE

        handle = -1
IF MKF_TYPE0_STRUCTURE
        handle = CreateBiosInfo(handle)
ENDIF
IF MKF_TYPE1_STRUCTURE
        handle = CreateSysInfo(handle)
ENDIF
IF MKF_TYPE2_STRUCTURE
        handle = CreateBaseBoardInfo(handle)
ENDIF
IF MKF_TYPE3_STRUCTURE
        handle = CreateSysChassisInfo(handle)
ENDIF
IF MKF_TYPE4_STRUCTURE
        handle = CreateProcessorInfo(handle)
ENDIF
IF MKF_TYPE5_STRUCTURE
        handle = CreateMemCtrlInfo(handle, handle+1)
ENDIF
IF MKF_TYPE6_STRUCTURE
        handle = CreateMemModuleInfo(handle)
ENDIF
IF MKF_TYPE7_STRUCTURE
        handle = CreateExternalCacheInfo(handle)
ENDIF
IF MKF_TYPE8_STRUCTURE
        handle = CreatePortConnectorInfo(handle)
ENDIF
IF MKF_TYPE9_STRUCTURE
        handle = CreateSystemSlotInfo(handle)
ENDIF
IF MKF_TYPE10_STRUCTURE
        handle = CreateOnboardDeviceInfo(handle)
ENDIF
IF MKF_TYPE11_STRUCTURE
        handle = CreateOemStringInfo(handle)
ENDIF
IF MKF_TYPE12_STRUCTURE
        handle = CreateSystemConfigOptionInfo(handle)
ENDIF
IF MKF_TYPE15_STRUCTURE
        handle = CreateEventLogInfo(handle)
ENDIF
IF MKF_TYPE16_STRUCTURE
        handle = CreateMemoryInfo(handle)
ENDIF
IF MKF_FLASH_MEMORY_ARRAY_INFO
        handle = CreateFlashMemoryInfo(handle)
ENDIF
IF MKF_TYPE21_STRUCTURE
        handle = CreateBuiltinPointingDeviceInfo(handle)
ENDIF
IF MKF_TYPE22_STRUCTURE
        handle = CreatePortableBatteryInfo(handle)
ENDIF
IF MKF_TYPE23_STRUCTURE
        handle = CreateSystemResetInfo(handle)
ENDIF
IF MKF_TYPE24_STRUCTURE
        handle = CreateHardwareSecurityInfo(handle)
ENDIF
IF MKF_TYPE25_STRUCTURE
        handle = CreateSystemPowerControlsInfo(handle)
ENDIF
IF MKF_TYPE30_STRUCTURE
        handle = CreateOutofBandRemoteAccessInfo(handle)
ENDIF
IF MKF_TYPE31_STRUCTURE
        handle = CreateBootIntegrityServicesInfo(handle)
ENDIF
IF MKF_TYPE32_STRUCTURE
        handle = CreateSystemBootInfo(handle)
ENDIF
IF MKF_TYPE33_STRUCTURE
        handle = CreateSixtyFourBitMemoryErrorInfo(handle)
ENDIF
IF MKF_TYPE34_STRUCTURE
        handle = CreateManagementDeviceInfo(handle)
ENDIF
IF MKF_TYPE37_STRUCTURE
        handle = CreateMemoryChannelInfo(handle)
ENDIF
IF MKF_TYPE39_STRUCTURE
        handle = CreateSystemPowerSupplyInfo(handle)
ENDIF
IF MKF_TYPE40_STRUCTURE
        handle = CreateAdditionalInformation(handle)
ENDIF
IF MKF_TYPE41_STRUCTURE
        handle = CreateOnboardDevicesExtendedInfo(handle)
ENDIF
IF MKF_TYPE241_STRUCTURE
        handle = CreateOEMMemoryMappedGpnvInfo(handle)
ENDIF
IF MKF_TYPE240_STRUCTURE
        handle = CreateOEMIOMappedGpnvInfo(handle)
ENDIF
IF MKF_TYPE38_STRUCTURE
        handle = CreateIPMIDeviceInfo(handle)
ENDIF
IF MKF_TYPE44_STRUCTURE
        handle = CreateProcessorAdditionalInfo(handle)
ENDIF
IF MKF_TYPE129_STRUCTURE
        handle = CreateIntelASFTable(handle)
ENDIF
        handle = CreateEndOfTable(handle)

        db      MKF_EXTRA_RESERVED_BYTES dup (0FFh)          ; Extra Space

SMBIOS_DSEG    ENDS                 ; End of Segment
END                                 ; End of File

;----------------------------------------------------------------------------
