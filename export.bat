@echo off
echo ========================================
echo Building Game Export (Release Build)
echo ========================================
echo.

REM Create export build directory
if not exist "build_export" mkdir build_export
cd build_export

REM Configure with editor disabled and release mode
cmake .. -G Ninja ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DENGINE_ENABLE_EDITOR=OFF ^
    -DENGINE_BUILD_EXAMPLES=ON

if %errorlevel% neq 0 (
    echo.
    echo ERROR: CMake configuration failed!
    pause
    exit /b 1
)

REM Build the game
cmake --build . --config Release

if %errorlevel% neq 0 (
    echo.
    echo ERROR: Build failed!
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build Complete!
echo ========================================
echo.
echo Exported game is in: build_export\bin\Game.exe
echo Assets are in: build_export\bin\assets
echo.
echo You can distribute the bin folder!
echo.
pause
