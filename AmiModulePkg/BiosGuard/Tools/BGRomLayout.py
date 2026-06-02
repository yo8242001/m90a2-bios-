#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************
# Use python 3.8.x
# For supported python 2.7 and python 3.x
from __future__ import print_function

import os
import re
import sys
import argparse
import struct
import shutil
import subprocess
import platform

ToolVersion='V0.04'

def HelpString():
	print ( "\nUsage : BGRomLayout.exe [PATH]SourceFile [PATH]BiosMap.Map [PATH]RomLayoutData.h [PATH]OUTFILE \n" )

def TitleString():
	print ( "BiosGuard RomLayout Utility %s" %ToolVersion )
	print ( " (64 Bits version)\n" )
	print ( "Copyright (c) 1985-2020, American Megatrends International LLC.\n" )
	print ( "All rights reserved. Subject to AMI licensing agreement.\n" )

def getSize(filename):
    st = os.stat(filename)
    return st.st_size

def readDataFromFile2 (binfile, offset=0, len=20):
    fd     = open(binfile, "rb")
    fd.seek(offset)
    puredata = fd.read(len)
    
    return puredata

def readDataFromFile (binfile, offset=0, len=20):
    fd     = open(binfile, "rb")
    fd.seek(offset)
    puredata = fd.read(len)
    fd.seek(offset)
    if sys.version_info < (3,0,0):
        bytearray = [ord(b) for b in fd.read(len)]
    else:
        bytearray = [b for b in fd.read(len)]
    
    return bytearray,puredata

def BGRomaLayoutFun(inputfilename,BiosMapname,RomlayoutName,OutPutName):

    # 
    # Check the out bin file is exist del it
    # 
    if not os.path.exists(inputfilename):
        print ("\nError : SourceFile(%s) not Found" %inputfilename)
        return 1

    if not os.path.exists(BiosMapname):
        print ("\nError : SourceFile(%s) not Found" %BiosMapname)
        return 1

    if not os.path.exists(RomlayoutName):
        print ("\nError : SourceFile(%s) not Found" %RomlayoutName)
        return 1

    File1Len1  = os.path.getsize(inputfilename)
    if File1Len1 == 0:
        print ("\nError : Size of SourceFile(%s) is 0" %inputfilename)
        return 1

    Romlayout = []
    # UINT8   AmiBiosGuardSign[] = "_AMIPFAT";
    
    # if ( CompareMem ( (UINT8 *)(gBiosGuardFwCapsuleBuffer + 8), AmiBiosGuardSign, 8 ) ) {
    #     return FALSE;
    # }
    struct_fmt2 = '=8B' #
    struct_fmt = '=8s' #
    data,data2 = readDataFromFile(inputfilename,0x08,struct.calcsize(struct_fmt2))
    # print (data)
    AmiSignName = struct.unpack(struct_fmt, data2) # use unpack will return Tuble data list
    # AmiSignName = str(AmiSignName[0])
    # print (AmiSignName)
    if AmiSignName[0] != b'_AMIPFAT':
        print ('This not AMI BIOS GUARD IMAGE')
        return 1

    struct_fmt = '=I' #
    data,data2 = readDataFromFile(inputfilename,0,struct.calcsize(struct_fmt))
    # print (data)
    offset = struct.unpack(struct_fmt, data2)
    offset = int(offset[0])
    # print (offset)
    # print ('offset:%x'%offset)
    Romlayout.append('AmiHeader, 0x00, %x, ROM_AREA_SIGNED'%offset)

    #  
    # Proccess the Ami_Pfat_Total_Header_Size
    #  
    # typedef struct {
    # 	UINT32                     Ami_Pfat_Total_Header_Size;    // Byte 0x00 - 0x03
    # 	UINT32                     Ami_Pfat_Digital_Signature;    // Byte 0x04 - 0x07
    # 	UINT64                     Ami_Pfat_Header_Signature;     // Byte 0x08 - 0x0F
    # } AmiPfatUnsignedStructure;
    # typedef struct {
    #   AmiPfatUnsignedStructure   AmiPfatUnsignedStruct;         // Byte 0x00 - 0x0F
    # 	UINT8                      Ami_Pfat_Header_Type;         // Byte 0x10
    # 	UINT8                      Ami_Pfat_Flash_File[0x1000];   // Byte 0x11 - 0x1011
    # } AmiPfatHeaderStruct;
    # Data format should be as below
    # AMI_BIOS_GUARD_FLASH_CONFIGURATIONSII001000110012000e000f00080009000a000b000c0006000d0000000700010002000300040005    
    # Flag and order, 2 Ascii for Flash 2 Ascii for Order.
    # So need to skip that code search end code '0A0D'
    # Quick way alway skip frist line.
    # So cahnge read offset from 0x11
    # Both below can work.
    # AMI_BIOS_GUARD_FLASH_CONFIGURATIONSII001000110012000e000f00080009000a000b000c0006000d0000000700010002000300040005     
    # AMI_BIOS_GUARD_FLASH_CONFIGURATIONSII
    # 

    namedata = readDataFromFile2(inputfilename,0x11,offset-0x11).decode('ascii')
    namedata = namedata.split('\r')
    namedata = "\r".join(namedata[1:])
    # print (namedata)

