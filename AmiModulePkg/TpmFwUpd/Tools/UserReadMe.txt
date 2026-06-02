1. Porting Guild for the Project.
    (1). Must Porting:
        "TPM_FMP_IMAGE_ID_GUID": Customer own it TPM FMP GUID, it should define by Customer.
        "TPM_FMP_IMAGE_ID_NAME_STRING": Cusotmer have it own FMP Wide-ASCII String.
        "TPM_FMP_PUBKEY_1_SHA2_HASH", "TPM_FMP_PUBKEY_2_SHA2_HASH": The Public Hash,
            It will binding on TPM FMP UEFI Driver authentication public source check.
            Please check the follow item (4) to get the correct public binding hash value. 
        "TPM20_FWUPD_Policy_NVInnerSecret": The token define the BIOS Inner use secret,
            Customer need to changed their own secret for security.
    (2). Check Kernel gRT->UpdateCapsule(...) identify dependence:
        a.  Check does the platform support TOKEN "AmiFwCapsuleGuids" e-link.
            Otherwise, you might need to add the library to support identify capsule GUID. (ex: SupportCapsuleImage() )
            you might need check satisfied follow list:
            MdePkg >= "SS: AptioV;$/AptioV/Source/Interfaces/MdePkg;MdePkg_13" 
            "MdeModulePkg.LibraryInstances" have support "AmiFwCapsuleGuids" e-link.
        b.  For old project (ex: Skylake, Kabylake early), it might need to modify the kernel code "ProcessCapsuleImage(...)",
            Add to supported identify "TPM_FMP_IMAGE_ID_GUID".


2. Create the customer management RSA2048 Private Key and Public Key
/*
    Customer need to management their private key well, 
    On the project case, it allow two private Key management for authentication. 
    If Customer/User already have their own Private key, skip the step
*/
Command example:
keygen.exe Pri.key myPub.key

3. Extra the PKCS_1_5 Public key raw data, the size must be 256 bytes (Big-endian)
Command example:
CryptoCon.exe -k Pri.key -w -o Pub.key

4. Get the Public Key Hash and fill on TOKEN "TPM_FMP_PUBKEY_?_SHA2_HASH", (?): 1 or 2
Command example:
HashTls.exe -Hash -f Pub.key -dispHex 2
/*
ex:
J:\Work\EzPkgUpdImg\Release>HashTls.exe -Hash -f Pub.key -dispHex 2
SHA256 Hash:
 28 a4 b5 b5 b4 ef 29 c4 51 dc d3 32 b2 1e 39 66
 59 90 ca 60 03 08 e4 ab 95 5d 8b 5a 27 b3 54 6d
 
Modify Token as:
TOKEN
    Name  = "TPM_FMP_PUBKEY_1_SHA2_HASH"
    Value  = "{ 0x28, 0xA4, 0xB5, 0xB5, 0xB4, 0xEF, 0x29, 0xC4, 0x51, 0xDC, 0xD3, 0x32, 0xB2, 0x1E, 0x39, 0x66, 0x59, 0x90, 0xCA, 0x60, 0x03, 0x08, 0xE4, 0xAB, 0x95, 0x5D, 0x8B, 0x5A, 0x27, 0xB3, 0x54, 0x6D }"
    Help  = "Important!!! The Support Public Key, use for verified authentication variable on TPM FMP and TPM ESRT Package"
    TokenType = Expression
    TargetH = Yes
End
*/

