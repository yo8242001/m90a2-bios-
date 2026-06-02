
#ifdef SETUP_DATA_DEFINITION
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)>>++
//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module >>--
//UINT8   HttpsSupport;
//UINT8   HttpsBoot;
//UINT8   LenovoCloudService;
//UINT8   WinDVIBoot;
//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module <<--

//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module >>++
UINT8   HttpsBoot;
UINT8   CustomHttpsBoot;
UINT8   CLOUD_BOOT_SUPPORT;
UINT8   WinVdiHttpsBoot;
UINT8   FwCloudUpdate;
//EIP573593 [USI][Lenovo-AIO][M90a-2][Internal] Integrate CloudBootMenu module <<++
UINT16  TlsAuthConfig;
UINT8   IpvProtocol;
CHAR16  BootUrl[37];
UINT16  HttpsBootOption;
UINT16  AutoConnection;
//EIP570574 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 03(End)<<++
// Use CRB Value, UINT8   NetworkPxeOprom ;
// Use CRB Value, UINT8   NetworkPxeIpv4 ;
// Use CRB Value, UINT8   NetworkPxeIpv6 ;
UINT8   WifiDetected ; //EIP570233	[USI][Lenovo-AIO][M90a-2][Internal] WMI draft - ListALL function++
//EIP427972 & EIP427900 Modify Setup menu Device & Advanced page >>+
//EIP575215 >>>
//UINT8   NetworkWirelessLan ; // Replace OEM Value with CRB Value 
//EIP567545 Devices Page Setup Layout >> ++
//UINT8   WirelessLanPxeBoot;
//EIP575215 <<<
UINT8   WirelessAutoDisconnection;
//EIP567545 Devices Page Setup Layout << ++
#endif


#ifndef __OEM_SETUP_DEVICES_NETWORK_H__
#define __OEM_SETUP_DEVICES_NETWORK_H__

#define VALUE_NETWORK_ONBOARD_CONTROLLER_OFF  0
#define VALUE_NETWORK_ONBOARD_CONTROLLER_ON   1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        NetworkOnboardControllerOff  = VALUE_NETWORK_ONBOARD_CONTROLLER_OFF,
        NetworkOnboardControllerOn   = VALUE_NETWORK_ONBOARD_CONTROLLER_ON
} NETWORK_ONBOARD_CONTROLLER_SWITCH ;
#endif

#define VALUE_NETWORK_PXE_OPTION_ROM_OFF  1
#define VALUE_NETWORK_PXE_OPTION_ROM_ON   2
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        NetworkPxeOptionRomOff  = VALUE_NETWORK_PXE_OPTION_ROM_OFF,
        NetworkPxeOptionRomOn   = VALUE_NETWORK_PXE_OPTION_ROM_ON
} NETWORK_PXE_OPTION_ROM_SWITCH ;
#endif

#define VALUE_NETWORK_PXE_IPV4_OFF  0
#define VALUE_NETWORK_PXE_IPV4_ON   1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        NetworkPxeIpv4Off  = VALUE_NETWORK_PXE_IPV4_OFF,
        NetworkPxeIpv4On   = VALUE_NETWORK_PXE_IPV4_ON
} NETWORK_PXE_IPV4_SWITCH ;
#endif

#define VALUE_NETWORK_PXE_IPV6_OFF  0
#define VALUE_NETWORK_PXE_IPV6_ON   1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        NetworkPxeIpv6Off  = VALUE_NETWORK_PXE_IPV6_OFF,
        NetworkPxeIpv6On   = VALUE_NETWORK_PXE_IPV6_ON
} NETWORK_PXE_IPV6_SWITCH ;
#endif

#define VALUE_NETWORK_WIRELESS_LAN_OFF  0
#define VALUE_NETWORK_WIRELESS_LAN_ON   1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        NetworkWirelessLanOff  = VALUE_NETWORK_WIRELESS_LAN_OFF,
        NetworkWirelessLanOn   = VALUE_NETWORK_WIRELESS_LAN_ON
} NETWORK_WIRELESS_LAN_SWITCH ;
#endif

#endif
