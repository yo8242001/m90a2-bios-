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
	print ( "\nUsage : RomAlignment.exe [PATH]SourceFile [PATH]DestinationFile [Decimal]FinalRomSize \n" )

def TitleString():
	print ( "Rom Alignment Utility %s" %ToolVersion )
	print ( " (64 Bits version)\n" )
	print ( "Copyright (c) 1985-2019, American Megatrends International LLC.\n" )
	print ( "All rights reserved. Subject to AMI licensing agreement.\n" )

def getSize(filename):
    st = os.stat(filename)
    return st.st_size

def RomAlignanmentFunction(inputfilename,OutPutName,Alignmentsize):

    # 
    # Check the out bin file is exist del it
    # 
    if not os.path.exists(inputfilename):
        print ("\nError : SourceFile(%s) not Found" %inputfilename)
        return

    File1Len1  = os.path.getsize(inputfilename)
    if File1Len1 == 0:
        print ("\nError : Size of SourceFile(%s) is 0" %inputfilename)
        return
    
    Alignmentsize = int(Alignmentsize,0)
    if Alignmentsize < File1Len1:
      print ("\nError : FinalRomSize(%lx) > size of %s(%x)" %(Alignmentsize, inputfilename, File1Len1))
      return
    
    howmanyDatacount = Alignmentsize - File1Len1

    f1 = open(inputfilename, 'rb') 
    data = f1.read()
    f = open(OutPutName, 'wb')
    f.write(data)
    if howmanyDatacount > 0:
        for i in range(0, howmanyDatacount):
            Digital_Signature = struct.pack('B',0xff) # B mean unsigned char 1 byte.
            f.write(Digital_Signature)
    f.close()
    f1.close()

    print ("\nSave to %s successfully.\n" %OutPutName)

    return

def main2():
    # Script starts from here 
    if len(sys.argv) == 4: 
        inputfilename = sys.argv[1]
        OutPutName = sys.argv[2]
        asize = sys.argv[3]
    else:
        HelpString()
        return

    TitleString()

    RomAlignanmentFunction(inputfilename,OutPutName,asize)

    return


if __name__ == '__main__':
    sys.exit(main2())    