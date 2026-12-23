@echo off
call "%~dp0cuda\01-device-query\build.cmd"
exit /b %errorlevel%
