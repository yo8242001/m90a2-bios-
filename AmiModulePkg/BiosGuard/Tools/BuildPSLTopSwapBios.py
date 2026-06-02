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
import BGRomLayout
import time
from multiprocessing import Pool
import multiprocessing as mp
# Frist way use Partial as belows codes.
# from functools import partial

BiosGuard_Verbose_Log='0'

def main2():
    parser = argparse.ArgumentParser(prog="my_example", usage="usage", description="a tool for BuildPSLTopSwapBios Release files!!")
    parser.add_argument("--Bios", action='store_true', help="Create BiosGurad Bios Image")
    parser.add_argument("--MeBios", action='store_true', help="Create BiosGurad FITC Image")

    # call AmiChipsetModulePkg/BiosGuard/BiosGuardPubKeysAndBuildPSL/BuildPSL.bat 
    # Build/MeBiosMap.map 
    # Build/BuildBiosGuard 
    # 356352 
    # 0x100000 
    # Build/BiosGuardName.txt 
    # Build/BiosGuardHeader.ini
    # BIOSGuardSL2BIN.exe
    # BIOSGuardPB.exe
    # call AmiChipsetModulePkg/BiosGuard/BiosGuardPubKeysAndBuildPSL/BuildPSLBios.bat 
    # Build/BiosMap.map 
    # Build/BuildBiosGuard 
    # 356352
    # 0x100000
    # Build/BiosGuardName2.txt
    # Build/BiosGuardHeader.ini
    # BIOSGuardSL2BIN.exe 
    # BIOSGuardPB.exe

    parser.add_argument("-m", "--MapFile", help="Biosmap or MeBiosMap", default="MeBiosMap.map")
    parser.add_argument("-w", "--WorkPath", help="Work path")
    parser.add_argument("-b", "--BiosSvn", help="BiosSvn")
    parser.add_argument("-s", "--SectionSize", help="BiosSectionSize", default="BuildBiosGuardMemapElink.h")
    parser.add_argument("-n", "--BiosName", help="Biosname")
    parser.add_argument("-o", "--BiosGuardHeader", help="Biosname")
    parser.add_argument("-t1", "--BIOSGuardSL2BIN", help="BIOSGuardSL2BIN.exe", default="BIOSGuardSL2BIN.exe")
    parser.add_argument("-t2", "--BIOSGuardPB", help="BIOSGuardPB.exe", default="BIOSGuardPB.exe")
    
    args = parser.parse_args()

    if CheckWine() == 1:
        print ("======================================================================")
        print ("Current OS Linux didn't insatll Wine ")
        print ("Exit the tool")
        print ("======================================================================")
        return

    if args.MeBios:
        # Verify the input data
        # print ("Auto Create BiosGuard Image")
        # if not os.path.exists(args.PlatformFdf):
        #     print ("Not ind the " + args.PlatformFdf)
        #     print ("exit the tool")
        #     return
        CreateMeBIOS(args.MapFile, args.WorkPath, args.BiosSvn, args.SectionSize, args.BiosName, args.BiosGuardHeader, args.BIOSGuardSL2BIN, args.BIOSGuardPB)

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

# Frist way use Partial as belows codes.
# The key thing here is that, using multiprocessing, the threads (well, processes) don't share state.
# def MultiPFuncationCall(command,Verbose_on):
#     FNULL = open(os.devnull, 'w')
#     if Verbose_on != '0':
#         print (command)
#     if platform.system() == 'Windows':
#         #
#         # subprocess.STARTUPINFO() this only work under the windows system.
#         #
#         startupInfo = subprocess.STARTUPINFO()
#         startupInfo.dwFlags |= subprocess.STARTF_USESHOWWINDOW    
#         if Verbose_on == '0':
#             callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False, stdout=FNULL, stderr=subprocess.STDOUT)
#         else:
#             callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False)
#     elif platform.system() == 'Linux':
#         command = "wine cmd /c " + command
#         callFunctionWoConsole = subprocess.Popen(command, shell = True)
#     else:
#         print ("UnKnew system didn't launch command: %s " %command)
#         return
#     callFunctionWoConsole.wait()
#     retCode = callFunctionWoConsole.returncode
#     if retCode:
#         print ("retCode: %x" %retCode)
#         print ("!!!! Return get Error please check %s"%command)
#         callFunctionWoConsole.kill()
#     return retCode

# Seconds way use map lamba pass two args to function.
def launchWithoutConsole3(inputargs):
    command,Verbose_on = inputargs
    FNULL = open(os.devnull, 'w')
    if Verbose_on != '0':
        print (command)
    if platform.system() == 'Windows':
        #
        # subprocess.STARTUPINFO() this only work under the windows system.
        #
        command = command.replace("/","\\")
        startupInfo = subprocess.STARTUPINFO()
        startupInfo.dwFlags |= subprocess.STARTF_USESHOWWINDOW    
        if Verbose_on == '0':
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False, stdout=FNULL, stderr=subprocess.STDOUT)
        else:
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False)
    elif platform.system() == 'Linux':
        command = command.replace("\\","/")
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


def launchWithoutConsole(command):
    FNULL = open(os.devnull, 'w')
    global BiosGuard_Verbose_Log
    if BiosGuard_Verbose_Log != '0':
        print (command)
    if platform.system() == 'Windows':
        #
        # subprocess.STARTUPINFO() this only work under the windows system.
        #
        command = command.replace("/","\\")
        startupInfo = subprocess.STARTUPINFO()
        startupInfo.dwFlags |= subprocess.STARTF_USESHOWWINDOW    
        if BiosGuard_Verbose_Log == '0':
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False, stdout=FNULL, stderr=subprocess.STDOUT)
        else:
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False)
    elif platform.system() == 'Linux':
        command = command.replace("\\","/")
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
        command = command.replace("/","\\")
        startupInfo = subprocess.STARTUPINFO()
        startupInfo.dwFlags |= subprocess.STARTF_USESHOWWINDOW    
        if BiosGuard_Verbose_Log == '0':
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False, stdout=FNULL, stderr=subprocess.STDOUT)
        else:
            callFunctionWoConsole = subprocess.Popen(command, startupinfo = startupInfo, shell = False)
    elif platform.system() == 'Linux':
        command = command.replace("\\","/")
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
    tempname = "Build/binTemp.bin"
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
    tempname = "Build/binTemp.bin"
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

