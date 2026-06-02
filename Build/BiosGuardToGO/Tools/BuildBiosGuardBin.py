#***********************************************************************
#*                                                                     *
#*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
#*                                                                     *
#*      All rights reserved. Subject to AMI licensing agreement.       *
#*                                                                     *
#***********************************************************************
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
import BuildAmiBiosGuardHeader
import RomAlignment

BiosGuard_Verbose_Log='0'
def main2():
    parser = argparse.ArgumentParser(prog="BuildBiosGuardBin", usage="usage", description="a tool for BuildBiosGuardBin Release files!!")
    # parser.add_argument("--BiosGuardBin", action='store_true', help="Create BiosGurad Image")

    # call AmiChipsetModulePkg/BiosGuard/BiosGuardPubKeysAndBuildPSL/BuildPSLBios.bat 
    # Build/BiosMap.map 
    # Build/BuildBiosGuard 
    # 356352
    # 0x100000
    # Build/BiosGuardName2.txt
    # Build/BiosGuardHeader.ini
    # BIOSGuardSL2BIN.exe 
    # BIOSGuardPB.exe

    parser.add_argument("-m", "--MapFile", help="BiosGuardmap", default="Build\\NewTest.map")
    parser.add_argument("-w", "--WorkPath", help="Work path", default="Build\BuildBiosGuard")
    parser.add_argument("-b", "--BiosSvn", help="BiosSvn", default="356352")
    parser.add_argument("-s", "--SectionSize", help="BiosSectionSize", default="0x100000")
    parser.add_argument("-o", "--BiosGuardHeader", help="BiosGuardheader", default="Build\\BiosGuardHeader.ini")
    parser.add_argument("-t1", "--BIOSGuardSL2BIN", help="BIOSGuardSL2BIN.exe", default="BIOSGuardSL2BIN.exe")
    parser.add_argument("-t2", "--BIOSGuardPB", help="BIOSGuardPB.exe", default="BIOSGuardPB.exe")
    
    args = parser.parse_args()

    if CheckWine() == 1:
        print ("======================================================================")
        print ("Current OS Linux didn't insatll Wine ")
        print ("Exit the tool")
        print ("======================================================================")
        return

    # if args.BiosGuardBin:
    #     # Verify the input data
    #     # print ("Auto Create BiosGuard Image")
    #     # if not os.path.exists(args.PlatformFdf):
    #     #     print ("Not ind the " + args.PlatformFdf)
    #     #     print ("exit the tool")
    #     #     return
    #     CreateBiosGuardBin(args.MapFile, args.WorkPath, args.BiosSvn, args.SectionSize, args.InputFile, args.BiosGuardHeader, args.BIOSGuardSL2BIN, args.BIOSGuardPB)
    
    CreateBiosGuardBin(args.MapFile, args.WorkPath, args.BiosSvn, args.SectionSize, args.BiosGuardHeader, args.BIOSGuardSL2BIN, args.BIOSGuardPB)
    print ("======================================================================")
    print ("Exit the tool")
    print ("======================================================================")

    return

def CheckWine():
    FNULL = open(os.devnull, 'w')
    status = 0
    if platform.system() == 'Linux':
        command = "wine --version"        
        callFunctionWoConsole = subprocess.Popen(command, shell = True,stdout=subprocess.PIPE).stdout.read()
        # print (callFunctionWoConsole)
        if callFunctionWoConsole == '':
            print ("Not find wine in this OS.")
            status = 1
    return status

def launchWithoutConsole(command):
    FNULL = open(os.devnull, 'w')
    global BiosGuard_Verbose_Log
    if BiosGuard_Verbose_Log != '0':
        print (command)
    if platform.system() == 'Windows':
        #
        # subprocess.STARTUPINFO() this only work under the windows system.
        #
        startupInfo = subprocess.STARTUPINFO()
        startupInfo.dwFlags |= subprocess.STARTF_USESHOWWINDOW    
        if BiosGuard_Verbose_Log == '0':
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False, stdout=FNULL, stderr=subprocess.STDOUT)
        else:
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False)
    elif platform.system() == 'Linux':
        command = "wine cmd /c " + command
        callFunctionWoConsole = subprocess.Popen(command, shell = True)
    else:
        print ("UnKnew system didn't launch command: %s " %command)
        return
    callFunctionWoConsole.wait()
    retCode = callFunctionWoConsole.returncode
    if retCode:
        print ("retCode: %x" %retCode)
        print ("!!!! Return get Error please check %s"%command)
        callFunctionWoConsole.kill()
    return retCode

def launchWithoutWine(command):
    FNULL = open(os.devnull, 'w')
    global BiosGuard_Verbose_Log
    if BiosGuard_Verbose_Log != '0':
        print (command)    
    if platform.system() == 'Windows':
        #
        # subprocess.STARTUPINFO() this only work under the windows system.
        #
        startupInfo = subprocess.STARTUPINFO()
        startupInfo.dwFlags |= subprocess.STARTF_USESHOWWINDOW    
        if BiosGuard_Verbose_Log == '0':
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False, stdout=FNULL, stderr=subprocess.STDOUT)
        else:
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False)
    elif platform.system() == 'Linux':
        callFunctionWoConsole = subprocess.Popen(command, shell = True)
    else:
        print ("UnKnew system didn't launch command: %s " %command)
        return
    callFunctionWoConsole.wait()
    retCode = callFunctionWoConsole.returncode
    if retCode:
        print ("retCode: %x" %retCode)
        print ("!!!! Return get Error please check %s"%command)
        callFunctionWoConsole.kill()
    return retCode  

def cutrom(inputrom, outputrom, startaddress, length):
    # print ("-----------Cutrom--------------")
    # print inputrom + " " + outputrom + " " + str(hex(startaddress)) + " " + str(hex(length))
    try:
        with open(inputrom, 'rb') as f:
            f.seek(startaddress)
            chumk2 = f.read(length)
            if len(chumk2) != 0:
                with open(outputrom,'wb+') as chunk_file:
                    chunk_file.write(chumk2)
                try:
                    with open(outputrom,'wb+') as chunk_file:
                        chunk_file.write(chumk2)
                except :
                    print ("Can't create a file %s"%outputrom)
                    return 1
            else:
                print ("can't cut offset:%x len:%x at %s"%(startaddress,length,inputrom))
                return 1
    except:
        print ("can't open file :%s"%inputrom)
        return 1
    return 0

