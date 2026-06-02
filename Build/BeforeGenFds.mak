include AmiPkg/Configuration/utilities.mak
.PHONY : all
all:

.PHONY : FontFile
all: FontFile
FontFile : 
	FontTool -F 2.1 -C C:/VisualeBios_371/Tools/Fontcfg.ini -IL drawing en-US fr-FR zh-cht ru-RU -T C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/font.tmp
	FontTool -F 2.1 -C C:/VisualeBios_371/Tools/Fontcfg.ini -O C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/font.out -T C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/font.tmp

.PHONY : IfrDirList
all: IfrDirList
IfrDirList : 
ifneq ('$(wildcard C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/IfrList/*.txt)','')
	C:/VisualeBios_371/Tools/cat C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/IfrList/*.txt > C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/IfrDirList.txt
endif

.PHONY : HpkTool
all: HpkTool
HpkTool :
	gawk -f C:/M90a2_2FA/Build/IfrListScript.txt C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/IfrDirList.txt> C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/IfrList.mak
	make --no-print-directory -C C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015 -f C:/M90a2_2FA/Build/AmiTseGenFds.mak

.PHONY : ESAFontTool
all: ESAFontTool
ESAFontTool :
	copy AmiTsePkg\SkiaPkg\GraphicsLib\Fonts\English\Amble-Regular.ttf Build\RocketLake\Amble-Regular.ttf
	FontTool  /T C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/font.tmp  /TTF  C:/M90a2_2FA\Build/RocketLake\Amble-Regular.ttf /O  C:/M90a2_2FA\Build/RocketLake\Amble-Regular.ttf
	copy /y  Build\RocketLake\Amble-Regular.ttf AmiTsePkg\SkiaPkg\GraphicsLib\Fonts
	

.PHONY : ESACustomFont
all: ESACustomFont
ESACustomFont :
	copy AmiTsePkg\SkiaPkg\ESACustom\Fonts\Font2\DroidSansFallback.ttf Build\RocketLake\DroidSansFallback.ttf
	FontTool  /T C:/M90a2_2FA\Build/RocketLake/RELEASE_VS2015/font.tmp  /TTF  C:/M90a2_2FA\Build/RocketLake\DroidSansFallback.ttf /O  C:/M90a2_2FA\Build/RocketLake\DroidSansFallback.ttf
	copy /y  Build\RocketLake\DroidSansFallback.ttf AmiTsePkg\SkiaPkg\GraphicsLib\Fonts
	