def CreateMeBIOS(MapFile, WORKING_PATH, BIOS_SVN, FlashSectionSize, BiosName, BiosGuardHeader, BiosGuardSl2Bin, BiosGuardPb):
    print ("======================================================================")
    print ("= Create BiosGuard Image!!                                           =")
    print ("= This tool will call windows app tool. In Linux system that need    =")
    print ("= install the wine for launch the windows tools.                     =")
    print ("======================================================================")
    print ('Python: %s'%sys.version)
    print ('')
    BiosGuardHeaderData = list()
    MapFileData = list()
    BiosBackUpMapData = list()
    BiosBackUpMapDataUpdate = list()

    # BiosGuardHeaderData.append("AMI_BIOS_GUARD_FLASH_CONFIGURATIONS")
    FlashSectionSize = int(FlashSectionSize,16)
    BuildBiosMeRom=0x0
    BIOSGUARDME_SIZE=0x0
    BIOSGUARDME_EC_SIZE=0x0
    BEFORE_END_IMAGE_SIZE=0x0
    TOTAL_MEUD_ALIGN_SIZE=0x0
    FWCAPSULE_IMAGE_ALIGN=0x0
    SIGNATURE_SIZE=256
    ME_ALIGNMENT_SIZE=0x0
    EC_FW_BIN_ALIGNMENT_SIZE=0x0
    SHA_FULL_IMAGE_SUPPORT=0x2
    FixedOldSHA256='1'
    NullValue=0xFFFFFFFF
    BIOSRegionStartingAddress=0x0
    BIOSRegionLength=NullValue
    OriginAddress=0x0
    BackupAddress=0x0
    BackupLength=0x0
    ClearTopSwap=0x0
    EraseFvHeaderAddress=0x0
    SetTopSwap=0x0
    MEFW_PATH="MEFWSIGN.CAP"
    GENSIGNATURE_PATH=""
    GENSIGNATURE_PATH2=""
    ScriptFilePath = ""
    MpBuildSupport=0
    SignCPUNumber=0
    OrderListFile=""
    global BiosGuard_Verbose_Log

    BIOS_GUARD_SL2BIN=WORKING_PATH+"/"+BiosGuardSl2Bin
    BIOS_GUARD_PB=WORKING_PATH+"/"+BiosGuardPb
    BIOS_GUARD_CRYPTCON="AmiModulePkg/BiosGuard/Tools/BiosGuardCryptoCon"

    # Check the input data exist
    if not os.path.exists(MapFile):
        print ("Not find %s" %MapFile)
        print ("exit the tool")
        return
    if not os.path.exists(BiosName):
        print ("Not find %s" %BiosName)
        print ("exit the tool")
        return
    
    f = open(BiosName)
    data = f.readlines()
    f.close()
    print (data)
    data = data[0].split() 
    if len(data) == 2:
        INPUT_BIOS_IMAGE = data[0]
        OUTPUT_BIOS_IMAGE = data[1]
    elif len(data) == 1:
        INPUT_BIOS_IMAGE = data[0]
    else:
        print ("Data error %s" %BiosName)
        print ("exit the tool")
        return

    if not os.path.exists(INPUT_BIOS_IMAGE):
        print ("Error:INPUT_BIOS_IMAGE isn't found, please check the %s" %INPUT_BIOS_IMAGE)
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
        elif tempdata[0] == "RecoveryImageSize":
            if (tempdata[1].find("0x") == -1) and (tempdata[1].find("0X") == -1):
                RECOVERY_IMAGE_SIZE= int(tempdata[1])
            else:
                RECOVERY_IMAGE_SIZE= int(tempdata[1],16)
        elif tempdata[0] == "MeudBiosSize":
            if (tempdata[1].find("0x") == -1) and (tempdata[1].find("0X") == -1):
                MEUD_BIOS_SIZE= int(tempdata[1])
            else:
                MEUD_BIOS_SIZE= int(tempdata[1],16)
        elif tempdata[0] == "MeAlignmentSize":
            if (tempdata[1].find("0x") == -1) and (tempdata[1].find("0X") == -1):
                ME_ALIGNMENT_SIZE= int(tempdata[1])
            else:
                ME_ALIGNMENT_SIZE= int(tempdata[1],16)
        elif tempdata[0] == "EcFwBinAlignmentSize":
            if (tempdata[1].find("0x") == -1) and (tempdata[1].find("0X") == -1):
                EC_FW_BIN_ALIGNMENT_SIZE= int(tempdata[1])
            else:
                EC_FW_BIN_ALIGNMENT_SIZE= int(tempdata[1],16)
        elif tempdata[0] == "EcFwBinPath":
            EC_FW_BIN_PATH= tempdata[1]
        elif tempdata[0] == "BiosGuardPriKey":
            PRIVATE_KEY_FILENAME=tempdata[1]
        elif tempdata[0] == "FwCapsuleImageAlign":
            if (tempdata[1].find("0x") == -1) and (tempdata[1].find("0X") == -1):
                FWCAPSULE_IMAGE_ALIGN= int(tempdata[1])
            else:
                FWCAPSULE_IMAGE_ALIGN= int(tempdata[1],16)
        elif tempdata[0] == "CertficateHdrPath":
            CERTIFICATE_HEADER_PATH= tempdata[1]
        elif tempdata[0] == "CertificateAlignSize":
            if (tempdata[1].find("0x") == -1) and (tempdata[1].find("0X") == -1):
                CERTIFICATE_ALIGN_SIZE= int(tempdata[1])
            else:
                CERTIFICATE_ALIGN_SIZE= int(tempdata[1],16)
        elif tempdata[0] == "OriginalRomPath":
            ORIGINAL_ROM_PATH= tempdata[1]
        elif tempdata[0] == "UseFTU":
            UseFTU= tempdata[1]
        elif tempdata[0] == "MEFW_CAPSULE":
            MEFW_PATH= tempdata[1]
        elif tempdata[0] == "GenSignatureSupport":
            GENSIGNATURE_PATH= tempdata[1]
        elif tempdata[0] == "GenSignatureSupport2":
            GENSIGNATURE_PATH2= tempdata[1]
        elif tempdata[0] == "BiosGuard_Cryptocon_Location":
            BIOS_GUARD_CRYPTCON= tempdata[1]
        elif tempdata[0] == "ShaFullImageSupport":
            SHA_FULL_IMAGE_SUPPORT= int(tempdata[1])
        elif tempdata[0] == "FixedOldSHA256HASH":
            FixedOldSHA256 = tempdata[1]
        elif tempdata[0] == "MultiprocessBuildSupport":
            MpBuildSupport= int(tempdata[1])
        elif tempdata[0] == "ProcessMpNumber":
            SignCPUNumber= int(tempdata[1])
        elif tempdata[0] == "BGUpdateSequenceFile":
            OrderListFile= tempdata[1]
        elif tempdata[0] == "BiosGuard_Verbose_Log":
            BiosGuard_Verbose_Log= tempdata[1]

    if FixedOldSHA256 == '0':
        SIGNATURE_SIZE=4096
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

    # 
    # Here update that BiosGuard update sequence
    # 
    OrderList = list()
    # OrderListFile = "Order.txt"
    if os.path.exists(OrderListFile) and os.path.isfile(OrderListFile):
        print (" ")
        print ("Update runtime order list !!")
        OrderList2 = list()
        f = open(OrderListFile,'rb')
        lines2 = f.readlines()
        for i in range(0,len(lines2)):
            if sys.version_info >= (3,0,0):
                OrderList2.append(lines2[i].decode(errors='ignore'))
            else:
                OrderList2.append(lines2[i].decode(errors='ignore').encode('utf-8'))
        # FV_DATA
        # FV_MAIN_WRAPPER
        # FV_NETWORK_WRAPPER
        # FV_SMBIOS
        # NVRAM 
        # NVRAM_BACKUP 
        # OA_TABLE 
        # DescriptorRegion
        # ECRegion
        # GBERegion
        # CSERegion
        # RequiredPadding(Region9)        
        for i in range(0,len(OrderList2)):
            if re.match(r'^#',OrderList2[i]) == None:
                if re.search(',',OrderList2[i]) != None:
                    OrderList2[i] = OrderList2[i].split(',')
                    OrderList2[i] = ",".join(OrderList2[i])
                if re.search(' ',OrderList2[i]) != None:
                    OrderList2[i] = OrderList2[i].split(' ')
                    OrderList2[i] = "".join(OrderList2[i])
                OrderList2[i] = OrderList2[i].replace("\r","")
                OrderList2[i] = OrderList2[i].replace("\n","")
                if len(OrderList2[i]) != 0:
                    OrderList2[i] = OrderList2[i].replace("(",'')
                    OrderList2[i] = OrderList2[i].replace(")",'')
                    OrderList.append(OrderList2[i])
        print ("InputOrderList : %s "%OrderList)
        # print (len(OrderList))

        # Check the duplicate FV name that will cause error.
        # set that will use ement to be key, and that key can't duplicate
        # so after set don't had duplicate data.
        if len(OrderList) != len(set(OrderList)):
            print ('Error Input data had duplicate')
            print (OrderList)
            return
        # 0 DescriptorRegion /DESC 0x0 0x1000 0x0
        # 2 ECRegion /EC 0x1000 0x80000 0x1000
        # 0 GBERegion /GBE 0x81000 0x2000 0x81000
        # 0 CSERegion /ME 0x83000 0x1000000 0x83000
        # 0 RequiredPadding(Region9) /PAD 0x1083000 0x37d000 0x1083000
        # 1 NVRAM /N 0x1400000 0x30000 0x1400000
        # 1 NVRAM_BACKUP /NB 0x1430000 0x30000 0x1430000
        # 1 OA_TABLE /OA 0x1460000 0x10000 0x1460000
        # 1 FV_MAIN_WRAPPER /P 0x1470000 0x390000 0x1470000
        emptyOrderList = list()
        OrgMapOrderList = list()
        OrderList2 = list()
        f = open(MapFile)
        lines = f.readlines()
        f.close()
        for line in lines:
            OrderList2.append(line)
            OrgMapOrderList.append('0')

        for i in range(len(OrderList2),0 ,-1):
            # print (i)
            emptyOrderList.append(i-1)
        
        # print ('Create Emtpyorder list size:%d'%len(emptyOrderList))
        # print (emptyOrderList)
        # print ('')
        FlagOrderList = list()
        find = 0
        orderi = 0
        # FV_DATA
        # FV_MAIN_WRAPPER
        # FV_NETWORK_WRAPPER
        # FV_SMBIOS
        # NVRAM 
        # NVRAM_BACKUP 
        # OA_TABLE 
        # DescriptorRegion
        # ECRegion
        # GBERegion
        # CSERegion
        # RequiredPaddingRegion9
        for i in range(0, len(OrderList)):
            if re.search(',',OrderList[i]) != None:
                partten = OrderList[i].split(',')[0]
                FlagOrder = OrderList[i].split(',')[1:]
            else:
                partten = OrderList[i]
                FlagOrder = ''
            # print ('%s %d'%(partten,i))
            # OrderList2 is BiosMap files.
            for j in range(0, len(OrderList2)):
                if partten == OrderList2[j].split(' ')[1]:
                    # print ('  find the partten :%s at %d'%(partten,j))
                    TempFlash = 0
                    if FlagOrder != '':
                        # print (FlagOrder)
                        for k in range(0,len(FlagOrder)):
                            if FlagOrder[k] == 'DISABLE':
                                TempFlash = TempFlash | 1
                            if FlagOrder[k] == 'TSON_FLASH':
                                TempFlash = TempFlash | 2
                            if FlagOrder[k] == 'TSOFF_NO_FLASH':
                                TempFlash = TempFlash | 4
                        # print (TempFlash)
                    FlagOrderList.append(str(TempFlash))
                    emptyOrderList[j] = orderi
                    OrgMapOrderList[j] = '1'
                    find =1
                    orderi = orderi + 1
                    break
            # print ('')
            # if find == 0:
            #     print ("can't find %s in %s"%(partten,MapFile))
            #     print ("Please check %s"%OrderListFile)
            #     print ("exit the tool")
            #     return
            # else:
            #     find = 0
            if find == 0:
                print ("can't find %s in %s, ignore this order!!"%(partten,MapFile))
            else:
                find = 0
        print ('Flash order list:')
        print (emptyOrderList)
        # print (len(emptyOrderList))
        print ('Flash Flag list:')
        print (FlagOrderList)
        # print (len(FlagOrderList))

        # Check the duplicate FV name that will cause error.
        # set that will use ement to be key, and that key can't duplicate
        # so after set don't had duplicate data.
        if len(emptyOrderList) != len(set(emptyOrderList)):
            print ('Error sequence order had duplicate number')
            print ('Add below items to %s'%OrderListFile)
            # print (OrgMapOrderList)
            for i in range(0,len(OrderList2)):
                if OrgMapOrderList[i] == '0':
                    print (OrderList2[i].split(' ')[1])
            return

        # show the FV name oder
        showOrderName = list()
        for i in range(0,len(emptyOrderList)):
            for j in range(0,len(emptyOrderList)):
                if i == emptyOrderList[j]:
                    # print (OrderList2[j].split(' ')[1])
                    showOrderName.append(OrderList2[j].split(' ')[1])

        showOrderName = "->".join(showOrderName)
        print (" ")
        print ("Runtime Update sequence list:")
        print (showOrderName)
        print (" ")

        showOrderName = showOrderName.split("->")
        # show the FV name oder
        showOrderName2 = list()
        for i in range(0,len(showOrderName)):
            if int(FlagOrderList[i]) & 2 == 2:
                showOrderName2.append(showOrderName[i])
        if len(showOrderName2) != 0:
            showOrderName2 = "->".join(showOrderName2)
            print ("TopSwap on Update sequence list:")
            print (showOrderName2)
            print (" ")

        numberorderlist = list()
        for i in range(0, len(emptyOrderList)):
            data2 = int(emptyOrderList[i])
            data3 = int(FlagOrderList[i])
            data2 = "%02x%02x" % (data3,data2)
            numberorderlist.append(data2)
        # print (numberorderlist)
        Conffiguration2 = "AMI_BIOS_GUARD_FLASH_CONFIGURATIONSII"+"".join(numberorderlist)
        # print (Conffiguration2)
        BiosGuardHeaderData.append(Conffiguration2)
    else:
        BiosGuardHeaderData.append("AMI_BIOS_GUARD_FLASH_CONFIGURATIONS")

    #Define_Flash_Type
    MeType=0
    BiosType=1
    EcType=2
    OthersType=3
    t1 = time.time()
    MAIN_REGION_ROM="BIOS_FV_MAIN.bin"
    BIOS_GUARD_SL_FILE="AmiBiosGuardSL"
    BIOS_GUARD_SCRIPT_HDR=WORKING_PATH+"/BiosGuardCertHeader.bin"
    # BIOS_GUARD_PLAT_ID=SKYLAKE
    BIOS_GUARD_UPDATEPKG_FILENAME=".update_package"
    BIOS_GUARD_SIGNATURE_FILENAME=".out_PfatCer"
    BIOS_GUARD_INTREGRATION_ROM=WORKING_PATH+"/AMIBiosGuard.bin"
    AMI_BIOS_GUARD_HEADER=WORKING_PATH+"/AmiBiosGuardHeader.bin"
    BuildAmiBiosGuardHeader.EmptyAmiBiosGuardHeaderFunction(AMI_BIOS_GUARD_HEADER)
    # WORKING_PATH/BuildAmiBiosGuardHeader.exe /Empty %AMI_BIOS_GUARD_HEADER%
    BuildAmiBiosGuardHeader.EmptyAmiBiosGuardHeaderFunction(BIOS_GUARD_INTREGRATION_ROM)
    # shutil.copyfile(AMI_BIOS_GUARD_HEADER, BIOS_GUARD_INTREGRATION_ROM)
    # copy %AMI_BIOS_GUARD_HEADER% %BIOS_GUARD_INTREGRATION_ROM%
    MergerData = list()
    CopyData1 = list()
    # CopyData1.append('echo off')
    f = open(MapFile)
    lines = f.readlines()
    f.close()
    for line in lines:
        MapFileData.append(line)

    if not os.path.exists(WORKING_PATH+"/TempFolder"):
        os.makedirs(WORKING_PATH+"/TempFolder")

    f = open("Build/BiosBackupMap.map")
    lines = f.readlines()
    f.close()
    for line in lines:
        BiosBackUpMapData.append(line)
        BiosBackUpMapDataUpdate.append(0)

    # BUILD_MEBIOS_REGION_ROM_FIRST_FV big loop
    # BUILD_MEBIOS_REGION_ROM_REMAINDER
    HeaderClearAddress = 0x0
    TopswapCommand = "NO"
    DealClearHeader = 0 # 0 don't need to special clear HEADER
                        # 1 do special clear HEADER
    for FV_Number in range(0, len(MapFileData)):
        tempdata = MapFileData[FV_Number].split()
        print ("\n============== Now process (%d) ===================="%FV_Number)
        print (tempdata)
        MiscType=tempdata[0]
        # MiscType=str(BiosType)
        ROM_PRIORITY=tempdata[1]
        ROM_PRIORITY=ROM_PRIORITY.replace("(",'')
        ROM_PRIORITY=ROM_PRIORITY.replace(")",'')
        ROM_PRIORITY2=ROM_PRIORITY
        ROM_PRIORITY=ROM_PRIORITY+'.bin'
        FlashCMD=tempdata[2]
        FV_StartingAddress=int(tempdata[3],16)
        FV_Length=int(tempdata[4],16)
        HeaderClearAddress = 0x0
        SkipOn = 0
        TopswapCommand = "NO"
        ScriptFilePath = ""
        if len(tempdata) >= 6:
            FV_UpdateAddress=int(tempdata[5],16)
        else:
            FV_UpdateAddress=int(tempdata[3],16)
        if len(tempdata) >= 7:
            # here case arg 6  could be clearhader address or new command
            # skip or scriptpath
            if is_number(tempdata[6]):
                HeaderClearAddress=int(tempdata[6],16)
            else:
                tempdata2 = tempdata[6].split('@')
                if tempdata2[0].lower() == "skip":
                    if len(tempdata2) >= 3:
                        SkipOffset = int(tempdata2[1],16)
                        SkipLength = int(tempdata2[2],16)
                        SkipOn = 1
                        print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
                elif tempdata2[0].lower() == "scriptpath":
                    ScriptFilePath = tempdata2[1] 
                    print ("ScriptFilePath:%s"%ScriptFilePath)
                else:
                    TopswapCommand=tempdata[6]
                    print ("TopswapCommand:%s"%TopswapCommand)

            # HeaderClearAddress=int(tempdata[6],16)
        if len(tempdata) >= 8:
            # here case arg 7 could be TopSwapcommand or new command
            # skip or scriptpath
            tempdata2 = tempdata[7].split('@')
            if tempdata2[0].lower() == "skip":
                if len(tempdata2) >= 3:
                    SkipOffset = int(tempdata2[1],16)
                    SkipLength = int(tempdata2[2],16)
                    SkipOn = 1
                    print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
            elif tempdata2[0].lower() == "scriptpath":
                ScriptFilePath = tempdata2[1] 
                print ("ScriptFilePath:%s"%ScriptFilePath)
            else:
                TopswapCommand=tempdata[7]
                print ("TopswapCommand:%s"%TopswapCommand)

            # TopswapCommand=tempdata[7]
        if len(tempdata) >= 9:
            # here case arg 8 new command
            # skip or scriptpath
            tempdata2 = tempdata[8].split('@')
            if tempdata2[0].lower() == "skip":
                if len(tempdata2) >= 3:
                    SkipOffset = int(tempdata2[1],16)
                    SkipLength = int(tempdata2[2],16)
                    SkipOn = 1
                    print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
            elif tempdata2[0].lower() == "scriptpath":
                ScriptFilePath = tempdata2[1] 
                print ("ScriptFilePath:%s"%ScriptFilePath)
        if len(tempdata) >= 10:
            # here case arg 8 new command
            # skip or scriptpath
            tempdata2 = tempdata[9].split('@')
            if tempdata2[0].lower() == "skip":
                if len(tempdata2) >= 3:
                    SkipOffset = int(tempdata2[1],16)
                    SkipLength = int(tempdata2[2],16)
                    SkipOn = 1
                    print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
            elif tempdata2[0].lower() == "scriptpath":
                ScriptFilePath = tempdata2[1] 
                print ("ScriptFilePath:%s"%ScriptFilePath)

        if SkipOn == 1:
            SkipEndOffset = SkipOffset + SkipLength
		
        OriginAddress=0x0
        BackupAddress=0x0
        BackupLength=0x0
        ClearTopSwap=0x0
        EraseFvHeaderAddress=0x0
        SetTopSwap=0x0
        BackupAddress2=0x0
        if MiscType == '1' or MiscType == '9':
            DealClearHeader = 1
        # start do the SETUP_PARAMETERS

# :SETUP_PARAMETERS
        # echo ROM_PRIORITY=%ROM_PRIORITY%
        for index1 in range(0, len(BiosBackUpMapData)):
            BiosBackTempData = BiosBackUpMapData[index1].split()
            if ROM_PRIORITY2 == BiosBackTempData[0]:
                BiosBackUpMapDataUpdate[index1]=1
                # print BiosBackTempData
                OriginAddress=int(BiosBackTempData[1])
                BackupAddress=int(BiosBackTempData[2])
                BackupLength=int(BiosBackTempData[3])
                ClearTopSwap=int(BiosBackTempData[4])
                EraseFvHeaderAddress=int(BiosBackTempData[5])
                SetTopSwap=int(BiosBackTempData[6])
                # print len(BiosBackTempData)
                if len(BiosBackTempData) > 7:
                    BackupAddress2=int(BiosBackTempData[7])
                else:
                    BackupAddress2=0
                if BackupAddress != 0:
                    DealClearHeader = 0
        
        # FOR /F "usebackq tokens=1-7" %%G IN ("Build\BiosBackupMap.map") DO (
        #     if /I %ROM_PRIORITY% EQU %%G (
        #         Set /a OriginAddress=%%H
        #         Set /a BackupAddress=%%I
        #         Set /a BackupLength=%%J
        #         Set /a ClearTopSwap=%%K
        #         Set /a EraseFvHeaderAddress=%%L
        #         Set /a SetTopSwap=%%M
        #     )
        # )    
        if OriginAddress != 0:
            OriginAddress+=BIOSRegionStartingAddress
        if BackupAddress != 0:
            BackupAddress+=BIOSRegionStartingAddress
        if EraseFvHeaderAddress != 0:
            EraseFvHeaderAddress+=BIOSRegionStartingAddress
        if BackupAddress2 != 0:
            BackupAddress2+=BIOSRegionStartingAddress
    
        print ("OriginAddress=%x"%OriginAddress)
        print ("BackupAddress=%x"%BackupAddress)
        print ("BackupLength=%x"%BackupLength)
        print ("ClearTopSwap=%d"%ClearTopSwap)
        print ("EraseFvHeaderAddress=%x"%EraseFvHeaderAddress)
        print ("SetTopSwap=%d"%SetTopSwap)
        print ("BackupAddress2=%x"%BackupAddress2)

        # REM This will cut the source bin file form FV_startingAddress and Length.
        status = cutrom(INPUT_BIOS_IMAGE, WORKING_PATH+'/TempFolder/'+ROM_PRIORITY, FV_StartingAddress, FV_Length)
        if status != 0:
            print ("Error on Cut rom exit tool\n Please check BiosMap file")
            return
        # %CUTROM% %INPUT_BIOS_IMAGE% %ROM_PRIORITY% %FV_StartingAddress% %FV_Length%
        # REM Change the FV_StartingAddress to FV_UpdateAddress.
        # REM After that below scripte will update cut data to FV_UpdateAddress
        FV_StartingAddress=FV_UpdateAddress
        HeaderBackupAddress=FV_StartingAddress+FV_Length-0x1000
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

        BACKUP_END_OF_SIZE=BackupAddress+BackupLength
        BACKUP_END_OF_SIZE2=BackupAddress2+BackupLength
        ORIGINAL_END_OF_SIZE=OriginAddress+BackupLength
        #
        # Next will ref the FV data to split to each Block data.
        # Create biosguard scripte data then run the BiosGuard tools
        # Get the each Biosguard sign block data.
        #
        while True:
# :AutoBuildBiosGuardSL
            START_FLASH_SECTION=START_COUNT*FlashSectionSize
            # START_FLASH_SECTION_IN_MB=START_FLASH_SECTION/FlashSectionSize
            FLASH_ROM=WORKING_PATH+'/TempFolder/'+"AMI_"  +ROM_PRIORITY + "_" + str(int(START_COUNT)) + ".rom"
            PSL_OUT_FILENAME=WORKING_PATH+"/TempFolder/AmiBiosGuardPSLOutput_" +ROM_PRIORITY + "_" + str(int(START_COUNT)) + ".bin"
            FLASH_ROM_OUTPUT_FILENAME=WORKING_PATH+"/TempFolder/ABiosGuard_"+ROM_PRIORITY + "_" + str(int(START_COUNT)) + ".bin"
            SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE=FV_StartingAddress
            SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS=OriginAddress
            SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS=BackupAddress
            SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2=BackupAddress2
            CURRENT_SIZE=START_COUNT+1
            CURRENT_SIZE*=FlashSectionSize
            CURRENT_SIZE-=0x1000
            # print ("-----------------------------------------------------------")
            # print ("START_COUNT %x"%START_COUNT)
            # print ("CURRENT_SIZE %x"%CURRENT_SIZE)
            if SKIP_CUT_ROM == 1:
                if NoRemainderCount >= START_COUNT:
                    status = cutrom(WORKING_PATH+'/TempFolder/'+ROM_PRIORITY, FLASH_ROM, START_FLASH_SECTION, FlashSectionSize)
                    if status != 0:
                        print ("Error on Cut rom exit tool")
                        return
                    # %CUTROM% %ROM_PRIORITY% %FLASH_ROM% %START_FLASH_SECTION% %FlashSectionSize%
                    SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE+=CURRENT_SIZE
                    SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS+=CURRENT_SIZE
                    SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS+=CURRENT_SIZE
                    SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2+=CURRENT_SIZE
                else :
                    status = cutrom(WORKING_PATH+'/TempFolder/'+ROM_PRIORITY, FLASH_ROM, START_FLASH_SECTION, FlashRemainderSize)
                    if status != 0:
                        print ("Error on Cut rom exit tool")
                        return
                    # %CUTROM% %ROM_PRIORITY% %FLASH_ROM% %START_FLASH_SECTION% %FlashRemainderSize%
                    SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE=END_OF_SIZE-0x1000
                    SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE=FlashRemainderSize-0x1000
                    SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS=ORIGINAL_END_OF_SIZE-0x1000
                    SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS=BACKUP_END_OF_SIZE-0x1000
                    SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2=BACKUP_END_OF_SIZE2-0x1000
            else:
                FLASH_ROM=WORKING_PATH+'/TempFolder/'+ROM_PRIORITY
                SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE=END_OF_SIZE-0x1000
                SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE=FlashRemainderSize-0x1000
                SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS=ORIGINAL_END_OF_SIZE-0x1000
                SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS=BACKUP_END_OF_SIZE-0x1000
                SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2=BACKUP_END_OF_SIZE2-0x1000

            # print ("F0 BoardFlash Address=%x"%SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE)
            # print ("B0 input Address=%x"%SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE)
            # print ("FV_StartingAddress=%x"%FV_StartingAddress)
            # print ("OriginAddress=%x"%OriginAddress)
            # print ("BackupAddress=%x"%BackupAddress)
            # print ("BackupAddress2=%x"%BackupAddress2)
            # print ("BackupLength=%x"%BackupLength)

            # if BackupAddress != 0 :        
            #     print ("SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS=%x"%SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS)
            #     print ("SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS=%x"%SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS)
            #     if BackupAddress2 != 0 :
            #         print ("SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2=%x"%SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2)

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
            if BackupAddress != 0 :
                TempPslData.append(" ")
                TempPslData.append("// OriginAddress %s " %(str(hex(OriginAddress))))
                TempPslData.append("// BackupAddress %s " %(str(hex(BackupAddress))))
                if BackupAddress2 != 0 :
                    TempPslData.append("// BackupAddress2 %s " %(str(hex(BackupAddress2))))
                TempPslData.append("// BackupLength %s " %(str(hex(BackupLength))))
                TempPslData.append("// ClearTopSwap %s " %(str(ClearTopSwap)))
                TempPslData.append("// EraseFvHeaderAddress %s " %(str(hex(EraseFvHeaderAddress))))
                TempPslData.append("// SetTopSwap %s " %(str(SetTopSwap)))
                TempPslData.append(" ")
                TempPslData.append("// SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS %s " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS))))
                TempPslData.append("// SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS %s " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS))))
                if BackupAddress2 != 0 :
                    TempPslData.append("// SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2 %s " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2))))

            TempPslData.append("  ")
            TempPslData.append("  set F0 %s; Total ROM size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
            TempPslData.append("  set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))

            #
            # This will use the Image offset 0x44 recode Bios Start address.
            #
            TempPslData.append("  set F0 0x44")
            TempPslData.append("  read B1 F0 2; read one byte from F0")
            TempPslData.append("  loadword IB B1; load one byte from B1 to I0")
            TempPslData.append("  shiftl IB 12; shift left I0 in 12 bit 0x000")
            TempPslData.append("  set IC IB")
            TempPslData.append("  add IC %s" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
            TempPslData.append("  set F0 IC; Total ROM size")

            TempPslData.append("  set I0 0; the offset count")
            TempPslData.append("  set I1 0x1000; the FLASH BLOCK SIZE")
            TempPslData.append("  set I2 0; Erase error count")
            TempPslData.append("  set I3 0; Write error count")
            TempPslData.append("  set I4 3; Max errors")
            TempPslData.append("  set I5 0; Error Code Buffer")
            TempPslData.append("  set I6 0; Read error count")

            if BackupAddress != 0:
                #
                # This will use the Image offset 0x44 recode Bios Start address.
                #
                
                TempPslData.append("  ")
                TempPslData.append(" ; --------------------------------------------- ")
                TempPslData.append(" ; ------------ start do backup code ----------- ")
                TempPslData.append(" ; --------------------------------------------- ")
            
                TempPslData.append("    set I7 0; Store TopSwap status ")

                TempPslData.append("    ")
                TempPslData.append("    rdts I7; Read TopSwap Status ")
                TempPslData.append("    compare I7 1; Check if TopSwap is set ")
                TempPslData.append("    je _change_top_swap; TopSwap is set, goto update flash data flow ")

                if BackupAddress2 != 0 :
                    TempPslData.append(" ")
                    TempPslData.append("    ; --------------------------------------------- ")
                    TempPslData.append("    ; ------- Before back old FV to backup add ------ ")
                    TempPslData.append("    ; ------- Check new Backup addess data is exist ------ ")
                    TempPslData.append("    ; --------------------------------------------- ")

                    TempPslData.append("    set I8 %s; Backup Address " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2))))
                    TempPslData.append("    jmp _VerifyLoop;")
                    TempPslData.append("    ")
                    TempPslData.append("_Verify_retry_label: ")
                    TempPslData.append("    add I6 1; increase the retry counter ")    
                    TempPslData.append("    compare I6 I4; compare retry counter to max retry count ")
                    TempPslData.append("    je _end2; error, stop loop ")
                    
                    TempPslData.append("    ")
                    TempPslData.append("_VerifyLoop: ")
                    # REM TempPslData.append("    set F0 I8; ")
                    TempPslData.append("    set IC IB ")
                    TempPslData.append("    add IC I8 ")
                    TempPslData.append("    set F0 IC; Total ROM size ")

                    TempPslData.append("    ")
                    TempPslData.append("    read B1 F0 I1; read block 4KB ")
                    TempPslData.append("    rdsts I5; read the HW status into I5 ")
                    TempPslData.append("    compare I5 0; ")
                    TempPslData.append("    jne _Verify_retry_label; ")

                    TempPslData.append("    compare B0 B1 I1; compare B0 vs B1 ")    
                    TempPslData.append("    jne _VerifyEND; if B0 != B1  start do Back old FV")  

                    TempPslData.append("    ")
                    TempPslData.append("    add I0 I1; ")
                    # TempPslData.append("    compare I0 %s; compare count with BackupLength " %(str(hex(BackupLength))))
                    # TempPslData.append("    jge _before_backup_end; if the count is greater or equal to %s then complete " %(str(hex(BackupLength))))
                    if BackupLength > FlashSectionSize:
                        if NoRemainderCount >= START_COUNT:
                            TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashSectionSize))))
                            TempPslData.append("    jge _VerifyENDOK; if the count is greater or equal to %s then complete  " %(str(hex(FlashSectionSize))))
                        else :
                            TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                            TempPslData.append("    jge _VerifyENDOK; if the count is greater or equal to %s then complete  " %(str(hex(FlashRemainderSize))))
                    else:
                        TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(BackupLength))))
                        TempPslData.append("    jge _VerifyENDOK; if the count is greater or equal to %s then complete  " %(str(hex(BackupLength))))

                    TempPslData.append("    ")
                    TempPslData.append("    sub I8 I1; ")
                    TempPslData.append("    sub B0 I1; ")
                    # REM TempPslData.append("    set F0 I9; ")

                    TempPslData.append("    jmp _VerifyLoop; ")
                    TempPslData.append("_VerifyENDOK: ")
                    TempPslData.append("    set I0 0; the offset count")
                    TempPslData.append("    set I1 0x1000; the FLASH BLOCK SIZE")
                    TempPslData.append("    set I2 0; Erase error count")
                    TempPslData.append("    set I3 0; Write error count")
                    TempPslData.append("    set I4 3; Max errors")
                    TempPslData.append("    set I5 0; Error Code Buffer")
                    TempPslData.append("    set I6 0; Read error count")                    
                    TempPslData.append("    set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))
                    TempPslData.append("    set IC IB")
                    TempPslData.append("    add IC %s" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
                    TempPslData.append("    set F0 IC; Total ROM size")
                    TempPslData.append("    jmp _StartNormalUpdate; ")
                    
                    TempPslData.append("_VerifyEND: ")
                    TempPslData.append("    set I0 0; the offset count")
                    TempPslData.append("    set I1 0x1000; the FLASH BLOCK SIZE")
                    TempPslData.append("    set I2 0; Erase error count")
                    TempPslData.append("    set I3 0; Write error count")
                    TempPslData.append("    set I4 3; Max errors")
                    TempPslData.append("    set I5 0; Error Code Buffer")
                    TempPslData.append("    set I6 0; Read error count")
                    TempPslData.append("    set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))

                    TempPslData.append("    ; ------- Check new Backup addess data is exist END ------ ")
                    TempPslData.append("    ")

                # REM  =================================================================
                # REM  Flash Original Address data to BackupAddress
                # REM  =================================================================
                TempPslData.append(" ")
                TempPslData.append("    ; ------------------------------------------------------------ ")
                TempPslData.append("    ; ------- Flash Original Address data to BackupAddress ------ ")
                TempPslData.append("    ; ------------------------------------------------------------ ")
   
                TempPslData.append("    ")
                TempPslData.append("    ; ---------------- Check Original data is OK ------------------ ")
                TempPslData.append("    set I9 %s; Original Address " %(str(hex(OriginAddress))))
                TempPslData.append("    set IC IB ")
                TempPslData.append("    add IC I9 ")
                TempPslData.append("    set F0 IC; Total ROM size ")
                TempPslData.append("    read B1 F0 4; read one byte from F0 ")
                TempPslData.append("    loadDWord I2 B1; load one byte from B1 to I0 ")
                TempPslData.append("    compare I2 0xffffffff; ")
                TempPslData.append("    je _before_backup_end ")
                TempPslData.append("    set I2 0; Erase error count")
                TempPslData.append("    ; ---------------- Check Original data is OK END------------------ ")
                TempPslData.append(" ")

                TempPslData.append("    set I8 %s; Backup Address " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS))))
                TempPslData.append("    set I9 %s; Original Address " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS))))
                if EraseFvHeaderAddress != 0 :
                    TempPslData.append("    set IA %s; Erase Fv Header address " %(str(hex(EraseFvHeaderAddress))))
                    # REM TempPslData.append("    Set F0 IA; ")
                    TempPslData.append("    set IC IB ")
                    TempPslData.append("    add IC IA ")
                    TempPslData.append("    set F0 IC; Total ROM size ")

                    TempPslData.append("    eraseblk F0; ")
                # REM TempPslData.append("    Set F0 I9; ")
                TempPslData.append("    set IC IB ")
                TempPslData.append("    add IC I9 ")
                TempPslData.append("    set F0 IC; Total ROM size ")

                TempPslData.append("    jmp _backup_loop; TopSwap is not set, goto backup flash flow ")
                
                TempPslData.append("    ")
                TempPslData.append("_backup_retry_label: ")
                TempPslData.append("    add I6 1; increase the retry counter ")
                # REM TempPslData.append("    set F0 I9; ")
                TempPslData.append("    set IC IB ")
                TempPslData.append("    add IC I9 ")
                TempPslData.append("    set F0 IC; Total ROM size ")

                TempPslData.append("    compare I6 I4; compare retry counter to max retry count ")
                TempPslData.append("    je _end2; error, stop loop ")
                
                TempPslData.append("    ")
                TempPslData.append("_backup_loop: ")
                
                TempPslData.append("    ")
                TempPslData.append("    read B1 F0 I1; read block 4KB ")
                TempPslData.append("    rdsts I5; read the HW status into I5 ")
                TempPslData.append("    compare I5 0; ")
                TempPslData.append("    jne _backup_retry_label; ")
                
                TempPslData.append("    ")
                # REM TempPslData.append("    set F0 I8; ")
                TempPslData.append("    set IC IB ")
                TempPslData.append("    add IC I8 ")
                TempPslData.append("    set F0 IC; Total ROM size ")


                TempPslData.append("    eraseblk F0; erase backup address data ")
                TempPslData.append("    rdsts I5; read the HW status into I5 ")
                TempPslData.append("    compare I5 0; ")
                TempPslData.append("    jne _backup_retry_label; ")
                
                TempPslData.append("    ")
                TempPslData.append("    write F0 B1 I1; backup data ")
                TempPslData.append("    rdsts I5; read the HW status into I5 ")
                TempPslData.append("    compare I5 0; ")
                TempPslData.append("    jne _backup_retry_label; ")
                
                TempPslData.append("    ")
                TempPslData.append("    add I0 I1; ")
                # TempPslData.append("    compare I0 %s; compare count with BackupLength " %(str(hex(BackupLength))))
                # TempPslData.append("    jge _before_backup_end; if the count is greater or equal to %s then complete " %(str(hex(BackupLength))))
                if BackupLength > FlashSectionSize:
                    if NoRemainderCount >= START_COUNT:
                        TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashSectionSize))))
                        TempPslData.append("    jge _before_backup_end; if the count is greater or equal to %s then complete  " %(str(hex(FlashSectionSize))))
                    else :
                        TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                        TempPslData.append("    jge _before_backup_end; if the count is greater or equal to %s then complete  " %(str(hex(FlashRemainderSize))))
                else:
                    TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(BackupLength))))
                    TempPslData.append("    jge _before_backup_end; if the count is greater or equal to %s then complete  " %(str(hex(BackupLength))))

                TempPslData.append("    ")
                TempPslData.append("    sub I8 I1; ")
                TempPslData.append("    sub I9 I1; ")
                # REM TempPslData.append("    set F0 I9; ")
                TempPslData.append("    set IC IB ")
                TempPslData.append("    add IC I9 ")
                TempPslData.append("    set F0 IC; Total ROM size ")
                
                TempPslData.append("    jmp _backup_loop; ")
                
                TempPslData.append("    ")
                TempPslData.append("_before_backup_end: ")

                if END_COUNT >= 1:
                    if START_COUNT == END_COUNT:
                        if SetTopSwap == 1 and UseFTU.lower() == "true":
                            TempPslData.append("    setts; ")
                else:
                    if SetTopSwap == 1 and UseFTU.lower() == "true":
                        TempPslData.append("    setts; ")
                # if SetTopSwap == 1 and UseFTU.lower() == "true":
                #     TempPslData.append("    setts; ")

                TempPslData.append("    jmp _end2; ")
                # REM  =================================================================
                # REM     TopSwap on
                # REM  =================================================================
                
                TempPslData.append(" ")
                TempPslData.append("    ; ------------------------------------------------------------ ")
                TempPslData.append("    ; ------------------------- TopSwap on ----------------------- ")
                TempPslData.append("    ; ------------------------------------------------------------ ")
                TempPslData.append(" ")
                TempPslData.append("_change_top_swap: ")
                if ClearTopSwap == 1:
                    if BackupAddress2 != 0 :
                        # REM  =================================================================
                        # REM     Flash New FV data to NewBackUpdateAddress2
                        # REM  =================================================================
                        TempPslData.append("    ")
                        TempPslData.append("    ; ------------------------------------------------------------ ")
                        TempPslData.append("    ; ------- Flash New FV data to NewBackUpdateAddress2 ------ ")
                        TempPslData.append("    ; ------------------------------------------------------------ ")
                        TempPslData.append("    ")

                        TempPslData.append("    set I8 %s; Backup Address " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2))))

                        TempPslData.append("    set I0 0; the offset count")
                        TempPslData.append("    set I1 0x1000; the FLASH BLOCK SIZE")
                        TempPslData.append("    set I2 0; Erase error count")
                        TempPslData.append("    set I3 0; Write error count")
                        TempPslData.append("    set I4 3; Max errors")
                        TempPslData.append("    set I5 0; Error Code Buffer")
                        TempPslData.append("    set I6 0; Read error count")
                        TempPslData.append("    set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))

                        TempPslData.append("    jmp _backup_loop2;")
                        TempPslData.append("    ")
                        TempPslData.append("_backup_retry_label2: ")
                        TempPslData.append("    add I6 1; increase the retry counter ")    
                        TempPslData.append("    compare I6 I4; compare retry counter to max retry count ")
                        TempPslData.append("    je _end2; error, stop loop ")
                        
                        TempPslData.append("    ")
                        TempPslData.append("_backup_loop2: ")
                                            
                        TempPslData.append("    ")
                        # REM TempPslData.append("    set F0 I8; ")
                        TempPslData.append("    set IC IB ")
                        TempPslData.append("    add IC I8 ")
                        TempPslData.append("    set F0 IC; Total ROM size ")

                        TempPslData.append("    eraseblk F0; erase backup address data ")
                        TempPslData.append("    rdsts I5; read the HW status into I5 ")
                        TempPslData.append("    compare I5 0; ")
                        TempPslData.append("    jne _backup_retry_label2; ")
                        
                        TempPslData.append("    ")
                        TempPslData.append("    write F0 B0 I1; backup data ")
                        TempPslData.append("    rdsts I5; read the HW status into I5 ")
                        TempPslData.append("    compare I5 0; ")
                        TempPslData.append("    jne _backup_retry_label2; ")
                    
                        TempPslData.append("    ")
                        TempPslData.append("    add I0 I1; ")
                        # TempPslData.append("    compare I0 %s; compare count with BackupLength " %(str(hex(BackupLength))))
                        # TempPslData.append("    jge _before_backup_end2; if the count is greater or equal to %s then complete " %(str(hex(BackupLength))))
                        if BackupLength > FlashSectionSize:
                            if NoRemainderCount >= START_COUNT:
                                TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashSectionSize))))
                                TempPslData.append("    jge _before_backup_end2; if the count is greater or equal to %s then complete  " %(str(hex(FlashSectionSize))))
                            else :
                                TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                                TempPslData.append("    jge _before_backup_end2; if the count is greater or equal to %s then complete  " %(str(hex(FlashRemainderSize))))
                        else:
                            TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(BackupLength))))
                            TempPslData.append("    jge _before_backup_end2; if the count is greater or equal to %s then complete  " %(str(hex(BackupLength))))


                        TempPslData.append("    ")
                        TempPslData.append("    sub I8 I1; ")
                        TempPslData.append("    sub B0 I1; ")
                        
                        TempPslData.append("    jmp _backup_loop2; ")
                        TempPslData.append("    ")
                        TempPslData.append("_before_backup_end2: ")
                        TempPslData.append("    ; ------- start do newbackup code END ------ ")
                        TempPslData.append("    set B0 %s; Data size" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_DATA_SIZE))))
                        TempPslData.append("    set IC IB")
                        TempPslData.append("    add IC %s" %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
                        TempPslData.append("    set F0 IC; Total ROM size")
            
                        TempPslData.append("    set I0 0; the offset count")
                        TempPslData.append("    set I1 0x1000; the FLASH BLOCK SIZE")
                        TempPslData.append("    set I2 0; Erase error count")
                        TempPslData.append("    set I3 0; Write error count")
                        TempPslData.append("    set I4 3; Max errors")
                        TempPslData.append("    set I5 0; Error Code Buffer")
                        TempPslData.append("    set I6 0; Read error count")
                    BackNormalState = 0
                    if END_COUNT >= 1:
                        if START_COUNT == END_COUNT:
                            if UseFTU.lower() == "true":
                                TempPslData.append("    clearts; ")
                            BackNormalState = 1
                    else:
                        if UseFTU.lower() == "true":
                            TempPslData.append("    clearts; ")
                        BackNormalState = 1
                    # REM  =================================================================
                    # REM     After Clear TopSwap bit
                    # REM  =================================================================
                    
                    if BackupAddress2 != 0 :
                        if BackNormalState == 1:
                            # REM  =================================================================
                            # REM     Flash New BackUpAddress 2 to Original Address Full FV
                            # REM  =================================================================
                            TempPslData.append("    ")
                            TempPslData.append("    ; ------------------------------------------------------------------- ")
                            TempPslData.append("    ; ------- Flash New BackUpAddress 2 to Original Address Full FV ------ ")
                            TempPslData.append("    ; ------------------------------------------------------------------- ")
                            TempPslData.append("    ")

                            TempPslData.append("    ")
                            TempPslData.append("    ; ------- start new backup to normal ------ ")
                            TempPslData.append("    set I9 %s; Backup Address2 " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_BACKUP_ADDRESS2))))
                            TempPslData.append("    set I8 %s; Original Address " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_ORIGIN_ADDRESS))))
                            
                            if EraseFvHeaderAddress != 0 :
                                TempPslData.append("    set IA %s; Erase Fv Header address " %(str(hex(EraseFvHeaderAddress))))
                                TempPslData.append("    set IC IB ")
                                TempPslData.append("    add IC IA ")
                                TempPslData.append("    set F0 IC; Total ROM size ")
                                TempPslData.append("    eraseblk F0; ")

                            # REM TempPslData.append("    Set F0 I9; ")
                            TempPslData.append("    set IC IB ")
                            TempPslData.append("    add IC I9 ")
                            TempPslData.append("    set F0 IC; Total ROM size ")

                            TempPslData.append("    jmp _NewBuToORG_loop3; TopSwap is not set, goto backup flash flow ")
                            
                            TempPslData.append("    ")
                            TempPslData.append("_NewBuToOrg_retry3: ")
                            TempPslData.append("    add I6 1; increase the retry counter ")
                            # REM TempPslData.append("    set F0 I9; ")
                            TempPslData.append("    set IC IB ")
                            TempPslData.append("    add IC I9 ")
                            TempPslData.append("    set F0 IC; Total ROM size ")

                            TempPslData.append("    compare I6 I4; compare retry counter to max retry count ")
                            TempPslData.append("    je _end2; error, stop loop ")
                            
                            TempPslData.append("    ")
                            TempPslData.append("_NewBuToORG_loop3: ")
                            
                            TempPslData.append("    ")
                            TempPslData.append("    read B1 F0 I1; read block 4KB ")
                            TempPslData.append("    rdsts I5; read the HW status into I5 ")
                            TempPslData.append("    compare I5 0; ")
                            TempPslData.append("    jne _NewBuToOrg_retry3; ")
                            
                            TempPslData.append("    ")
                            # REM TempPslData.append("    set F0 I8; ")
                            TempPslData.append("    set IC IB ")
                            TempPslData.append("    add IC I8 ")
                            TempPslData.append("    set F0 IC; Total ROM size ")


                            TempPslData.append("    eraseblk F0; erase backup address data ")
                            TempPslData.append("    rdsts I5; read the HW status into I5 ")
                            TempPslData.append("    compare I5 0; ")
                            TempPslData.append("    jne _NewBuToOrg_retry3; ")
                            
                            TempPslData.append("    ")
                            TempPslData.append("    write F0 B1 I1; backup data ")
                            TempPslData.append("    rdsts I5; read the HW status into I5 ")
                            TempPslData.append("    compare I5 0; ")
                            TempPslData.append("    jne _NewBuToOrg_retry3; ")
                            
                            TempPslData.append("    ")
                            TempPslData.append("    add I0 I1; ")
                            # TempPslData.append("    compare I0 %s; compare count with BackupLength " %(str(hex(BackupLength))))
                            # TempPslData.append("    jge _before_backup_end3; if the count is greater or equal to %s then complete " %(str(hex(BackupLength))))
                            # if BackupLength > FlashSectionSize:
                            #     if NoRemainderCount >= START_COUNT:
                            #         TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashSectionSize))))
                            #         TempPslData.append("    jge _before_backup_end3; if the count is greater or equal to %s then complete  " %(str(hex(FlashSectionSize))))
                            #     else :
                            #         TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(FlashRemainderSize))))
                            #         TempPslData.append("    jge _before_backup_end3; if the count is greater or equal to %s then complete  " %(str(hex(FlashRemainderSize))))
                            # else:
                            TempPslData.append("    compare I0 %s; compare count with BIOS image size " %(str(hex(BackupLength))))
                            TempPslData.append("    jge _before_backup_end3; if the count is greater or equal to %s then complete  " %(str(hex(BackupLength))))

                            TempPslData.append("    ")
                            TempPslData.append("    sub I8 I1; ")
                            TempPslData.append("    sub I9 I1; ")
                            # REM TempPslData.append("    set F0 I9; ")
                            TempPslData.append("    set IC IB ")
                            TempPslData.append("    add IC I9 ")
                            TempPslData.append("    set F0 IC; Total ROM size ")
                            
                            TempPslData.append("    jmp _NewBuToORG_loop3; ")
                            
                            TempPslData.append("    ")
                            TempPslData.append("_before_backup_end3: ")        
                            TempPslData.append("    ; ------- start new backup to normal END------ ")                    
                            TempPslData.append("    ")

                        TempPslData.append("    je _end2;")
                TempPslData.append(" ")
                TempPslData.append("    ; ------- backup code END ------ ")
                TempPslData.append(" ")
                TempPslData.append("_StartNormalUpdate: ")

            # REM  =================================================================
            # REM     Normal Flash update process
            # REM  =================================================================
            TempPslData.append(" ")
            TempPslData.append("  ; ------------------------------------------------------------ ")
            TempPslData.append("  ; ------- Normal Flash update process ------ ")
            TempPslData.append("  ; ------------------------------------------------------------ ")
            TempPslData.append(" ")
            # if MiscType == '1' or MiscType == '9':
            if DealClearHeader == 1:
                TempPslData.append(" ")
                TempPslData.append("  ; Erase Header proccess start")
                if START_COUNT == 0:
                    # TempPslData.append(" ")
                    # TempPslData.append("set F0 %s;  " %(str(hex(FV_StartingAddress))))
                    # TempPslData.append("eraseblk F0; ")
                    # TempPslData.append("set F0 %s; Total ROM size " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
                    TempPslData.append(" ")
                    TempPslData.append("  ; Erase the Header first")
                    TempPslData.append(" ")
                    TempPslData.append("set IC IB ")
                    if HeaderClearAddress != 0: 
                        TempPslData.append("  add IC %s " %(str(hex(HeaderClearAddress))))
                    else:
                        TempPslData.append("  add IC %s " %(str(hex(FV_StartingAddress))))
                    TempPslData.append("  set F0 IC; Total ROM size ")
                    TempPslData.append("  eraseblk F0; ")
                    TempPslData.append("  set IC IB ")
                    TempPslData.append("  add IC %s " %(str(hex(SUBTRACT_BLOCK_SIZE_FROM_TOTAL_ROM_SIZE))))
                    TempPslData.append("  set F0 IC; Total ROM size ")
                    TempPslData.append(" ")

                if END_COUNT >= 1:
                    if START_COUNT == END_COUNT:
                        TempPslData.append(" ")
                        TempPslData.append("  ; Save org FV header save to B2")
                        TempPslData.append("  read B2 F0 I1; ")
                        TempPslData.append(" ")
                TempPslData.append("  ; Erase Header proccess END")
                TempPslData.append(" ")

            if TopswapCommand == "setts" and UseFTU.lower() == "true":
                TempPslData.append(" ")
                TempPslData.append("  ; --- Setting TopSwap bit ---")
                TempPslData.append("  setts; ")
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
                TempPslData.append("  set IC IB; This BiosStartAddress ")
                TempPslData.append("  add IC %s " %(str(hex(SkipEndOffset))))
                TempPslData.append("  compare F0 IC; ")
                TempPslData.append("  jge _writec; ")
                TempPslData.append("  set IC IB; This BiosStartAddress ")
                TempPslData.append("  add IC %s " %(str(hex(SkipOffset))))
                TempPslData.append("  compare F0 IC; ")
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
                    TempPslData.append("  jge _end; if the count is greater or equal to %s then complete  " %(str(hex(FlashRemainderSize))))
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
            # if MiscType == '1' or MiscType == '9':
            if DealClearHeader == 1:
                if END_COUNT >= 1:
                    TempPslData.append(" ")
                    TempPslData.append("  ; Backup Header proccess start")
                    if START_COUNT == 0:
                        TempPslData.append(" ")
                        TempPslData.append("  ; Need to erase FV Header seem that had be update!")
                        # TempPslData.append("  set F0 %s;  " %(str(hex(FV_StartingAddress))))
                        TempPslData.append("  set IC IB ")
                        TempPslData.append("  add IC %s " %(str(hex(FV_StartingAddress))))
                        TempPslData.append("  set F0 IC; Total ROM size ")
                        TempPslData.append("  eraseblk F0; ")
                        
                        TempPslData.append(" ")
                        # TempPslData.append("  set F0 %s;  " %(str(hex(HeaderBackupAddress))))
                        TempPslData.append("  ; Save B0(FV Header) to : %s " %(str(hex(HeaderBackupAddress))))
                        TempPslData.append("  ; When End Block update will save this to B2")
                        TempPslData.append("  set IC IB ")
                        TempPslData.append("  add IC %s " %(str(hex(HeaderBackupAddress))))
                        TempPslData.append("  set F0 IC; Total ROM size ")

                        TempPslData.append("  eraseblk F0; ")
                        TempPslData.append("  write F0 B0 I1; ")
                    if START_COUNT == END_COUNT:
                        TempPslData.append(" ")
                        TempPslData.append("  ; Last update FV Header back to %s" %(str(hex(FV_StartingAddress))))
                        # TempPslData.append("  set F0 %s;  " %(str(hex(FV_StartingAddress))))
                        TempPslData.append("  set IC IB ")
                        TempPslData.append("  add IC %s " %(str(hex(FV_StartingAddress))))
                        TempPslData.append("  set F0 IC; Total ROM size ")

                        TempPslData.append("  write F0 B2 I1; ")
                    TempPslData.append("  ; Backup Header proccess end")
                    TempPslData.append(" ")

            if TopswapCommand == "clearts" and UseFTU.lower() == "true":
                TempPslData.append(" ")
                TempPslData.append("  ; --- Clear TopSwap bit ---")
                TempPslData.append("  clearts; ")
                TempPslData.append(" ")
            TempPslData.append(" ")
            TempPslData.append("_end2: ")
            TempPslData.append(" ")

            TempPslData.append(" ")
            TempPslData.append("end ")

            if not os.path.exists(ScriptFilePath):
                name2 = WORKING_PATH+'/'+BIOS_GUARD_SL_FILE+"_"+ROM_PRIORITY + "_"+str(int(START_COUNT))+".psl"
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

            # name = WORKING_PATH+"/BuildPslBios_"+ROM_PRIORITY + "_"+ BIOS_GUARD_SL_FILE+"_"+str(int(START_COUNT))+".txt"
            # f = open(name, "w+")
            # for line in TempPslData:
            #     f.write(line + "\n")
            # f.close()

            # tempcmd = BIOS_GUARD_SL2BIN + ' ' + WORKING_PATH+'/'+ BIOS_GUARD_SL_FILE+"_"+str(START_FLASH_SECTION_IN_MB)+"M.psl " + PSL_OUT_FILENAME
            tempcmd = BIOS_GUARD_SL2BIN + ' ' + name2 +" " + PSL_OUT_FILENAME
            if MpBuildSupport == 1:
                tempcmd = tempcmd.replace("/","\\")
                MergerData.append(tempcmd)
            else :
                status = launchWithoutConsole(tempcmd)
                if status != 0:
                    return

            # %BIOS_GUARD_SL2BIN%  %BIOS_GUARD_SL_FILE%_%START_FLASH_SECTION_IN_MB%M.psl  %PSL_OUT_FILENAME%
            tempcmd = BIOS_GUARD_PB + " -script " + PSL_OUT_FILENAME +" -data " + FLASH_ROM + " -package " + FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_UPDATEPKG_FILENAME + " -use_sfam true -bios_svn " + BIOS_SVN + " -platform_id " + BIOS_GUARD_PLAT_ID + " -gfx_mitigation_dis true -use_ftu " + UseFTU
            if MpBuildSupport == 1:
                tempcmd = tempcmd.replace("/","\\")
                MergerData.append(tempcmd)                
            else:
                status = launchWithoutConsole(tempcmd)
                if status != 0:
                    return

            # %BIOS_GUARD_PB% -script %PSL_OUT_FILENAME% -data %FLASH_ROM% -package %BIOS_GUARD_UPDATEPKG_FILENAME% -use_sfam true -bios_svn %BIOS_SVN% -platform_id %BIOS_GUARD_PLAT_ID% -gfx_mitigation_dis true -use_ftu %UseFTU%
            if not os.path.exists(GENSIGNATURE_PATH):
                tempcmd = BIOS_GUARD_CRYPTCON + " -z -k " + PRIVATE_KEY_FILENAME + " -f " + FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_UPDATEPKG_FILENAME + " -o " + FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_SIGNATURE_FILENAME + " -s" 
            else:
                tempcmd = GENSIGNATURE_PATH + " " + FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_UPDATEPKG_FILENAME + " "+FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_SIGNATURE_FILENAME
            if MpBuildSupport == 1:
                tempcmd = tempcmd.replace("/","\\")
                if tempcmd.find(".bat") != -1:
                    tempcmd = 'call ' + tempcmd
                elif  tempcmd.find(".py") != -1:
                    tempcmd = 'python ' + tempcmd
                MergerData.append(tempcmd)
                tempcmd = 'IF %ERRORLEVEL% NEQ 0 SET /A errno^|=%ERRORLEVEL%'
                MergerData.append(tempcmd)
            else:
                tempcmd = tempcmd.replace("\\","/")
                if  tempcmd.find(".py") != -1:
                    tempcmd = 'python ' + tempcmd
                status = launchWithoutWine(tempcmd)
                if status != 0:
                    return

            if MpBuildSupport == 1:
                tempcmd=FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_UPDATEPKG_FILENAME + "+" + BIOS_GUARD_SCRIPT_HDR + "+" + FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_SIGNATURE_FILENAME + " " + FLASH_ROM_OUTPUT_FILENAME
                tempcmd = tempcmd.replace("/","\\")
                tempcmd="copy /b " + tempcmd
                MergerData.append(tempcmd)
                tempcmd = 'EXIT /B %errno%'
                MergerData.append(tempcmd)
            else:  
                bincopy3(FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_UPDATEPKG_FILENAME,BIOS_GUARD_SCRIPT_HDR,FLASH_ROM_OUTPUT_FILENAME + BIOS_GUARD_SIGNATURE_FILENAME, FLASH_ROM_OUTPUT_FILENAME)
                # copy /b %BIOS_GUARD_UPDATEPKG_FILENAME% + %BIOS_GUARD_SCRIPT_HDR% + %BIOS_GUARD_SIGNATURE_FILENAME% %FLASH_ROM_OUTPUT_FILENAME%
                delfile(".out_key")
                delfile(".out_PfatCer")
                delfile(BIOS_GUARD_UPDATEPKG_FILENAME)
            
            # tempcmd= "del .out_key"
            # MergerData.append(tempcmd)
            # tempcmd= "del .out_PfatCer"
            # MergerData.append(tempcmd)
            # tempcmd= "del "+BIOS_GUARD_UPDATEPKG_FILENAME
            # MergerData.append(tempcmd)
            # delfile(".out_key")
            # delfile(".out_PfatCer")
            # delfile(BIOS_GUARD_UPDATEPKG_FILENAME)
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
        while True:
            START_FLASH_SECTION=START_COUNT*FlashSectionSize 
            # START_FLASH_SECTION_IN_MB=START_FLASH_SECTION/FlashSectionSize
            if MpBuildSupport == 1:
                tempcmd= BIOS_GUARD_INTREGRATION_ROM + " " + WORKING_PATH+"/TempFolder/ABiosGuard_"+ROM_PRIORITY + "_"+str(int(START_COUNT))+".bin " + BIOS_GUARD_INTREGRATION_ROM
                tempcmd = tempcmd.replace("\\","/")
                # tempcmd= "copy /b "+tempcmd
                CopyData1.append(tempcmd)
            else:
                bincopy(BIOS_GUARD_INTREGRATION_ROM,WORKING_PATH+"/TempFolder/ABiosGuard_"+ROM_PRIORITY + "_"+str(int(START_COUNT))+".bin",BIOS_GUARD_INTREGRATION_ROM)
                # copy /b %BIOS_GUARD_INTREGRATION_ROM%+ABiosGuard%START_FLASH_SECTION_IN_MB%M.bin %BIOS_GUARD_INTREGRATION_ROM%

            # name = WORKING_PATH+"/ABiosGuard_"+ROM_PRIORITY + "_"+str(int(START_COUNT))+".bin"
            # print ("deleted "+name)
            # delfile(name)
            # # del ABiosGuard%START_FLASH_SECTION_IN_MB%M.bin
            # name = WORKING_PATH+"/AmiBiosGuardPSLOutput_" +ROM_PRIORITY + "_"+str(int(START_COUNT))+".bin"
            # print ("deleted "+name)
            # delfile(name)
            # del AmiBiosGuardPSLOutput_%START_FLASH_SECTION_IN_MB%M.bin
            # name = WORKING_PATH+"/AMI_"+str(int(START_COUNT))+".rom"
            # print ("deleted "+name)
            # if os.path.exists(name):
            #     delfile(name)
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
        # for root, dirs, files in os.walk(WORKING_PATH):
        #     for name in files:
        #         if(name.endswith(".psl")):
        #             # print(name)
        #             delfile(os.path.join(root, name))
        # del *.psl
        END_COUNT+=1
        # print (WORKING_PATH+'/'+ROM_PRIORITY)
        # delfile(WORKING_PATH+'/'+ROM_PRIORITY)
        # del %ROM_PRIORITY%
        BiosGuardHeaderData.append(MiscType + " " + FlashCMD + " " +  str((END_COUNT)) + " ;" +ROM_PRIORITY2)
        # echo %MiscType% %FlashCMD% %END_COUNT% ;%ROM_PRIORITY%>>%AMI_BIOS_GUARD_FLASH_CONFIGURATIONS%
        # goto BUILD_MEBIOS_REGION_ROM_REMAINDER

        # End do the SETUP_PARAMETERS 
    print ('')
    print ('Process Signing tool')
    # Multi Process supported
    if MpBuildSupport == 1:
        print ('Multi processing start!!!!')
        runtbats = list()
        k = 0
        for i in range(0, len(MergerData),6):
            if platform.system() == 'Windows':
                name = 'Build\mergeFvs'+str(k)+'.bat'
            else:
                name = 'Build/mergeFvs'+str(k)+'.bat'
            k = k + 1
            f = open(name, "w+")
            runtbats.append(name)
            f.write('echo off\n')
            f.write('SET /A errno=0\n')
            for j in range(0,6):
                if platform.system() == 'Windows':
                    f.write(MergerData[i+j] + "\n")
                else :
                    f.write(MergerData[i+j] + "\r\n")
            f.close()

        # print ('-------------------')
        # print (runtbats)
        # print ('-------------------')
        cpuconut = mp.cpu_count()
        print ('Cpu count:%d'%cpuconut)
        if SignCPUNumber == 0:
            pool = Pool() # Pool()
        else:
            if SignCPUNumber >= cpuconut:
                pool = Pool() # Pool()
            else:
                pool = Pool(SignCPUNumber)
        # print (runtbats)
        # The key thing here is that, using multiprocessing, the threads (well, processes) don't share state.
        # Parallel run of a function with multiple arguments
        # To use pool.map for functions with multiple arguments, partial can be used to set constant values to all arguments which are not changed during parallel processing, such that only the first argument remains for iterating. (The variable input needs to be always the first argument of a function, not second or later arguments).
        # Example: multiply all numbers in a list by 10
        # import multiprocessing
        # from functools import partial
        # data_list = [1, 2, 3, 4]
        # def prod_xy(x,y):
        #     return x * y
        # def parallel_runs(data_list):
        #     pool = multiprocessing.Pool(processes=4)
        #     prod_x=partial(prod_xy, y=10) # prod_x has only one argument x (y is fixed to 10)
        #     result_list = pool.map(prod_x, data_list)
        #     print(result_list)
        # if __name__ == '__main__':
        #     parallel_runs(data_list)
        # [10, 20, 30, 40]        
        # 
        # Frist way use Partial as belows codes.
        # customized_testfunc = partial(MultiPFuncationCall, Verbose_on=BiosGuard_Verbose_Log)
        # results = pool.map(customized_testfunc, runtbats)

        # Seconds way use map lamba pass two args to function.
        results = pool.map(launchWithoutConsole3, map(lambda x: (x, BiosGuard_Verbose_Log), runtbats))

        # results = pool.map(launchWithoutConsole,runtbats) 
        # print (results)
        for i in range(0, len(results)):
            if results[0] != 0x0:
                print ('!!!!  Error  !!!!')
                return
        pool.close()
        pool.join()
        print ('Multi processing end!!!!')
        # Del all bat files
        for i in runtbats:
            delfile(i)
    # else:
    #     # For speed up process seem py call the shell exe file take to long.
    #     print ('Singe processing start!!!!')
    #     name = 'mergeFvs.bat'
    #     f = open(name, "w+")
    #     for line in MergerData:
    #         #
    #         # Seem Linux system \n that will transfer to 0x0A.
    #         # But in Windows system that will transfer to 0x0A0D
    #         # For the match the window and linux create the same 
    #         # Biosguard image. use \r\n when run in Liunx
    #         #
    #         if platform.system() == 'Windows':
    #             f.write(line + "\n")
    #         else :
    #             f.write(line + "\r\n")
    #     f.close()
    #     launchWithoutConsole(name)
    #     print ('Singe processing end!!!!')
    #     delfile(name)

        print ('@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@')
        print ('copy all fvs !!')
        # name = 'CopyFvs.bat'
        # f = open(name, "w+")
        fristcopydat = 1
        for line in CopyData1:
            temparg = line.split()
            test2name = temparg[2]
            if (len(temparg) == 3):
                # bincopy(temparg[0],temparg[1],temparg[2])
                try:
                    with open(temparg[1], 'rb') as f:
                        chumk2 = f.read()
                except :
                    print ("Can't read a file %s"%temparg[1])
                    return 
                if fristcopydat == 1:
                    tempbytesdata = chumk2
                else:
                    tempbytesdata += chumk2
                fristcopydat = 0
        try:
            with open(test2name,'ab') as chunk_file:
                chunk_file.seek(0,2)
                chunk_file.write(tempbytesdata)
        except :
            print ("Can't create a file %s"%test2name)
            return 
            
        # f.close()
        # launchWithoutConsole(name)
        # delfile(name)

    if os.path.exists(WORKING_PATH+'/TempFolder'):
        shutil.rmtree(WORKING_PATH+'/TempFolder')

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
    BuildAmiBiosGuardHeader.UpdateAmiBiosGuardHeaderF(BiosGuardHeader, AMI_BIOS_GUARD_HEADER, "b")
    # %WORKING_PATH%/BuildAmiBiosGuardHeader.exe %AMI_BIOS_GUARD_FLASH_CONFIGURATIONS% %AMI_BIOS_GUARD_HEADER% a
    if not os.path.exists("Build/AmiCrbMeRoms/BiosGuard"):
        os.makedirs('Build/AmiCrbMeRoms/BiosGuard')
    # if not exist Build/AmiCrbMeRoms/BiosGuard (
    #     MKDIR Build/AmiCrbMeRoms/BiosGuard
    # )

    bincopy(AMI_BIOS_GUARD_HEADER,BIOS_GUARD_INTREGRATION_ROM,"Temp.bin")    
    # copy /b %AMI_BIOS_GUARD_HEADER%+%BIOS_GUARD_INTREGRATION_ROM% Temp.bin

    # Error check
    datsize = os.path.getsize("Temp.bin")
    if datsize > MEUD_BIOS_SIZE:
        print (" !!! Error !!!  ")
        print (" BiosGuard size over BIOSGUARD_MEUD_BIOS_SIZE token value ")
        print (" Target BiosGuard Image size:%x "%datsize)
        print (" BIOSGUARD_MEUD_BIOS_SIZE:%x "%MEUD_BIOS_SIZE)
    RomAlignment.RomAlignanmentFunction("Temp.bin", "Build/AmiCrbMeRoms/BiosGuard/TEMP.cap", str(MEUD_BIOS_SIZE))
    delfile("Temp.bin")

    shutil.copyfile("Build/AmiCrbMeRoms/BiosGuard/TEMP.cap", "Build/AmiCrbMeRoms/BiosGuard/BIOS.cap")

    # ================Create the BIOS.cap ===========
    print ("\n================Create the BIOS.cap ===========")
    INPUT_BIN="Build/AmiCrbMeRoms/BiosGuard/TEMP.cap"
    BIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/BIOS.cap"
    BEFORE_END_IMAGE_SIZE=MEUD_BIOS_SIZE-FWCAPSULE_IMAGE_ALIGN
    if BEFORE_END_IMAGE_SIZE != MEUD_BIOS_SIZE:
        BEFORE_END_IMAGE_SIZE-=SIGNATURE_SIZE
        status = cutrom(INPUT_BIN, "BeforeEndRom.bin", 0, BEFORE_END_IMAGE_SIZE)
        if status != 0:
            print ("Error on Cut rom exit tool")
            return
        if not os.path.exists(ORIGINAL_ROM_PATH):
            print ("Error can't find :%s "%ORIGINAL_ROM_PATH)
            return
        status = cutrom(ORIGINAL_ROM_PATH, "TempCert.bin", 0, FWCAPSULE_IMAGE_ALIGN)
        if status != 0:
            print ("Error on Cut rom exit tool")
            return

        bincopy("BeforeEndRom.bin","TempCert.bin","Temp.bin")
        RomAlignment.RomAlignanmentFunction("Temp.bin",BIN_SELECTION,str(MEUD_BIOS_SIZE))
        delfile("BeforeEndRom.bin")
        delfile("TempCert.bin")
        delfile("Temp.bin")

    if SHA_FULL_IMAGE_SUPPORT != 0:
        SIGN_LENGTHA=MEUD_BIOS_SIZE-SIGNATURE_SIZE
        print ("MEUD_BIOS_SIZE = %x" %MEUD_BIOS_SIZE)
        print ("SIGNATURE_SIZE = %x" %SIGNATURE_SIZE)
        print ("SIGN_LENTTHA = %x" %SIGN_LENGTHA)
        status = cutrom(BIN_SELECTION, "Temp2.bin", 0, SIGN_LENGTHA)
        if status != 0:
            print ("Error on Cut rom exit tool")
            return
        if FixedOldSHA256 == '0':
            status = BGRomLayout.BGRomaLayoutFun("Temp2.bin",MapFile,"Build/RomLayoutData.h","Build/BiosGuardRomLayoutEx.bin")
            if status != 0:
                print ("Error on BGRomaLayoutFun exit tool")
                delfile(BIN_SELECTION)
                delfile("Temp2.bin")
                return
        if not os.path.exists(GENSIGNATURE_PATH2):
            if FixedOldSHA256 == '0':
                # TEMPBIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS.cap"
                TEMPBIN2_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS2.cap"
                # Avoid can't find FwCapHdr ffs so don't use -m command.
                # [FwCapHdr] : Did not find valid FwCapHdr ffs inside 'Temp2.bin' to write FwSignature block to(0x530 bytes)
                # tempcmd = BIOS_GUARD_CRYPTCON + " -m -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -f Temp2.bin" + " -o " + TEMPBIN_SELECTION
                tempcmd = BIOS_GUARD_CRYPTCON + " -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f Temp2.bin" + " -o " + TEMPBIN2_SELECTION
                tempcmd = tempcmd.replace("\\","/")
                if  tempcmd.find(".py") != -1:
                    tempcmd = 'python ' + tempcmd
                launchWithoutWine(tempcmd)

                # tempcmd = BIOS_GUARD_CRYPTCON + " -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f " + TEMPBIN_SELECTION + " -o " + TEMPBIN2_SELECTION
                # if  tempcmd.find(".py") != -1:
                #     tempcmd = 'python ' + tempcmd
                # launchWithoutWine(tempcmd)
                status = cutrom(TEMPBIN2_SELECTION, "signature.bin", 0x00, SIGNATURE_SIZE)
                # delfile(TEMPBIN_SELECTION)
                delfile(TEMPBIN2_SELECTION)
            else:
                tempcmd = BIOS_GUARD_CRYPTCON + " -s -k " + PRIVATE_KEY_FILENAME + " -f Temp2.bin -o signature.bin"
                tempcmd = tempcmd.replace("\\","/")
                if  tempcmd.find(".py") != -1:
                    tempcmd = 'python ' + tempcmd        
                launchWithoutWine(tempcmd)
        else:
            if FixedOldSHA256 == '0':
                tempcmd = GENSIGNATURE_PATH2 + " Temp2.bin" + " signature.bin  Build/BiosGuardRomLayoutEx.bin"
            else:
                tempcmd = GENSIGNATURE_PATH2 + " Temp2.bin" + " signature.bin"
            if  tempcmd.find(".py") != -1:
                tempcmd = 'python ' + tempcmd
            tempcmd = tempcmd.replace("\\","/")
            launchWithoutWine(tempcmd)
        bincopy("Temp2.bin","signature.bin", BIN_SELECTION)
        delfile("Temp2.bin")
        delfile("signature.bin")

    # ================Create the BIOS+MESing.cap ===========
# :BuildBiosGuardMeRom2
    if ME_ALIGNMENT_SIZE != 0 and os.path.exists(MEFW_PATH):
        print ("\n================Create the BIOS+MESing.cap ===========")
        BuildAmiBiosGuardHeader.PatchAmiBiosGuardHeaderFunction(BiosGuardHeader, "Build/AmiCrbMeRoms/BiosGuard/TEMP.cap", "c")
        bincopy("Build/AmiCrbMeRoms/BiosGuard/TEMP.cap",MEFW_PATH, "Build/AmiCrbMeRoms/BiosGuard/TEMP.cap")
        
        BIOSGUARDME_SIZE=MEUD_BIOS_SIZE+ME_ALIGNMENT_SIZE
        # Error check
        datsize = os.path.getsize("Build/AmiCrbMeRoms/BiosGuard/TEMP.cap")
        if datsize > BIOSGUARDME_SIZE:
            print (" !!! Error !!!  ")
            print (" BiosGuard size over BIOSGUARD_MEUD_BIOS_SIZE + ME_ALIGNMENT_SIZE token value ")
            print (" Target BiosGuard Image size:%x"%datsize)
            print (" BIOSGUARDME_SIZE:%x" %BIOSGUARDME_SIZE)

        RomAlignment.RomAlignanmentFunction("Build/AmiCrbMeRoms/BiosGuard/TEMP.cap", "Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME.cap", str(BIOSGUARDME_SIZE))
        
        BIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME.cap"

        delfile(AMI_BIOS_GUARD_HEADER)
        delfile(BIOS_GUARD_INTREGRATION_ROM)
        if FWCAPSULE_IMAGE_ALIGN != 0x0:
            BEFORE_END_IMAGE_SIZE=BIOSGUARDME_SIZE - FWCAPSULE_IMAGE_ALIGN - SIGNATURE_SIZE
            status = cutrom(BIN_SELECTION, "BeforeEndRom.bin", 0, BEFORE_END_IMAGE_SIZE)
            if status != 0:
                print ("Error on Cut rom exit tool")
                return
            if not os.path.exists(ORIGINAL_ROM_PATH):
                print ("Error can't find :%s "%ORIGINAL_ROM_PATH)
                return
            status = cutrom(ORIGINAL_ROM_PATH, "TempCert.bin", 0, FWCAPSULE_IMAGE_ALIGN)
            if status != 0:
                print ("Error on Cut rom exit tool")
                return

            bincopy("BeforeEndRom.bin","TempCert.bin","Temp.bin")
            RomAlignment.RomAlignanmentFunction("Temp.bin",BIN_SELECTION,str(BIOSGUARDME_SIZE))
            delfile("BeforeEndRom.bin")
            delfile("TempCert.bin")
            delfile("Temp.bin")
        SIGN_LENGTH=BIOSGUARDME_SIZE-SIGNATURE_SIZE
        if SHA_FULL_IMAGE_SUPPORT != 0:
            status = cutrom(BIN_SELECTION, "Temp.bin", 0, SIGN_LENGTH)
            if status != 0:
                print ("Error on Cut rom exit tool")
                return
            if FixedOldSHA256 == '0':
                status = BGRomLayout.BGRomaLayoutFun("Temp.bin",MapFile,"Build/RomLayoutData.h","Build/BiosGuardRomLayoutEx.bin")
                if status != 0:
                    print ("Error on BGRomaLayoutFun exit tool")
                    delfile(BIN_SELECTION)
                    delfile("Temp.bin")
                    return
            if not os.path.exists(GENSIGNATURE_PATH2):
                if FixedOldSHA256 == '0':
                    # TEMPBIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS.cap"
                    TEMPBIN2_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS2.cap"
                    # Avoid can't find FwCapHdr ffs so don't use -m command.
                    # [FwCapHdr] : Did not find valid FwCapHdr ffs inside 'Temp2.bin' to write FwSignature block to(0x530 bytes)
                    # tempcmd = BIOS_GUARD_CRYPTCON + " -m -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -f Temp.bin" + " -o " + TEMPBIN_SELECTION
                    tempcmd = BIOS_GUARD_CRYPTCON + " -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f Temp.bin" + " -o " + TEMPBIN2_SELECTION
                    tempcmd = tempcmd.replace("\\","/")
                    if  tempcmd.find(".py") != -1:
                        tempcmd = 'python ' + tempcmd
                    launchWithoutWine(tempcmd)

                    # tempcmd = BIOS_GUARD_CRYPTCON + " -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f " + TEMPBIN_SELECTION + " -o " + TEMPBIN2_SELECTION
                    # if  tempcmd.find(".py") != -1:
                    #     tempcmd = 'python ' + tempcmd
                    # launchWithoutWine(tempcmd)
                    status = cutrom(TEMPBIN2_SELECTION, "signature.bin", 0x00, SIGNATURE_SIZE)
                    # delfile(TEMPBIN_SELECTION)
                    delfile(TEMPBIN2_SELECTION)
                else:
                    tempcmd = BIOS_GUARD_CRYPTCON + " -s -k " + PRIVATE_KEY_FILENAME + " -f Temp.bin -o signature.bin"
                    tempcmd = tempcmd.replace("\\","/")
                    if  tempcmd.find(".py") != -1:
                        tempcmd = 'python ' + tempcmd        
                    launchWithoutWine(tempcmd)
            else:
                if FixedOldSHA256 == '0':
                    tempcmd = GENSIGNATURE_PATH2 + " Temp.bin" + " signature.bin  Build/BiosGuardRomLayoutEx.bin"
                else:
                    tempcmd = GENSIGNATURE_PATH2 + " Temp.bin" + " signature.bin"
                if  tempcmd.find(".py") != -1:
                    tempcmd = 'python ' + tempcmd
                tempcmd = tempcmd.replace("\\","/")
                launchWithoutWine(tempcmd)
            bincopy("Temp.bin","signature.bin", BIN_SELECTION)
            delfile("Temp.bin")
            delfile("signature.bin")

# :Append_EC
    # ================Create the BIOS+ME+EC.cap ===========
    if EC_FW_BIN_ALIGNMENT_SIZE != 0:
        print ("\n================ Process with EC  ===========")
        if os.path.exists("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME.cap"):
            print ("\n================Create the BIOS+ME+EC.cap ===========")
            shutil.copyfile("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME.cap", "Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME2.cap")
            BuildAmiBiosGuardHeader.PatchAmiBiosGuardHeaderFunction(BiosGuardHeader, "Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME2.cap", "d")

            BIOSGUARDME_EC_SIZE=BIOSGUARDME_SIZE+EC_FW_BIN_ALIGNMENT_SIZE
            bincopy("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME2.cap",EC_FW_BIN_PATH, "Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDMEEC_TEMP.cap")
            delfile("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME2.cap")
            # Error check
            datsize = os.path.getsize("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDMEEC_TEMP.cap")
            if datsize > BIOSGUARDME_EC_SIZE:
                print (" !!! Error !!!  ")
                print (" BiosGuard size over BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARDME_EC_SIZE token value ")
                print (" Target BiosGuard Image size:%x "%datsize)
                print (" BIOSGUARDME_EC_SIZE:%x"%BIOSGUARDME_EC_SIZE)
            RomAlignment.RomAlignanmentFunction("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDMEEC_TEMP.cap", "Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME_EC.cap", str(BIOSGUARDME_EC_SIZE))            
            delfile("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDMEEC_TEMP.cap")
            BIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDME_EC.cap"
            if FWCAPSULE_IMAGE_ALIGN != 0x0:
                BEFORE_END_IMAGE_SIZE=BIOSGUARDME_EC_SIZE - FWCAPSULE_IMAGE_ALIGN - SIGNATURE_SIZE
                status = cutrom(BIN_SELECTION, "BeforeEndRom.bin", 0, BEFORE_END_IMAGE_SIZE)
                if status != 0:
                    print ("Error on Cut rom exit tool")
                    return
                if not os.path.exists(ORIGINAL_ROM_PATH):
                    print ("Error can't find :%s "%ORIGINAL_ROM_PATH)
                    return
                status = cutrom(ORIGINAL_ROM_PATH, "TempCert.bin", 0, FWCAPSULE_IMAGE_ALIGN)
                if status != 0:
                    print ("Error on Cut rom exit tool")
                    return

                bincopy("BeforeEndRom.bin","TempCert.bin","Temp.bin")
                RomAlignment.RomAlignanmentFunction("Temp.bin",BIN_SELECTION,str(BIOSGUARDME_EC_SIZE))
                delfile("BeforeEndRom.bin")
                delfile("TempCert.bin")
                delfile("Temp.bin")

            SIGN_LENGTH=BIOSGUARDME_EC_SIZE-SIGNATURE_SIZE
            if SHA_FULL_IMAGE_SUPPORT != 0:
                status = cutrom(BIN_SELECTION, "Temp.bin", 0, SIGN_LENGTH)
                if status != 0:
                    print ("Error on Cut rom exit tool")
                    return
                if FixedOldSHA256 == '0':
                    status = BGRomLayout.BGRomaLayoutFun("Temp.bin",MapFile,"Build/RomLayoutData.h","Build/BiosGuardRomLayoutEx.bin")
                    if status != 0:
                        print ("Error on BGRomaLayoutFun exit tool")
                        delfile(BIN_SELECTION)
                        delfile("Temp.bin")
                        return
                if not os.path.exists(GENSIGNATURE_PATH2):
                    if FixedOldSHA256 == '0':
                        # TEMPBIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS.cap"
                        TEMPBIN2_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS2.cap"
                        # Avoid can't find FwCapHdr ffs so don't use -m command.
                        # [FwCapHdr] : Did not find valid FwCapHdr ffs inside 'Temp2.bin' to write FwSignature block to(0x530 bytes)
                        # tempcmd = BIOS_GUARD_CRYPTCON + " -m -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -f Temp.bin" + " -o " + TEMPBIN_SELECTION
                        tempcmd = BIOS_GUARD_CRYPTCON + " -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f Temp.bin" + " -o " + TEMPBIN2_SELECTION
                        tempcmd = tempcmd.replace("\\","/")
                        if  tempcmd.find(".py") != -1:
                            tempcmd = 'python ' + tempcmd
                        launchWithoutWine(tempcmd)

                        # tempcmd = BIOS_GUARD_CRYPTCON + " -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f " + TEMPBIN_SELECTION + " -o " + TEMPBIN2_SELECTION
                        # if  tempcmd.find(".py") != -1:
                        #     tempcmd = 'python ' + tempcmd
                        # launchWithoutWine(tempcmd)
                        status = cutrom(TEMPBIN2_SELECTION, "signature.bin", 0x00, SIGNATURE_SIZE)
                        # delfile(TEMPBIN_SELECTION)
                        delfile(TEMPBIN2_SELECTION)
                    else:
                        tempcmd = BIOS_GUARD_CRYPTCON + " -s -k " + PRIVATE_KEY_FILENAME + " -f Temp.bin -o signature.bin"
                        tempcmd = tempcmd.replace("\\","/")
                        if  tempcmd.find(".py") != -1:
                            tempcmd = 'python ' + tempcmd        
                        launchWithoutWine(tempcmd)
                else:
                    if FixedOldSHA256 == '0':
                        tempcmd = GENSIGNATURE_PATH2 + " Temp.bin" + " signature.bin  Build/BiosGuardRomLayoutEx.bin"
                    else:
                        tempcmd = GENSIGNATURE_PATH2 + " Temp.bin" + " signature.bin"
                    if  tempcmd.find(".py") != -1:
                        tempcmd = 'python ' + tempcmd
                    tempcmd = tempcmd.replace("\\","/")
                    launchWithoutWine(tempcmd)
                bincopy("Temp.bin","signature.bin", BIN_SELECTION)
                delfile("Temp.bin")
                delfile("signature.bin")

        #================Create only BIOSEC.cap ===========
        print ("\n================Create only BIOS+EC.cap ===========")
