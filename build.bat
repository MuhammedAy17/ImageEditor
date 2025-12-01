@echo off
chcp 65001 >nul
setlocal

echo [🔨] Building image_editor.exe...

g++ -std=c++17 -O2 -IThirdParty *.cpp -o image_editor.exe

if %ERRORLEVEL% NEQ 0 (
    echo [❌] Build failed.
) else (
    echo [✅] Build successful.
)

endlocal
