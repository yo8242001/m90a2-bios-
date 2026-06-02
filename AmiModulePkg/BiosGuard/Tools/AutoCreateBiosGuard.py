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
import platform

def main2():
    parser = argparse.ArgumentParser(prog="my_example", usage="usage", description="a tool for AutoCreateBiosGuard Release files!!")
    parser.add_argument("--BiosMap", action='store_true', help="Create the BiosMap.map")
    parser.add_argument("--SfamRang", action='store_true',  help="Create BiosGuardRecoverymapElink.h")
    parser.add_argument("--SortBiosMap", action='store_true', help="Sort the BiosMap")
    parser.add_argument("--MeBiosMap", action='store_true', help="Create the MEBIOS map")
    parser.add_argument("--BiosGuardMap", action='store_true', help="Create the BiosGuardMap.map")
    parser.add_argument("-p", "--PlatformFdf", help="PlatformFDF file", default="Platform.fdf")    
    parser.add_argument("-b", "--BuildBiosmap", help="BiosMap setting range", default="BuildBiosGuardmapElink.h")

    #  TBD
    parser.add_argument("-s", "--Sfam", help="Sfam setting range", default="BiosGuardSfamRangeMapElink.h")
    parser.add_argument("-o", "--outfile", help="output file")

    parser.add_argument("-f", "--FitcOutputMap", help="FITC output Map", default="CML_U_Cons_Prod.map")
    parser.add_argument("-m", "--PreMeBiosMap", help="Pre MeBiosmap files", default="BuildBiosGuardMemapElink.h")
    # parser.add_argument("-x", "--Configxml", help="FITC config xml", default="Platform.fdf")
    # parser.add_argument("-m", "--MapImage", help="IFWI image map")
    # parser.add_argument("-b", "--BiosMapFile", help="BiosMap.map")
    args = parser.parse_args()
            
    if args.BiosMap:
        # Verify the input data
        # print ("Auto Create the BiosMap.map")
        if not os.path.exists(args.PlatformFdf):
            print ("Not ind the %s" %args.PlatformFdf)
            print ("exit the tool")
            return
        AutoPassingBiosMap(args.PlatformFdf,args.BuildBiosmap, args.outfile)
    elif args.SfamRang:
        # Verify the input data
        print ("Auto Create the BiosGuardSfam.h")
        if not os.path.exists(args.Sfam):
            print ("Not find the %s" %args.Sfam)
            print ("exit the tool")
            return
        if not os.path.exists(args.PlatformFdf):
            print ("Not find the %s" %args.PlatformFdf)
            print ("exit the tool")
            return

        AutoPassingRecoveryMapLink(args.PlatformFdf, args.Sfam, args.outfile)
    elif args.SortBiosMap:
        # Verify the input data
        print ("Create the Sort the BiosMap.map")
        if not os.path.exists(args.BuildBiosmap):
            print ("Not find the %s" %args.BuildBiosmap)
            print ("exit the tool")
            return

        SortBiosMapLink(args.BuildBiosmap, args.outfile)

    elif args.MeBiosMap:
        # Verify the input data
        # print ("Create MeBios Map")
        if not os.path.exists(args.FitcOutputMap):
            print ("Not find the %s" %args.FitcOutputMap)
            print ("exit the tool")
            return
        if not os.path.exists(args.PreMeBiosMap):
            print ("Not find the %s" %args.PreMeBiosMap)
            print ("exit the tool")
            return
        if not os.path.exists(args.BuildBiosmap):
            print ("Not find the %s" %args.BuildBiosmap)
            print ("exit the tool")
            return

        CreateMEBIOSMAP(args.FitcOutputMap, args.PreMeBiosMap, args.BuildBiosmap, args.outfile)
    elif args.BiosGuardMap:
        CreateBiosGuardMap(args.BuildBiosmap, args.outfile)

    print ("======================================================================")
    print ("Exit the tool")
    print ("======================================================================")

    return

