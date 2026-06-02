import os
import sys
import stat
import re
import getopt


def ScanSpecificString(fullpath, HashFileContent):
    NeedModified = 0
    Keyword = 'OemPublicKeyHash value="'
    ReplaceNewHash = Keyword+HashFileContent+'"'
    os.chmod(fullpath, stat.S_IRWXU|stat.S_IRWXG|stat.S_IRWXO)
    # Here is to open xml file to check the keyword whether it is existed or not.
    OpenXmlFile = open(fullpath, "rb+")
    XmlFileContent = OpenXmlFile.read()
    OemHashPosition = XmlFileContent.find(Keyword)
    OpenXmlFile.close()
    RegularEpx = "OemPublicKeyHash value=\"[A-F0-9\s]{" + str(len(HashFileContent)) + "}\""
    #print RegularEpx
    if OemHashPosition >= 0:
 #       pattern = re.compile(r'^\s*\<OemPublicKeyHash value=\"([A-F0-9][A-F0-9]\s*){32}\"',re.I)
 #       pattern = re.compile('(OemPublicKeyHash value="([A-F0-9][A-F0-9]\s*){32}")',re.I)
        # To use regular expression Search the key word and replace new hash value to xml.
        # ex : OemPublicKeyHash value="D0 0F BD D4 8C EF FF 50 13 FD 9E 85 13 09 8F 5B A6 67 47 B0 A7 8B 34 3C E9 E6 08 98 E2 DA 52 F6"
        # {95} : There are to exist 32 hex values and 31 spaces and then 32 hex values can be divided to 32 high bytes and 32 low bytes.
        #        So total number is 32+32+31=95.
        #pattern = re.compile('OemPublicKeyHash value="[A-F0-9\s]{143}"',re.I)
        pattern = re.compile(RegularEpx,re.I)
        result = pattern.findall(XmlFileContent)
#        print type(result)
#        print(result)
        
        XmlFileContent = XmlFileContent.replace(result[0], ReplaceNewHash)
        NewOpenFile = open(fullpath, "wb")
        NewOpenFile.write(XmlFileContent)
        NewOpenFile.close()

def ChangeBootGuardProfile(fullpath, ProfileValue):
    NeedModified = 0
    ProfileKey = str(ProfileValue)
    Keyword = 'BtGuardProfileConfig value="'
    FullKeyword = ""
    BGProfile_Dict = {"0": "Boot Guard Profile 0 - No_FVME", "3": "Boot Guard Profile 3 - VM", "4": "Boot Guard Profile 4 - FVE", "5": "Boot Guard Profile 5 - FVME"}
#    ReplaceNewHash = Keyword+HashFileContent+'"'
    ReplaceNewSetting = ""
    for BGkey, BGValue in BGProfile_Dict.items():
        if ProfileKey in BGkey:
            ReplaceNewSetting = Keyword+BGValue+'"'
#            print "New BG profile : ",ReplaceNewSetting

    if ReplaceNewSetting == "":
        print "Boot Guard Profile is incorrect."
        exit (1)
        
    os.chmod(fullpath, stat.S_IRWXU|stat.S_IRWXG|stat.S_IRWXO)
    # Here is to open xml file to check the keyword whether it is existed or not.
    OpenXmlFile = open(fullpath, "rb+")
    XmlFileContent = OpenXmlFile.read()
    for BGkey, BGValue in BGProfile_Dict.items():
        FullKeyword = Keyword+BGValue+'"'
        BGProfilePosition = XmlFileContent.find(FullKeyword)
        OpenXmlFile.close()
        if BGProfilePosition >= 0:
#            print "Original BG profile : ", BGValue
            pattern = re.compile(FullKeyword,re.I)
            result = pattern.findall(XmlFileContent)
#            print type(result)
#            print(result)
        
            XmlFileContent = XmlFileContent.replace(result[0], ReplaceNewSetting)
            NewOpenFile = open(fullpath, "wb")
            NewOpenFile.write(XmlFileContent)
            NewOpenFile.close()
            break

