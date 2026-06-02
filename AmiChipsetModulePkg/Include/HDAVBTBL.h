//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file HDAVBTBL.h
    HD Audio Verb Table

**/

#ifndef _HDAVBTBL_H // To Avoid this header get compiled twice
#define _HDAVBTBL_H
#ifdef __cplusplus
extern "C" {
#endif

#include <ConfigBlock.h>
#include <ConfigBlock/Hda/HdAudioConfig.h>
#include <Ppi/SiPolicy.h>

typedef struct {
  HDA_VERB_TABLE_HEADER      VerbTableHeader;  ///< The header information in Azalia verb table.
  UINT32                     *VerbPtr;         ///< Pointer to the buffer containing verb tables data provided by platform.
} SB_HDA_VERB_TABLE;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 

