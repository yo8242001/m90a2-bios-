import os
import sys
import shutil

OldMeFwCap = sys.argv[1]

file = open(OldMeFwCap, "r+")
Oriline = file.readlines()

file_data = ""

for Newline in Oriline:
	if "FILE_NAME" in Newline:
		##Create folder and copy file
		folderstring = Newline[Newline.find('Build'):Newline.rfind('\\')]
		##folderstring = folderstring.replace('\\\\','\\')
		Newfoldername = 'BiosSignPkg\\' + folderstring
		if os.path.isdir(Newfoldername) == False :
			os.makedirs(Newfoldername)
		OriFFsName = Newline[Newline.find('=')+2:-1]
		NewFFsName = 'BiosSignPkg\\' + Newline[Newline.find('Build'):-1]
		shutil.copyfile(OriFFsName,NewFFsName)
	
		##Replace file
		replaceline = Newline[0:Newline.find('=')+1]+Newline[Newline.find('Build'):]
		Newline = Newline.replace(Newline,replaceline)
		
	file_data += Newline
file.close()	

NewMeFwCap = 'BiosSignPkg\\' + sys.argv[1]
file = open(NewMeFwCap, "a")	
file.write(file_data)
file.close()