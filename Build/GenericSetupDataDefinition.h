#pragma pack(1)
typedef struct{
  UINT8 Numlock;
  #define SETUP_DATA_DEFINITION
  #include <SetupDefinitions.h>
  #undef SETUP_DATA_DEFINITION
} SETUP_DATA;
#pragma pack()

