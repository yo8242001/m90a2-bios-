UINT8 MatchUefiHddBootGroup(EFI_DEVICE_PATH_PROTOCOL *pDp);
UINT8 MatchUefiCdBootGroup(EFI_DEVICE_PATH_PROTOCOL *pDp);
UINT8 MatchUefiNetworkBootGroup(EFI_DEVICE_PATH_PROTOCOL *pDp);
UINT8 MatchUefiFloppyBootGroup(EFI_DEVICE_PATH_PROTOCOL *pDp);

#define BCP_BOOT_GROUP_DETECTION MatchUefiHddBootGroup,MatchUefiCdBootGroup,MatchUefiNetworkBootGroup,MatchUefiFloppyBootGroup,