def CreateMEBIOSMAP(FitcMap, PreMeMap, BiosMap, OutFile):
    print ("======================================================================")
    print ("- Proccess Fitc Output Image Map file, BuildBiosGuardMemapElink.h    -")
    print ("- And BiosMap.map.                                                   -")
    print ("- Create the Full Image ME and BIOSmap file                          -")
    print ("======================================================================")
    PreMeMapData = list()
    ReadFitcMapData = list()
    BiosMapData = list()
    type9data = list()

    f = open(PreMeMap)
    lines = f.readlines()
    f.close()   
    for line in lines:
        PreMeMapData.append(line)
    # print (PreMeMapData)
    # print ("\n------------------------")
    for i in range(0,len(PreMeMapData)):
        PreMeMapData[i] = PreMeMapData[i].split(',')
        # print PreMeMapData[i]
        if len(PreMeMapData[i]) < 4:
            print (PreMeMapData[i])
            print ("The data range error %x" %PreMeMapData[i])
            return
        # if len(PreMeMapData[i]) == 6:
        #     print ("Input PreME Map had pass the offset and leng")
        
        # print (PreMeMapData[i])
        PreMeMapData[i][len(PreMeMapData[i]) -1] = PreMeMapData[i][len(PreMeMapData[i]) -1].replace("\n","")
        PreMeMapData[i][1] = PreMeMapData[i][1].replace(" ","")
        # print (PreMeMapData[i])
        # If Input didn't had Update address but had StartAddr and Length.

    f = open(FitcMap)
    lines = f.readlines()
    f.close()   
    for line in lines:
        ReadFitcMapData.append(line)
    # print (ReadFitcMapData)
    # print ("\n------------------------")
    for i in range(0,len(ReadFitcMapData)):
        # In Python 2, the filter() function returned a list, 
        # the result of filtering a sequence through a function that returned True or False for each item in the sequence. 
        # In Python 3, the filter() function returns an iterator, not a list. 
        # ReadFitcMapData[i] = filter(None,ReadFitcMapData[i].split(" ")) that need to change.
        ReadFitcMapData[i] = list(filter(None,ReadFitcMapData[i].split(" ")))
        data1 = "".join(ReadFitcMapData[i][3:]).replace("\r\n","")
        data1 = data1.replace("\n","")
        # print ("Now find this ---------%s" %data1)
        for j in range(0,len(PreMeMapData)):
            data2 = PreMeMapData[j][1].replace(" ","")
            if data1 == data2:
                # print ("found : %s" %data2)
                if len(PreMeMapData[j]) == 4:
                    PreMeMapData[j] = " ".join(PreMeMapData[j])
                    # print (PreMeMapData[j])
                    PreMeMapData[j] = PreMeMapData[j] + " 0x" + ReadFitcMapData[i][0] + " 0x" + ReadFitcMapData[i][2] + " 0x" + ReadFitcMapData[i][0]
                    # print (PreMeMapData[j])
        if data1.lower() == "BIOSRegion".lower():
            BiosStartAddress = "0x" + ReadFitcMapData[i][0]
    
    print ("BiosStartAddress %s " %BiosStartAddress)
    print ("\n---------Update the Fitc Output Map get the offset and leng ---------------")
    newData1 = list()
    for i in range(0,len(PreMeMapData)):
        # print (type(PreMeMapData[i]))
        # print (PreMeMapData[i])
        if type(PreMeMapData[i]) == str:
            PreMeMapData[i] = list(filter(None,PreMeMapData[i].split(" ")))

        if len(PreMeMapData[i]) >= 5:
            # Del the arg 1 for name
            # ['0', 'DescriptorRegion', ' DescriptorRegion.bin', ' /DESC', ' 0', ' 0x1000']
            # Del the arg 2 for name
            # ['0', 'DescriptorRegion', ' DescriptorRegion.bin', ' /DESC', ' 0', ' 0x1000']
            PreMeMapData[i][1]=PreMeMapData[i][1].replace("(",'')
            PreMeMapData[i][1]=PreMeMapData[i][1].replace(")",'')
            data2 = PreMeMapData[i].pop(2)
            for j in range(0,len(PreMeMapData[i])):
                PreMeMapData[i][j] = PreMeMapData[i][j].replace(" ","")
            newData1.append(PreMeMapData[i])
    # print ("\n====================== Remove not match in the Fitc OutPut map ======================")
    for i in range(0,len(newData1)):
        # for the sorted need tranf to number.
        newData1[i][3] = int(newData1[i][3],16)
        newData1[i][4] = int(newData1[i][4],16)

        # print newData1[i]
    # print ("-------------------------")

    #
    # Sorted by FV start addresss
    #
    buffer1 = 0
    errorhappen = 0
    newData1 = sorted(newData1,key=lambda x:x[3])

    # newData3 = list()
    # # pop type 9 data
    # for i in range(0,len(newData1)):
    #     if newData1[i][0] != '9':
    #         newData3.append(newData1[i]) 
    #     else:
    #         type9data.append(newData1[i])
    # newData1 = newData3

    # for i in range(0,len(newData1)):
    #     if newData1[i][0] != '9':
    #         if buffer1 == newData1[i][3]:
    #             buffer1 = newData1[i][3] + newData1[i][4]
    #         else:
    #             errorhappen = 1
    #             break
    #     # # verify the last address should be equal to BiosStartAddress
    #     # if i == (len(newData1) - 1):
    #     #     if int(BiosStartAddress,16) != buffer1:
    #     #         errorhappen = 1
    #     #         break
    #     # # Aftre sorted we can tranfer the number to str.
    #     newData1[i][3] = str(hex(newData1[i][3]))
    #     newData1[i][4] = str(hex(newData1[i][4]))
        
        # print newData1[i]

    #  
    # Skip check ME area sequence because ME data could be put after BIOS.
    # <RegionOrder value="45213" label="Region Order" help_text="1=BIOS, 2=ME/IFWI, 3=GbE, 4=PDR, 5=EC" />
    # That Gbe region will put after BIOS. So this monent check sequence didn't correct.
    # Skip Check sequence.
    # 
    # if errorhappen == 1:
    #     print ("======================= ME Area din't sequence =======================")
    #     print '{:5}'.format("Type") + '{:25}'.format("Name") + '{:10}'.format("Command") + '{:>11}'.format("StartAddr") + '{:>11}'.format("Length") + '{:>11}'.format("NextAdd")
    #     for i in range(0,len(newData1)):
    #         if type(newData1[i][3]) == str: 
    #             newData1[i][3] = int(newData1[i][3],16)
    #             newData1[i][4] = int(newData1[i][4],16)
    #         nextad = newData1[i][3] + newData1[i][4]
    #         if type(newData1[i][3]) == int:
    #             newData1[i][3] = str(hex(newData1[i][3]))
    #             newData1[i][4] = str(hex(newData1[i][4]))
    #         if newData1[i][0] != '9':
    #             print '{:5}'.format(newData1[i][0]) + '{:25}'.format(newData1[i][1]) + '{:10}'.format(newData1[i][2]) + '{:>11}'.format(newData1[i][3]) + '{:>11}'.format(newData1[i][4]) + '{:>11}'.format(str(hex(nextad)))
    #     print '{:5}'.format('1') + '{:25}'.format('BiosStarAdd') + '{:10}'.format('') + '{:>11}'.format(BiosStartAddress)
    #     print ("!!!! ERROR ERROR exit tool")
        # return
    # print ("0000000000000000000000000000000000000000000000")
    # for i in range(0,len(type9data)):
    #     # print type9data[i]
    #     if type(type9data[i][3]) == int:
    #         type9data[i][3] = str(hex(type9data[i][3]))
    #     if type(type9data[i][4]) == int:
    #         type9data[i][4] = str(hex(type9data[i][4]))
    #     newData1.append(type9data[i])
    # print ("0000000000000000000000000000000000000000000000")
    #print ("\n====================== Append the BiosMap.map ======================")
    f = open(BiosMap)
    lines = f.readlines()
    f.close()   
    for line in lines:
        # print line
        newData1.append(line)
    for i in range(0,len(newData1)):
        if type(newData1[i]) == str:
            newData1[i] = newData1[i].replace("\r\n","")
            newData1[i] = newData1[i].replace("\n","")
            newData1[i] = list(filter(None,newData1[i].split(" ")))
            print (newData1[i])
            if len(newData1[i]) >= 5:
                newData1[i][3] = str(hex(int(newData1[i][3],16) + int(BiosStartAddress,16)))
                # newData1[i][4] = newData1[i][4].replace("\n","")
                if len(newData1[i]) >= 6:
                    if is_number(newData1[i][5]):
                        newData1[i][5] = str(hex(int(newData1[i][5],16) + int(BiosStartAddress,16)))
                    else:
                        tempdata2 = newData1[i][5].split('@')
                        if tempdata2[0].lower() == "skip":
                            if len(tempdata2) >= 3 and newData1[i][0] == '1':
                                SkipOffset = str(hex(int(tempdata2[1],16) + int(BiosStartAddress,16)))
                                SkipLength = tempdata2[2]
                                # print ("SkipOffset:%x SkipLength:%x"%(SkipOffset,SkipLength))
                                newData1[i][5] = tempdata2[0]+'@'+SkipOffset+'@'+SkipLength
                                # print (newData1[i][5])
                    if len(newData1[i]) >= 7:
                        if is_number(newData1[i][6]):
                            newData1[i][6] = str(hex(int(newData1[i][6],16) + int(BiosStartAddress,16)))
                        else:
                            tempdata2 = newData1[i][6].split('@')
                            if tempdata2[0].lower() == "skip":
                                if len(tempdata2) >= 3 and newData1[i][0] == '1':
                                    SkipOffset = str(hex(int(tempdata2[1],16) + int(BiosStartAddress,16)))
                                    SkipLength = tempdata2[2]
                                    # print ("SkipOffset:%s SkipLength:%s"%(SkipOffset,SkipLength))
                                    newData1[i][6] = tempdata2[0]+'@'+SkipOffset+'@'+SkipLength
                                    # print (newData1[i][6])
                        if len(newData1[i]) >= 8:
                            tempdata2 = newData1[i][7].split('@')
                            if tempdata2[0].lower() == "skip":
                                if len(tempdata2) >= 3 and newData1[i][0] == '1':
                                    SkipOffset = str(hex(int(tempdata2[1],16) + int(BiosStartAddress,16)))
                                    SkipLength = tempdata2[2]
                                    # print ("SkipOffset:%s SkipLength:%s"%(SkipOffset,SkipLength))
                                    newData1[i][7] = tempdata2[0]+'@'+SkipOffset+'@'+SkipLength
                                    # print (newData1[i][7])
                            if len(newData1[i]) >= 9:
                                tempdata2 = newData1[i][8].split('@')
                                if tempdata2[0].lower() == "skip":
                                    if len(tempdata2) >= 3 and newData1[i][0] == '1':
                                        SkipOffset = str(hex(int(tempdata2[1],16) + int(BiosStartAddress,16)))
                                        SkipLength = tempdata2[2]
                                        # print ("SkipOffset:%s SkipLength:%s"%(SkipOffset,SkipLength))
                                        newData1[i][8] = tempdata2[0]+'@'+SkipOffset+'@'+SkipLength
                                        # print (newData1[i][8])

            else:
                print ("Input BiosMap file didn't correct arg should be 5 items")

        # newData1[i][len(newData1[i]) -1] = newData1[i][len(newData1[i]) -1].replace("\n","")
        # print newData1[i]

    #
    # Update the Update address if no one
    #
    print ("\n====================== Update the update address ======================")
    for i in range(0,len(newData1)):
        if len(newData1[i]) == 5:
            newData1[i].append(newData1[i][3])
        print (newData1[i])
        if type(newData1[i][3]) == str:
            newData1[i][3] = int(newData1[i][3],16)
    #
    # Seem that ME region will could be put after BIOS.
    # <RegionOrder value="45213" label="Region Order" help_text="1=BIOS, 2=ME/IFWI, 3=GbE, 4=PDR, 5=EC" />
    # So Need to re sorted the BIOSME map to same as BIOSGUARDME.map file.(FITC map)
    #
    newData1 = sorted(newData1,key=lambda x:x[3])


    #
    # That need to put Type9 block at last Biosmap for avoid happen check wrong Block.
    #
    newData4 = list()
    type9data2 = list()
    # pop type 9 data
    for i in range(0,len(newData1)):
        if type(newData1[i][3]) == int:
            newData1[i][3] = str(hex(newData1[i][3]))
        if newData1[i][0] != '9':
            newData4.append(newData1[i]) 
        else:
            type9data2.append(newData1[i])
    newData1 = newData4
    for i in range(0,len(type9data2)):
        # print type9data2[i]
        if type(type9data2[i][3]) == int:
            type9data2[i][3] = str(hex(type9data2[i][3]))
        if type(type9data2[i][4]) == int:
            type9data2[i][4] = str(hex(type9data2[i][4]))
        newData1.append(type9data2[i])

    print ("\n========================= MeBIOS map ===============================")
    finaldata = newData1

    # Change the number format del the first 0 number.
    # example: 0x001000 to 0x1000
    for i in range(0,len(finaldata)):
        if type(finaldata[i][3]) == str:
            finaldata[i][3] = int(finaldata[i][3],16)
            finaldata[i][3] = str(hex(finaldata[i][3]))
        elif type(finaldata[i][3]) == int:
            finaldata[i][3] = str(hex(finaldata[i][3]))
        if type(finaldata[i][4]) == str:
            finaldata[i][4] = int(finaldata[i][4],16)
            finaldata[i][4] = str(hex(finaldata[i][4]))
        elif type(finaldata[i][4]) == int:
            finaldata[i][4] = str(hex(finaldata[i][4]))
        if type(finaldata[i][5]) == str:
            if is_number(finaldata[i][5]):
                finaldata[i][5] = int(finaldata[i][5],16)
                finaldata[i][5] = str(hex(finaldata[i][5]))
        elif type(finaldata[i][5]) == int:
            finaldata[i][5] = str(hex(finaldata[i][5]))

    # print '{:5}'.format("Type") + '{:25}'.format("Name") + '{:10}'.format("Command") + '{:>11}'.format("StartAddr") + '{:>11}'.format("Length") + '{:>11}'.format("UpdateAddr")
    # for i in range(0,len(finaldata)):
    #     print '{:5}'.format(finaldata[i][0]) + '{:25}'.format(finaldata[i][1]) + '{:10}'.format(finaldata[i][2]) + '{:>11}'.format(finaldata[i][3]) + '{:>11}'.format(finaldata[i][4]) + '{:>11}'.format(finaldata[i][5])
        # finaldata[i] = " ".join(finaldata[i]) + "\n"
    FormatOutMap(finaldata)
    print (" ")
    for i in range(0,len(finaldata)):
        finaldata[i] = " ".join(finaldata[i]) + "\n"
        # finaldata[i] = temp + "\n"    

    fp = open(OutFile,'w')
    fp.writelines(finaldata)
    fp.close
    print ("Success create %s" + OutFile)
    return

