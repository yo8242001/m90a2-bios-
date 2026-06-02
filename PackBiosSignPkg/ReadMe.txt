﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿********************************************************************************
* Package Version       : v1.05
* Date                  : 2021/01/14
* Code Base             : EIP569279
********************************************************************************
1. EIP588501 The BiosSignPkg build error at RKL014.
   File : \PackBiosSignPkg\PackBiosSignPkg.cif (Rank 49->153)
          \PackBiosSignPkg\PackBiosSignPkg.mak
          \PackBiosSignPkg\PackBiosSignPkg.sdl
          \PackBiosSignPkg\MakeSignMak.py
2. Patch for RKL014 about RomImage.mak (RKL015 will implement) - Optional 

﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿********************************************************************************
* Package Version       : v1.05 Draft
* Date                  : 2021/01/12
* Code Base             : EIP569279
********************************************************************************
1. EIP585534 The BiosSignPkg could be reduce size for upload performance.
   File : \PackBiosSignPkg\PackBiosSignPkg.cif
          \PackBiosSignPkg\PackBiosSignPkg.mak
          \PackBiosSignPkg\PackBiosSignPkg.sdl
          \PackBiosSignPkg\MakeSignMak.py
          \PackBiosSignPkg\CPRomImage.py

﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿********************************************************************************
* Package Version       : v1.04
* Date                  : 2021/01/08
* Code Base             : EIP569279
********************************************************************************
--------------------------------------------------------------------------------
 1. EIP584842 The BiosSignPkg need support RKL TopSwap2 + KGB BuildTimeBackup patch. (EIP584842_v4.7z)
    File : \PackBiosSignPkg\MakeSignMak.py
           \PackBiosSignPkg\PackBiosSignPkg.mak

﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿********************************************************************************
* Package Version       : v1.03
* Date                  : 2020/12/01
* Code Base             : EIP569279
********************************************************************************
--------------------------------------------------------------------------------
 1. EIP580690 The BiosSignPkg can’t signed by another PC. Only engineer PC can build pass.
    File : \PackBiosSignPkg\AutoMeudFix.py
	   \PackBiosSignPkg\PackBiosSignPkg.cif
	   \PackBiosSignPkg\PackBiosSignPkg.mak
--------------------------------------------------------------------------------
﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿********************************************************************************
* Package Version       : v1.02
* Date                  : 2020/11/10
* Code Base             : EIP569279
********************************************************************************
--------------------------------------------------------------------------------
 1. Copy Pri384.key for BootGuard BPM/KM key to meet SHA384
    File : \PackBiosSignPkg\PackBiosSignPkg.mak
 2. Add version in CIF
   \PackBiosSignPkg\PackBiosSignPkg.cif
--------------------------------------------------------------------------------
﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿********************************************************************************
* Package Version       : v1.01
* Date                  : 2020/10/27
* Code Base             : EIP569279
********************************************************************************
--------------------------------------------------------------------------------
 1. Copy PriKey and PubKey to BiosGuard and BootGuard folder to meet LNV SVR required
    File : \PackBiosSignPkg\PackBiosSignPkg.mak
 2. Add version in CIF
   \PackBiosSignPkg\PackBiosSignPkg.cif

 Note. The MAK file need 'TAB' for cmd line, used Code Writer or NotePad++ to edit.
       The VeB and TXT edit can't do it or your Sign.mak will build error.
--------------------------------------------------------------------------------

﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿﻿********************************************************************************
* Package Version       : v1.00
* Date                  : 2020/10/22
* Code Base             : EIP569279
********************************************************************************
--------------------------------------------------------------------------------
 1. Rename Sign.bat to SignKey.bat
    File : \PackBiosSignPkg\PackBiosSignPkg.mak
 2. Copy HW programming rom to SignedImage folder (default only copy flash rom)
    File : \PackBiosSignPkg\MakeSignMak.py
 3. Add version in CIF
    \PackBiosSignPkg\PackBiosSignPkg.cif

 Note. If project want to copy the *.bin and *.rom, you can refer MakeSignMak.py
--------------------------------------------------------------------------------