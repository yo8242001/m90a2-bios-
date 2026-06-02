

#ifndef __LEM_PROGRESS_BAR_PROTOCOL_H__
#define __LEM_PROGRESS_BAR_PROTOCOL_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------

// {C4086171-4AFA-4160-B44C-CB2321F84719}
//DEFINE_GUID(<<name>>, 
//0xc4086171, 0x4afa, 0x4160, 0xb4, 0x4c, 0xcb, 0x23, 0x21, 0xf8, 0x47, 0x19);
#define LEM_PROGRESS_BAR_PROTOCOL_GUID \
  { \
    0xc4086171, 0x4afa, 0x4160, 0xb4, 0x4c, 0xcb, 0x23, 0x21, 0xf8, 0x47, 0x19 } \
  }


#pragma pack(push,1)

typedef struct _LEM_PROGRESS_BAR_PROTOCOL  LEM_PROGRESS_BAR_PROTOCOL;
typedef enum {
    LEM_PROGRESS_BAR_INIT,
    LEM_PROGRESS_BAR_UPDATE,
    LEM_PROGRESS_BAR_CLOSE
}LEM_PROGRESS_BAR_STATE;

/**
    Returns the flag to indicate progress bar is already initiated or not.

    @param none
    
    @retval BOOLEAN      TRUE - If progress bar is already drawn on the screen.
                         FALSE- If progress bar is already drawn on the screen.
    
    
**/
typedef
BOOLEAN
(EFIAPI *LEM_IS_PROGRESS_BAR_INITIATED)(
  );

/**
  Display progress bar and updates the progress percentage.
  Before updating the progress percentage, draw the progress bar
  with

  @param  IN This                 protocol instance.
  @param  UINT8                   Percent

  @retval EFI_SUCCESS           - progress bar updated successfully
  @retval EFI_INVALID_PARAMETER - Input parametes are wrong.
  @retval EFI_UNSUPPORTED	    - If the current post stage is unsupported.

**/
typedef
EFI_STATUS
(EFIAPI *LEM_DISPLAY_PROGRESS_BAR)(
    IN  LEM_PROGRESS_BAR_PROTOCOL    *This,
    IN  LEM_PROGRESS_BAR_STATE       ProgressBarState,
    IN  UINTN                        Percent    // 0 - 100
  );

///
///
struct _LEM_PROGRESS_BAR_PROTOCOL {
  LEM_DISPLAY_PROGRESS_BAR          DisplayProgressBar;
  LEM_IS_PROGRESS_BAR_INITIATED     IsProgressBarInitiated;
};


#pragma pack(pop)
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gLEMProgressBarProtocolGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