def SortBiosMapLink(BuildBiosmap, OutFile):
    print ("===============================================================================")
    print ("-  This will sort the input file: %s to output file: %s" %(BuildBiosmap,OutFile))
    print ("-  Also will verify the BiosMap sequence list if not sequence will show ERROR -")
    print ("================================================================================")
    result = list()
    f = open(BuildBiosmap)
    lines = f.readlines()
    f.close()   
    for line in lines:
        result.append(line)
    # print result
    print ("\n------------------------")
    for i in range(0,len(result)):
        result[i] = result[i].split(',')
        # print result[i]
        if len(result[i]) < 4:
            print (result[i])
            print ("The data range error %x" %result[i])
            return
         
        result[i][3] = list(filter(str.isalnum, result[i][3]))
        print (result[i])
        result[i][2] = int(result[i][2],16)
        # print result[i]
    
    data = sorted(result,key=lambda x:x[2])
    print ("\n--------After sort the data-----------\n")
    for i in range(0,len(data)):
        # Change back to 0x format for easy to reading
        data[i][2] = str(hex(data[i][2]))
        print (data[i])

    # Verify the data muse is sequence data
    for i in range(0,len(data)-1):
        if int(data[i][2],16)+int(data[i][3],16) == int(data[i+1][2],16):
            continue
        else:
            print ("\nERROR ERROR The data didn't sequence!!!")
            print (data[i])

    # Create the biosmap
    biosmap = list()
    for j in range(0,len(data)):
    
        # Need create the command for the BGT tools usage
        i = data[j][0] + " " + data[j][1] + " " + data[j][2] + " " + data[j][3] + "\n"
        biosmap.append(i)

    fp = open(OutFile,'w')
    fp.writelines(biosmap)
    fp.close
    print ("\nSuccess sort write to %s"%OutFile)



