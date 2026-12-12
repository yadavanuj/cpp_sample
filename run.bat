@echo off
setlocal
pushd "%~dp0"

set "CONFIG=Debug"
set "PRESET_SUFFIX=debug"
set "DO_CONFIG=1"
set "DO_BUILD=1"
set "DO_TEST=1"
set "DO_RUN=1"
set "APP_ARGS=15 3"

if /i "%~1"=="help" goto :usage
if /i "%~1"=="-h" goto :usage
if /i "%~1"=="--help" goto :usage

if /i "%~1"=="clean" (
    echo [Clean] Removing build directory...
    if exist "build" rmdir /s /q "build"
    echo Done.
    popd
    exit /b 0
)

if /i "%~1"=="build" (
    set "DO_TEST=0"
    set "DO_RUN=0"
    if /i "%~2"=="release" (
        set "CONFIG=Release"
        set "PRESET_SUFFIX=release"
    )
    goto :run_pipeline
)

if /i "%~1"=="test" (
    set "DO_RUN=0"
    if /i "%~2"=="release" (
        set "CONFIG=Release"
        set "PRESET_SUFFIX=release"
    )
    goto :run_pipeline
)

if /i "%~1"=="run" (
    set "DO_TEST=0"
    if /i "%~2"=="release" (
        set "CONFIG=Release"
        set "PRESET_SUFFIX=release"
        if not "%~3"=="" if not "%~4"=="" set "APP_ARGS=%~3 %~4"
    ) else (
        if not "%~2"=="" if not "%~3"=="" set "APP_ARGS=%~2 %~3"
    )
    if exist ".\build\vs2022\%CONFIG%\cmake_sample.exe" (
        set "DO_CONFIG=0"
        set "DO_BUILD=0"
    )
    goto :run_pipeline
)

if /i "%~1"=="release" (
    set "CONFIG=Release"
    set "PRESET_SUFFIX=release"
    if not "%~2"=="" if not "%~3"=="" set "APP_ARGS=%~2 %~3"
    goto :run_pipeline
)

if not "%~1"=="" if not "%~2"=="" (
    set "APP_ARGS=%~1 %~2"
)

:run_pipeline
if "%DO_CONFIG%"=="1" (
    echo ============================================================
    echo [Configure] CMake preset: vs2022
    echo ============================================================
    cmake --preset vs2022
    if errorlevel 1 goto :fail
)

if "%DO_BUILD%"=="1" (
    echo.
    echo ============================================================
    echo [Build] Preset: vs2022-%PRESET_SUFFIX% (%CONFIG%)
    echo ============================================================
    cmake --build --preset vs2022-%PRESET_SUFFIX%
    if errorlevel 1 goto :fail
)

if "%DO_TEST%"=="1" (
    echo.
    echo ============================================================
    echo [Test] CTest preset: vs2022-%PRESET_SUFFIX%
    echo ============================================================
    ctest --preset vs2022-%PRESET_SUFFIX%
    if errorlevel 1 goto :fail
)

if "%DO_RUN%"=="1" (
    echo.
    echo ============================================================
    echo [Run] cmake_sample.exe %APP_ARGS% (%CONFIG%)
    echo ============================================================
    ".\build\vs2022\%CONFIG%\cmake_sample.exe" %APP_ARGS%
    if errorlevel 1 goto :fail
)

echo.
echo Done.
popd
exit /b 0

:usage
echo Usage:
echo   run.bat                  Configure, build Debug, run CTest, and run cmake_sample.exe (15 3)
echo   run.bat 20 5             Configure, build Debug, run CTest, and run cmake_sample.exe (20 5)
echo   run.bat release [a b]    Full pipeline in Release mode (default args: 15 3)
echo   run.bat build [release]  Configure and build only (Debug by default)
echo   run.bat test [release]   Configure, build, and run CTest only (Debug by default)
echo   run.bat run [release] [a b]  Run cmake_sample.exe (builds first if missing)
echo   run.bat clean            Delete the build directory
echo   run.bat help             Show this help message
popd
exit /b 0

:fail
set "ERR=%errorlevel%"
echo.
echo [ERROR] Step failed with exit code %ERR%.
popd
exit /b %ERR%
