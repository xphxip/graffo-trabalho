@echo off
echo Procurando compilador C...

REM Tenta encontrar o Microsoft C Compiler (cl.exe)
setlocal enabledelayedexpansion

REM Verifica se tem MinGW instalado
for /f "tokens=*" %%A in ('where gcc 2^>nul') do (
    set "COMPILER=gcc"
    goto :found
)

REM Tenta com Clang
for /f "tokens=*" %%A in ('where clang 2^>nul') do (
    set "COMPILER=clang"
    goto :found
)

REM Tenta Visual Studio 2022
if exist "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC" (
    call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" 2>nul
    set "COMPILER=cl"
    goto :found
)

REM Tenta Visual Studio 2019
if exist "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary" (
    call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars32.bat" 2>nul
    set "COMPILER=cl"
    goto :found
)

echo.
echo ERRO: Nenhum compilador C foi encontrado no sistema!
echo.
echo Opcoes disponiveis:
echo 1. Instale MinGW: https://www.mingw-w64.org/
echo 2. Instale Visual Studio Community (gratuito): https://visualstudio.microsoft.com/
echo 3. Use compilador online: https://www.onlinegdb.com/
echo.
pause
exit /b 1

:found
echo Compilador encontrado: %COMPILER%
echo Compilando...

if "%COMPILER%"=="cl" (
    cl /Fe:programa.exe main.c grafo_voos.c matriz_esparsa.c
) else (
    %COMPILER% -o programa main.c grafo_voos.c matriz_esparsa.c
)

if %errorlevel% equ 0 (
    echo.
    echo Compilacao concluida com sucesso!
    echo Executando programa...
    echo.
    programa
) else (
    echo.
    echo Erro na compilacao!
    pause
)
