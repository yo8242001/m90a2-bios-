//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file
  Include file to support building the third-party QR Code library.
 **/ 
 
#ifndef _AMI_QR_CODE_SUPPORT_LIB_H_
#define _AMI_QR_CODE_SUPPORT_LIB_H_

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>

#define HAVE_STRDUP        0

#define MAJOR_VERSION      1
#define MINOR_VERSION      0
#define MICRO_VERSION      0
#define VERSION            ""

#define STATIC_IN_RELEASE  static

#define INT_MAX            MAX_INT32        /* max value for an int */

// Error codes - Taken from reference file bsd/sys/errno.h
#define EINVAL             22               /* Invalid argument */
#define ERANGE             34               /* Math software */

// Macros that directly map functions to BaseLib, MemoryAllocationLib and BaseMemoryLib functions
#define malloc(size)                        AllocatePool((UINTN)size)
#define calloc(Num,Size)                    AllocatePool((UINTN)Num *(UINTN)Size)
#define free(ptr)                           FreePool(ptr)
#define memset(buffer, value, size)         SetMem(buffer, size, value)
#define memcpy(destination, source, size)   CopyMem(destination, source, size)
#define memmove(destination, source, size)  CopyMem(destination, source, size)
#define strlen(string)                      AsciiStrLen(string)
#define abs(num)                            ABS(num)

// Global variables
int  errno;

#endif