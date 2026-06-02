#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************

import os.path
import sys

def HelpMsg():
    print("\nUsage:")
    print("    ConvertToByteArray.py <Filename1> <Filename2> ...\n")
    print("  LogoBinData.h will be generated which contains byte array of input images")
    print("  Byte array will have name as <Filename>Data[]")
    
    
def main():
    n = len(sys.argv)
    if(n <= 1):
        HelpMsg()
        return

    OutputFilePath = sys.argv[1]
    ScriptFilePath = sys.path[0]
    
    BinDataFile = open(OutputFilePath + "\\LogoBinData.h", "w+")
    BinDataFile.write("//***********************************************************************\n")
    BinDataFile.write("//*                                                                     *\n")
    BinDataFile.write("//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *\n")
    BinDataFile.write("//*                                                                     *\n")
    BinDataFile.write("//*      All rights reserved. Subject to AMI licensing agreement.       *\n")
    BinDataFile.write("//*                                                                     *\n")
    BinDataFile.write("//***********************************************************************\n")
    BinDataFile.write("/** @file LogoBinData.h\n")
    BinDataFile.write("**/\n\n")
    BinDataFile.write("#ifndef _LOGO_BIN_DATA_H_\n")
    BinDataFile.write("#define _LOGO_BIN_DATA_H_\n\n")

    for i in range (2, n):
    
        if(not os.path.exists(ScriptFilePath + "\\" + sys.argv[i])):
            print(ScriptFilePath + "\\" + sys.argv[i] + " file not found")
            continue
    
        # Gets file name alone from full path
        FileFullName = os.path.basename(sys.argv[i])
        DotIndex = FileFullName.find('.')
        FileName = FileFullName[:DotIndex]

        # Reads BMP file in binary mode
        with open(ScriptFilePath + "\\" + sys.argv[i], "rb") as ImageFile:
            myArr = bytearray(ImageFile.read())

        # Writes data as binary array in LogoBinData.h
        # Byte array name will have name as <Filename>Data[]
        Count = 0
        ArraySize = len(myArr)
        BinDataFile.write("UINT8 " + FileName + "Data[" + str(ArraySize) + "] = {\n    ")
        for Index in myArr:	
            Count += 1
	
            BinDataFile.write('0x{:02X}'.format(Index))
            if(Count != ArraySize):
	            BinDataFile.write(", ")
    
            if(Count % 12 == 0):
                BinDataFile.write("\n    ")

        BinDataFile.write("\n};\n\n")

    BinDataFile.write("#endif")
    BinDataFile.close()

if __name__ == "__main__":
   main()