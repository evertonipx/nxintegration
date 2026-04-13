@echo off
setlocal

set SDK_DIR=%~dp0..\..\..\..
set BUILD_DIR=%~dp0build_release
set INSTALL_DIR=C:\Program Files\Network Optix\Nx Meta\MediaServer\plugins\ip_extreme_plugin

echo === IP Extreme Analytics Plugin Build ===
echo SDK: %SDK_DIR%
echo Build: %BUILD_DIR%
echo.

:: Criar pasta de build
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd /d "%BUILD_DIR%"

:: Configurar com CMake (apenas o plugin ip_extreme)
cmake "%SDK_DIR%\samples" ^
    -G "Visual Studio 17 2022" -A x64 ^
    -DCMAKE_BUILD_TYPE=Release

if errorlevel 1 (
    echo.
    echo ERRO: CMake configure falhou.
    pause
    exit /b 1
)

:: Compilar
cmake --build . --config Release --target ip_extreme_plugin

if errorlevel 1 (
    echo.
    echo ERRO: Build falhou.
    pause
    exit /b 1
)

echo.
echo === Build OK ===
echo.

:: Instalar
echo Instalando em: %INSTALL_DIR%
if not exist "%INSTALL_DIR%" mkdir "%INSTALL_DIR%"

copy /Y "%BUILD_DIR%\analytics\ip_extreme_plugin\Release\ip_extreme_plugin.dll" "%INSTALL_DIR%\"

echo.
echo === Instalado! ===
echo Reinicie o servico: Network Optix MetaVMS Media Server
echo.
pause