def AutoPassingRecoveryMapLink(PlatformFDF, Sfamfile, OutFile):
    result = list()
    NameResult = list()
    print ("======================================================================")
    print ("- Auto passing the Sfamfile and Platform fdf file to LockSfam range  -")
    print ("- The SfamFile date muse be FV_Name or Address|length                -")
    print ("- like FV_MAIN_WRAPPER,FV_FSP_S,FV_FSP,FV_BB,0x920000|0xe0000,       -")
    print ("- Sfamfile FV name muse same as define in the Platform.fdf           -")
    print ("- Will replace the FV name to PlatformFdf address and length         -")
    print ("- merge the sequence area, then output to files                      -")
    print ("======================================================================")
    f = open(Sfamfile)
    line = f.readline()
    f.close()   
    if line[-2] == '}':
        line = line[:-2]
    data = line.split('}')
    for i in range(0,len(data)):
        data[i] = data[i][1:]
        if data[i].find(',') != -1:
            test1 = data[i]
            data[i] = test1.replace(',', '|') 
            # data[i] = result[i].replace(',', '|')

    print ("Show the SfamFile data" )
    print (data)

    lines = list()
    # process the platformfdf
    # f = open(PlatformFDF)
    # lines = f.readlines()

    # f = open(PlatformFDF,errors='ignore')
    f = open(PlatformFDF,'rb')
    lines2 = f.readlines()
    for i in range(0,len(lines2)):
        if sys.version_info >= (3,0,0):
            lines.append(lines2[i].decode(errors='ignore'))
        else:
            lines.append(lines2[i].decode(errors='ignore').encode('utf-8'))
    # print (lines)

    FDCount = 0x0
    for i in range(0,len(lines)):
        # Process frist FD section data.
        if re.match(r'^#FD Section',lines[i]) != None:
            if re.match(r'^\[FD\.',lines[i+1]) != None:
                FDCount = FDCount + 1
                if FDCount > 1:
                    print ("\n Only process frist FD section data.\n")
                    print (" Skip process %s"%lines[i+1])
        if re.match(r'^0[xX][A-Fa-f0-9]+\|0[xX][A-Fa-f0-9]+[\s\n]+',lines[i]) != None and FDCount <= 1:
            if len(lines) >= (i+1):
                namefilter = lines[i+1].split()
                # print (len(namefilter))
                #RAW - NVRAM_BACKUP
                #FV = NVRAM
                #FV_FSP
                if(len(namefilter) == 3 or len(namefilter) == 1):
                    # print (lines[i].split())
                    # print (namefilter)
                    result.append(lines[i])
                    NameResult.append(lines[i+1])

    f.close()    
    # print (result)
    # print (NameResult)
    # deal the nameResult data
    for j in range(0,len(result)):
        i = result[j].split()[-1]
        # Remove the FV char
        result[j] = i
    # print (result)

    # deal the nameResult data
    for j in range(0,len(NameResult)):
        i = NameResult[j].split()[-1]
        # Remove the FV char
        NameResult[j] = i.lstrip('#')
    print ("\nShow the Platform FDF data" )
    print (NameResult)
    
    # print (len(data))
    # Replace the FV name to Address:leng ref the Platform.FDF
    for i in range(0,len(data)):
        # print (data[i])
        for j in range(0,len(NameResult)):
            if data[i] == NameResult[j]:
                print ("find the same name in platformfdf")
                print ("replace %s to %s" %(data[i],result[j]))
                data[i] = result[j]
    
    print ("\nChagne the FV name to address and length")
    print (data)

    # If FV name didn't find in platform.fdf delete that FV items.
    print ("\nVerify the FV name if not exist in platform.fdf deleted it!")
    var = 1
    maxleng = len(data)
    i = 0
    while var:
        if i == (maxleng - 1):
            var = 0
        if data[i].find('|') == -1:
            # can't find the | that mean no address find.
            # That need to deleted that item
            print ("The %s Not in Platform.fdf" %data[i])
            print ("deleted that FV name")
            del data[i]
            i = 0
            maxleng = len(data)
        else:
            i = i + 1

    for i in range(0,len(data)):
        data[i] = data[i].split('|')
        data[i][0] = int(data[i][0],16)        
    # print (data)

    data3 = sorted(data,key=lambda x:x[0])
    print ("\nfor 0 to big number address")
    # change int to hex
    for i in range(0,len(data3)):
        data3[i][0] = str(hex(data3[i][0]))
    print (data3)
    # process the data split to add[] and leng[]
    # for i in range(0,len(data3)):
    #     print data3[i]
    var = 1
    i = 0
    
    maxleng = len(data3)
    # print ("maxleng : " + str(maxleng))
    print ("Process the Sfam list")
    while var:
        print ("-----------------")
        # print maxleng
        print ("current i:%x" %i)
        if i == (maxleng -1):
            var = 0
            break
        if int(data3[i][0],16)+int(data3[i][1],16) == int(data3[i+1][0],16):
            print ("%s pluse %s == next address: %s" %(data3[i][0], data3[i][1], data3[i+1][0]))
            data3[i][1] = str(hex(int(data3[i][1],16) + int(data3[i+1][1],16)))
            print ("range to %s"%data3[i][1])
            del data3[i+1]
            maxleng = len(data3)
            print ("change maxleng to %x" %maxleng)
        elif int(data3[i][0],16)+int(data3[i][1],16) > int(data3[i+1][0],16):
            print ("%s pluse %s > next address:%s "%(data3[i][0], data3[i][1]), data3[i+1][0])
            overdata = int(data3[i][0],16) + int(data3[i][1],16) - int(data3[i+1][0],16)
            data3[i][1] = str(hex(int(data3[i][1],16) + int(data3[i+1][1],16) - overdata))
            print ("range to %s"%data3[i][1])
            del data3[i+1]
            maxleng = len(data3)
            print ("change maxleng to %x" %maxleng)
        else:
            print ("No match find current ++ !!")
            i = i + 1
            if i == (maxleng -1):
                var = 0
    print ("\nFinally the arrange the list to below")
    print (data3)
    # define BIOS_GUARD_RECOVERY_MAP_LIST @Elink(BiosGuardRecoveryMapList,"@Child","","%n")
    # Write the header file for C code ref it.
    # define BIOS_GUARD_SFAM_MAP {address,len},{address,leng},
    outdata = "#define BIOS_GUARD_SFAM_MAP "
    for i in range(0,len(data3)):
        outdata = outdata + "{" + data3[i][0] + "," + data3[i][1] + "},"
    print (outdata)

    fp = open(OutFile,'w')
    fp.writelines(outdata)
    fp.close
    print ("Success update the %s" + OutFile)
    return

def tranfBIOSFVname(name):

    if name == 'NVRAM':
        temp ='BIOS_FV_NVRAM.bin'
    elif name == 'NVRAM_BACKUP':
        temp ='BIOS_FV_NVRAM_BACKUP.bin'
    elif name == 'WHEA':
        temp ='BIOS_FV_' + name + '.bin'
    elif name == 'WHEABASE':
        temp ='BIOS_FV_WHEA.bin'
    elif name == 'GPNV':
        temp ='BIOS_FV_' + name + '.bin'
    elif name == 'FIT':
        temp ='BIOS_FV_FIT.bin'
    elif name == 'OA_TABLE':
        temp ='BIOS_FV_OA.bin'
    elif name == 'FV_MAIN_WRAPPER':
        temp ='BIOS_FV_MAIN.bin'
    elif name == 'FV_MAIN':
        temp ='BIOS_FV_MAIN.bin'
    elif name == 'FV_NETWORK_WRAPPER':
        temp ='BIOS_FV_NETWORK.bin'
    elif name == 'FV_SMBIOS':
        temp ='BIOS_FV_SMBIOS.bin'
    elif name == 'FV_DATA':
        temp ='BIOS_FV_DATA.bin'
    elif name == 'FV_BB_AFTER_MEMORY_BACKUP':
        temp ='BIOS_FV_AfterBB_BU.bin'
    elif name == 'FV_FSP_S_BACKUP':
        temp ='BIOS_FV_FSPS_BU.bin'
    elif name == 'FV_BB_AFTER_MEMORY':
        temp ='BIOS_FV_AfterBB.bin'
    elif name == 'FV_FSP_S':
        temp ='BIOS_FV_FSPS.bin'
    elif name == 'FV_FSP_BACKUP':
        temp ='BIOS_FV_FSPTM_BU.bin'
    elif name == 'FV_BB_BACKUP':
        temp ='BIOS_FV_BB_BU.bin'
    elif name == 'FV_FSP':
        temp ='BIOS_FV_FSPTM.bin'
    elif name == 'FV_BB':
        temp ='BIOS_FV_BB.bin'
    else:
        if re.match(r"^FV_.*", name) != None:
            name = name[3:]
        temp = list(filter(str.isalnum, name))
        temp ='BIOS_FV_' + name+'.bin'
    return temp

