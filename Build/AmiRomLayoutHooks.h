BOOLEAN BtGFtFvBeforePublishing(IN CONST EFI_PEI_SERVICES **PeiServices, IN OUT AMI_ROM_AREA *Area, IN UINT32 FvType);

#define PeiProcessFvBeforePublishing BtGFtFvBeforePublishing,


#define DxeProcessFvBeforePublishing 

#define LegacyProcessFvBeforePublishing 