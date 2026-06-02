//***********************************************************************
//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file SbRstPpi.h
    This header file contains the PPI definition for RST.
*/

#ifndef __SB_RST_PPI_H__
#define __SB_RST_PPI_H__

#ifdef __cplusplus
extern "C" {
#endif

#define AMI_READY_FOR_RST_PEIM_EXECUTION_PPI_GUID \
    { 0x10814D62, 0xB1B7, 0x4C22, { 0x89, 0x9D, 0x49, 0xC1, 0xA5, 0XC7, 0Xc2, 0x68 }}

extern EFI_GUID gAmiReadyForRstPeimExecutionPpiGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif