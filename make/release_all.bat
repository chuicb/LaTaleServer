del Release.log
devenv.exe ..\LataleServerLib.sln /rebuild  "Release" /out Release.log
devenv.exe ..\LataleAS\LataleAS.sln /rebuild "Release" /out Release.log
devenv.exe ..\LataleToolServer.sln /rebuild "Release" /out Release.log
devenv.exe ..\LataleLoginServer.sln /rebuild "Release" /out Release.log
devenv.exe ..\LataleMGMTServer.sln /rebuild "Release" /out Release.log
devenv.exe ..\LataleBayServer.sln /rebuild "Release" /out Release.log
devenv.exe ..\LataleRoomServer.sln /rebuild "Release" /out Release.log
devenv.exe ..\LataleServer.sln /rebuild "Release" /out Release.log
