@echo off
setlocal

set "ROOT=%~dp0"
set "SDL=%ROOT%vendor\SDL3-3.4.22"
set "OUT=%ROOT%build"

set CommonCompilerFlags=/nologo /std:c++20 /EHsc /Zi /Od /MTd /W4 /wd4201 /D_CRT_SECURE_NO_WARNINGS
set IncludeFlags=/I%SDL%\include
set OutputFlags=/Fe:%OUT%\strategy.exe /Fo:%OUT%\\ /Fd:%OUT%\strategy.pdb
set LinkerFlags=/link /DEBUG:FULL /INCREMENTAL:NO /LIBPATH:%SDL%\lib\x64 SDL3.lib user32.lib shell32.lib advapi32.lib

if not exist "%OUT%" mkdir "%OUT%"

cl ^
  %CommonCompilerFlags% ^
  %IncludeFlags% ^
  "%ROOT%src\sdl3_smallstrategy.cpp" ^
  "%ROOT%src\smallstrategy.cpp" ^
  %OutputFlags% ^
  %LinkerFlags%

copy /Y "%SDL%\lib\x64\SDL3.dll" "%OUT%\SDL3.dll" >nul

exit /b 0

