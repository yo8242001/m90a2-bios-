
#ifdef SETUP_DATA_DEFINITION
UINT8   UsbSupport ; // Step2. Have ported function, wait for verifying
// UINT8   UsbLegacySupport ; // Replace OEM Value with CRB Value
// Use Lenovo Value , UINT8   UsbEnumeDelay ;
UINT8   UsbFrontPort ; // USB front ports on/off switch, if off, all USB front ports disable
                       // Step2. Have ported function, wait for verifying
 //EIP570573 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 02 >>++
UINT8   UsbSidePort ; // USB side ports on/off switch, if off, all USB side ports disable
                      // Step2. Have ported function, wait for verifying
 //EIP570573 [USI][Lenovo-AIO][M90a-2][Internal] Setup Layout porting review and function implement - Device Page 02 <<++
UINT8   UsbRearPort ; // Like USB front ports
                      // Step2. Have ported function, wait for verifying
UINT8   UsbPort[13] ; // Step1. Have ported function, wait for verifying
// UINT8   UsbCable ; // The value is replaced with UsbPort[6]
UINT8   CameraDetect; //EIP578983 [USI][Lenovo-AIO][M90a-2] BIOS Item "Integrated Camera" set Disabled and test fail ++
UINT8   IntegratedCamera; // Step2. Have ported function, wait for verifying
UINT8   CardReaderDetect; //EIP569649 [USI][Lenovo-AIO][M90a-2] CardReader item displays by actual connecting.++
UINT8   CardReader ; // Step2. Have ported function, wait for verifying
UINT8   BlueTooth ; // Step2. Have ported function, wait for verifying
UINT8   TouchScreen ; // Step2. Have ported function, wait for verifying
//EIP589340 [USI][Lenovo-AIO][M90a-2] BIOS Item "Express Card" need to be hidden >>--              
//UINT8   ExpressCard ; // Step2. Have ported function, wait for verifying
//UINT8   FrontButtonsCtrl ; // Step2. Have ported function, wait for verifying
//UINT8   SideButtonsCtrl ; // Step2. Have ported function, wait for verifying
//EIP589340 [USI][Lenovo-AIO][M90a-2] BIOS Item "Express Card" need to be hidden <<--              
UINT8   CameraFwUpdateSupport; //EIP593233 [Lenovo][USI] M90a-2/M838z-2_GPP_E7 default setting ~CAM_FW_WR_EN for V0.3 MB ++
//EIP492305 [USI][Lenovo-AIO][M90a] Fine tune USB2PP1 and USB2PP2 value >>++
UINT8   Usb2PP1PP2;
//USB2PP1
UINT8   OemPetxiset[16];
UINT8   OemTxiset[16];
UINT8   OemPehalfbit[16];
//USB2PP2
UINT8   OemPredeemp[16];
//EIP492305 [USI][Lenovo-AIO][M90a] Fine tune USB2PP1 and USB2PP2 value <<++
#endif

#ifndef __OEM_SETUP_DEVICES_USB_H__
#define __OEM_SETUP_DEVICES_USB_H__

#define VALUE_USB_LEGACY_SUPPORT_ON  0
#define VALUE_USB_LEGACY_SUPPORT_OFF 1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        UsbLegacySupportOff  = VALUE_USB_LEGACY_SUPPORT_OFF,
        UsbLegacySupportOn   = VALUE_USB_LEGACY_SUPPORT_ON
} USB_LEGACY_SUPPORT_SWITCH ;
#endif

#define VALUE_USB_DISABLED  0
#define VALUE_USB_ENABLED   1
#if !defined(VFRCOMPILE) && !defined(SETUP_DATA_DEFINITION)
typedef enum {
        UsbDisabled  = VALUE_USB_DISABLED,
        UsbEnabled   = VALUE_USB_ENABLED
} USB_SWITCH ;
#endif

#endif
