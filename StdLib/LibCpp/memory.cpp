/** @file
    Generic definitions of new/delete

    Copyright (c) 2011, American Megatrends Inc. All rights reserved.<BR>
  
    This program and the accompanying materials
    are licensed and made available under the terms and conditions of the BSD License
    which accompanies this distribution.  The full text of the license may be found at
    http://opensource.org/licenses/bsd-license.php

    THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
    WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/

#include <stdlib.h>
extern "C" {
#include <Library/UefiBootServicesTableLib.h>
#include <string.h>
void     *memset(void *S, int C, size_t N);
}
#include <efi_mem_leak_check.h>

#if !EFI_MEM_LEAK_CHECK_NEW_DELETE

void* operator new (size_t size) throw () {
  void* p = malloc (size);
  memset(p, 0, size);	
  return p;
}

void* operator new [] (size_t size) throw () {
  void* p = malloc (size); 
  memset(p, 0, size);	
  return p;
}

void operator delete (void* ptr) throw () {
  free (ptr);
}

void operator delete[] (void* ptr) throw () {
  free (ptr);
}

void operator delete (void* ptr,UINTN) throw () {
    free (ptr);
}
extern "C" void dump_new_ptrs_in_use (void) {
  gST->ConOut->OutputString (gST->ConOut,(CHAR16*) L"Leak checks for new () and new [] () not on.\n\r");
}

#else

extern "C" {
#include <Library/BaseLib.h>
#include <Library/PrintLib.h>
}
// Size is 64 bytes
#define OFFSET 64
#define MEM_BLOCK_HEAD_SIGNATURE   SIGNATURE_32 ('m', 'e', 'h', 'd')
#define MEM_BLOCK_TAIL_SIGNATURE   SIGNATURE_32 ('m', 'e', 't', 'l')

typedef struct _mem_block {
  unsigned int       signature;
  int                empty0;
  const char         *file_name;
  int                line_num;
  int                block_size;
  struct _mem_block  *next;
  struct _mem_block  *prev;
  int                empty1;
  int                empty2;
  int                empty3;
  int                empty4;
  int                empty5;
  int                empty6;
} mem_block;

#ifdef __cplusplus
extern "C" {
#endif
  const char *gCur_New_File_Name = (const char *)NULL;
  int        gCur_New_Line_Num   = 0;

  const char *gCur_Del_File_Name = (const char *)NULL;
  int        gCur_Del_Line_Num   = 0;

  const char *gPrev_New_File_Name = (const char *)NULL;
  int        gPrev_New_Line_Num   = 0;

  const char *gPrev_Del_File_Name = (const char *)NULL;
  int        gPrev_Del_Line_Num   = 0;

  static mem_block       *gNewest_Block = (mem_block       *)NULL;
#ifdef __cplusplus
}
#endif

extern "C"
int efi_new_record (const char *file_name, int line_num) {
  gCur_New_File_Name = file_name;
  gCur_New_Line_Num  = line_num;
  return 0;
}

extern "C"
int efi_del_record (const char *file_name, int line_num) {
  gCur_Del_File_Name = file_name;
  gCur_Del_Line_Num  = line_num;
  return 0;
}

void* operator new (size_t size) throw () {
  // If we see both the previous file name and line number are equal
  // to our current values, this means that this call did not originate
  // from macro, so don't record it
  int not_to_record = (gPrev_New_File_Name == gCur_New_File_Name) && (gPrev_New_Line_Num == gCur_New_Line_Num);

  gPrev_New_File_Name = gCur_New_File_Name;
  gPrev_New_Line_Num = gCur_New_Line_Num;

  if (not_to_record) {
    void* p = malloc (size);
    memset(p, 0, size);
    return p;
  }
  else {
    // Adjust for new size
    unsigned int new_size = (unsigned int)(size + OFFSET * 2);
    void* p = malloc (new_size);
    memset(p, 0, new_size);
    void* actual_ptr = (void*)((UINTN)p + OFFSET);
    void* actual_tail_ptr = (void*)((UINTN)actual_ptr + size);
    
    // Fill out structure for head
    mem_block *cur_block_head = (mem_block*) p;
    cur_block_head->signature  = MEM_BLOCK_HEAD_SIGNATURE;
    cur_block_head->file_name  = gCur_New_File_Name;
    cur_block_head->line_num   = gCur_New_Line_Num;
    cur_block_head->block_size = (int)size;
    cur_block_head->next       = (_mem_block *)NULL;
    cur_block_head->prev       = gNewest_Block;
    
    // Update next of previous block
    if (NULL != cur_block_head->prev)
      cur_block_head->prev->next = cur_block_head;
    
    // Fill out structure for tail
    mem_block *cur_block_tail = (mem_block*) actual_tail_ptr;
    cur_block_tail->signature  = MEM_BLOCK_TAIL_SIGNATURE;
    
    // The current block is now the head
    gNewest_Block = cur_block_head;
    
    return actual_ptr;
  }
}
  
void* operator new [] (size_t size) throw () {
  // If we see both the previous file name and line number are equal
  // to our current values, this means that this call did not originate
  // from macro, so don't record it
  int not_to_record = (gPrev_New_File_Name == gCur_New_File_Name) && (gPrev_New_Line_Num == gCur_New_Line_Num);

  gPrev_New_File_Name = gCur_New_File_Name;
  gPrev_New_Line_Num = gCur_New_Line_Num;

  if (not_to_record) {
    void* p = malloc (size);
    memset(p, 0, size);
    return p;
  }
  else {
    // Adjust for new size
    unsigned int new_size = (unsigned int)(size + OFFSET * 2);
    void* p = malloc (new_size);
    memset(p, 0, new_size);
    void* actual_ptr = (void*)((UINTN)p + OFFSET);
    void* actual_tail_ptr = (void*)((UINTN)actual_ptr + size);
    
    // Fill out structure for head
    mem_block *cur_block_head = (mem_block*) p;
    cur_block_head->signature  = MEM_BLOCK_HEAD_SIGNATURE;
    cur_block_head->file_name  = gCur_New_File_Name;
    cur_block_head->line_num   = gCur_New_Line_Num;
    cur_block_head->block_size = (int)size;
    cur_block_head->next       = (_mem_block *)NULL;
    cur_block_head->prev       = gNewest_Block;
    
    // Update next of previous block
    if (NULL != cur_block_head->prev)
      cur_block_head->prev->next = cur_block_head;
    
    // Fill out structure for tail
    mem_block *cur_block_tail = (mem_block*) actual_tail_ptr;
    cur_block_tail->signature  = MEM_BLOCK_TAIL_SIGNATURE;
    
    // The current block is now the head
    gNewest_Block = cur_block_head;
    
    return actual_ptr;
  }
}

void DeleteImplementation (void* ptr)
{
  if(ptr == NULL) return;
  void* actual_head_ptr = (void*)((UINTN)ptr - OFFSET);
  mem_block* cur_block_head = (mem_block*) actual_head_ptr;

  // If we don't see our signature, either the memory did not go through macro,
  // or it's corrupted, we will assume the first
  int not_recorded = (cur_block_head->signature != MEM_BLOCK_HEAD_SIGNATURE);
  
  if (not_recorded) {
    free (ptr);
  }
  else {
    //void* actual_tail_ptr = (void*)((UINTN)ptr + cur_block_head->block_size);
    //mem_block* cur_block_tail = (mem_block*) actual_tail_ptr;

    // Remove block from list
    if (NULL != cur_block_head->prev)
      cur_block_head->prev->next = cur_block_head->next;
    if (NULL != cur_block_head->next)
      cur_block_head->next->prev = cur_block_head->prev;

    // Update 
    if (gNewest_Block == cur_block_head) {
      gNewest_Block = gNewest_Block->prev;
    }

    // Free block
    free (cur_block_head);
  }
}

void operator delete (void* ptr) throw () {
	DeleteImplementation (ptr);

  }
    
void operator delete[] (void* ptr) throw () {
	DeleteImplementation (ptr);
    
    }

void operator delete (void* ptr, UINTN) throw () {   //Added For vs2015 
	DeleteImplementation (ptr);
}

extern "C"
void dump_new_ptrs_in_use (void) {
  CHAR16 uni_buffer [255];
  CHAR16 uni_file_name [255];
  mem_block *cur_ptr = gNewest_Block;

  gST->ConOut->OutputString (gST->ConOut, (CHAR16*)L"Current memory in use by new () and new [] ():\n\n\r");

  while (NULL != cur_ptr) {
    AsciiStrToUnicodeStr (cur_ptr->file_name, uni_file_name);
    UnicodeSPrintAsciiFormat (uni_buffer, 255, "File: %s Line: %d\n\r",
                              uni_file_name, cur_ptr->line_num);
    gST->ConOut->OutputString (gST->ConOut, uni_buffer);
    cur_ptr = cur_ptr->prev;
  }
}

#endif
