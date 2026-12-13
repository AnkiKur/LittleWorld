@echo off
cd /d "%~dp0"
cmake -S . -B build -A x64 || goto fail
cmake --build build --config Release || goto fail
copy /Y build\Release\LittleWorld.exe LittleWorld.exe || goto fail
echo Build complete: LittleWorld.exe
pause
exit /b 0
:fail
echo Build failed. Install Visual Studio 2022 with Desktop development with C++ and CMake. Internet is required for first build.
pause
exit /b 1
