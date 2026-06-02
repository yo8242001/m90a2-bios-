#ifndef _EFI_LNV_PDR_OFBD_H_
#define _EFI_LNV_PDR_OFBD_H_
#ifdef __cplusplus
extern "C" {
#endif

VOID
LnvPdrOfbdEntry(
    IN      VOID    *Buffer,
    IN  OUT UINT8   *OfbdDataHandled
);

#ifdef __cplusplus
}
#endif
#endif