def ChangeTxtSupported(fullpath, TxtSupportedValue):
    NeedModified = 0
    Keyword = 'TxtSupported value="'
    TxtSupported_List = ["Yes","No"]
    ReplaceNewSetting = ""
    for CheckTxtValue in TxtSupported_List:
        if TxtSupportedValue in CheckTxtValue:
            ReplaceNewSetting = Keyword+TxtSupportedValue+'"'
#            print "New TxtSupport value : ",ReplaceNewSetting

    if ReplaceNewSetting == "":
        print "TxtSupported value is incorrect."
        exit (1)
        
    os.chmod(fullpath, stat.S_IRWXU|stat.S_IRWXG|stat.S_IRWXO)
    # Here is to open xml file to check the keyword whether it is existed or not.
    OpenXmlFile = open(fullpath, "rb+")
    XmlFileContent = OpenXmlFile.read()
    TxtSupportedPosition = XmlFileContent.find(Keyword)
    OpenXmlFile.close()
    RegularEpx = "TxtSupported value=\"\S+\""
    #print RegularEpx
    if TxtSupportedPosition >= 0:
        pattern = re.compile(RegularEpx,re.I)
        result = pattern.findall(XmlFileContent)
#        print type(result)
#        print(result)
        
        XmlFileContent = XmlFileContent.replace(result[0], ReplaceNewSetting)
        NewOpenFile = open(fullpath, "wb")
        NewOpenFile.write(XmlFileContent)
        NewOpenFile.close()

def ChangePttPwrUpState(fullpath, PttPwrUpStateValue):
    NeedModified = 0
    Keyword = 'PttPwrUpState value="'
    PttPwrUpState_List = ["Enabled","Disabled"]
    ReplaceNewSetting = ""
    for CheckPttValue in PttPwrUpState_List:
        if PttPwrUpStateValue in CheckPttValue:
            ReplaceNewSetting = Keyword+PttPwrUpStateValue+'"'
#            print "New TxtSupport value : ",ReplaceNewSetting

    if ReplaceNewSetting == "":
        print "PttPwrUpStateValue value is incorrect."
        exit (1)
        
    os.chmod(fullpath, stat.S_IRWXU|stat.S_IRWXG|stat.S_IRWXO)
    # Here is to open xml file to check the keyword whether it is existed or not.
    OpenXmlFile = open(fullpath, "rb+")
    XmlFileContent = OpenXmlFile.read()
    PttPwrUpStatePosition = XmlFileContent.find(Keyword)
    OpenXmlFile.close()
    RegularEpx = "PttPwrUpState value=\"\S+\""
    #print RegularEpx
    if PttPwrUpStatePosition >= 0:
        pattern = re.compile(RegularEpx,re.I)
        result = pattern.findall(XmlFileContent)
#        print type(result)
#        print(result)
        
        XmlFileContent = XmlFileContent.replace(result[0], ReplaceNewSetting)
        NewOpenFile = open(fullpath, "wb")
        NewOpenFile.write(XmlFileContent)
        NewOpenFile.close()