#   UINT16 Version;           ///< Version of the update package header.  Must be 0x0002.
#   UINT8  Reserved3[2];      ///< Reserved bits.
#   UINT8  PlatId[16];        ///< PLAT_ID used to be compared against the one found in the BGPDT to prevent cross platform flashing.
#   UINT16 PkgAttributes;
#   UINT8  Reserved4[2];      ///< Reserved bits.
#   UINT16 PslMajorVer;       ///< Indicates the PSL major version. Must be 2.
#   UINT16 PslMinorVer;       ///< Indicates the PSL minor version. Must be 0.
#   UINT32 ScriptSectionSize; ///< Size in bytes of the script.
#   UINT32 DataSectionSize;   ///< Size of the data region in bytes.
#   UINT32 BiosSvn;           ///< BIOS SVN.
#   UINT32 EcSvn;             ///< EC SVN.
#   UINT32 VendorSpecific;    ///< Vendor specific data.
    # struct_fmt = '=H2S16SH2SHHIIIII' #
    struct_fmt2 = 'H2B16BH2BHHIIIII' #
    struct_fmt = 'H2s16sH2sHHIIIII' #
    BGUP_HEADER = struct.calcsize(struct_fmt2)
    BIOSGUARD_PACKAGE_CERT = 524
    # print (struct.calcsize(struct_fmt2))
    # print (struct.calcsize(struct_fmt))
    # data,data2 = readDataFromFile(inputfilename,offset,struct.calcsize(struct_fmt2))
    # Version,Reseverd3,PlatId,PkgAttributes,Reserved4,PslMajorVer,PslMinorVer,ScriptSectionSize,DataSectionSize,BiosSvn,EcSvn,VendorSpecific = struct.unpack(struct_fmt, data2)
    # print ('Version:%x'%Version)
    # print ('PlatId:%s'%PlatId)
    # print ('PslMajorVer:%x'%PslMajorVer)
    # print ('PslMinorVer:%x'%PslMinorVer)
    # print ('DataSectionSize:%x'%DataSectionSize)
    # print ('ScriptSectionSize:%x'%ScriptSectionSize)
    # print ('BiosSvn:%x'%BiosSvn)
    # print ('EcSvn:%x'%EcSvn)
    # print ('VendorSpecific:%x'%VendorSpecific)

    AmiBiosGuardHeaderLength = offset
    CurrentBGUPAddress = 0
    fristcopydat = 1
    datsize = os.path.getsize(inputfilename)

    f = open(BiosMapname)
    namelines = f.readlines()
    f.close()
    f = open(RomlayoutName)
    romlayoutlines = f.readlines()
    f.close()
    romlayoutdata = []
    for i in range(0, len(romlayoutlines)):
        romlayoutlines[i] = romlayoutlines[i].rstrip()
        # print(romlayoutlines[i])
        tempdata = romlayoutlines[i].split(',')
        # print (len(tempdata))
        if len(tempdata) == 5:
            for i2 in range(0, len(tempdata)):
                tempdata[i2] = re.sub(r'\W', "", tempdata[i2])
            test2data = " ".join(tempdata) + romlayoutlines[i+1].rstrip()
            # print (test2data)
            # memoffset  offset    lenght  type                     attribute
            # 0xFFFC0000 0xbc0000 0x40000 RomAreaTypeFv 			ROM_AREA_FV_PEI|ROM_AREA_FV_DXE|ROM_AREA_VITAL|ROM_AREA_SIGNED|ROM_AREA_BOOT_TIME_UPDATABLE|ROM_AREA_RUN_TIME_UPDATABLE
            # 0xfffc0000 0xb80000 0x40000 RomAreaTypeFv 			ROM_AREA_SIGNED
            romlayoutdata.append(test2data)
            # print (romlayoutlines[i]+romlayoutlines[i+1])

    # print (romlayoutdata)
    findoffset = 0x0
    biosoffset = 0x0
    for i in range(0, len(namelines)):
        namelines[i] = namelines[i].rstrip()
        # print(namelines[i])
        # 0        1          2  3    4        
        # 1 BIOS_FV_NVRAM.bin /N 0x0 0x30000
        # 1 BIOS_FV_NVRAM_BACKUP.bin /NB 0x30000 0x30000
        # 1 BIOS_FV_OA.bin /OA 0x60000 0x10000
        offset1 = namelines[i].split()[3]
        FvType = namelines[i].split()[0]
        if findoffset == 0x0 and FvType == '1':
            findoffset = 0x1
            biosoffset = int(offset1,16)
            print ("Frist Type 1 for BIOS offset value:%x"%(biosoffset))
        if findoffset == 1:
            offset1 = str(hex(int(offset1,16) - biosoffset))
        # print (offset1)
        if FvType != '1':
            namelines[i] = namelines[i] + ' ROM_AREA_SIGNED'
            # TBD if need to supported OEM select no Bios area need to NO Sign 
            # We Can Chagne at here.
            continue

        # Searh RomLayoutData.h find which one need to SIGNED.
        for i2 in range(0, len(romlayoutdata)):
            # 0          1        2       3
            # 0xFFFC0000 0xbc0000 0x40000 RomAreaTypeFv 			ROM_AREA_FV_PEI|ROM_AREA_FV_DXE|ROM_AREA_VITAL|ROM_AREA_SIGNED|ROM_AREA_BOOT_TIME_UPDATABLE|ROM_AREA_RUN_TIME_UPDATABLE
            # 0xfffc0000 0xb80000 0x40000 RomAreaTypeFv 			ROM_AREA_SIGNED
            if offset1 == romlayoutdata[i2].split()[1]:
                # print (romlayoutdata[i2])
                # print ('find the offset at %s'%offset1)
                if re.search('ROM_AREA_SIGNED',romlayoutdata[i2]):
                    # print ('Find ROM_AREA_SIGNED')
                    namelines[i] = namelines[i] + ' ROM_AREA_SIGNED'

    # Exten the Block number to 1.
    namedata2 = namedata.split('\r')
    namelines2 = []
    for i in range(0, len(namelines)):
        namedata2[i]= ' '.join(namedata2[i].split())
        # print (namedata2[i])
        # 0  1       2    3
        # 1 /N       1 ;BIOS_FV_NVRAM.bin
        # 1 /NB      1 ;BIOS_FV_NVRAM_BACKUP.bin
        # 1 /OA      1 ;BIOS_FV_OA.bin
        # 1 /P       4 ;BIOS_FV_MAIN.bin
        # 1 /NETWORK 4 ;BIOS_FV_NETWORK.bin
        i3 = int(namedata2[i].split()[2])
        namelines2.append(namelines[i])
        if i3 > 1:
            for i4 in range(1,i3):
                namelines2.append(namelines[i])
    # Now the namelines2 should be be come as below format.
    # 0 DescriptorRegion.bin /DESC 0x0 0x1000 0x0 ROM_AREA_SIGNED
    # 2 ECRegion.bin /EC 0x1000 0x80000 0x1000 ROM_AREA_SIGNED
    # 0 GBERegion.bin /GBE 0x81000 0x2000 0x81000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 CSERegion.bin /ME 0x83000 0x1000000 0x83000 ROM_AREA_SIGNED
    # 0 PaddingRegion.bin /PAD 0x1083000 0x17d000 0x1083000 ROM_AREA_SIGNED
    # 0 PaddingRegion.bin /PAD 0x1083000 0x17d000 0x1083000 ROM_AREA_SIGNED
    # 1 BIOS_FV_NVRAM.bin /N 0x1200000 0x30000 0x1200000 ROM_AREA_SIGNED
    # 1 BIOS_FV_NVRAM_BACKUP.bin /NB 0x1230000 0x30000 0x1230000 ROM_AREA_SIGNED
    # 1 BIOS_FV_OA.bin /OA 0x1260000 0x10000 0x1260000
    # 1 BIOS_FV_MAIN.bin /P 0x1270000 0x370000 0x1270000 ROM_AREA_SIGNED
    # 1 BIOS_FV_MAIN.bin /P 0x1270000 0x370000 0x1270000 ROM_AREA_SIGNED
    # 1 BIOS_FV_MAIN.bin /P 0x1270000 0x370000 0x1270000 ROM_AREA_SIGNED    
    # print ('=============namelines2==============')
    # for i in namelines2:
    #     print (i)

    # Read the Orig BiosGuardImage bin. speare the header, data, sign data.
    i = 0
    while True: 
        # print ('offset:%x'%offset)
        # print ('datsize:%x'%datsize)
        if offset >= datsize:
            break 
        data,data2 = readDataFromFile(inputfilename,offset,struct.calcsize(struct_fmt2))
        Version,Reseverd3,PlatId,PkgAttributes,Reserved4,PslMajorVer,PslMinorVer,ScriptSectionSize,DataSectionSize,BiosSvn,EcSvn,VendorSpecific = struct.unpack(struct_fmt, data2)
        # print ('Version:%x'%Version)
        # print ('PlatId:%s'%PlatId)
        # print ('PslMajorVer:%x'%PslMajorVer)
        # print ('PslMinorVer:%x'%PslMinorVer)
        # print ('DataSectionSize:%x'%DataSectionSize)
        # print ('ScriptSectionSize:%x'%ScriptSectionSize)
        # print ('BGUP_HEADER:%x'%BGUP_HEADER)
        # print ('BiosSvn:%x'%BiosSvn)
        # print ('EcSvn:%x'%EcSvn)
        # print ('VendorSpecific:%x'%VendorSpecific)

        if ScriptSectionSize == 0xFFFFFFFF:
            break
        nameheader1=namelines2[i].split()[1] + "_header"
        namedata1=namelines2[i].split()[1] + "_data"
        Romlayout.append('%s , %x, %x, ROM_AREA_SIGNED'%(nameheader1,offset,ScriptSectionSize + BGUP_HEADER))
        if re.search('ROM_AREA_SIGNED',namelines2[i]):
            Romlayout.append('%s , %x, %x, ROM_AREA_SIGNED'%(namedata1,offset+ScriptSectionSize + BGUP_HEADER,DataSectionSize))
        else:
            Romlayout.append('%s , %x, %x'%(namedata1,offset+ScriptSectionSize + BGUP_HEADER,DataSectionSize))
        namedata1=namelines2[i].split()[1] + "_BGSign"
        Romlayout.append('%s , %x, %x, ROM_AREA_SIGNED'%(namedata1,offset+ScriptSectionSize + BGUP_HEADER + DataSectionSize,BIOSGUARD_PACKAGE_CERT))
        i = i + 1
        AmiBiosGuardHeaderLength = AmiBiosGuardHeaderLength + ScriptSectionSize + BGUP_HEADER
        # print ("After skip ScriptSection and BGUP hader AmiBiosGuardHeaderLength:%x "%AmiBiosGuardHeaderLength)

        # print ("BgupHdr->DataSectionSize:%x "%DataSectionSize)

        CurrentBGUPAddress = CurrentBGUPAddress + DataSectionSize
        try:
            data,data2 = readDataFromFile(inputfilename,AmiBiosGuardHeaderLength,DataSectionSize)
        except :
            print ("Can't read file :%s offset:%x len:%x"%(inputfilename,AmiBiosGuardHeaderLength,DataSectionSize))
            break
        if fristcopydat == 1:
            tempbytesdata = data
        else:
            tempbytesdata += data
        fristcopydat = 0
        AmiBiosGuardHeaderLength += (DataSectionSize + BIOSGUARD_PACKAGE_CERT)
        offset = AmiBiosGuardHeaderLength
    
    # DeCompress the Bios Image without the BiosGuard sign data. need to same as Input Image.
    # test2name = inputfilename+'.org.bin'
    # fd = open(test2name,'wb+')
    # # bytesdata2 = struct.pack('B',tempbytesdata)
    # bytesdata2 = bytearray(tempbytesdata)
    # # print (bytesdata2)
    # fd.write(bytesdata2)

    # Add Remain data range
    for i in range(0,len(Romlayout)):
        if i == len(Romlayout) -1:
            offset2 = int(Romlayout[i].split(',')[1],16)
            len2 = int(Romlayout[i].split(',')[2],16)
            offset2 = offset2 + len2
            namedata1 = 'Remaindata'
            Romlayout.append('%s , %x, %x, ROM_AREA_SIGNED'%(namedata1,offset2,(datsize - offset2)))

    print ('=========================== ROMLAYOUT ===========================')
    print('{:<25}: {:>10} {:>10} {:>10}'.format('Name','Offset','Size','Attributes'))
    print ('-------------------------------------------------------------------')
    for i in Romlayout:
        showline = i.split(",")
        showline[0]=showline[0].replace('.bin','')
        showline[0]=showline[0].replace('BIOS_','')
        if len(showline) == 4:
            print('{:<25}: {:>10} {:>10} {:>10}'.format(*showline))
        else:
            print('{:<25}: {:>10} {:>10}'.format(*showline))

    print ('-------------------------------------------------------------------')
    print ('=========================== Compress to  ===========================')
    # Deal connect Sign area to one.
    Romlayout2 = []
    Offset = 0
    size = 0
    if len(Romlayout[0].split(',')) == 4:
        SignChanged = 1
        Offset = int(Romlayout[0].split(',')[1],16)
        size = int(Romlayout[0].split(',')[2],16)
    else:
        SignChanged = 0
        Offset = int(Romlayout[0].split(',')[1],16)
        size = int(Romlayout[0].split(',')[2],16)
    partnumber = 0
    # -------------------------------------------------------------------
    #        0                           1          2          3
    # AmiHeader                :       0x00        2df  ROM_AREA_SIGNED
    # DescriptorRegion_header  :        2df        1c0  ROM_AREA_SIGNED
    # DescriptorRegion_data    :        49f       1000  ROM_AREA_SIGNED
    # ECRegion_header          :       16ab        1c0  ROM_AREA_SIGNED
    # ECRegion_data            :       186b      80000  ROM_AREA_SIGNED
    # GBERegion_header         :      81a77        1c0  ROM_AREA_SIGNED
    # GBERegion_data           :      81c37       2000  ROM_AREA_SIGNED
    # CSERegion_header         :      83e43        1c0  ROM_AREA_SIGNED        
    # FV_NVRAM_header          :    120529b        1d8  ROM_AREA_SIGNED
    # FV_NVRAM_data            :    1205473      30000  ROM_AREA_SIGNED
    # FV_NVRAM_BACKUP_header   :    123567f        1d8  ROM_AREA_SIGNED
    # FV_NVRAM_BACKUP_data     :    1235857      30000  ROM_AREA_SIGNED
    # FV_OA_header             :    1265a63        1d8  ROM_AREA_SIGNED
    # FV_OA_data               :    1265c3b      10000
    # FV_MAIN_header           :    1275e47        200  ROM_AREA_SIGNED
    # FV_MAIN_data             :    1276047     100000  ROM_AREA_SIGNED        
    for i in range(1,len(Romlayout)):
        showline = Romlayout[i].split(",")
        if len(showline) == 4:
            size = size +int(showline[2],16)
            SignChanged = 1
        else:
            if SignChanged == 1:
                partnumber = partnumber + 1
                namedata1 = 'part'+str(partnumber)
                Romlayout2.append('%s , %x, %x, ROM_AREA_SIGNED'%(namedata1,Offset,size))
            partnumber = partnumber + 1
            namedata1 = 'part'+str(partnumber)
            Romlayout2.append('%s , %x, %x'%(namedata1,int(showline[1],16),int(showline[2],16)))
            SignChanged = 0
            Offset = int(showline[1],16) + int(showline[2],16)
            size = 0
        if i == len(Romlayout) -1:
            partnumber = partnumber + 1
            namedata1 = 'part'+str(partnumber)
            Romlayout2.append('%s , %x, %x, ROM_AREA_SIGNED'%(namedata1,Offset,size))
            
    # Show after Compress data become as below.
    for i in Romlayout2:
        showline = i.split(",")
        showline[0]=showline[0].replace('.bin','')
        showline[0]=showline[0].replace('BIOS_','')
        if len(showline) == 4:
            print('{:<25}: {:>10} {:>10} {:>10}'.format(*showline))
        else:
            print('{:<25}: {:>10} {:>10}'.format(*showline))


    fd = open(OutPutName,'wb')

    memoffset = 0x100000000
    for i in range(0,len(Romlayout2)):
        memoffset = memoffset - int(Romlayout2[i].split(',')[2],16)
        # print ('%x'%memoffset)
        # print (bytes(memoffset))
        # print(struct.pack("I", memoffset))
        fd.write(struct.pack("I", memoffset))
        data2 = 0x0
        fd.write(struct.pack("I", data2))
        fd.write(struct.pack("I", int(Romlayout2[i].split(',')[1],16)))
        fd.write(struct.pack("I", int(Romlayout2[i].split(',')[2],16)))
        data2 = 0x0
        fd.write(struct.pack("I", data2))
        if re.search('ROM_AREA_SIGNED',Romlayout2[i]):
            data2 = 0x0200
        else:
            data2 = 0x0
        fd.write(struct.pack("I", data2))
    data2 = 0x0
    fd.write(struct.pack("I", data2))
    data2 = 0x0
    fd.write(struct.pack("I", data2))
    data2 = 0x0
    fd.write(struct.pack("I", data2))
    data2 = 0x0
    fd.write(struct.pack("I", data2))
    data2 = 0x0
    fd.write(struct.pack("I", data2))
    data2 = 0x0
    fd.write(struct.pack("I", data2))
    fd.close()
    return 0

def main2():
    # Script starts from here 
    if len(sys.argv) == 5: 
        inputfilename = sys.argv[1]
        BiosMapname = sys.argv[2]
        RomlayoutName = sys.argv[3]
        OutPutName = sys.argv[4]
    else:
        HelpString()
        return

    TitleString()

    BGRomaLayoutFun(inputfilename,BiosMapname,RomlayoutName,OutPutName)

    return


if __name__ == '__main__':
    sys.exit(main2())    