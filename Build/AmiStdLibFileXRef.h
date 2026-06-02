#ifndef __STDLIB_FILEXREF_H__
#define __STDLIB_FILEXREF_H__
#define STRINGAIZE(A) #A
#define END_OF_LINK {0,{0}}
#define MAX_FILE_LENGTH 128
struct _filexref
{
char Filename[MAX_FILE_LENGTH];
EFI_GUID ResourceGUID;
};
#define STDLIB_FILEXREF {END_OF_LINK}
#endif
 
