@REM
@REM Usage:
@REM   GenCapsuleSysFwMe.bat [Fwupdate.bin] [Output Path]
@REM   FMP Payload      : The FMP payload used to create the Capsule image.
@REM   Output Path      : The path for output Capsule image.
@REM
@echo off
setlocal
echo start

set FMP_CAPSULE_PAYLOAD=%1
set FMP_CAPSULE_OUTPUT_DIR=%2
set FMP_KEY_CRT=TestCert.pem
set FMP_KEY_ROOT_PUBLIC=TestRoot.pub.pem
set FMP_KEY_SUB_PUBLIC=TestSub.pub.pem

@REM
@REM Setup enviroment variables
@REM
set FMP_CAPSULE_VENDOR=Intel
set ME_VERSION_HEX=0x000A0540
set FMP_CAPSULE_GUID=0EAB05C1-766A-4805-A039-3081DE0210C7
set FMP_CAPSULE_FILE=SystemFwMe.cap
set FMP_CAPSULE_VERSION=%ME_VERSION_HEX%
set FMP_CAPSULE_STRING=15.0.10.1344
set FMP_CAPSULE_NAME="Intel CSME UEFI %FMP_CAPSULE_STRING%"
set FMP_CAPSULE_LSV=0x00000000

if not exist "%FMP_CAPSULE_PAYLOAD%" (
        %FMP_CAPSULE_PAYLOAD% does not exist
        exit /b 1
)

@REM
@REM Check Keys before building Capsules
@REM
if not exist %FMP_KEY_CRT% (
         echo %FMP_KEY_CRT% does not exist
         exit /b 1
)
if not exist %FMP_KEY_ROOT_PUBLIC% (
         echo %FMP_KEY_ROOT_PUBLIC% does not exist
         exit /b 1
)
if not exist %FMP_KEY_SUB_PUBLIC% (
         echo %FMP_KEY_SUB_PUBLIC% does not exist
         exit /b 1
)

REM
REM Delete files if exist
REM
@del %FMP_CAPSULE_OUTPUT_DIR%\%FMP_CAPSULE_FILE% 1>NUL 2>&1


REM
REM Sign capsule using OpenSSL with EDK II Test Certificate
REM
call python -B ./Tools/GenerateCapsule.py ^
  --encode ^
  -v ^
  --guid %FMP_CAPSULE_GUID% ^
  --fw-version %FMP_CAPSULE_VERSION% ^
  --lsv %FMP_CAPSULE_LSV% ^
  --capflag PersistAcrossReset ^
  --capflag InitiateReset ^
  --signing-tool-path=./Tools/OpenSSL ^
  --signer-private-cert=TestCert.pem ^
  --other-public-cert=TestSub.pub.pem ^
  --trusted-public-cert=TestRoot.pub.pem ^
  -o %FMP_CAPSULE_FILE% ^
  %FMP_CAPSULE_PAYLOAD%

if not exist "%FMP_CAPSULE_OUTPUT_DIR%" MD %FMP_CAPSULE_OUTPUT_DIR%
copy %FMP_CAPSULE_FILE% %FMP_CAPSULE_OUTPUT_DIR%/%FMP_CAPSULE_FILE%

@echo.
@echo Me Fmp Capsule build is completed.
@echo.