def tranfCommandLine(name):

    if name == 'NVRAM':
        temp = '/N'
    elif name == 'NVRAM_BACKUP':
        temp = '/NB'
    elif name == 'WHEA':
        temp = '/WHEA'
    elif name == 'WHEABASE':
        temp = '/WHEA'
    elif name == 'GPNV':
        temp = '/GPNV'
    elif name == 'FIT':
        temp = '/FIT'
    elif name == 'OA_TABLE':
        temp = '/OA'
    elif name == 'FV_MAIN_WRAPPER':
        temp = '/P'
    elif name == 'FV_MAIN':
        temp = '/P'
    elif name == 'FV_NETWORK_WRAPPER':
        temp = '/NETWORK'
    elif name == 'FV_SMBIOS':
        temp = '/SMBIOS'
    elif name == 'FV_DATA':
        temp = '/DATA'
    elif name == 'FV_BB_AFTER_MEMORY_BACKUP':
        temp = '/BUAB'
    elif name == 'FV_FSP_S_BACKUP':
        temp = '/BUS'
    elif name == 'FV_BB_AFTER_MEMORY':
        temp = '/AB'
    elif name == 'FV_FSP_S':
        temp = '/FSPS'
    elif name == 'FV_FSP_BACKUP':
        temp = '/BUTM'
    elif name == 'FV_BB_BACKUP':
        temp = '/BUB'
    elif name == 'FV_FSP':
        temp = '/FSPTM'
    elif name == 'FV_BB':
        temp = '/B'
    else:
        if re.match(r"^FV_.*", name) != None:
            name = name[3:]
        temp = list(filter(str.isalnum, name))
        temp="".join(temp)
        temp = "/"+temp

    return temp

