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

AmiPrivateKey = 0x2192

def TitleString ():
 	print ( "Build AMI Bios Guard Header Utility V0.06") 
 	print ( "(c)2020 Copyright American Megatrends Inc\n" ) 

def getSize(filename):
    st = os.stat(filename)
    return st.st_size

def readDataFromFile (binfile, len=1):
    fd     = open(binfile, "r+b")
    fsize  = os.path.getsize(binfile)
    endnumber = 0
    for i in range(0, fsize):
        offval = i & 0xFFFFFFFF
        if (offval & 0x80000000):
            offval = fsize - (0xFFFFFFFF - offval + 1)
        fd.seek(offval)
        # bytearray = [b for b in fd.read(len)]
        value = fd.read(len)
        # value = 0
        # idx   = len - 1
        # while  idx >= 0:
        #     value = value << 8 | bytearray[idx]
        #     idx = idx - 1
        value = ord(value)
        endnumber = endnumber + value
        # print (endnumber)
    fd.close()
    return endnumber

def EmptyAmiBiosGuardHeaderFunction(OutPutName):
    f = open(OutPutName, 'wb')
    f.close()
    print ("Create the %s successfully" %OutPutName)
    return

def PatchAmiBiosGuardHeaderFunction(inifilename,OutPutName,typeimage):
    if (sys.version_info > (3, 0)):
        # Python 3 code in this block
        print ("python verison: %s "%sys.version)
        ByteTypeUpdate=bytes(typeimage, encoding = "utf-8")
    else:
        # Python 2 code in this block
        print ("python verison: %s "%sys.version)
        print (sys.version_info)
        ByteTypeUpdate=(typeimage)

    f = open(OutPutName, 'rb+')
    f.seek(0x10)
    f.write(ByteTypeUpdate)
    # /// Nee to re do the digital signaure value.
    addtype = ord(typeimage)
    print (" Patchvalue: ", str(hex(addtype)));  
    digSigdata = readDataFromFile(inifilename)
    
    digSigdata = digSigdata + AmiPrivateKey + addtype
    print (" New Digital signature: ", str(hex(digSigdata)));  
    Digital_Signature = struct.pack('i',digSigdata) # i mean integer 4 bytes.

    f.seek(0x04)
    f.write(Digital_Signature)

    f.close()
    print ("\nPatch the %s successfully" %OutPutName)

    return

