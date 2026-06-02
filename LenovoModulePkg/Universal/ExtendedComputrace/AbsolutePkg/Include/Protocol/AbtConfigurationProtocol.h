

#ifndef __ABT_CONFIGURATION_PROTOCOL_H__
#define __ABT_CONFIGURATION_PROTOCOL_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

// {fa02fb02-c112-4d4e-b29b-347a446ae9ad}
#define ABT_CONFIGURATION_PROTOCOL_GUID \
    {0xfa02fb02, 0xc112, 0x4d4e, {0xb2, 0x9b, 0x34, 0x7a, 0x44, 0x6a, 0xe9, 0xad}}


typedef struct _ABT_CONFIGURATION_PROTOCOL  ABT_CONFIGURATION_PROTOCOL;

typedef struct _ABT_CONFIGURATION_PROTOCOL {
    UINT32  Flags;
    UINT64  Signature;
};

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gAbtConfigurationProtocolGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
