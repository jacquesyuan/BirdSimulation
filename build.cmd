@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
pushd "%~dp0"
if not exist build mkdir build
cl /nologo /std:c++17 /EHsc /MD /utf-8 /W4 /I"C:\CodingProgram\minifb-master\include" /Fobuild\ /Fe"build\BirdSimulation.exe" main.cpp simulation.cpp renderer.cpp "C:\CodingProgram\minifb-master\build\Release\minifb.lib" user32.lib gdi32.lib winmm.lib opengl32.lib shell32.lib
set "buildResult=%errorlevel%"
popd
exit /b %buildResult%
