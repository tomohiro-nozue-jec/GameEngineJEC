@echo off

rem ÉRÉsÅ[
xcopy ..\Chapter01\Assets        ..\GameEngineJEC-Skelton\Assets /Y /I /E
xcopy ..\Chapter01\Shaders       ..\GameEngineJEC-Skelton\Shaders /Y /I /E
xcopy ..\Chapter01\*.h           ..\GameEngineJEC-Skelton\ /Y
xcopy ..\Chapter01\*.cpp         ..\GameEngineJEC-Skelton\ /Y
xcopy ..\External                ..\GameEngineJEC-Skelton\External /Y /I /E
xcopy ..\x64\Debug\*.dll         ..\GameEngineJEC-Skelton\x64\Debug\ /Y /I /E
xcopy ..\x64\Release\*.dll        ..\GameEngineJEC-Skelton\x64\Release\ /Y /I /E

xcopy .\Chapter01.vcxproj*       ..\GameEngineJEC-Skelton\ /Y
xcopy .\GameEngineJEC.sln.temp        ..\GameEngineJEC-Skelton\ /Y
xcopy .\copy2submission.bat.temp ..\GameEngineJEC-Skelton\ /Y
xcopy .\setup.bat.temp           ..\GameEngineJEC-Skelton\ /Y
xcopy .\update.bat.temp          ..\GameEngineJEC-Skelton\ /Y

rem çÌèú
del ..\GameEngineJEC-Skelton\External\*.pdb /F /S

del ..\GameEngineJEC-Skelton\GameEngineJEC.sln /F /S
ren ..\GameEngineJEC-Skelton\GameEngineJEC.sln.temp GameEngineJEC.sln
del ..\GameEngineJEC-Skelton\setup.bat /F /S
ren ..\GameEngineJEC-Skelton\setup.bat.temp setup.bat
del ..\GameEngineJEC-Skelton\update.bat /F /S
ren ..\GameEngineJEC-Skelton\update.bat.temp update.bat

pause