def AutoPassingBiosMap(PlatformfdfData,BuildBiosmap,Outputname):
    # use lineread file 
    # find the specical line had | char
    print ("======================================================================")
    print ("- Auto passing BiosGuardMapElink and Platform.fdf to Create BIOSMAP  -")
    print ("- BiosGuardMapElink format                                           -")
    print ("- {FV_NAME BinName command Address length UpdateAddress}             -")
    print ("- FV_NAME must same as Platform.fdf, It will support auto-update it. -")
    print ("- If FV_NAME didn't same as Platform.fdf. It didn't auto-update it.  -")
    print ("======================================================================")

    result = list()
    NameResult = list()
    BuildBiosMapData = list()
    OutputData = list()
    RNameReseult = list()
    Rresult = list()
    globaldata = list()
    removeindex = list()
    type9data = list()
    lines = list()
    BiosSize = 0x00

    # f = open(PlatformfdfData,errors='ignore')
    f = open(PlatformfdfData,'rb')
    lines2 = f.readlines()
    for i in range(0,len(lines2)):
        if sys.version_info >= (3,0,0):
            lines.append(lines2[i].decode(errors='ignore'))
        else:
            lines.append(lines2[i].decode(errors='ignore').encode('utf-8'))
    # print (lines)

    FDCount = 0x0
    for i in range(0,len(lines)):
        # Process frist FD section data.
        if re.match(r'^#FD Section',lines[i]) != None:
            if re.match(r'^\[FD\.',lines[i+1]) != None:
                FDCount = FDCount + 1
                if FDCount > 1:
                    print ("\n Only process frist FD section data.\n")
                    print (" Skip process %s"%lines[i+1])
        if re.match(r'^0[xX][A-Fa-f0-9]+\|0[xX][A-Fa-f0-9]+[\s\n]+',lines[i]) != None and FDCount <= 1:
            if len(lines) >= (i+1):
                namefilter = lines[i+1].split()
                # print (len(namefilter))
                #RAW - NVRAM_BACKUP
                #FV = NVRAM
                #FV_FSP
                if(len(namefilter) == 3 or len(namefilter) == 1):
                    # print (lines[i].split())
                    # print (namefilter)
                    result.append(lines[i])
                    NameResult.append(lines[i+1])
        #
        # Get BIOS image size.
        #
        if re.match(r"^Size =.*", lines[i]) != None and FDCount <= 1:
            # print (lines[i])
            tempdata = lines[i].split()
            BiosSize = int(tempdata[len(tempdata) -1],16)
    f.close() 
    # print ("result size :%x " %(len(result))
    # print ("NameResult size :%x" %(len(NameResult))
    # print ("==================== Show the Platform data ====================")

    #print result
    # print NameResult
    # deal the nameResult data
    for j in range(0,len(NameResult)):
        i = NameResult[j].split()[-1]
        # keep the Alphabet and number
        # i = list(filter(str.isalnum, i))
        # Remove the FV char

        # Del # word
        if i[0] == '#':
            i = i[1:]
        NameResult[j] = i
    # print NameResult
    
    # deal the address and length
    for j in range(0,len(result)):
        i = result[j].replace('|', ' ')
        i = i.replace('\n','')
        result[j] = i
    # print result
    # ------------------------ Now we had platform.fdf name and address size-------------------------
    #
    # ['NVRAM', 'NVRAM_BACKUP', 'OA_TABLE', 'FV_MAIN_WRAPPER', 'FV_NETWORK_WRAPPER', 'FV_DATA', 'FV_BB_AFTER_MEMORY', 'FV_FSP_S', 'FV_FSP', 'FV_BB']
    # ['0x0 0x30000', '0x30000 0x30000', '0x60000 0x10000', '0x70000 0x340000', '0x3b0000 0x3c0000', '0x770000 0xB0000', '0x820000 0xd0000', '0x8f0000 0x98000', '0x988000 0xb8000', '0xa40000 0xc0000'] 
    #

    # ------------------------- Start process BuildBiosMap data ------------------------------------
    print ("------------------------- Start process BuildBiosMap data -------------------------")
    if os.path.exists(BuildBiosmap):
        f = open(BuildBiosmap)
        lines = f.readlines()
        f.close()   
        for line in lines:
            BuildBiosMapData.append(line)
    
    # 1, NVRAM, BIOS_FV_NVRAM.bin,/N, 0x0, 0x30000
    # 1, NVRAM_BACKUP, BIOS_FV_NVRAM_BACKUP.bin,/NB,0x30000,0x30000
    # 1, OA_TABLE, BIOS_FV_OA.bin,/OA,
    # 1, FV_DATA, BIOS_FV_DATA.bin,/DATA, 
    # 1, FV_MAIN_WRAPPER1, BIOS_FV_MAIN1.bin,/P1, 0x70000, 0x300000
    # 1, FV_MAIN_WRAPPER2, BIOS_FV_MAIN2.bin,/P2, 0x370000, 0x40000
    # 1, FV_BB_AFTER_MEMORY, BIOS_FV_AfterBB.bin,/AB, 0x820000, 0xd0000
    # 1, FV_FSP_S, BIOS_FV_FSPS.bin,/FSPS, 0x8f0000, 0x98000
    # 1, FV_FSP, BIOS_FV_FSPTM.bin,/FSPTM, 0x988000, 0xb8000
    # 1, FV_NETWORK_WRAPPER, BIOS_FV_NETWORK.bin,/NETWORK, 0x3b0000, 0x3c0000        

    for i in range(0,len(BuildBiosMapData)):
        print (BuildBiosMapData[i].replace("\n",""))
        tempBiosMap = BuildBiosMapData[i].replace("\r\n","")
        tempBiosMap = tempBiosMap.replace("\n","")
        tempBiosMap = tempBiosMap.replace(" ","")
        tempBiosMap = tempBiosMap.split(",")
        # print ("----------------------------")
        # print tempBiosMap 
        # if len(tempBiosMap) == 5:
        #     print ("not thing need to update.")
        #     OutputData.append(tempBiosMap)
        #     continue
        for platformIndex in range(0,len(NameResult)):
            if tempBiosMap[0] == NameResult[platformIndex]:
                # print ("find the match define. updating")
                if len(tempBiosMap) == 2:
                    # print ("Update NameBin command address size")
                    temp = tranfBIOSFVname(NameResult[platformIndex])
                    # print temp
                    tempBiosMap.append(temp)
                    temp = tranfCommandLine(NameResult[platformIndex])
                    # print temp
                    tempBiosMap.append(temp)
                    temp = result[platformIndex].split()
                    # print temp
                    tempBiosMap.append(temp[0])
                    tempBiosMap.append(temp[1])
                elif len(tempBiosMap) == 3:
                    # print ("Update command address size")
                    temp = tranfCommandLine(NameResult[platformIndex])
                    # print temp
                    tempBiosMap.append(temp)
                    temp = result[platformIndex].split()
                    # print temp
                    tempBiosMap.append(temp[0])
                    tempBiosMap.append(temp[1])

                elif len(tempBiosMap) == 4:
                    # print ("Update address size")
                    temp = result[platformIndex].split()
                    # print temp
                    tempBiosMap.append(temp[0])
                    tempBiosMap.append(temp[1])

                elif len(tempBiosMap) == 5:
                    # print ("Update size")
                    temp = result[platformIndex].split()
                    # print temp
                    tempBiosMap.append(temp[1])
                # NameResult.pop(platformIndex)
                # result.pop(platformIndex)
                removeindex.append(platformIndex)
        #
        # Case input FV_Name didn't match any FV in Platform.fdf
        # And the data didn't include the Binname command address length
        # So Skip this FV_Name avoid later process OutputData get error.
        #
        if len(tempBiosMap) >= 6:
            OutputData.append(tempBiosMap)
    print ("\n######################## After update BiosMap as below ########################")
    for i in range(0,len(OutputData)):
        print (OutputData[i])

    #
    # save Type 9 to map list end
    #
    returndata2 = list()
    for i in range(0,len(OutputData)):
        if int(OutputData[i][0]) != 0x9:
            returndata2.append(OutputData[i])
        else:
            type9data.append(OutputData[i])
    OutputData = returndata2

    # need do the sorted because the removeindex could be not sequence
    # And we need to pop the item begin form end side.
    # Use the set command that will delete same index data.
    removeindex2 = list(set(removeindex))
    # print removeindex2
    # removeindex = sorted(removeindex,key=lambda x:x)
    # print removeindex
    
    for i in range(len(removeindex2)-1,-1,-1):
        result.pop(removeindex2[i])
        NameResult.pop(removeindex2[i])

    # print ("\n#################### Platform.fdf had not match the BiosMap ####################")
    # print NameResult
    # print result

    #
    # Verify the remain Platform.fdf block range 
    #
    # print ("\n################## Verify the remain Platform.fdf block range ##################")

    for platformIndex in range(0,len(NameResult)):
        temp = result[platformIndex].split()
        targadd = int(temp[0],16)
        # print ("Now check the " + str(hex(targadd)))
        find = 0
        for i in range(0,len(OutputData)):
            addr = int(OutputData[i][4],16)
            endadd = addr + int(OutputData[i][5],16)
            # print str(hex(targadd)) + " >= " + str(hex(addr)) + " and " + str(hex(targadd)) + " < " + str(hex(endadd))
            if ((targadd>=addr) and (targadd<endadd)):
                # print NameResult[platformIndex] + " -- range cover in below setting !!"
                # print ("    [" + " ".join(OutputData[i]) + "]")
                find = 1
        if find == 0:
            RNameReseult.append(NameResult[platformIndex])
            Rresult.append(result[platformIndex])
                
    print ("\n@@@@@@@@@@@@@@ Below date from Platform.fdf that need to process @@@@@@@@@@@@@@")
    print (RNameReseult)
    print (Rresult)
    #
    # Put the remain Platform.fdf data to BiosMap.
    #
    for i in range(0,len(OutputData)):
        globaldata.append(OutputData[i])
    #['FV_NETWORK_WRAPPER', ' BIOS_FV_NETWORK.bin', '/NETWORK', ' 0x3b0000', '0x3c0000']
    for i in range(0,len(RNameReseult)):
        temp = "1 " + RNameReseult[i] + " " + tranfBIOSFVname(RNameReseult[i])
        temp = temp + " " + tranfCommandLine(RNameReseult[i])
        temp = temp + " " + Rresult[i].split()[0]
        temp = temp + " " + Rresult[i].split()[1]
        temp = temp.split()
        globaldata.append(temp)

    # print ("@@@@@@@@@@@@@ sort BiosMap data @@@@@@@@@@@@@@@@@@@@")
    # Tranfer data to int data.
    for i in range(0,len(globaldata)):
        # print globaldata[i]
        globaldata[i][4] = int(globaldata[i][4],16)
    # Start sorted map
    returndata = sorted(globaldata,key=lambda x:x[4])

    # Tranfer the data back the str
    for i in range(0,len(returndata)):
        returndata[i][4] = str(hex(returndata[i][4]))
        # print returndata[i]

    # =================== Verify Map must is sequence data ===================
    print ("\n=================== Verify Map must is sequence data ===================")
    find = 0
    gaplist = list()
    for i in range(0,len(returndata)-1):
        if int(returndata[i][4],16)+int(returndata[i][5],16) == int(returndata[i+1][4],16):
            continue
        else:
            print ("\nERROR ERROR Map didn't sequence!!!")
            print (returndata[i])
            find = 1
            # Deal with gap area 
            if int(returndata[i+1][4],16) > int(returndata[i][4],16)+int(returndata[i][5],16):
                print ("!! Here had Gap area auto crate the data to it.")
                tempadd =int(returndata[i][4],16)+int(returndata[i][5],16)
                templen = int(returndata[i+1][4],16) - tempadd
                gapname = "1 gap" + str(len(gaplist))
                gapbinname = "gap" + str(len(gaplist)) +".bin"
                gapcommand = "/gap" + str(len(gaplist))
                newdata = gapname + " " +gapbinname + " " +gapcommand + " " +str(hex(tempadd)) + " " +str(hex(templen))
                newdata = newdata.split()
                gaplist.append(newdata)
    #
    # For check last one data range.
    #
    if BiosSize > int(returndata[len(returndata)-1][4],16)+int(returndata[len(returndata)-1][5],16):
            print ("!! Here had Gap area auto crate the data to it2.")
            tempadd =int(returndata[len(returndata)-1][4],16)+int(returndata[len(returndata)-1][5],16)
            templen = BiosSize - tempadd
            gapname = "1 gap" + str(len(gaplist))
            gapbinname = "gap" + str(len(gaplist)) +".bin"
            gapcommand = "/gap" + str(len(gaplist))
            newdata = gapname + " " +gapbinname + " " +gapcommand + " " +str(hex(tempadd)) + " " +str(hex(templen))
            newdata = newdata.split()
            gaplist.append(newdata)
            find = 1

    if find == 0:
        print ("BiosMap data is a sequence!!!")
    else:
        for i in range(0,len(gaplist)):
            # print gaplist[i]
            returndata.append(gaplist[i])
        #
        # need to re sort data
        #
        for i in range(0,len(returndata)):
            returndata[i][4] = int(returndata[i][4],16)
        # Start sorted map
        returndata = sorted(returndata,key=lambda x:x[4])
        # Tranfer the data back the str
        for i in range(0,len(returndata)):
            returndata[i][4] = str(hex(returndata[i][4]))
            # print returndata[i]
    
    #
    # Restore Type 9 to map list end
    #
    for i in range(0,len(type9data)):
            returndata.append(type9data[i])
    print ("-------------test ------------------------\n")
    for i in range(0,len(returndata)):
        print (returndata[i])
        # 
        # Check Update address if not number.
        # That need to insert update address.
        # 
        if len(returndata[i]) >= 7:
            if is_number(returndata[i][6]) == False:
                returndata[i].insert(6,returndata[i][4])
        print (returndata[i])

    print ("\n@@@@@@@@@@@@@@@@@@@@ Finish create the BiosMap data @@@@@@@@@@@@@@@@@@@@")
    for i in range(0,len(returndata)):
        # Del FV name didn't need to use. arg 1
        # 1, NVRAM, BIOS_FV_NVRAM.bin,/N, 0x0, 0x30000
        # Del FV name didn't need to use. arg 2
        # 1, NVRAM, BIOS_FV_NVRAM.bin,/N, 0x0, 0x30000
        returndata[i][1] = returndata[i][1].replace("(",'')
        returndata[i][1] = returndata[i][1].replace(")",'')
        del returndata[i][2]

    FormatOutMap(returndata)

    for i in range(0,len(returndata)):
        # returndata[i] = returndata[i][0:1]
        returndata[i] = " ".join(returndata[i]) + "\n"
        # returndata[i] = temp + "\n"

    fp = open(Outputname,'w')
    fp.writelines(returndata)
    fp.close
    print ("Success update %s" %Outputname)
    return