def main (argv):
    NewHashFile = ""
    HashFileContent = ""
    XmlFile = ""
    XmlFilesPath = ""
    ProfileNumber = ""
    TxtSupportedValue = ""
    PttPwrUpStateValue = ""
    ProfileValue = 0

    if len(sys.argv) == 1:
        print 'The argument is invalid.'
        print 'Please use ChangeDataToXml -? or ChangeDataToXml --help to display more parameter'
        sys.exit(2)

    try:
        opts, args = getopt.getopt(argv,"?f:F:d:D:h:H:p:P:t:T:",["Help","file=","File=","dir=","Dir=","hash=","Hash=","profile=","Profile=","txt=","Txt=","ptt=","PTT="])
    except getopt.GetoptError:
        print 'The argument is invalid.'
        print 'Please use ChangeDataToXml -? or ChangeDataToXml --help to display more parameter'
        sys.exit(2)
    for opt, arg in opts:
        if opt in ("-?", "--Help"):
            print 'ChangeDataToXml -f [XmlFile] -h [NewHashFile]'
            print 'ChangeDataToXml -f [XmlFile] -h [NewHashFile] -p [ProfileNumber]'
            print 'ChangeDataToXml -d [XmlFilesPath] -h [NewHashFile]'
            print 'ChangeDataToXml -d [XmlFilesPath] -h [NewHashFile] -p [ProfileNumber]'
            print '    -f, -F, --file or --File        - A ME xml file.'
            print '    -d, -D, --dir or --Dir          - A directory included one or above ME xml file.'
            print '    -h, -H, --hash or --Hash        - A .txt file included hash value is used to udpate Hash in Xml file.'
            print '    -p, -P, --profile or --Profile  - Boot Guard Profile => (0, 3, 4 or 5)'
            print '    -t, -T, --txt or --Txt          - Txt Support Setting => (Yes or No)'
            print '    --ptt or --PTT                  - PttPwrUpState Setting => (Enabled or Disabled)'
            sys.exit(2)
        elif opt in ("-f", "-F", "--file", "--File"):
            XmlFile = arg
        elif opt in ("-d", "-D", "--dir", "--Dir"):
            XmlFilesPath = arg
        elif opt in ("-h", "-H", "--hash", "--Hash"):
            NewHashFile = arg
        elif opt in ("-p", "-P", "--profile", "--Profile"):
            ProfileNumber = arg
        elif opt in ("-t", "-T", "--txt", "--Txt"):
            TxtSupportedValue = arg
        elif opt in ("--ptt", "--PTT"):
            PttPwrUpStateValue = arg

    if NewHashFile:
        os.chmod(NewHashFile, stat.S_IRWXU|stat.S_IRWXG|stat.S_IRWXO)
        OpenHashFile = open(NewHashFile, "rb+")
        HashFileContent = OpenHashFile.read()
        OpenHashFile.close()

    if XmlFile:
        if HashFileContent:
            print 'Start running ChangeDataToXml tool.'
            ScanSpecificString(XmlFile, HashFileContent)
        
        if ProfileNumber:
            if ProfileNumber[:2] in ("0x"):
                ProfileValue = int(ProfileNumber, 16)
            else :
                ProfileValue = int(ProfileNumber, 10)

            if ProfileValue != int("0xFF", 16):
                print 'Start running ChangeDataToXml tool for updating Boot Guard Profile into XML.'
                ChangeBootGuardProfile(XmlFile, ProfileValue)

        if TxtSupportedValue:
            if TxtSupportedValue != '0xFF':
                print 'Start running ChangeDataToXml tool for updating TxtSupported into XML.'
                ChangeTxtSupported(XmlFile, TxtSupportedValue)

        if PttPwrUpStateValue:
            if PttPwrUpStateValue != '0xFF':
                print 'Start running ChangeDataToXml tool for updating PttPwrUpState into XML.'
                ChangePttPwrUpState(XmlFile, PttPwrUpStateValue)
                

    if XmlFilesPath:
        for Root, Dirs, AllFiles in os.walk(XmlFilesPath):
            for file in AllFiles:
                if file.endswith(".xml"):
                    fullpath = os.path.join(Root, file)
                    if os.path.isfile(fullpath):
#                        print 'File name is '+fullpath
                        if HashFileContent:
                            ScanSpecificString(fullpath, HashFileContent)
                            
                        if ProfileNumber:
                            if ProfileNumber[:2] in ("0x"):
                                ProfileValue = int(ProfileNumber, 16)
                            else :
                                ProfileValue = int(ProfileNumber, 10)
                                
                            if ProfileValue != int("0xFF", 16):
                                print 'Start running ChangeDataToXml tool for updating Boot Guard Profile into XML.'
                                ChangeBootGuardProfile(fullpath, ProfileValue)

                            if TxtSupportedValue:
                                if TxtSupportedValue != '0xFF':
                                    print 'Start running ChangeDataToXml tool for updating TxtSupported into XML.'
                                    ChangeTxtSupported(XmlFile, TxtSupportedValue)

                            if PttPwrUpStateValue:
                                if PttPwrUpStateValue != '0xFF':
                                    print 'Start running ChangeDataToXml tool for updating PttPwrUpState into XML.'
                                    ChangePttPwrUpState(XmlFile, PttPwrUpStateValue)

if __name__ == "__main__":
    main (sys.argv[1:])
