@echo off
setlocal
call "D:\VisualStudio\Community\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1
if errorlevel 1 (
    echo [ERROR] vcvars64.bat failed
    exit /b 1
)

set "SRC=%~f1"
set "ROOT=%~dp0.."
set "OUTDIR=%ROOT%\build"
if not exist "%OUTDIR%" mkdir "%OUTDIR%"

pushd "%OUTDIR%"
cl /nologo /EHsc /std:c++17 /Zc:__cplusplus /utf-8 /W3 /Zi /O2 "%SRC%" /Fe:"%~n1.exe" /Fo:"%~n1.obj" /Fd:"%~n1.pdb"
set "RC=%ERRORLEVEL%"
popd

if not "%RC%"=="0" (
    echo.
    echo [BUILD FAILED]
    exit /b %RC%
)
echo.
echo [OK] %OUTDIR%\%~n1.exe
exit /b 0
