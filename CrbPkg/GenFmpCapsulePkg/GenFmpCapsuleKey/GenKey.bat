echo off

set DEBUG=0
set Password="P@ssw0rd"
set RootSubj="/C=TW/O=AMI/OU=CSP/ST=Taiwan/L=Taipei/CN=test1/emailAddress=test1@test.com"
set SubSubj="/C=TW/O=AMI/OU=CSP/ST=Taiwan/L=Taipei/CN=test2/emailAddress=test2@test.com"
set CertSubj="/C=TW/O=AMI/OU=CSP/ST=Taiwan/L=Taipei/CN=test3/emailAddress=test3@test.com"
set Toolsubj="./../Tools"
set FmpKeyCert=TestCert.pem
set FmpKeyRootPublic=TestRoot.pub.pem
set FmpKeySubPublic=TestSub.pub.pem

del TestRoot.*
del TestSub.*
del TestCert.*
del .rnd

REM Set openssl.cnf to current folder
set OPENSSL_CONF=%cd%\openssl.cnf
if %DEBUG% == 1 echo OPENSSL_CONF=%OPENSSL_CONF%

rd demoCA /S/Q
mkdir demoCA
type NUL > demoCA/index.txt
echo 01 > demoCA/serial
mkdir demoCA\newcerts

%Toolsubj%\OpenSSL\openssl genrsa -aes256 -passout pass:%Password%  -out TestRoot.key 2048 
%Toolsubj%\OpenSSL\openssl req -extensions v3_ca -new -x509 -days 3650 -key TestRoot.key -out TestRoot.crt -passin pass:%Password% -subj=%RootSubj%
%Toolsubj%\OpenSSL\openssl x509 -in TestRoot.crt -out TestRoot.cer -outform DER
%Toolsubj%\OpenSSL\openssl x509 -inform DER -in TestRoot.cer -outform PEM -out TestRoot.pub.pem

%Toolsubj%\OpenSSL\openssl genrsa -aes256 -passout pass:%Password% -out TestSub.key 2048
%Toolsubj%\OpenSSL\openssl req -new -days 3650 -key TestSub.key -out TestSub.csr -passin pass:%Password% -subj=%SubSubj%
%Toolsubj%\OpenSSL\openssl ca -extensions v3_intermediate_ca -in TestSub.csr -days 3650 -out TestSub.crt -cert TestRoot.crt -keyfile TestRoot.key -passin pass:%Password%
%Toolsubj%\OpenSSL\openssl x509 -in TestSub.crt -out TestSub.cer -outform DER
%Toolsubj%\OpenSSL\openssl x509 -inform DER -in TestSub.cer -outform PEM -out TestSub.pub.pem

%Toolsubj%\OpenSSL\openssl genrsa -aes256 -passout pass:%Password% -out TestCert.key 2048
%Toolsubj%\OpenSSL\openssl req -new -days 3650 -key TestCert.key -out TestCert.csr -passin pass:%Password% -subj=%CertSubj%
%Toolsubj%\OpenSSL\openssl ca -extensions usr_cert -in TestCert.csr -days 3650 -out TestCert.crt -cert TestSub.crt -keyfile TestSub.key -passin pass:%Password%
%Toolsubj%\OpenSSL\openssl x509 -in TestCert.crt -out TestCert.cer -outform DER
%Toolsubj%\OpenSSL\openssl x509 -inform DER -in TestCert.cer -outform PEM -out TestCert.pub.pem

%Toolsubj%\OpenSSL\openssl pkcs12 -export -out TestCert.pfx -inkey TestCert.key -in TestCert.crt -passout pass:%Password% -passin pass:%Password%
%Toolsubj%\OpenSSL\openssl pkcs12 -in TestCert.pfx -nodes -out TestCert.pem -passin pass:%Password%

copy %FmpKeyCert% "./../"
copy %FmpKeyRootPublic% "./../"
copy %FmpKeySubPublic% "./../"

python %Toolsubj%\BinToPcd.py -i TestRoot.cer -p gFmpDevicePkgTokenSpaceGuid.PcdFmpDevicePkcs7CertBufferXdr -x -o TestRoot.cer.gFmpDevicePkgTokenSpaceGuid.PcdFmpDevicePkcs7CertBufferXdr.inc
copy TestRoot.cer.gFmpDevicePkgTokenSpaceGuid.PcdFmpDevicePkcs7CertBufferXdr.inc "./../"
pause