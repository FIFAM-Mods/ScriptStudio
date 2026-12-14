@echo off
rem Builds the fifam libraries into output\libs from the fifam sources:
rem   generic_qt.lib, fmapi_qt.lib - DLL C runtime (/MD), for ScriptStudio, which uses Qt
rem   generic_mt.lib, fmapi_mt.lib - static C runtime (/MT), for ScriptCompilerCLI, a single exe
rem Nothing inside the fifam folder is changed. Re-run after fifam's generic or fmapi code changes.
setlocal
set "HERE=%~dp0"
if "%FIFAM%"=="" set "FIFAM=%HERE%..\fifam\"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat" -arch=x86 >nul
set "COMMON=/t:Build /p:Configuration=Release /p:Platform=Win32 /m /v:minimal /nologo /p:SolutionDir=%FIFAM% /p:OutDir=%HERE%output\libs\"
set "QT=/p:ForceImportBeforeCppTargets=%HERE%fifam_qt_libs.props"
msbuild "%FIFAM%generic\generic.vcxproj" %COMMON% %QT% /p:TargetName=generic_qt /p:IntDir=%HERE%output\fifam_obj\generic\ || exit /b 1
msbuild "%FIFAM%fmapi\fmapi.vcxproj" %COMMON% %QT% /p:TargetName=fmapi_qt /p:IntDir=%HERE%output\fifam_obj\fmapi\ || exit /b 1
rem fifam's own Release settings already use the static runtime
msbuild "%FIFAM%generic\generic.vcxproj" %COMMON% /p:TargetName=generic_mt /p:IntDir=%HERE%output\fifam_obj\generic_mt\ || exit /b 1
msbuild "%FIFAM%fmapi\fmapi.vcxproj" %COMMON% /p:TargetName=fmapi_mt /p:IntDir=%HERE%output\fifam_obj\fmapi_mt\ || exit /b 1
