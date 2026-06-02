@REM
@REM Usage:
@REM   GenCapsuleMcu.bat [FMP Payload] [MCU Build Version] [Output Path]
@REM   FMP Payload      : The FMP payload used to create the Capsule image.
@REM   MCU Build Version: MCU Build version (in HEX format)
@REM   Output Path      : The path for output Capsule image.
@REM
@echo off
setlocal
echo start

set FMP_CAPSULE_PAYLOAD=%1
set MCU_VERSION_HEX=%2
set FMP_CAPSULE_OUTPUT_DIR=%3
set FMP_KEY_CRT=TestCert.pem
set FMP_KEY_ROOT_PUBLIC=TestRoot.pub.pem
set FMP_KEY_SUB_PUBLIC=TestSub.pub.pem

@REM
@REM Setup enviroment variables
@REM
set FMP_CAPSULE_VENDOR=Intel
set FMP_CAPSULE_GUID=69585d92-b50a-4ad7-b265-2eb1ae066574
set FMP_CAPSULE_FILE=%~n1.cap
set FMP_CAPSULE_VERSION=0x%MCU_VERSION_HEX%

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

@REM
@REM Delete files if exist
@REM
@del %FMP_CAPSULE_OUTPUT_DIR%\%FMP_CAPSULE_FILE% 1>NUL 2>&1

@REM
@REM Sign capsule using OpenSSL with EDK II Test Certificate
@REM
call python ./Tools/GenerateCapsule.py ^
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
copy %FMP_CAPSULE_FILE% %FMP_CAPSULE_OUTPUT_DIR%\%FMP_CAPSULE_FILE%
del %FMP_CAPSULE_FILE%

@echo.
@echo MCU Fmp Capsule build is completed.
@echo.