def bincopy(inputrom, inputrom2, outputrom):
    # print ("-----------Binary copy--------------")
    # print inputrom + " " + inputrom2 + " " + outputrom
    tempname = "binTemp.bin"
    if os.path.exists(tempname):
        os.remove(tempname)
    with open(inputrom, 'rb') as f:
        chumk2 = f.read()
        with open(tempname,'ab+') as chunk_file:
            chunk_file.seek(0,2)
            chunk_file.write(chumk2)
    with open(inputrom2, 'rb') as f:
        chumk2 = f.read()
        with open(tempname,'ab') as chunk_file:
            chunk_file.seek(0,2)
            chunk_file.write(chumk2)

    if os.path.exists(outputrom):
        os.remove(outputrom)

    try:
        shutil.copyfile(tempname, outputrom)
        # print("File copied successfully.") 
    # If source and destination are same 
    except shutil.SameFileError: 
        print("Source and destination represents the same file.") 
    # If destination is a directory. 
    except IsADirectoryError: 
        print("Destination is a directory.") 
    # If there is any permission issue 
    except PermissionError: 
        print("Permission denied.") 
    # For other errors 
    except: 
        print("Error occurred while copying file.") 
    os.remove(tempname)

    return

def bincopy3(inputrom, inputrom2, inputrom3,  outputrom):
    # print ("-----------Binary3 copy--------------")
    # print inputrom + " " + inputrom2 + " " + inputrom3 + " " + outputrom
    tempname = "binTemp.bin"
    if os.path.exists(tempname):
        os.remove(tempname)
    with open(inputrom, 'rb') as f:
        chumk2 = f.read()
        with open(tempname,'ab+') as chunk_file:
            chunk_file.seek(0,2)
            chunk_file.write(chumk2)
    with open(inputrom2, 'rb') as f:
        chumk2 = f.read()
        with open(tempname,'ab') as chunk_file:
            chunk_file.seek(0,2)
            chunk_file.write(chumk2)
    with open(inputrom3, 'rb') as f:
        chumk2 = f.read()
        with open(tempname,'ab') as chunk_file:
            chunk_file.seek(0,2)
            chunk_file.write(chumk2)    

    if os.path.exists(outputrom):
        os.remove(outputrom)

    shutil.copyfile(tempname, outputrom)
    os.remove(tempname)

    return

def delfile(filename):
    if os.path.exists(filename):
        os.remove(filename)
    # else:
    #     print ("Del file " + filename +" did not exists !!")
    return

def is_number(num):
  pattern = re.compile(r'^[0][xX][0-9a-fA-F]+$|^[0-9a-fA-F]+$|^[0-9]+$')
  result = pattern.match(num)
  if result:
    return True
  else:
    return False

def CreateBiosGuardBin(MapFile, WORKING_PATH, BIOS_SVN, FlashSectionSize, BiosGuardHeader, BiosGuardSl2Bin, BiosGuardPb):
    print ("======================================================================")
    print ("= Create BiosGuard Image!!                                           =")
    print ("= This tool will call windows app tool. In Linux system that need    =")
    print ("= install the wine for launch the windows tools.                     =")
    print ("======================================================================")
    BiosGuardHeaderData = list()
    MapFileData = list()

    BiosGuardHeaderData.append("AMI_BIOS_GUARD_FLASH_CONFIGURATIONS")
    FlashSectionSize = int(FlashSectionSize,16)
    SIGNATURE_SIZE=256
    SHA_FULL_IMAGE_SUPPORT=0x2
    BackUpAddress=0x0
    GENSIGNATURE_PATH=""
    GENSIGNATURE_PATH2=""
    global BiosGuard_Verbose_Log

    BIOS_GUARD_SL2BIN=WORKING_PATH+"/"+BiosGuardSl2Bin
    BIOS_GUARD_PB=WORKING_PATH+"/"+BiosGuardPb
    BIOS_GUARD_CRYPTCON="AmiModulePkg/BiosGuard/Tools/BiosGuardCryptoCon"

    # Check the input data exist
    if not os.path.exists(MapFile):
        print ("Not find %s" %MapFile)
        print ("exit the tool")
        return
    

    f = open("Build/BiosGuardVariable.txt")
    data = f.readlines()
    # print (data)
    f.close()
    for line in data:
        tempdata = line.split()
        print (tempdata)
        # print len(tempdata)
        if len(tempdata) == 1:
            continue
        if tempdata[0] == "PlatformID":
            BIOS_GUARD_PLAT_ID=tempdata[1]
        elif tempdata[0] == "BiosGuardPriKey":
            PRIVATE_KEY_FILENAME=tempdata[1]
        elif tempdata[0] == "FwCapsuleImageAlign":
            if (tempdata[1].find("0x") == -1) and (tempdata[1].find("0X") == -1):
                FWCAPSULE_IMAGE_ALIGN= int(tempdata[1])
            else:
                FWCAPSULE_IMAGE_ALIGN= int(tempdata[1],16)
        elif tempdata[0] == "UseFTU":
            UseFTU= tempdata[1]
 
        elif tempdata[0] == "GenSignatureSupport":
            GENSIGNATURE_PATH= tempdata[1]
        elif tempdata[0] == "GenSignatureSupport2":
            GENSIGNATURE_PATH2= tempdata[1]
        elif tempdata[0] == "BiosGuard_Cryptocon_Location":
            BIOS_GUARD_CRYPTCON= tempdata[1]
        elif tempdata[0] == "ShaFullImageSupport":
            SHA_FULL_IMAGE_SUPPORT= int(tempdata[1])
        elif tempdata[0] == "BiosGuard_Verbose_Log":
            BiosGuard_Verbose_Log= tempdata[1]
 
    #
    # Check loca pri key or use HSM that need GenSignatureSupport exist.
    #
    if os.path.exists(PRIVATE_KEY_FILENAME):
        print ("Find that private key %s"%PRIVATE_KEY_FILENAME)
    else:
        if not os.path.exists(GENSIGNATURE_PATH):
            # print ("No Find that GENSIGNATURE_PATH %s"%GENSIGNATURE_PATH)
            print ("WARNING!!! Missing RSA private key '$(BIOS_GUARD_PRIKEY)")
            print ("WARNING!!! Missing GenSignature support '$(BIOS_GUARD_GEN_SIGNATURE)")
            print ("To sign BIOS image, so BIOS Guard binary don't be generated")
            return
        if not os.path.exists(GENSIGNATURE_PATH2):
            # print ("No Find that GENSIGNATURE_PATH2 %s"%GENSIGNATURE_PATH2)
            print ("WARNING!!! Missing RSA private key '$(BIOS_GUARD_PRIKEY)")
            print ("WARNING!!! Missing GenSignature support '$(BIOS_GUARD_GEN_SIGNATURE2)")
            print ("To sign BIOS image, so BIOS Guard binary don't be generated")
            return

    #Define_Flash_Type
    MeType=0
    BiosType=1
    EcType=2
    OthersType=3

    BIOS_GUARD_SL_FILE="AmiBiosGuardSL"
    BIOS_GUARD_SCRIPT_HDR=WORKING_PATH+"/BiosGuardCertHeader.bin"
    # BIOS_GUARD_PLAT_ID=SKYLAKE
    BIOS_GUARD_UPDATEPKG_FILENAME="update_package.BiosGuard"
    BIOS_GUARD_SIGNATURE_FILENAME=".out_PfatCer"
    BIOS_GUARD_INTREGRATION_ROM=WORKING_PATH+"/AMIBiosGuard.bin"
    AMI_BIOS_GUARD_HEADER=WORKING_PATH+"/AmiBiosGuardHeader.bin"
    
    f = open(MapFile)
    lines = f.readlines()
    f.close()
    for line in lines:
        MapFileData.append(line)

    # BUILD_MEBIOS_REGION_ROM_FIRST_FV big loop
    # BUILD_MEBIOS_REGION_ROM_REMAINDER
    # print (MapFileData)
    for FV_Number in range(0, len(MapFileData)):
        tempdata = MapFileData[FV_Number].split()
        print ("\n============== Now process (%d) ===================="%FV_Number)
        print (tempdata)
        if len(tempdata) < 0x06:
            continue
        MiscType=tempdata[0]
        # MiscType=str(BiosType)
        ROM_PRIORITY=tempdata[1]
        FlashCMD=tempdata[2]
        FV_StartingAddress=int(tempdata[3],16)
        FV_Length=int(tempdata[4],16)
        FV_UpdateAddress=int(tempdata[5],16)
        SkipOn = 0
        
        # print ("ROM_PRIORITY: %s"%ROM_PRIORITY)
        # print ("FlashCMD: %s"%FlashCMD)
        # print ("FV_StartingAddress: %x"%FV_StartingAddress)
        # print ("FV_UpdateAddress: %x"%FV_UpdateAddress)
        # print ("FV_Length: %x"%FV_Length)
        if FV_Length & 0xfff != 0:
            print ("Error:Length must align with 4KB size input length :%x "%FV_Length)
            continue
        ScriptFilePath = ""
        if len(tempdata) == 7:
            if is_number(tempdata[6]):
                BackUpAddress=int(tempdata[6],16)
            else:
                tempdata2 = tempdata[6].split('@')
                if tempdata2[0].lower == "skip":
                    if len(tempdata2) >= 3:
                        SkipOffset = int(tempdata2[1],16)
                        SkipLength = int(tempdata2[2],16)
                        SkipOn = 1
                        print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
                elif tempdata2[0].lower == "scriptpath":
                    ScriptFilePath = tempdata2[1] 
                    print ("ScriptPath:%s"%ScriptFilePath)

        if len(tempdata) == 8:
            if is_number(tempdata[6]):
                BackUpAddress=int(tempdata[6],16)
            else:
                tempdata2 = tempdata[6].split('@')
                if tempdata2[0].lower == "skip":
                    if len(tempdata2) >= 3:
                        SkipOffset = int(tempdata2[1],16)
                        SkipLength = int(tempdata2[2],16)
                        SkipOn = 1
                        print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
                elif tempdata2[0].lower == "scriptpath":
                    ScriptFilePath = tempdata2[1] 
                    print ("ScriptPath:%s"%ScriptFilePath)
            tempdata2 = tempdata[7].split('@')
            if tempdata2[0].lower == "skip":
                if len(tempdata2) >= 3:
                    SkipOffset = int(tempdata2[1],16)
                    SkipLength = int(tempdata2[2],16)
                    SkipOn = 1
                    print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
            elif tempdata2[0].lower == "scriptpath":
                ScriptFilePath = tempdata2[1] 
                print ("ScriptPath:%s"%ScriptFilePath)

        if len(tempdata) == 9:
            if is_number(tempdata[6]):
                BackUpAddress=int(tempdata[6],16)
            else:
                tempdata2 = tempdata[6].split('@')
                if tempdata2[0].lower == "skip":
                    if len(tempdata2) >= 3:
                        SkipOffset = int(tempdata2[1],16)
                        SkipLength = int(tempdata2[2],16)
                        SkipOn = 1
                        print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
                elif tempdata2[0].lower == "scriptpath":
                    ScriptFilePath = tempdata2[1] 
                    print ("ScriptPath:%s"%ScriptFilePath)
            tempdata2 = tempdata[7].split('@')
            if tempdata2[0].lower == "skip":
                if len(tempdata2) >= 3:
                    SkipOffset = int(tempdata2[1],16)
                    SkipLength = int(tempdata2[2],16)
                    SkipOn = 1
                    print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
            elif tempdata2[0].lower == "scriptpath":
                ScriptFilePath = tempdata2[1] 
                print ("ScriptPath:%s"%ScriptFilePath)
            tempdata2 = tempdata[8].split('@')
            if tempdata2[0].lower == "skip":
                if len(tempdata2) >= 3:
                    SkipOffset = int(tempdata2[1],16)
                    SkipLength = int(tempdata2[2],16)
                    SkipOn = 1
                    print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
            elif tempdata2[0].lower == "scriptpath":
                ScriptFilePath = tempdata2[1] 
                print ("ScriptPath:%s"%ScriptFilePath)

            # print ("BackUpAddress: %x"%BackUpAddress)

        if SkipOn == 1:
            SkipEndOffset = SkipOffset + SkipLength

        ScriptFilePath = ScriptFilePath.replace("\\","/")
        if ScriptFilePath != "":
            if not os.path.exists(ScriptFilePath):
                print ("Error: Can't find input :%s "%ScriptFilePath)
                continue

        # start do the SETUP_PARAMETERS
        BuildAmiBiosGuardHeader.EmptyAmiBiosGuardHeaderFunction(AMI_BIOS_GUARD_HEADER)
        BuildAmiBiosGuardHeader.EmptyAmiBiosGuardHeaderFunction(BIOS_GUARD_INTREGRATION_ROM)

        INPUT_BIOS_IMAGE = ROM_PRIORITY
        # print (INPUT_BIOS_IMAGE)
        name = INPUT_BIOS_IMAGE.replace("\\","/")
        name = name.split("/")
        Outputname = name[-1]
        # print (Outputname)
        ROM_PRIORITY = Outputname
        # print ("ROM_PRIORITY:%s "%ROM_PRIORITY)
        print ("INPUT_BIOS_IMAGE:%s "%INPUT_BIOS_IMAGE)
        print ("")

        if not os.path.exists(INPUT_BIOS_IMAGE):
            print ("Error:INPUT_BIOS_IMAGE isn't found, please check the %s" %INPUT_BIOS_IMAGE)
            continue

        datsize = os.path.getsize(INPUT_BIOS_IMAGE)
        FinallyBGBinSize = datsize + 0x80000
        TempCount = FinallyBGBinSize & 0xffff
        TempCount = 0x10000 - TempCount
        FinallyBGBinSize = FinallyBGBinSize + TempCount

        # :SETUP_PARAMETERS
        # REM This will cut the source bin file form FV_startingAddress and Length.
        cutrom(INPUT_BIOS_IMAGE, WORKING_PATH+'/'+ROM_PRIORITY, FV_StartingAddress, FV_Length)
        # print ("cut the rom name %s"%ROM_PRIORITY)
        # %CUTROM% %INPUT_BIOS_IMAGE% %ROM_PRIORITY% %FV_StartingAddress% %FV_Length%
        # REM Change the FV_StartingAddress to FV_UpdateAddress.
        # REM After that below scripte will update cut data to FV_UpdateAddress
        FV_StartingAddress=FV_UpdateAddress
        # HeaderBackupAddress=FV_StartingAddress+FV_Length-0x1000
        FlashRemainderSize=FV_Length%FlashSectionSize
        SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE=FlashSectionSize-0x1000
        START_COUNT=0
        NoRemainderCount=FV_Length/FlashSectionSize
        NoRemainderCount = int(NoRemainderCount)
        if NoRemainderCount > 0:
            NoRemainderCount-=1
            SKIP_CUT_ROM=1
        else :
            SKIP_CUT_ROM=0
        if  FlashRemainderSize == 0:
            END_COUNT=FV_Length/FlashSectionSize-1
            # print ("tranf back to int")
            END_COUNT = int(END_COUNT)
        else :
            END_COUNT=FV_Length/FlashSectionSize
            # print ("tranf back to int")
            END_COUNT = int(END_COUNT)
        END_OF_SIZE=FV_StartingAddress+FV_Length
        BACKUP_END_OF_SIZE=BackUpAddress+FV_Length
        # print ("START_COUNT:%x "%START_COUNT)
        # print ("END_COUNT:%x "%END_COUNT)
        # print ("END_OF_SIZE:%x "%END_OF_SIZE)
        # print ("BACKUP_END_OF_SIZE:%x "%BACKUP_END_OF_SIZE)
        # print ("FlashSectionSize:%x "%FlashSectionSize)
        # print ("FlashRemainderSize:%x "%FlashRemainderSize)
        #
        # Next will ref the FV data to split to each Block data.
        # Create biosguard scripte data then run the BiosGuard tools
        # Get the each Biosguard sign block data.
        #
        while True:
            # :AutoBuildBiosGuardSL
            START_FLASH_SECTION=START_COUNT*FlashSectionSize
            # START_FLASH_SECTION_IN_MB=START_FLASH_SECTION/FlashSectionSize
            FLASH_ROM=WORKING_PATH+'/'+"AMI_" + str(int(START_COUNT)) + ".rom"
            PSL_OUT_FILENAME=WORKING_PATH+"/AmiBiosGuardPSLOutput_" + str(int(START_COUNT)) + ".bin"
            FLASH_ROM_OUTPUT_FILENAME=WORKING_PATH+"/ABiosGuard" + str(int(START_COUNT)) + ".bin"
            SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE=FV_StartingAddress
            SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS=BackUpAddress
            CURRENT_SIZE=START_COUNT+1
            CURRENT_SIZE*=FlashSectionSize
            CURRENT_SIZE-=0x1000
            # print ("SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE:%x "%SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE)
            # print ("SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS:%x "%SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS)
            # print ("CURRENT_SIZE:%x "%CURRENT_SIZE)
            # print ("SKIP_CUT_ROM:%x "%SKIP_CUT_ROM)
            if SKIP_CUT_ROM == 1:
                if NoRemainderCount >= START_COUNT:
                    cutrom(WORKING_PATH+'/'+ROM_PRIORITY, FLASH_ROM, START_FLASH_SECTION, FlashSectionSize)
                    # %CUTROM% %ROM_PRIORITY% %FLASH_ROM% %START_FLASH_SECTION% %FlashSectionSize%
                    SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE+=CURRENT_SIZE
                    SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS+=CURRENT_SIZE
                else :
                    cutrom(WORKING_PATH+'/'+ROM_PRIORITY, FLASH_ROM, START_FLASH_SECTION, FlashRemainderSize)
                    # %CUTROM% %ROM_PRIORITY% %FLASH_ROM% %START_FLASH_SECTION% %FlashRemainderSize%
                    SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE=END_OF_SIZE-0x1000
                    SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE=FlashRemainderSize-0x1000
                    SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS=BACKUP_END_OF_SIZE-0x1000
            else:
                FLASH_ROM=WORKING_PATH+'/'+ROM_PRIORITY
                SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE=END_OF_SIZE-0x1000
                SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE=FlashRemainderSize-0x1000
                SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS=BACKUP_END_OF_SIZE-0x1000
            # print ("---------------------------")
            # print ("SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE:%x "%SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE)
            # print ("SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE:%x "%SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE)
            # print ("SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS:%x "%SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS)
            TempPslData = list()
            TempPslData.append("begin")
            TempPslData.append("// Set up initial values for update process")
            TempPslData.append("// FLASH_ROM: %s "%(FLASH_ROM))
            TempPslData.append("// F0 BoardFlash Address: %s "%(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
            TempPslData.append("// B0 InData address: %s "%(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))
            TempPslData.append("// FV_StartingAddress %s " %(str(hex(FV_StartingAddress))))
            TempPslData.append("// START_COUNT %s " %(str(hex(START_COUNT))))
            TempPslData.append("// END_COUNT %s " %(str(hex(END_COUNT))))
            TempPslData.append("// NoRemainderCount %s " %(str(hex(NoRemainderCount))))
            TempPslData.append(" ")
            TempPslData.append("  set F0 %s; Total ROM size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
            TempPslData.append("  set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))

            # #
            # # This will use the Image offset 0x44 recode Bios Start address.
            # #
            # TempPslData.append("  set F0 0x44")
            # TempPslData.append("  read B1 F0 2; read one byte from F0")
            # TempPslData.append("  loadword I8 B1; load one byte from B1 to I0")
            # TempPslData.append("  shiftl I8 12; shift left I0 in 12 bit 0x000")
            # TempPslData.append("  set I9 I8")
            # TempPslData.append("  add I9 %s" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
            # TempPslData.append("  set F0 I9; Total ROM size")


            TempPslData.append("  set I0 0; the offset count")
            TempPslData.append("  set I1 0x1000; the FLASH BLOCK SIZE")
            TempPslData.append("  set I2 0; Erase error count")
            TempPslData.append("  set I3 0; Write error count")
            TempPslData.append("  set I4 3; Max errors")
            TempPslData.append("  set I5 0; Error Code Buffer")
            TempPslData.append("  set I6 0; Read error count")

            if BackUpAddress != 0 :
                print ("---Start process BackUp update ---")
                TempPslData.append(" ")
                TempPslData.append("    // OriginAddress %s " %(str(hex(FV_UpdateAddress))))
                TempPslData.append("    // BackUpAddress %s " %(str(hex(BackUpAddress))))
                TempPslData.append("    // SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS %s " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS))))
                TempPslData.append("    // SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE %s " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))
                TempPslData.append("    ")
                TempPslData.append("    rdts I7; Read TopSwap Status ")
                TempPslData.append("    compare I7 1; Check if TopSwap is set ")
                TempPslData.append("    je _change_top_swap; TopSwap is set, goto update flash data flow ")

                TempPslData.append("    set F0 %s; Total ROM size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS))))
                TempPslData.append("    set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))

                # #
                # # This will use the Image offset 0x44 recode Bios Start address.
                # #
                # TempPslData.append("    set F0 0x44")
                # TempPslData.append("    read B1 F0 2; read one byte from F0")
                # TempPslData.append("    loadword I8 B1; load one byte from B1 to I0")
                # TempPslData.append("    shiftl I8 12; shift left I0 in 12 bit 0x000")
                # TempPslData.append("    set I9 I8")
                # TempPslData.append("    add I9 %s" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS))))
                # TempPslData.append("    set F0 I9; Total ROM size")


                TempPslData.append("    jmp _read2;")

                TempPslData.append("   ")
                TempPslData.append("_read_retry_label2:  ")
                TempPslData.append("    add I6 1; increment the read retries count ")
                TempPslData.append("    compare I6 I4; compare read retries count to max retries ")
                TempPslData.append("    jge _read_error_label2 ")
                TempPslData.append("    jmp _read2; if error START_COUNT is smaller than Max errors jump to read")

                TempPslData.append("   ")
                TempPslData.append("_erase_retry_label2:  ")
                TempPslData.append("    add I2 1; increment the erase retries count ")
                TempPslData.append("    compare I2 I4; compare erase retries count to max retries ")
                TempPslData.append("    jge _erase_error_label2 ")
                TempPslData.append("    jmp _erase2; if error START_COUNT is smaller than Max errors jump to erase ")

                TempPslData.append("   ")
                TempPslData.append("_write_retry_label2: ")
                TempPslData.append("    add I3 1; increment the write retries count ")
                TempPslData.append("    compare I3 I4; compare write retries count to max retries ")
                TempPslData.append("    jge _write_error_label2 ")
                TempPslData.append("    jmp _write2; if error START_COUNT is smaller than Max errors jump to write")

                TempPslData.append("   ")
                TempPslData.append("_loop2: ")

                TempPslData.append("   ")
                TempPslData.append("_read2: ")
                TempPslData.append("    read B1 F0 I1; read block 4KB ")
                TempPslData.append("    rdsts I5; read the HW status into I5 ")
                TempPslData.append("    compare I5 0; ")
                TempPslData.append("    jne _read_retry_label2; if HW status != 0 jump to retry ")
                TempPslData.append("    compare B0 B1 I1; compare B0 vs B1 ")    
                TempPslData.append("    je _skip_erase_and_write2; if B0 == B1 skip erase and write ")  

                TempPslData.append("   ")
                TempPslData.append("_erase2: ")
                TempPslData.append("    eraseblk F0; erase block 4KB ")
                TempPslData.append("    rdsts I5; read the HW status into I5 ")
                TempPslData.append("    compare I5 0; ")
                TempPslData.append("    jne _erase_retry_label2; if HW status != 0 jump to retry ")

                TempPslData.append("   ")
                TempPslData.append("_write2: ")
                TempPslData.append("    write F0 B0 I1; write block ")
                TempPslData.append("    rdsts I5; read the HW status into I5 ")
                TempPslData.append("    compare I5 0; ")
                TempPslData.append("    jne _write_retry_label2; if HW status != 0 jump to retry  ")

                TempPslData.append("   ")
                TempPslData.append("_skip_erase_and_write2: ")
                TempPslData.append("    add I0 I1; increment offset ")

                TempPslData.append("   ")
                TempPslData.append("    // check if we reached the end of the buffer. We can't increment F0.offset and B0.offset to be more than BIOS size. ")
                if SKIP_CUT_ROM == 1:
                    if NoRemainderCount >= START_COUNT:
                        TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashSectionSize))))
                        TempPslData.append("    jge _end2; if the count is greater or equal to %s then complete  " %(str(hex(FlashSectionSize))))
                    else :
                        TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                        TempPslData.append("    jge _end2; if the count is greater or equal to %s then complete  " %(str((FlashRemainderSize))))
                else:
                    TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                    TempPslData.append("    jge _end2; if the count is greater or equal to %s then complete  " %(str(hex(FlashRemainderSize))))

                TempPslData.append("   ")
                TempPslData.append("    //Sub 4KB to offsets ")
                TempPslData.append("    sub F0 I1; Decrement flash offset ")
                TempPslData.append("    sub B0 I1; Decrement buffer offset ")
                TempPslData.append("    jmp _loop2; work on the next block ")

                TempPslData.append("   ")
                TempPslData.append("_read_error_label2: ")
                TempPslData.append("    set If 1; set error in If ")
                TempPslData.append("    jmp _end2; ")

                TempPslData.append("   ")
                TempPslData.append("_erase_error_label2: ")
                TempPslData.append("    set If 2; set error in If ")
                TempPslData.append("    jmp _end2; ")

                TempPslData.append("   ")
                TempPslData.append("_write_error_label2: ")
                TempPslData.append("    set If 3; set error in If ")

                TempPslData.append(" ")
                TempPslData.append("_end2: ")
                TempPslData.append("    set If 0; set error = 0 if success ")


            if END_COUNT >= 1:
                if START_COUNT == 0:
                    if UseFTU.lower() == "true":
                        TempPslData.append("   ")
                        TempPslData.append("    ; --- Setting TopSwap bit ---")
                        TempPslData.append("    setts; ")
                        TempPslData.append("   ")

            else:
                if UseFTU.lower() == "true":
                    TempPslData.append("   ")
                    TempPslData.append("    ; --- Setting TopSwap bit ---")
                    TempPslData.append("    setts; ")
                    TempPslData.append("   ")

            
            TempPslData.append("_change_top_swap: ")

            TempPslData.append("  set F0 %s; Total ROM size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
            TempPslData.append("  set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))

            # #
            # # This will use the Image offset 0x44 recode Bios Start address.
            # #
            # TempPslData.append("  set F0 0x44")
            # TempPslData.append("  read B1 F0 2; read one byte from F0")
            # TempPslData.append("  loadword I8 B1; load one byte from B1 to I0")
            # TempPslData.append("  shiftl I8 12; shift left I0 in 12 bit 0x000")
            # TempPslData.append("  set I9 I8")
            # TempPslData.append("  add I9 %s" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
            # TempPslData.append("  set F0 I9; Total ROM size")

            TempPslData.append("  set I0 0; the offset count")
            TempPslData.append("  set I1 0x1000; the FLASH BLOCK SIZE")
            TempPslData.append("  set I2 0; Erase error count")
            TempPslData.append("  set I3 0; Write error count")
            TempPslData.append("  set I4 3; Max errors")
            TempPslData.append("  set I5 0; Error Code Buffer")
            TempPslData.append("  set I6 0; Read error count")

            # REM  =================================================================
            # REM     Normal Flash update process
            # REM  =================================================================
            TempPslData.append(" ")
            TempPslData.append("  ; ------------------------------------------------------------ ")
            TempPslData.append("  ; ------- Normal Flash update process ------ ")
            TempPslData.append("  ; ------------------------------------------------------------ ")
            TempPslData.append(" ")            

            TempPslData.append("  jmp _read;")

            TempPslData.append(" ")
            TempPslData.append("_read_retry_label:  ")
            TempPslData.append("  add I6 1; increment the read retries count ")
            TempPslData.append("  compare I6 I4; compare read retries count to max retries ")
            TempPslData.append("  jge _read_error_label ")
            TempPslData.append("  jmp _read; if error START_COUNT is smaller than Max errors jump to read")

            TempPslData.append(" ")
            TempPslData.append("_erase_retry_label:  ")
            TempPslData.append("  add I2 1; increment the erase retries count ")
            TempPslData.append("  compare I2 I4; compare erase retries count to max retries ")
            TempPslData.append("  jge _erase_error_label ")
            TempPslData.append("  jmp _erase; if error START_COUNT is smaller than Max errors jump to erase ")

            TempPslData.append(" ")
            TempPslData.append("_write_retry_label: ")
            TempPslData.append("  add I3 1; increment the write retries count ")
            TempPslData.append("  compare I3 I4; compare write retries count to max retries ")
            TempPslData.append("  jge _write_error_label ")
            TempPslData.append("  jmp _write; if error START_COUNT is smaller than Max errors jump to write")

            TempPslData.append(" ")
            TempPslData.append("_loop: ")

            TempPslData.append(" ")
            TempPslData.append("_read: ")
            TempPslData.append("  read B1 F0 I1; read block 4KB ")
            TempPslData.append("  rdsts I5; read the HW status into I5 ")
            TempPslData.append("  compare I5 0; ")
            TempPslData.append("  jne _read_retry_label; if HW status != 0 jump to retry ")
            TempPslData.append("  compare B0 B1 I1; compare B0 vs B1 ")    
            TempPslData.append("  je _skip_erase_and_write; if B0 == B1 skip erase and write ")  

            TempPslData.append(" ")
            TempPslData.append("_erase: ")
            TempPslData.append("  eraseblk F0; erase block 4KB ")
            TempPslData.append("  rdsts I5; read the HW status into I5 ")
            TempPslData.append("  compare I5 0; ")
            TempPslData.append("  jne _erase_retry_label; if HW status != 0 jump to retry ")

            TempPslData.append(" ")
            TempPslData.append("_write: ")
            if SkipOn == 1:
                TempPslData.append("  ;Skip offset %s - %s "%(str(hex(SkipOffset)), str(hex(SkipEndOffset))))
                TempPslData.append("  ;Skip length %s"%(str(hex(SkipLength))))
                TempPslData.append("  compare F0 %s; "%str(hex(SkipEndOffset)))
                TempPslData.append("  jge _writec; ")
                TempPslData.append("  compare F0 %s; "%str(hex(SkipOffset)))
                TempPslData.append("  jl _writec; ")
                TempPslData.append("  jmp _skip_erase_and_write; ")
                TempPslData.append("_writec: ")

            TempPslData.append("  write F0 B0 I1; write block ")
            TempPslData.append("  rdsts I5; read the HW status into I5 ")
            TempPslData.append("  compare I5 0; ")
            TempPslData.append("  jne _write_retry_label; if HW status != 0 jump to retry  ")

            TempPslData.append(" ")
            TempPslData.append("_skip_erase_and_write: ")
            TempPslData.append("  add I0 I1; increment offset ")

            TempPslData.append(" ")
            TempPslData.append("  // check if we reached the end of the buffer. We can't increment F0.offset and B0.offset to be more than BIOS size. ")
            if SKIP_CUT_ROM == 1:
                if NoRemainderCount >= START_COUNT:
                    TempPslData.append("  compare I0 %s; compare count with BIOS image size " %(str(hex(FlashSectionSize))))
                    TempPslData.append("  jge _end; if the count is greater or equal to %s then complete  " %(str(hex(FlashSectionSize))))
                else :
                    TempPslData.append("  compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                    TempPslData.append("  jge _end; if the count is greater or equal to %s then complete  " %(str((FlashRemainderSize))))
            else:
                TempPslData.append("  compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                TempPslData.append("  jge _end; if the count is greater or equal to %s then complete  " %(str(hex(FlashRemainderSize))))

            TempPslData.append(" ")
            TempPslData.append("  //Sub 4KB to offsets ")
            TempPslData.append("  sub F0 I1; Decrement flash offset ")
            TempPslData.append("  sub B0 I1; Decrement buffer offset ")
            TempPslData.append("  jmp _loop; work on the next block ")

            TempPslData.append(" ")
            TempPslData.append("_read_error_label: ")
            TempPslData.append("  set If 1; set error in If ")
            TempPslData.append("  jmp _end; ")

            TempPslData.append(" ")
            TempPslData.append("_erase_error_label: ")
            TempPslData.append("  set If 2; set error in If ")
            TempPslData.append("  jmp _end; ")

            TempPslData.append(" ")
            TempPslData.append("_write_error_label: ")
            TempPslData.append("  set If 3; set error in If ")

            TempPslData.append(" ")
            TempPslData.append("_end: ")
            TempPslData.append("  set If 0; set error = 0 if success ")

            if END_COUNT >= 1:
                if START_COUNT == END_COUNT:
                    if UseFTU.lower() == "true":
                        TempPslData.append(" ")
                        TempPslData.append("  ; --- Clear TopSwap bit ---")
                        TempPslData.append("  clearts; ")
                        TempPslData.append(" ")
            else:
                if UseFTU.lower() == "true":
                    TempPslData.append(" ")
                    TempPslData.append("  ; --- Clear TopSwap bit ---")
                    TempPslData.append("  clearts; ")
                    TempPslData.append(" ")

            # if UseFTU.lower() == "true":
            #     TempPslData.append(" ")
            #     TempPslData.append("  ; --- Clear TopSwap bit ---")
            #     TempPslData.append("  clearts; ")
            #     TempPslData.append(" ")

            TempPslData.append(" ")
            TempPslData.append("end ")
            
            if not os.path.exists(ScriptFilePath):
                name2 = WORKING_PATH+'/'+BIOS_GUARD_SL_FILE+"_"+str(int(START_COUNT))+".psl"
                f = open(name2, "w+")
                for line in TempPslData:
                    f.write(line + "\n")
                f.close()
            else:
                if START_COUNT == 0:
                    name2 = ScriptFilePath
                else:
                    if ScriptFilePath.find('.') != -1:
                        name2 = ScriptFilePath.split('.')[:-1]
                        extfile = ScriptFilePath.split('.')[-1]
                        name2 = '.'.join(name2)
                        name2 = name2 + "_" + str(int(START_COUNT)) + "." + extfile
                    else:
                        name2 = ScriptFilePath + "_" + str(START_COUNT) 
            if not os.path.exists(name2):
                print ("====================== ERROR ===========================")
                print ("= ERROR can't find this file %s"%name2)
                print ("= Need to provide mutil script psl files")
                print ("= If input lenght big then BiosSectionSize")
                print ("= Tool will auto search script name add _1")
                print ("= example:")
                print ("= input scripte file path AmiModulePkg\mcu.psl")
                print ("= when need deal next Block data search AmiModulePkg\mcu_1.psl")
                print ("= next will be AmiModulePkg\mcu_2.psl etc")
                print ("====================== ERROR ===========================")
                break

            name = WORKING_PATH+"/AmiBiosGuard_"+str(FV_Number) + '_' +ROM_PRIORITY + "_"+ BIOS_GUARD_SL_FILE+"_"+str(int(START_COUNT))+".txt"
            f = open(name, "w+")
            for line in TempPslData:
                f.write(line + "\n")
            f.close()

            tempcmd = BIOS_GUARD_SL2BIN + ' ' + name2 +" " + PSL_OUT_FILENAME
            print (tempcmd)
            launchWithoutConsole(tempcmd)
            # %BIOS_GUARD_SL2BIN%  %BIOS_GUARD_SL_FILE%_%START_FLASH_SECTION_IN_MB%M.psl  %PSL_OUT_FILENAME%
            tempcmd = BIOS_GUARD_PB + " -script " + PSL_OUT_FILENAME +" -data " + FLASH_ROM + " -package " + BIOS_GUARD_UPDATEPKG_FILENAME + " -use_sfam true -bios_svn " + BIOS_SVN + " -platform_id " + BIOS_GUARD_PLAT_ID + " -gfx_mitigation_dis true -use_ftu " + UseFTU
            print (tempcmd)
            launchWithoutConsole(tempcmd)
            # %BIOS_GUARD_PB% -script %PSL_OUT_FILENAME% -data %FLASH_ROM% -package %BIOS_GUARD_UPDATEPKG_FILENAME% -use_sfam true -bios_svn %BIOS_SVN% -platform_id %BIOS_GUARD_PLAT_ID% -gfx_mitigation_dis true -use_ftu %UseFTU%
            if not os.path.exists(GENSIGNATURE_PATH):
                tempcmd = BIOS_GUARD_CRYPTCON + " -z -k " + PRIVATE_KEY_FILENAME + " -f " + BIOS_GUARD_UPDATEPKG_FILENAME + " -s"
            else:
                tempcmd = GENSIGNATURE_PATH + " " + BIOS_GUARD_UPDATEPKG_FILENAME + " .out_PfatCer"
            print (tempcmd)
            launchWithoutWine(tempcmd)
            # %BIOS_GUARD_CRYPTCON% -z -k %PRIVATE_KEY_FILENAME% -f %BIOS_GUARD_UPDATEPKG_FILENAME% -s
            bincopy3(BIOS_GUARD_UPDATEPKG_FILENAME,BIOS_GUARD_SCRIPT_HDR,BIOS_GUARD_SIGNATURE_FILENAME, FLASH_ROM_OUTPUT_FILENAME)
            # copy /b %BIOS_GUARD_UPDATEPKG_FILENAME% + %BIOS_GUARD_SCRIPT_HDR% + %BIOS_GUARD_SIGNATURE_FILENAME% %FLASH_ROM_OUTPUT_FILENAME%
            delfile(".out_key")
            delfile(".out_PfatCer")
            delfile(BIOS_GUARD_UPDATEPKG_FILENAME)
            print ("#########################################")
            if START_COUNT == END_COUNT:
                break
            elif START_COUNT > END_COUNT:
                break
            # if %START_COUNT% EQU %END_COUNT% goto FinishedAutoBuildBiosGuardSL
            START_COUNT+=1
            
            # goto AutoBuildBiosGuardSL
        #
        # Here we had success get this FV each biosguard sing Block data.
        #
        # :FinishedAutoBuildBiosGuardSL
        START_COUNT=0            
        # :IntegrateAllROMs
        # 
        # next combine each BiosGuard sign Block data. to the BIOS_GUARD_INTREGRATION_ROM.
        #
        # print ("\n ****************** combine each biosguars sign block data ********************")
        while True:
            START_FLASH_SECTION=START_COUNT*FlashSectionSize 
            # START_FLASH_SECTION_IN_MB=START_FLASH_SECTION/FlashSectionSize
            bincopy(BIOS_GUARD_INTREGRATION_ROM,WORKING_PATH+"/ABiosGuard"+str(int(START_COUNT))+".bin",BIOS_GUARD_INTREGRATION_ROM)
            # copy /b %BIOS_GUARD_INTREGRATION_ROM%+ABiosGuard%START_FLASH_SECTION_IN_MB%M.bin %BIOS_GUARD_INTREGRATION_ROM%

            name = WORKING_PATH+"/ABiosGuard"+str(int(START_COUNT))+".bin"
            delfile(name)
            # del ABiosGuard%START_FLASH_SECTION_IN_MB%M.bin
            name = WORKING_PATH+"/AmiBiosGuardPSLOutput_"+str(int(START_COUNT))+".bin"
            delfile(name)
            # del AmiBiosGuardPSLOutput_%START_FLASH_SECTION_IN_MB%M.bin
            name = WORKING_PATH+"/AMI_"+str(int(START_COUNT))+".rom"
            if os.path.exists(name):
                delfile(name)
            # if exist AMI_%START_FLASH_SECTION_IN_MB%M.rom (
            #     del AMI_%START_FLASH_SECTION_IN_MB%M.rom
            # )
            if START_COUNT == END_COUNT:
                break
            elif START_COUNT > END_COUNT:
                break                
            # if %START_COUNT% EQU %END_COUNT% goto FinishedIntegrateAllROMs
            START_COUNT+=1
            # goto IntegrateAllROMs

        # :FinishedIntegrateAllROMs
        for root, dirs, files in os.walk(WORKING_PATH):
            for name in files:
                if(name.endswith(".psl")):
                    # print(name)
                    delfile(os.path.join(root, name))
        # del *.psl
        END_COUNT+=1
        delfile(WORKING_PATH+'/'+ROM_PRIORITY)
        # del %ROM_PRIORITY%
        BiosGuardHeaderData = []
        BiosGuardHeaderData.append("AMI_BIOS_GUARD_FLASH_CONFIGURATIONS")
        BiosGuardHeaderData.append(MiscType + " " + FlashCMD + " " +  str((END_COUNT)) + " ;" +ROM_PRIORITY)
        # echo %MiscType% %FlashCMD% %END_COUNT% ;%ROM_PRIORITY%>>%AMI_BIOS_GUARD_FLASH_CONFIGURATIONS%
        # goto BUILD_MEBIOS_REGION_ROM_REMAINDER

        # End do the SETUP_PARAMETERS 

        #
        # Create AMI_BIOS_GUARD_FLASH_CONFIGURATIONS that ini file for 
        # BuildAmiBiosGuardHeader.exe ref it.
        # 
        print ("\nCreate %s" %BiosGuardHeader)
        name = BiosGuardHeader
        f = open(name, "w+")
        for line in BiosGuardHeaderData:
            #
            # Seem Linux system \n that will transfer to 0x0A.
            # But in Windows system that will transfer to 0x0A0D
            # For the match the window and linux create the same 
            # Biosguard image. use \r\n when run in Liunx
            #
            if platform.system() == 'Windows':
                f.write(line + "\n")
            else :
                f.write(line + "\r\n")
        f.close()

        # :BuildAmiBiosGuardHeader
        # if %BuildBiosMeRom% EQU 1 (
        #     goto BuildBiosGuardMeRom
        # )

        #
        # Use the BuildAmiBiosGuardHeader.exe and AMI_BIOS_GUARD_FLASH_CONFIGURATIONS
        # Get the AmiBiosGuard header data area.
        #
        BuildAmiBiosGuardHeader.UpdateAmiBiosGuardHeaderF(BiosGuardHeader, AMI_BIOS_GUARD_HEADER, "f")
        if not os.path.exists("Build/AmiCrbMeRoms/BiosGuard"):
            os.makedirs('Build/AmiCrbMeRoms/BiosGuard')

        bincopy(AMI_BIOS_GUARD_HEADER,BIOS_GUARD_INTREGRATION_ROM,"Temp.bin")    

        RomAlignment.RomAlignanmentFunction("Temp.bin", "Build/AmiCrbMeRoms/BiosGuard/AmiBiosGuard_"+str(FV_Number)+"_"+Outputname, str(FinallyBGBinSize))
        delfile("Temp.bin")
        # del Temp.bin

        # Seem FMP will verify the bin so don't need do Sign.
        # SIGN_LENGTHA=FinallyBGBinSize-SIGNATURE_SIZE
        # # print ("\n============== END process (%d) ===================="%FV_Number)
        # BIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/AmiBiosGuard_"+str(FV_Number)+"_"+Outputname
        # print ("=====Create the BiosGuard Bin: %s ======"%BIN_SELECTION)
        # if SHA_FULL_IMAGE_SUPPORT != 0:
        #     # print ("FinallyBGBinSize = %x" %FinallyBGBinSize)
        #     # print ("SIGNATURE_SIZE = %x" %SIGNATURE_SIZE)
        #     # print ("SIGN_LENTTHA = %x" %SIGN_LENGTHA)
        #     cutrom(BIN_SELECTION, "Temp2.bin", 0, SIGN_LENGTHA)
        #     # %CUTROM% %BIN_SELECTION% Temp2.bin 0 %SIGN_LENGTHA%
        #     if not os.path.exists(GENSIGNATURE_PATH2):
        #         tempcmd = BIOS_GUARD_CRYPTCON + " -s -k " + PRIVATE_KEY_FILENAME + " -f Temp2.bin -o signature.bin"
        #     else:
        #         tempcmd = GENSIGNATURE_PATH2 + " Temp2.bin" + " signature.bin"
            
        #     launchWithoutWine(tempcmd)
        #     # %BIOS_GUARD_CRYPTCON% -s -k %PRIVATE_KEY_FILENAME% -f Temp2.bin -o signature.bin
        #     bincopy("Temp2.bin","signature.bin", BIN_SELECTION)
        #     # copy /b Temp2.bin+signature.bin %BIN2_SELECTION%
        #     delfile("Temp2.bin")
        #     delfile("signature.bin")
        #     delfile(AMI_BIOS_GUARD_HEADER)
        #     delfile(BIOS_GUARD_INTREGRATION_ROM)

    return

if __name__ == '__main__':
    sys.exit(main2())    