5. Get the new TPM FW version.
/*
This is important, you might need to prepare another BIOS to get(update) new TPM firmware(version).
    (1) Enable TOKEN "EzFmpFwUpdate_SUPPORT" = 1, rebuild BIOS, flash BIOS than enter BIOS setup.
    (2) BIOS Setup: Flash to new TPM firmware version
        a. Load external UEFI driver: Advanced -> 'EzFmp Update Provision' -> 'Load/Execute FMP driver Files' -> Select your TPM FMP Uefi File (ex: Infineon, IFXTPMUpdate.efi )
        b. Select TPM device: Advanced -> 'EzFmp Update Provision' -> Select FMP Device Target [TPM]
        c. Flash TPM to new version: Advanced -> 'EzFmp Update Provision' -> Select FMP Binary File -> Select your TPM Vender FMP Update binary (ex: Infineon, TPM20_7.63.3353.0_to_TPM20_7.83.3358.0.BIN )
    (3) Get the TPM Vender define TPM FMP UINT32 version.
    ex:
        (a). on Windows, you might need to run as administrator.
            c:\WTpmCmdAct.exe -getFmpFwVer
            = = =
            Infineon Version: [0x3f0d1e00]
              -getFmpFwVer - [Success]
            = = =
            The version will be 3f0d1e00
        (b). on Shell, execute the follow command 
            Shell> ShellTpm20CmdAct.efi -getFmpFwVer
            
*/

6. Explain How to packaged FmpAuthImg.bin and EsrtFmpAuthImg.bin
  Prepare:
  (a). You need to have TPM Vender UEFI FMP Driver and FMP Update Binary.
    ex:
    (UEFI FMP: Infineon, IFXTPMUpdate.efi )
    (FMP Update Bin: TPM20_7.63.3353.0_to_TPM20_7.83.3358.0.BIN )
  (b). Copy the TpmFmpUefiDrv.efi (TpmFmpUefiDrv.inf) from:
    $(PROJECT_DIR)\Build\$(PLATFORM_NAME)\RELEASE_MYTOOLS\X64\$(TpmFwUpd_DIR)\TpmFmpUefiDrv\DEBUG\TpmFmpUefiDrv.efi
  
  BuildBin.bat Input Parameter:
  %1: Version, we get it from item #(5), the Input format is Hex notation. (ex: 3f0d1e00 )
  %2: Version String, it can define by customer use, for example
    (a). "AMI Internal version testing (02)"
    (b). "TPM Version: 7.83.3358.0"
  %3: Lowest support version, it can from 0, the Input format is Hex notation. (Format the same as %1)
  %4: Tpm Vender provide UEFI FMP Driver, ex: (Infineon, IFXTPMUpdate.efi)
  %5: Tpm Vender FMP Update Binary, ex: (Infineon, TPM20_7.63.3353.0_to_TPM20_7.83.3358.0.BIN )
  %6: Private key, it get from item #(2), ex: Pri.key
  %7: Public key, it get from item #(3), ex: Pub.key
  %8: AMI TPM FMP Update UEFI Driver, ex: TpmFmpUefiDrv.efi
  
  execute command: 
    BuildBin.bat 3f0d1e00 "AMI test version FIX:7.83.3358.0" 0 IFXTPMUpdate.efi TPM20_7.63.3353.0_to_TPM20_7.83.3358.0.BIN Pri.key Pub.key TpmFmpUefiDrv.efi
    
  We can get FmpAuthImg.bin and EsrtFmpAuthImg.bin
  FmpAuthImg.bin is use for FMP Firmware Update Input binary.
  EsrtFmpAuthImg.bin is use for Windows ESRT Capsule update binary.
  
  How to testing:
  (1). FmpAuthImg.bin, it can follow item #5:
        a. Load external UEFI driver: Advanced -> 'EzFmp Update Provision' -> 'Load/Execute FMP driver Files' -> Select your TPM FMP Uefi File (ex: TpmFmpUefiDrv.efi )
        b. Select TPM device: Advanced -> 'EzFmp Update Provision' -> Select FMP Device Target [Others]
        c. Flash TPM to new version: Advanced -> 'EzFmp Update Provision' -> Select FMP Binary File -> Select your TPM Vender FMP Update binary (ex: FmpAuthImg.bin )
  (2). EsrtFmpAuthImg.bin, please follow another document for testing windows capsule(ESRT capsule) update.

