@echo off
@setlocal

java -jar "%~dp0\cameo-server.jar" "%~dp0\config.xml" --log-console --proxy-path "%~dp0\"