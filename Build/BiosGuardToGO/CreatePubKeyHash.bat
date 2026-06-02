Tools\BiosGuardCryptoCon.exe -z -w -k BiosGuardPrivate.key
copy /b .out_key + Build\BuildBiosGuard\.BiosGuardVkeyExp PubKey.bin
if exist .out_key del .out_key
if exist .out_PfatCer del .out_PfatCer
Tools\BiosGuardCryptoCon.exe -h2 -f PubKey.bin -o PubKeyHash.bin
