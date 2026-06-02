#line 1 "c:\\m90a2_2fa\\AmiNetworkPkg\\UefiNetworkStack\\Common\\HttpBootDxe\\HttpBootConfigVfr.vfr"
#line 1 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\Build\\HttpBootDxe\\DEBUG\\HttpBootDxeStrDefs.h"

































extern unsigned char HttpBootDxeStrings[];











































































#line 111 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\Build\\HttpBootDxe\\DEBUG\\HttpBootDxeStrDefs.h"

#line 113 "c:\\m90a2_2fa\\Build\\RocketLake\\RELEASE_VS2015\\X64\\Build\\HttpBootDxe\\DEBUG\\HttpBootDxeStrDefs.h"
#line 1 "c:\\m90a2_2fa\\AmiNetworkPkg\\UefiNetworkStack\\Common\\HttpBootDxe\\HttpBootConfigVfr.vfr"









#line 1 "c:\\m90a2_2fa\\aminetworkpkg\\uefinetworkstack\\common\\httpbootdxe\\HttpBootConfigNVDataStruc.h"











#line 1 "c:\\m90a2_2fa\\AmiNetworkPkg\\Include\\Guid/HttpBootConfigHii.h"






















extern EFI_GUID { 0x4d20583a, 0x7765, 0x4e7a, { 0x8a, 0x67, 0xdc, 0xde, 0x74, 0xee, 0x3e, 0xc5 }};

#line 26 "c:\\m90a2_2fa\\AmiNetworkPkg\\Include\\Guid/HttpBootConfigHii.h"
#line 13 "c:\\m90a2_2fa\\aminetworkpkg\\uefinetworkstack\\common\\httpbootdxe\\HttpBootConfigNVDataStruc.h"



























#pragma pack(1)
typedef struct _HTTP_BOOT_CONFIG_IFR_NVDATA {
  UINT8     IpVersion;
  UINT8     Padding;
  CHAR16    Description[75];
  CHAR16    Uri[255];
} HTTP_BOOT_CONFIG_IFR_NVDATA;
#pragma pack()


#line 51 "c:\\m90a2_2fa\\aminetworkpkg\\uefinetworkstack\\common\\httpbootdxe\\HttpBootConfigNVDataStruc.h"
#line 11 "c:\\m90a2_2fa\\AmiNetworkPkg\\UefiNetworkStack\\Common\\HttpBootDxe\\HttpBootConfigVfr.vfr"



#line 15 "c:\\m90a2_2fa\\AmiNetworkPkg\\UefiNetworkStack\\Common\\HttpBootDxe\\HttpBootConfigVfr.vfr"


#line 18 "c:\\m90a2_2fa\\AmiNetworkPkg\\UefiNetworkStack\\Common\\HttpBootDxe\\HttpBootConfigVfr.vfr"


formset
  guid   = { 0x4d20583a, 0x7765, 0x4e7a, { 0x8a, 0x67, 0xdc, 0xde, 0x74, 0xee, 0x3e, 0xc5 } },
  title  = STRING_TOKEN(0x000D), 
  help   = STRING_TOKEN(0x0004),

  varstore HTTP_BOOT_CONFIG_IFR_NVDATA,
    name = HTTP_BOOT_CONFIG_IFR_NVDATA,
    guid = { 0x4d20583a, 0x7765, 0x4e7a, { 0x8a, 0x67, 0xdc, 0xde, 0x74, 0xee, 0x3e, 0xc5 } };

  form formid = 1,
    title  = STRING_TOKEN(0x000D); 

    string  varid   = HTTP_BOOT_CONFIG_IFR_NVDATA.Description,
            prompt  = STRING_TOKEN(0x000B),

            help    = STRING_TOKEN(0x000C), 

            flags   = INTERACTIVE,
            key     = 0x102,

            minsize = 6,
            maxsize = 75,
    endstring;

    oneof varid  = HTTP_BOOT_CONFIG_IFR_NVDATA.IpVersion,
          prompt = STRING_TOKEN(0x0005),
          help   = STRING_TOKEN(0x0006),
          option text = STRING_TOKEN(0x0007),   value = 0,   flags = DEFAULT;
          option text = STRING_TOKEN(0x0008),   value = 1,   flags = 0;
    endoneof;

    string  varid   = HTTP_BOOT_CONFIG_IFR_NVDATA.Uri,
            prompt  = STRING_TOKEN(0x0009),
            help    = STRING_TOKEN(0x000A),
            flags   = INTERACTIVE,
            key     = 0x101,
            minsize = 0,
            maxsize = 255,
    endstring;








    subtitle text = STRING_TOKEN(0x000E);

    goto formsetguid = { 0x7B59104A, 0xC00D, 0x4158, 0x87, 0xFF, 0xF0, 0x4D, 0x63, 0x96, 0xA9, 0x15 },\
        formid = 0x2001, question = 0,\
        prompt = STRING_TOKEN(0x000F),
        help = STRING_TOKEN(0x0010);

  endform;

endformset;