def UpdateAmiBiosGuardHeaderF(inifilename,OutPutName,typeimage):
    # 
    # Show the ini file information.
    # 
    f = open(inifilename)
    lines = f.readlines()
    # print(type(lines))
    for line in lines:
        d1 = line.split(' ')
        if len(d1) == 4:
            if d1[0] == '0':
                print ("[Found Me   Type] : " + d1[0] +  " Sessions -> " +d1[3]);   
            elif d1[0] == '1':
                print ("[Found BIOS Type] : " + d1[0] +  " Sessions -> " +d1[3]);   
            elif d1[0] == '2':
                print ("[Found EC   Type] : " + d1[0] +  " Sessions -> " +d1[3]);   
            elif d1[0] == '3':
                print ("[Found OtherType] : " + d1[0] +  " Sessions -> " +d1[3]);   
            else:
                print ("[Found UnknownType] : " + d1[0] +  " Sessions -> " +d1[3]);   
    f.close() 

    # 
    # Proccess the Ami_Pfat_Digital_Signature
    # 
    # ord()
    # Format: ord(c), c: character
    # input char reture unicode
    # >>> ord('a')
    # 97    
    addtype = ord(typeimage)
    # print (type(addtype))
    # print (addtype)

    digSigdata = readDataFromFile(inifilename)
    digSigdata = digSigdata + AmiPrivateKey + addtype

    # Digital_Signature = bytearray(4)
    # struct.pack_into('i',Digital_Signature,0,digSigdata)
    # print (Digital_Signature)
    # # Follow format fmt tranf data to str list
    # pack(fmt, v1, v2, ...)
    # #
    # unpack(fmt, string)      
    # #count fmt take how many byte
    # calcsize(fmt)    
    # fmt as below setting.
    # FORMAT	C TYPE	       PYTHON TYPE	        STANDARD SIZE	NOTES
    # x	        pad byte	                          no value		
    # c	        char	       string of length 1	  1	
    # b	        signed char	   integer	              1	(3)
    # B	        unsigned char  integer	              1	(3)
    # ?	        _Bool	       bool	                  1	(1)
    # h	        short	       integer	              2	(3)
    # H	        unsigned short integer	              2	(3)
    # i	        int	           integer	              4	(3)
    # I	        unsigned int   integer	              4	(3)
    # l	        long	       integer	              4	(3)
    # L	        unsigned long  integer	              4	(3)
    # q	        long long	   integer	              8	(2), (3)
    # Q	        unsigned long  long	integer	          8	(2), (3)
    # f	        float	       float	              4	(4)
    # d	        double	       float	              8	(4)
    # s	        char[]	       string		
    # p	        char[]	       string		
    # P	        void *	       integer		            (5), (3)
    # Not1: q and Q only on 64bit OS
    # Not2: each format can had number, meant how many
    # Not3: sfomat that mean special len str list,4s meant lent 4 str list,p meant pascal str list
    # Not4: P can be tranf point that len relate work platform.
    # Not5  This meant point, 4 bytes
    Digital_Signature = struct.pack('i',digSigdata) # i mean integer 4 bytes.
    # print (Digital_Signature)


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
    # 	UINT8                      Ami_Pfat_Header_Version;       // Byte 0x10
    # 	UINT8                      Ami_Pfat_Flash_File[0x1000];   // Byte 0x11 - 0x1011
    # } AmiPfatHeaderStruct;
    s2 = getSize(inifilename)
    s2 = s2 + 0x11
    # print (hex(s2))
    # Header_Size = bytearray(4)
    # struct.pack_into('i',Header_Size,0,s2)
    Header_Size = struct.pack('i',s2) # i mean integer 4 bytes.
    # print (Header_Size)

    if (sys.version_info > (3, 0)):
        # Python 3 code in this block
        print ("python verison: %s "%sys.version)
        ByteTypeUpdate=bytes(typeimage, encoding = "utf-8")
    else:
        # Python 2 code in this block
        print ("python verison: %s "%sys.version)
        print (sys.version_info)
        ByteTypeUpdate=(typeimage)

    
    # print (ByteTypeUpdate)
    # print (type(ByteTypeUpdate))
    # str.encode(encoding=)
    # string class encode also tranf str to bye, default encoding  utf-8, 
    # >>> test = "Test"
    # >>> test.encode()
    # b'Test'
    # >>> test.encode(encoding="utf-8")
    # b'Test'

    # 
    # Check the out bin file is exist del it
    # 
    if os.path.exists(OutPutName):
        os.remove(OutPutName)

    # 
    # Update out put bin
    # 
    f = open(OutPutName, 'wb')
    f.write(Header_Size)
    f.write(Digital_Signature)

        # define AMI_PFAT_HEADER_SIGNATURE  EFI_SIGNATURE_64 ('_', 'A', 'M', 'I', 'P', 'F', 'A', 'T')
    AMI_PFAT_HEADER_SIGNATURE = ['0x5F','0x41','0x4D','0x49','0x50','0x46','0x41','0x54']
    # print (AMI_PFAT_HEADER_SIGNATURE)
    f.write(bytearray(int(i, 16) for i in AMI_PFAT_HEADER_SIGNATURE))
    f.write(ByteTypeUpdate)

    f.close()

    # 
    # Update out put bin for input ini file data.
    # 
    f = open(OutPutName, 'a+')
    f2 = open(inifilename)
    lines = f2.readlines()
    for line in lines:
        f.write(line)
    f2.close() 
    f.close()

    print ("\nBuild AMI PFAT Header successfully, and save to %s.\n" %OutPutName)

    return

def main2():
    # Script starts from here 
    if len(sys.argv) == 4: 
        inifilename = sys.argv[1]
        OutPutName = sys.argv[2]
        typeimage = sys.argv[3]
        commandarg = '/Update'
        if not os.path.exists(inifilename):
            print ("%s don't exist !!")
            return
        # print (inifilename)
        # print (OutPutName)
        # print (typeimage)
    elif len(sys.argv) == 3:    
        # Empty destination file
        commandarg = sys.argv[1]
        OutPutName = sys.argv[2]
        # print ('Empty destianation')
        # print (commandarg)
        # print (OutPutName)
    elif len(sys.argv) == 5: 
        # patch data 
        commandarg = sys.argv[1]
        inifilename = sys.argv[2]
        OutPutName = sys.argv[3]
        typeimage = sys.argv[4]
        if not os.path.exists(inifilename):
            print ("%s don't exist !!")
            return
        # print ('patch')
        # print (commandarg)
        # print (inifilename)
        # print (OutPutName)
        # print (typeimage)
    else:
        print ( "\nUsage : BuildAmiBiosGuardHeader.exe [PATH]SourceFile [PATH]DestinationFile [ImageType]Type" ) 
        print ( "\nUsage : BuildAmiBiosGuardHeader.exe /Empty [PATH]DestinationFile" )
        print ( "\nUsage : BuildAmiBiosGuardHeader.exe /Patch [PATH]SourceFile [PATH]DestinationFile [ImageType]Type" )
        return

    TitleString()

    if commandarg == '/Empty' and len(sys.argv) == 3:
        EmptyAmiBiosGuardHeaderFunction(OutPutName)
    elif commandarg == '/Patch' and len(sys.argv) == 5:
        PatchAmiBiosGuardHeaderFunction(inifilename,OutPutName,typeimage)
    elif commandarg == '/Update' and len(sys.argv) == 4:
        UpdateAmiBiosGuardHeaderF(inifilename,OutPutName,typeimage)

    return


if __name__ == '__main__':
    sys.exit(main2())    