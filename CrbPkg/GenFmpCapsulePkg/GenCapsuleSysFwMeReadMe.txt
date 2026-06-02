How to generate ME FMP binary

1. Input your keys(TestCert.pem, TestRoot.pub.pem and TestSub.pub.pem) in this folder. If you don't have three keys, please go to GenFmpCapsuleKey folder and call GenKey.bat.
That will output those keys and one INC file.
* Please update the Pcd value to the PCD PcdFmpDevicePkcs7CertBufferXdr in your project code according to the INC file.
If you make three keys by yourself, you need to call the command below to generate the INC file.
Command is
python "./Tools/BinToPcd.py" -i TestRoot.cer -p gFmpDevicePkgTokenSpaceGuid.PcdFmpDevicePkcs7CertBufferXdr -x -o TestRoot.cer.gFmpDevicePkgTokenSpaceGuid.PcdFmpDevicePkcs7CertBufferXdr.inc

2. Modify GenCapsuleSysFwMe.bat for your ME image.
i. Set ME_VERSION_HEX
An UIN32 value 0xMMHHBBBB
¡V MM: Minor version of CSME FW
¡V HH: Hotfix value of CSME FW
¡V BBBB: Build version of CSME FW
Example:
CSME 15.0.10.1344 -> 0x000A0540

ii. Set FMP_CAPSULE_GUID
gFmpDevicePlatformMeGuid -> 0eab05c1-766a-4805-a039-3081de0210c7

iii. Set FMP_CAPSULE_STRING

3. Run the GenCapsuleSysFwMe.bat, usage: GenCapsuleSysFwMe.bat [Fwupdate.bin] [Output Path]