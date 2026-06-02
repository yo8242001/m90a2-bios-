import os
import sys
import shutil

for index in range(2,len(sys.argv)):
	shutil.copytree(sys.argv[index],sys.argv[1] + sys.argv[index])