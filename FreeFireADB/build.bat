@echo off
setlocal
where cmake >nul 2>nul || (echo CMake no esta instalado o no esta en PATH.& pause & exit /b 1)
if not exist build mkdir build
cmake -S . -B build -G Ninja
if errorlevel 1 (echo Error configurando CMake.& pause & exit /b 1)
cmake --build build --config Release
if errorlevel 1 (echo Error compilando.& pause & exit /b 1)
echo.
echo Compilacion terminada. Ejecutables en build\
echo   FreeFireADB.exe
echo   OverlayDemo.exe
pause
