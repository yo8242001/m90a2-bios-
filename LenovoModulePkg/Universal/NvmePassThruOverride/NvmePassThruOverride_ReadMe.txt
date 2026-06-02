

1. This module's default value is disabled.

2. This module will over ride NVM Express passthru protocol to follow LENOVO purchase specification.

IDENTIFY CONTROLLER Byte [3279] shall be set as follows:

TCG     SED     ATA_SEC Definition
bit 2   bit 1   bit 0   
0       0       0       Reserved
0       0       1       Non SED & ATA Pass-through Security supported
0       1       0       Reserved
0       1       1       Self-Encrypting using ATA Pass-through Security commands
1       0       0       TCG Pyrite supported and active
1       0       1       TCG Pyrite and ATA Security Pass-through supported
1       1       0       TCG Opal or Opalite supported and active
1       1       1       TCG Opal and ATA Security Pass-through supported

3. This module will install ATA security protocol(0xEF) on OPAL NVM express SSD whose 
firmware may not report that they actually can support ATA protocol(0xEF).

4. This module base on Kabylake desktop project. There are some building errors on Skylake
project because of changes of structure definition.