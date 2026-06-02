
#ifndef __LEM_FASTBOOT_H__
#define __LEM_FASTBOOT_H__

#ifdef __cplusplus
extern "C" {
#endif

// {ED30E217-3A42-4bea-ADF5-32008C6CD8BF}
//DEFINE_GUID(<<name>>, 
//0xed30e217, 0x3a42, 0x4bea, 0xad, 0xf5, 0x32, 0x0, 0x8c, 0x6c, 0xd8, 0xbf);
#define LEM_FASTBOOT_BEFORE_TSEHANDSHAKE_GUID \
  { \
    0xed30e217, 0x3a42, 0x4bea, 0xad, 0xf5, 0x32, 0x0, 0x8c, 0x6c, 0xd8, 0xbf } \
  }

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern  EFI_GUID    gLEMFastbootBeforeTseHandshakeGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif  //__LEM_FASTBOOT_H__
