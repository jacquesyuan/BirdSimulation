@echo off
setlocal
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1
set "CUDA_ENV=C:\Users\admin\Documents\Codex\2026-12-20\cpu-c-30-60-12-21\work\cuda-env"
set "PATH=%CUDA_ENV%;%CUDA_ENV%\Library\bin;%PATH%"
pushd "%~dp0"
if not exist build mkdir build
"%CUDA_ENV%\Library\bin\nvcc.exe" -Xcompiler=/utf-8 -std=c++17 -arch=native main.cu -o build\device-query.exe
set "buildResult=%errorlevel%"
popd
exit /b %buildResult%
