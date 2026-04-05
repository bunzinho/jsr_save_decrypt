@echo off
setlocal enabledelayedexpansion
set exename=jsr_save_decrypt

if not exist intermediate mkdir intermediate
if exist %exename%.pdb del %exename%.pdb

where /q cl.exe || (

  for /f "tokens=*" %%i in ('"C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe" -latest -requires Microsoft.VisualStudio.Workload.NativeDesktop -property installationPath') do set VS=%%i
  if "!VS!" equ "" (
    echo ERROR: Visual Studio installation not found
    exit /b 1
  )
  call "!VS!\Common7\Tools\VsDevCmd.bat" -no_logo || exit /b 1
)

cl /nologo /O2 /MD /std:clatest /Fo".\\intermediate\\" /W4 /Z7 src\jsr_save_decrypt.c /link /INCREMENTAL:NO