# :BuildBiosEc
        if os.path.exists(EC_FW_BIN_PATH):
            shutil.copyfile("Build/AmiCrbMeRoms/BiosGuard/BIOS.cap", "Build/AmiCrbMeRoms/BiosGuard/BIOS3.cap")
            BuildAmiBiosGuardHeader.PatchAmiBiosGuardHeaderFunction(BiosGuardHeader, "Build/AmiCrbMeRoms/BiosGuard/BIOS3.cap", "e")
            
            BIOSGUARD_EC_SIZE=MEUD_BIOS_SIZE+EC_FW_BIN_ALIGNMENT_SIZE    
            bincopy("Build/AmiCrbMeRoms/BiosGuard/BIOS3.cap",EC_FW_BIN_PATH, "Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDEC_TEMP.cap")
            delfile("Build/AmiCrbMeRoms/BiosGuard/BIOS3.cap")
            # Error check
            datsize = os.path.getsize("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDEC_TEMP.cap")
            if datsize > BIOSGUARD_EC_SIZE:
                print (" !!! Error !!!  ")
                print (" BiosGuard size over BIOSGUARD_MEUD_BIOS_SIZE + BIOSGUARD_EC_SIZE token value ")
                print (" Target BiosGuard Image size:%x "%datsize)
                print (" BIOSGUARD_EC_SIZE :%x " %BIOSGUARD_EC_SIZE)
            RomAlignment.RomAlignanmentFunction("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDEC_TEMP.cap", "Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDEC.cap", str(BIOSGUARD_EC_SIZE))
            
            delfile("Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDEC_TEMP.cap")
            BIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/BIOSGUARDEC.cap"

            if FWCAPSULE_IMAGE_ALIGN != 0x0:
                BEFORE_END_IMAGE_SIZE=BIOSGUARD_EC_SIZE - FWCAPSULE_IMAGE_ALIGN - SIGNATURE_SIZE
                status = cutrom(BIN_SELECTION, "BeforeEndRom.bin", 0, BEFORE_END_IMAGE_SIZE)
                if status != 0:
                    print ("Error on Cut rom exit tool")
                    return
                if not os.path.exists(ORIGINAL_ROM_PATH):
                    print ("Error can't find :%s "%ORIGINAL_ROM_PATH)
                    return
                status = cutrom(ORIGINAL_ROM_PATH, "TempCert.bin", 0, FWCAPSULE_IMAGE_ALIGN)
                if status != 0:
                    print ("Error on Cut rom exit tool")
                    return

                bincopy("BeforeEndRom.bin","TempCert.bin","Temp.bin")
                RomAlignment.RomAlignanmentFunction("Temp.bin",BIN_SELECTION,str(BIOSGUARD_EC_SIZE))
                delfile("BeforeEndRom.bin")
                delfile("TempCert.bin")
                delfile("Temp.bin")

            SIGN_LENGTH=BIOSGUARD_EC_SIZE-SIGNATURE_SIZE

            if SHA_FULL_IMAGE_SUPPORT != 0:
                status = cutrom(BIN_SELECTION, "Temp.bin", 0, SIGN_LENGTH)
                if status != 0:
                    print ("Error on Cut rom exit tool")
                    return
                if FixedOldSHA256 == '0':
                    status = BGRomLayout.BGRomaLayoutFun("Temp.bin",MapFile,"Build/RomLayoutData.h","Build/BiosGuardRomLayoutEx.bin")
                    if status != 0:
                        print ("Error on BGRomaLayoutFun exit tool")
                        delfile(BIN_SELECTION)
                        delfile("Temp.bin")
                        return
                if not os.path.exists(GENSIGNATURE_PATH2):
                    if FixedOldSHA256 == '0':
                        # TEMPBIN_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS.cap"
                        TEMPBIN2_SELECTION="Build/AmiCrbMeRoms/BiosGuard/S3BIOS2.cap"
                        # Avoid can't find FwCapHdr ffs so don't use -m command.
                        # [FwCapHdr] : Did not find valid FwCapHdr ffs inside 'Temp2.bin' to write FwSignature block to(0x530 bytes)
                        # tempcmd = BIOS_GUARD_CRYPTCON + " -m -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -f Temp.bin" + " -o " + TEMPBIN_SELECTION
                        tempcmd = BIOS_GUARD_CRYPTCON + " -r Build/BiosGuardRomLayoutEx.bin -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f Temp.bin" + " -o " + TEMPBIN2_SELECTION
                        tempcmd = tempcmd.replace("\\","/")
                        if  tempcmd.find(".py") != -1:
                            tempcmd = 'python ' + tempcmd
                        launchWithoutWine(tempcmd)

                        # tempcmd = BIOS_GUARD_CRYPTCON + " -c " + PRIVATE_KEY_FILENAME + " -k "+ PRIVATE_KEY_FILENAME + " -l 4096 -f " + TEMPBIN_SELECTION + " -o " + TEMPBIN2_SELECTION
                        # if  tempcmd.find(".py") != -1:
                        #     tempcmd = 'python ' + tempcmd
                        # launchWithoutWine(tempcmd)
                        status = cutrom(TEMPBIN2_SELECTION, "signature.bin", 0x00, SIGNATURE_SIZE)
                        # delfile(TEMPBIN_SELECTION)
                        delfile(TEMPBIN2_SELECTION)
                    else:
                        tempcmd = BIOS_GUARD_CRYPTCON + " -s -k " + PRIVATE_KEY_FILENAME + " -f Temp.bin -o signature.bin"
                        if  tempcmd.find(".py") != -1:
                            tempcmd = 'python ' + tempcmd        
                        tempcmd = tempcmd.replace("\\","/")
                        launchWithoutWine(tempcmd)
                else:
                    if FixedOldSHA256 == '0':
                        tempcmd = GENSIGNATURE_PATH2 + " Temp.bin" + " signature.bin  Build/BiosGuardRomLayoutEx.bin"
                    else:
                        tempcmd = GENSIGNATURE_PATH2 + " Temp.bin" + " signature.bin"
                    if  tempcmd.find(".py") != -1:
                        tempcmd = 'python ' + tempcmd
                    tempcmd = tempcmd.replace("\\","/")
                    launchWithoutWine(tempcmd)
                bincopy("Temp.bin","signature.bin", BIN_SELECTION)
                delfile("Temp.bin")
                delfile("signature.bin")

    delfile("Build/AmiCrbMeRoms/BiosGuard/TEMP.cap")

    for i in range(0, len(BiosBackUpMapDataUpdate)):
        if BiosBackUpMapDataUpdate[i] == 0:
            print ("Warning Input Arg %s didn't match at BiosMap.map"%BiosBackUpMapData[i].rstrip())
            print ("Could cause error please check Build/BiosBackupMap.map")
	
    print('Total time: %.1f s' % (time.time()-t1)) 
    return

if __name__ == '__main__':
    mp.freeze_support()
    sys.exit(main2())    