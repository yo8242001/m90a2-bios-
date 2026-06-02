/** @file
  Types common to Absolute's Software.

  Copyright (c) 2015-2019 Absolute Software Corporation. All rights reserved.
  Reproduction or transmission in whole or in part, in any form or by any means,
  electronic, mechanical or otherwise, is prohibited without the prior written
  consent of the copyright owner.
**/
#pragma once
#ifndef HDR_ABT_TYPES_H_
#define HDR_ABT_TYPES_H_

// Turn off warnings in C++ about the flexible array members.
#pragma warning( push )
#pragma warning( disable : 4200 )

/// Length of an Absolute Electronic Serial Number (ESN), in bytes.
#define   ABT_ESN_LENGTH              20

#ifdef __cplusplus
extern "C" {
#endif

// Define Absolute OEM Protocol signature to validate protocol instance installed by OEMs
#define ABT_SIGNATURE  SIGNATURE_64 ('A', 'B', 'S', 'O', 'L', 'U', 'T', 'E')

#pragma pack(push, 4)

typedef struct { UINT8 x[256] ; } UINT2048, *PUINT2048 ;
typedef struct { UINT8 x[128] ; } UINT1024, *PUINT1024 ;
typedef struct { UINT8 x[32] ; }  UINT256,  *PUINT256 ;
typedef struct { UINT8 x[16] ; }  UINT128,  *PUINT128 ;

#pragma pack(pop)

#ifdef __cplusplus
}
#endif

#pragma warning( pop )
#endif  //  HDR_ABT_TYPES_H_
