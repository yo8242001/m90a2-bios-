## @ RebaseAndPatchFspBinBaseAddress.py
#
# Copyright (c) 2017 - 2019, Intel Corporation. All rights reserved.<BR>
# SPDX-License-Identifier: BSD-2-Clause-Patent
#

import os
import sys
import re
import subprocess

if len(sys.argv) not in [6,7]:
  print ("RebaseAndPatchFspBinBaseAddress.py - Error in number of arguments received")
  print ("Usage - RebaseAndPatchFspBinBaseAddress.py <FlashMap file path> <FspBinPkg Folder> <Fsp.fd file name>\
  <Dsc file path to be patched> <pad_offset for Fsp-S Base Address> <OPTIONAL SplitFspBin.py tool path>")
# AMI_OVERRIDE_START - For py2exe
#  exit(1)
  sys.exit(1)
# AMI_OVERRIDE_END - For py2exe

flashMapName      = sys.argv[1]
fspBinPath        = sys.argv[2]
fspBinFile        = sys.argv[3]
targetDscFile     = sys.argv[4]
fvOffset          = int(sys.argv[5], 16)
fspBinFileRebased = "Fsp_Rebased.fd"
# AMI_OVERRIDE_START - For py2exe
#splitFspBinPath   = os.path.join("edk2","IntelFsp2Pkg","Tools","SplitFspBin.py")
splitFspBinPath   = os.path.join("IntelRoyalParkPkg", "edk2","IntelFsp2Pkg","Tools","SplitFspBin.exe")
# AMI_OVERRIDE_END - For py2exe
if len(sys.argv) == 7:
  splitFspBinPath   = sys.argv[6]
# AMI_OVERRIDE_START - Output Build folder
fspRebasedBinPath = "Build"
# AMI_OVERRIDE_END - Output Build folder

#
# Make sure argument passed or valid
#
if not os.path.exists(flashMapName):
  print ("WARNING!  " + str(flashMapName) + " is not found.")
# AMI_OVERRIDE_START - For py2exe
#  exit(1)
  sys.exit(1)
# AMI_OVERRIDE_END - For py2exe
fspBinFilePath = fspBinPath + os.sep + fspBinFile
if not os.path.exists(fspBinFilePath):
  print ("WARNING!  " + str(fspBinFilePath) + " is not found.")
# AMI_OVERRIDE_START - For py2exe
#  exit(1)
  sys.exit(1)
# AMI_OVERRIDE_END - For py2exe
if not os.path.exists(targetDscFile):
  print ("WARNING!  " + str(targetDscFile) + " is not found.")
# AMI_OVERRIDE_START - For py2exe
#  exit(1)
  sys.exit(1)
# AMI_OVERRIDE_END - For py2exe
ext_file = str(os.path.splitext(targetDscFile)[-1]).lower()
if ext_file != ".dsc":
  print ("WARNING!  " + str(targetDscFile) + " is not a dsc file")
# AMI_OVERRIDE_START - For py2exe
#  exit(1)
  sys.exit(1)
# AMI_OVERRIDE_END - For py2exe
if not os.path.exists(splitFspBinPath):
  print ("WARNING!  " + str(splitFspBinPath) + " is not found.")
# AMI_OVERRIDE_START - For py2exe
#  exit(1)
  sys.exit(1)
# AMI_OVERRIDE_END - For py2exe
  
#
# Get the FSP-S / FSP-M-T FV Base Address from Flash Map
#
file = open (flashMapName, "r")
data = file.read ()

# Get the Flash Base Address
# AMI_OVERRIDE_START - For AMI platform.fdf
#flashBase = int(data.split("FLASH_BASE")[1].split("=")[1].split()[0], 16)
flashBase = int(data.split("BaseAddress")[1].split("=")[1].split()[0], 16)
# AMI_OVERRIDE_END - For AMI platform.fdf

# Based on Build Target, select the section in the FlashMap file
flashmap = data

# Get FSP-S & FSP-M & FSP-T offset & calculate the base
for line in flashmap.split("\n"):
  if "PcdFlashFvFspSOffset" in line:
    fspSBaseOffset = int(line.split("=")[1].split()[0], 16)
  if "PcdFlashFvFspMOffset" in line:
    fspMBaseOffset = int(line.split("=")[1].split()[0], 16)
  if "PcdFlashFvFspTOffset" in line:
    fspTBaseOffset = int(line.split("=")[1].split()[0], 16)
file.close()

