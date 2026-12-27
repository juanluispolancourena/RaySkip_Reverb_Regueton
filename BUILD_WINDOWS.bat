@echo off
cd /d %~dp0
cmake -S . -B build -A x64
if errorlevel 1 exit /b %errorlevel%
cmake --build build --config Release --target ReverbReggaetonDembow_VST3
