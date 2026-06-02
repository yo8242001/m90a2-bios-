if exist BpmPEM.key (
	del BpmPEM.key
)
keygen.exe BpmPEM.key BpmPEM_a.key 0x10001
del BpmPEM_a.key

if exist KmPEM.key (
	del KmPEM.key
)
keygen.exe KmPEM.key KmPEM_a.key 0x10001
del KmPEM_a.key