#
# Get FSP-M Size, in order to calculate the FSP-T Base. Used SplitFspBin.py script 
# to dump the header, and get the ImageSize in FSP-M section
#
pythontool = 'python'
if 'PYTHON_HOME' in os.environ:
    pythontool = os.environ['PYTHON_HOME'] + os.sep + 'python'
# AMI_OVERRIDE_START - Change for py2exe
#Process = subprocess.Popen(PythonPath + " "+ FspSplitBinPath + " info -f" + fspBinFilePath, stdout=subprocess.PIPE)
#Add shell=True for GCC build.
Process = subprocess.Popen("IntelRoyalParkPkg\Edk2\IntelFsp2Pkg\Tools\SplitFspBin.exe info -f" + fspBinFilePath, shell=True, stdout=subprocess.PIPE)
# AMI_OVERRIDE_END - Change for py2exe
Output = Process.communicate()[0]
FsptInfo = Output.rsplit(b"FSP_M", 1);
for line in FsptInfo[1].split(b"\n"):
  if b"ImageSize" in line:
    fspMSize = int(line.split(b"=")[1], 16)
    break

# Calculate FSP-S/M/T base address, to which re-base has to be done
fspSBaseAddress = flashBase + fspSBaseOffset + fvOffset
fspMBaseAddress = flashBase + fspMBaseOffset
fspTBaseAddress = flashBase + fspTBaseOffset

#
# Re-base FSP bin file to new address and save it as fspBinFileRebased using SplitFspBin.py
#
# AMI_OVERRIDE_START - Change for py2exe and output build folder
#rebaseArguments = fspBinFilePath + " -c s m t -b " + str(hex(fspSBaseAddress).rstrip("L")) + " " + str(hex(fspMBaseAddress).rstrip("L")) + " " + str(hex(fspTBaseAddress).rstrip("L")) + " -o" + fspBinPath + " -n " + fspBinFileRebased
rebaseArguments = fspBinFilePath + " -c s m t -b " + str(hex(fspSBaseAddress).rstrip("L")) + " " + str(hex(fspMBaseAddress).rstrip("L")) + " " + str(hex(fspTBaseAddress).rstrip("L")) + " -o" + fspRebasedBinPath + " -n " + fspBinFileRebased
#os.system(PythonPath + " " + FspSplitBinPath + " rebase -f" + rebaseArguments)
os.system("IntelRoyalParkPkg\Edk2\IntelFsp2Pkg\Tools\SplitFspBin.exe rebase -f" + rebaseArguments)
# AMI_OVERRIDE_END - Change for py2exe and output build folder

#
# Split FSP bin to FSP-S/M/T segments
#
# AMI_OVERRIDE_START - Change for py2exe and output build folder
#splitArguments = fspBinPath + "\\" + fspBinFileRebased + " -o " + fspBinPath + " -n Fsp_Rebased.fd"
splitArguments = fspRebasedBinPath +"\\" + fspBinFileRebased + " -o " + fspRebasedBinPath + " -n Fsp_Rebased.fd"
#os.system(PythonPath + " " + FspSplitBinPath + " split -f" + splitArguments)
os.system("IntelRoyalParkPkg\Edk2\IntelFsp2Pkg\Tools\SplitFspBin.exe split -f" + splitArguments)
# AMI_OVERRIDE_END - Change for py2exe and output build folder

#
# Patch dsc file with the re-based FSP-S/M/T address, so internally build will use the same.
#
DscFile  = open(targetDscFile, "r")
DscLines = DscFile.readlines()
DscFile.close()
DscContent = []
for line in DscLines:
  DscContent.append(line)
DscFile = open(targetDscFile,"w")
for index in range(len(DscContent)):
  DscLine = DscContent[index]
  Match = re.match("([\s_a-zA-Z0-9]+).Pcd(Fspt|Fspm|Fsps)BaseAddress",DscLine)
  if Match:
    DscLine = Match.group(1) + ".Pcd" + Match.group(2) + "BaseAddress|0x"
    if Match.group(2) == 'Fspt':
      BaseAddrStr = str(hex(fspTBaseAddress)[2:]).zfill(8).upper().rstrip('L')
    elif Match.group(2) == 'Fspm':
      BaseAddrStr = str(hex(fspMBaseAddress)[2:]).zfill(8).upper().rstrip('L')
    elif Match.group(2) == 'Fsps':
      BaseAddrStr = str(hex(fspSBaseAddress)[2:]).zfill(8).upper().rstrip('L')
    DscLine = DscLine + BaseAddrStr + "\n"
  DscFile.writelines(DscLine)
DscFile.close()
# AMI_OVERRIDE_START - For py2exe
#exit(0)
sys.exit(0)
# AMI_OVERRIDE_END - For py2exe