def FormatOutMap(returndata):
    print (" ")
    print ('{:5}'.format("Type") + '{:30}'.format("Name") + '{:10}'.format("Command") + \
        '{:>11}'.format("StartAddr") + '{:>11}'.format("Length") + \
        '{:>11}'.format("UpdateAdd") + '{:>11}'.format("ClearHeader") + \
        '{:>10}'.format("Command") + '{:>17}'.format("ShowSkipArea") + \
        '{:>30}'.format("ShowScript"))

    print ("--------------------------------------------------------------------------------------------------------------------")
    #  0    1      2      3        4        5          6               7          8             9
    #  1    2      3      4        5        6          7               8          9              10
    # Type Name Command StartAddr Length UpdateAdd ClearHeader
    # Type Name Command StartAddr Length UpdateAdd skipoffsetlength
    # Type Name Command StartAddr Length UpdateAdd scriptpath
    # Type Name Command StartAddr Length UpdateAdd ClearHeader       Command
    # Type Name Command StartAddr Length UpdateAdd ClearHeader       Command skipoffsetlength
    # Type Name Command StartAddr Length UpdateAdd ClearHeader       Command scriptpath
    # Type Name Command StartAddr Length UpdateAdd ClearHeader       Command skipoffsetlength scriptpath
    # Type Name Command StartAddr Length UpdateAdd skipoffsetlength scriptpath
    # Type Name Command StartAddr Length UpdateAdd ClearHeader       skipoffsetlength
    # Type Name Command StartAddr Length UpdateAdd ClearHeader       scriptpath
    # Type Name Command StartAddr Length UpdateAdd ClearHeader       skipoffsetlength scriptpath

    for i in range(0,len(returndata)):
        # del returndata[i][1]
        skip = 0
        Showtype = ''
        Showname = ''
        Showcommand = ''
        ShowOffset = ''
        ShowLength = ''
        ShowUpdate = ''
        ShowClear = ''
        ShowTopSwap = ''
        ShowScript = ''
        ShowSkipArea = ''
        if len(returndata[i]) >= 10:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            if is_number(returndata[i][5]):
                ShowUpdate = returndata[i][5]
            else:
                tempdata2 = returndata[i][5].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][5]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][5]

            if is_number(returndata[i][6]):
                ShowClear = returndata[i][6]
            else:
                tempdata2 = returndata[i][6].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][6]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][6]
            tempdata2 = returndata[i][7].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][7]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][7]
            else:
                ShowTopSwap = returndata[i][7]

            tempdata2 = returndata[i][8].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][8]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][8]
            else:
                ShowTopSwap = returndata[i][8]

            tempdata2 = returndata[i][9].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][9]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][9]
            else:
                ShowTopSwap = returndata[i][9]

        if len(returndata[i]) >= 9:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            if is_number(returndata[i][5]):
                ShowUpdate = returndata[i][5]
            else:
                tempdata2 = returndata[i][5].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][5]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][5]

            if is_number(returndata[i][6]):
                ShowClear = returndata[i][6]
            else:
                tempdata2 = returndata[i][6].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][6]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][6]
            tempdata2 = returndata[i][7].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][7]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][7]
            else:
                ShowTopSwap = returndata[i][7]

            tempdata2 = returndata[i][8].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][8]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][8]
            else:
                ShowTopSwap = returndata[i][8]

        if len(returndata[i]) >= 8:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            if is_number(returndata[i][5]):
                ShowUpdate = returndata[i][5]
            else:
                tempdata2 = returndata[i][5].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][5]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][5]

            if is_number(returndata[i][6]):
                ShowClear = returndata[i][6]
            else:
                tempdata2 = returndata[i][6].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][6]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][6]
            tempdata2 = returndata[i][7].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][7]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][7]
            else:
                ShowTopSwap = returndata[i][7]
            # ShowScript = returndata[i][7]
        elif len(returndata[i]) >= 7:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            # ShowUpdate = returndata[i][5]
            if is_number(returndata[i][5]):
                ShowUpdate = returndata[i][5]
            else:
                tempdata2 = returndata[i][5].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][5]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][5]

            if is_number(returndata[i][6]):
                ShowClear = returndata[i][6]
            else:
                tempdata2 = returndata[i][6].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][6]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][6]

        elif len(returndata[i]) >= 6:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            if is_number(returndata[i][5]):
                ShowUpdate = returndata[i][5]
            else:
                tempdata2 = returndata[i][5].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][5]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][5]
        elif len(returndata[i]) >= 5:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]

        temp = '{:5}'.format(Showtype) + '{:30}'.format(Showname) + \
        '{:10}'.format(Showcommand) + '{:>11}'.format(ShowOffset) + \
        '{:>11}'.format(ShowLength) + '{:>11}'.format(ShowUpdate)  + \
        '{:>11}'.format(ShowClear) + '{:>10}'.format(ShowTopSwap)  + \
        '{:>17}'.format(ShowSkipArea) + '{:>30}'.format(ShowScript)
        print (temp)


def is_number(num):
  pattern = re.compile(r'^[0][xX][0-9a-fA-F]+$|^[0-9a-fA-F]+$|^[0-9]+$')
  result = pattern.match(num)
  if result:
    return True
  else:
    return False

