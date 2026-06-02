=====================================================================
BiosGuardToGOPkg Read Me File
=====================================================================
 User guide
 If change BiosGuard Key in BiosGuardToGOPkg
 please makesure Input Image use same key hash
 Way 1: Put new Biosgaurd key in Project then rebuild.
 use this image for BiosGuardToGOPkg.
 
 Way 2: Use CreatePubKeyHash.bat get pubkeyhash.bin
 Project enable ENABLE_FIXED_PUBKEYHASH1 token
 Point to Pubkeyhash.bin by this token FIXED_PUBKEYHASH1_FILE
 TOKEN	
     Name  = FIXED_PUBKEYHASH1_FILE
     Value  = OemPkg/BiosGuard/pubkeyhash.bin
     TokenType = Expression
     TargetMAK = Yes	
     TargetFDF = Yes 
 End
 Then Rebuild Image. Use this image for BiosGuardToGoPkg.
 
 
BuildBGBios.bat
---------------------------------------------------------------------
  for resign the Bios Image in Input folder.
  Use BiosGuardName2.txt define Input Image name.
  Now only support Bios Image as Input image.
  If Oem need to change biosguard setting please change Build\BiosGuardVariable.txt
  
BuildBG.bat
---------------------------------------------------------------------
  for resign Fit create Full Image.
  Will scan the Input folder.
  Bin name muse same as map name.
  If Oem need to change biosguard setting please change Build\BiosGuardVariable.txt
  
BuildBGBins.bat
---------------------------------------------------------------------
  for resign MCU/ACM bin
  Please ref Build\BGFile1.map, modify this file if need.
  Need manual copy Input file to this folder.
  
CreatePubKeyHash.bat
---------------------------------------------------------------------
  for create pubkeyhash.bin.
  BiosGuard private key format PKCS1 1.5
  VKeyMod Modulus of the RSA 2048 verification key (LSB format)
  VKeyExp Exponent of the RSA 2048 verification key (LSB format) 
  Pubkeyhash will use VkeyMod and VkeyExp to get the hash value.
  PubKeyHash.bin needs to be included in Bios code for BiosGuard ACM.
