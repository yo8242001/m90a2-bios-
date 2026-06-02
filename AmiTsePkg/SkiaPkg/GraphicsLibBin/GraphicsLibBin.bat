cd "%1"

if exist "GraphicsLibBin.inf" (
del "GraphicsLibBin.inf"
)

Echo [Defines] >> GraphicsLibBin.inf
Echo   INF_VERSION                    = 0x00010005  >> GraphicsLibBin.inf
Echo   BASE_NAME                      = GraphicsLib  >> GraphicsLibBin.inf
Echo   FILE_GUID                      = 6dce8d2c-cc8a-41b9-bfb9-c7edaceca1b0  >> GraphicsLibBin.inf
Echo   MODULE_TYPE                    = BASE  >> GraphicsLibBin.inf
Echo   VERSION_STRING                 = 1.0  >> GraphicsLibBin.inf
Echo   LIBRARY_CLASS                  = GraphicsLib  >> GraphicsLibBin.inf
Echo [binaries] >> GraphicsLibBin.inf
FOR /R "%3" %%G in (*.lib) DO (
 Pushd %%G
Echo %%~nG.lib
if "%%~nG.lib"=="EsaBin.lib" (
Echo Skipping %%~nG.lib
) else if "%%~nG.lib"=="Nt32HpetTimerLib.lib" (
Echo Skipping %%~nG.lib
) else (
 copy %%G .
 Echo LIB ^| %%~nG.lib >> GraphicsLibBin.inf
)
 Popd )

FOR /R "%4" %%G in (*.lib) DO (
 Pushd %%G
 copy %%G .
 Echo LIB ^| %%~nG.lib >> GraphicsLibBin.inf
 Popd )

Echo  [Packages] >> GraphicsLibBin.inf
Echo  MdePkg/MdePkg.dec >> GraphicsLibBin.inf
Echo  MdeModulePkg/MdeModulePkg.dec >> GraphicsLibBin.inf
Echo  StdLib/StdLib.dec >> GraphicsLibBin.inf
Echo [LibraryClasses] >> GraphicsLibBin.inf
Echo  DebugLib >> GraphicsLibBin.inf
Echo  PrintLib >> GraphicsLibBin.inf
Echo  UefiLib >> GraphicsLibBin.inf
Echo  LibCpp >> GraphicsLibBin.inf
Echo  LibMath >> GraphicsLibBin.inf
Echo  LibMath1 >> GraphicsLibBin.inf
Echo  SkiaTimerLib >> GraphicsLibBin.inf
Echo [Protocols] >> GraphicsLibBin.inf
Echo  gEfiFirmwareVolumeBlockProtocolGuid >> GraphicsLibBin.inf
Echo  gEfiSimplePointerProtocolGuid >> GraphicsLibBin.inf
Echo  gEfiTimestampProtocolGuid >> GraphicsLibBin.inf
Echo  [Guids] >> GraphicsLibBin.inf
Echo gEfiFileSystemInfoGuid >> GraphicsLibBin.inf
Echo gEfiFileInfoGuid >> GraphicsLibBin.inf

Echo "Done"
cd "%2"