@echo off
echo 仮提出フォルダ名を入力してください（例：22ci0400 電子太郎）
:loop
set /p input=
if "%input%"=="" (
  echo 入力が空です。もう一度入力してください。
  goto loop
)
echo 入力された仮提出フォルダ名は %input% です。
if not exist "..\%input%" md "..\%input%"

FOR /f "delims=\" %%i IN ("%cd%") DO SET currentDir=%%~nxi

rd /s /q "..\%input%\%currentDir%"
xcopy .\Assets          "..\%input%\%currentDir%\Assets" /Y /I /E
xcopy .\Shaders         "..\%input%\%currentDir%\Shaders" /Y /I /E
xcopy .\x64\Debug\*.dll "..\%input%\%currentDir%\" /Y
xcopy .\x64\Debug\*.exe "..\%input%\%currentDir%\" /Y
xcopy .\*.cpp           "..\%input%\%currentDir%\Src\" /Y
xcopy .\*.h             "..\%input%\%currentDir%\Src\" /Y

pause