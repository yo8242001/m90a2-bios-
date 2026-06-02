if exist BpmPEM.key (
	del BpmPEM.key
)
..\FitTools\openssl.exe genrsa -out BpmPEM.key 3072
del BpmPEM_a.key

if exist KmPEM.key (
	del KmPEM.key
)
..\FitTools\openssl.exe genrsa -out KmPEM.key 3072