def CreateBiosGuardMap(BuildBiosmap,Outputname):
    # use lineread file 
    # find the specical line had | char
    print ("======================================================================")
    print ("- Auto passing BiosGuardMapElink to Create BIOSGUARDMAP              -")
    print ("- BiosGuardMapElink format                                           -")
    print ("- {Type BinName command Address length BackAddress}                  -")
    print ("======================================================================")

    BuildBiosMapData = list()
    
    # ------------------------- Start process BuildBiosMap data ------------------------------------
    # print ("------------------------- Start process BuildBiosMap data -------------------------")
    if os.path.exists(BuildBiosmap):
        f = open(BuildBiosmap)
        lines = f.readlines()
        print (lines)
        f.close()   
        for line in lines:
            BuildBiosMapData.append(line)
    
    # print ("\n######################## After update BiosMap as below ########################")
    for i in range(0,len(BuildBiosMapData)):
        # print (BuildBiosMapData[i])
        BuildBiosMapData[i] = BuildBiosMapData[i].replace("\n","")
        BuildBiosMapData[i] = BuildBiosMapData[i].replace("\r","")
        BuildBiosMapData[i] = BuildBiosMapData[i].replace(" ","")
        BuildBiosMapData[i] = BuildBiosMapData[i].split(',')

    scriptpath = ''
    for i in range(0,len(BuildBiosMapData)):
        # print (BuildBiosMapData[i])
        if len(BuildBiosMapData[i]) < 6:
            continue
        if (BuildBiosMapData[i][3].find("0x") == -1) and (BuildBiosMapData[i][3].find("0X") == -1):
            BuildBiosMapData[i][3] = str(hex(int(BuildBiosMapData[i][3])))
        if (BuildBiosMapData[i][4].find("0x") == -1) and (BuildBiosMapData[i][4].find("0X") == -1):
            BuildBiosMapData[i][4] = str(hex(int(BuildBiosMapData[i][4])))
        if (BuildBiosMapData[i][5].find("0x") == -1) and (BuildBiosMapData[i][5].find("0X") == -1):
            BuildBiosMapData[i][5] = str(hex(int(BuildBiosMapData[i][5])))

        if len(BuildBiosMapData[i]) == 7:
            if is_number(BuildBiosMapData[i][6]):
                # print ("regx find that is number")
                if (BuildBiosMapData[i][6].find("0x") == -1) and (BuildBiosMapData[i][6].find("0X") == -1):
                    BuildBiosMapData[i][6] = str(hex(int(BuildBiosMapData[i][6])))
            else:
                BuildBiosMapData[i][6] = BuildBiosMapData[i][6].replace("\\","/")
                scriptpath = BuildBiosMapData[i][6]
                # print ("Input is file location path : %s"%scriptpath)
        if len(BuildBiosMapData[i]) >= 8:
                if is_number(BuildBiosMapData[i][7]):
                    # print ("regx find that is number")
                    if (BuildBiosMapData[i][7].find("0x") == -1) and (BuildBiosMapData[i][7].find("0X") == -1):
                        BuildBiosMapData[i][7] = str(hex(int(BuildBiosMapData[i][7])))
                BuildBiosMapData[i][7] = BuildBiosMapData[i][7].replace("\\","/")
                if platform.system() == 'Windows':
                    BuildBiosMapData[i][7] = BuildBiosMapData[i][7].replace("\r","")
                else:
                    BuildBiosMapData[i][7] = BuildBiosMapData[i][7].replace("\r\n","")

                scriptpath = BuildBiosMapData[i][7]
                # print ("Input is file location path : %s"%scriptpath)
        if len(BuildBiosMapData[i]) >= 9:
                if is_number(BuildBiosMapData[i][8]):
                    # print ("regx find that is number")
                    if (BuildBiosMapData[i][8].find("0x") == -1) and (BuildBiosMapData[i][8].find("0X") == -1):
                        BuildBiosMapData[i][8] = str(hex(int(BuildBiosMapData[i][8])))
                BuildBiosMapData[i][8] = BuildBiosMapData[i][8].replace("\\","/")
                if platform.system() == 'Windows':
                    BuildBiosMapData[i][8] = BuildBiosMapData[i][8].replace("\r","")
                else:
                    BuildBiosMapData[i][8] = BuildBiosMapData[i][8].replace("\r\n","")

                scriptpath = BuildBiosMapData[i][8]
                # print ("Input is file location path : %s"%scriptpath)

    # print ("@@@@@@@@@@@@@ sort BiosMap data @@@@@@@@@@@@@@@@@@@@")
    # Tranfer data to int data.
    for i in range(0,len(BuildBiosMapData)):
        # print (BuildBiosMapData[i])
        BuildBiosMapData[i][3] = int(BuildBiosMapData[i][3],16)
    # Start sorted map
    returndata = sorted(BuildBiosMapData,key=lambda x:x[3])

    # Tranfer the data back the str
    for i in range(0,len(returndata)):
        returndata[i][3] = str(hex(returndata[i][3]))
        # print returndata[i]

    #   0     1 name     2 command 3 StartAdd  4 length  5 UpdateAdd  6 BacupAdd(o) 7 SkipArea(o) 8 scriptpath(o)
    # ['1', ' ACM.bin', '/acm', ' 0xb80000', ' 0x80000']
    # print ("\n@@@@@@@@@@@@@@@@@@@@ Finish create the BiosMap data @@@@@@@@@@@@@@@@@@@@")
    print (" ")
    print ('{:5}'.format("Type") + '{:30}'.format("Name") + '{:10}'.format("Command") + \
        '{:>11}'.format("Offset") + '{:>11}'.format("Length") + \
        '{:>11}'.format("UpdateAdd")  + '{:>11}'.format("BackAdd(option)") + \
        '{:>17}'.format("SkipArea(o)") + '{:>30}'.format("ScriptFilePath(o)"))
    print ("-----------------------------------------------------------------------------------------------------------------------------------")
    HelpInfo = 0 
    FinalData = list()
    for i in range(0,len(returndata)):
        skip = 0
        Showtype = ''
        Showname = ''
        Showcommand = ''
        ShowOffset = ''
        ShowLength = ''
        ShowUpdate = ''
        ShowBack = ''
        ShowSkipArea = ''
        ShowScript = ''
        if len(returndata[i]) >= 9:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            ShowUpdate = returndata[i][5]
            if is_number(returndata[i][6]):
                ShowBack = returndata[i][6]
            else:
                tempdata2 = returndata[i][6].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][6]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][6]

            tempdata2 = returndata[i][7].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][7]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][7]

            tempdata2 = returndata[i][8].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][8]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][8]

            HelpInfo = 1
            skip = 1

        if len(returndata[i]) >= 8:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            ShowUpdate = returndata[i][5]
            if is_number(returndata[i][6]):
                ShowBack = returndata[i][6]
            else:
                tempdata2 = returndata[i][6].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][6]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][6]

            tempdata2 = returndata[i][7].split('@')
            if tempdata2[0].lower() == "skip":
                ShowSkipArea = returndata[i][7]
            elif tempdata2[0].lower() == "scriptpath":
                ShowScript = returndata[i][7]

            HelpInfo = 1
            skip = 1
        elif len(returndata[i]) == 7:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            ShowUpdate = returndata[i][5]
            if is_number(BuildBiosMapData[i][6]):
                ShowBack = returndata[i][6]
                HelpInfo = 1
            else:
                tempdata2 = returndata[i][6].split('@')
                if tempdata2[0].lower() == "skip":
                    ShowSkipArea = returndata[i][6]
                elif tempdata2[0].lower() == "scriptpath":
                    ShowScript = returndata[i][6]

            skip = 1
        elif len(returndata[i]) == 6:
            Showtype = returndata[i][0]
            Showname = returndata[i][1]
            Showcommand = returndata[i][2]
            ShowOffset = returndata[i][3]
            ShowLength = returndata[i][4]
            ShowUpdate = returndata[i][5]
            skip = 1

        if skip == 1:
            temp = '{:5}'.format(Showtype) + '{:30}'.format(Showname) + \
            '{:10}'.format(Showcommand) + '{:>11}'.format(ShowOffset) + \
            '{:>11}'.format(ShowLength) + '{:>11}'.format(ShowUpdate) + \
            '{:>11}'.format(ShowBack) +'{:>17}'.format(ShowSkipArea) + \
            '{:>30}'.format(ShowScript)
            print (temp)
            FinalData.append(" ".join(returndata[i]) + "\n")
        
    if HelpInfo == 1:
        print ('')
        print ('------------- Note Update sequence ----------------')
        print ('Enable BackUp update process after report this BackUp Address')
        print ('BuildBiosGuardBin.py will change update sequence.')
        print ('  Update BackUpAddress frist')
        print ('  Set TopSwap on')
        print ('  Update UpdateAddress ')
        print ('  Clear TopSwap')
        print ('')
    if len(FinalData) != 0:
        fp = open(Outputname,'w')
        fp.writelines(FinalData)
        fp.close
        print ("\nSuccess update %s" %Outputname)
        
    return


if __name__ == '__main__':
    sys.exit(main2())    