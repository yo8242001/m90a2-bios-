#ifndef __EFI_MEM_LEAK_CHECK__
#define __EFI_MEM_LEAK_CHECK__

/*
 * This file defines interfaces that may be used to detect memory
 * leaks.
 * 
 * EFI_MEM_LEAK_CHECK_NEW_DELETE should be used to check for leaks
 * through the usage of new () and delete ().
 *
 * EFI_MEM_LEAK_CHECK_MALLOC_FREE should be used to check for leaks
 * through the usage of malloc (), calloc (), realloc (), and free ()
 */

#include <sys/EfiCdefs.h>

#ifdef _EFI_SIZE_T_
  /** size_t is the unsigned integer type of the result of the sizeof operator. **/
  typedef _EFI_SIZE_T_  size_t;
  #undef _EFI_SIZE_T_
  #undef _BSD_SIZE_T_
#endif

#ifdef __cplusplus
#define EFI_MEM_LEAK_CHECK_NEW_DELETE  1
#endif // __cplusplus
// Seems to be some problems with rendering text using this, so
// avoid using this
#define EFI_MEM_LEAK_CHECK_MALLOC_FREE 0

#if EFI_MEM_LEAK_CHECK_NEW_DELETE
extern "C" int efi_new_record (const char*, int);
extern "C" int efi_del_record (const char*, int);
#endif // EFI_MEM_LEAK_CHECK_NEW_DELETE

#ifdef __cplusplus
extern "C" void dump_new_ptrs_in_use (void);
#endif // __cplusplus

#if EFI_MEM_LEAK_CHECK_MALLOC_FREE
#ifdef __cplusplus
extern "C" {
#endif // __cplusplus
  void *efi_malloc (size_t, const char*, int);
  void efi_free (void*, const char*, int);
  void *efi_calloc (size_t, size_t, const char*, int);
  void *efi_realloc (void*, size_t, const char*, int);
#ifdef __cplusplus
}
#endif // __cplusplus
#endif // EFI_MEM_LEAK_CHECK_MALLOC_FREE

#ifdef __cplusplus
extern "C" {
#endif // __cplusplus
void dump_malloc_ptrs_in_use (void);
#ifdef __cplusplus
}
#endif // __cplusplus

#endif // __EFI_MEM_LEAK_CHECK__
