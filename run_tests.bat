@echo off
chcp 65001 >nul
setlocal

echo [🧪] Running all test configs...

if not exist output mkdir output

for %%f in (tests\*.json) do (
    echo ---------------------------------------
    echo Running: %%f
    image_editor.exe --config %%f
    if ERRORLEVEL 1 (
        echo ❌ Failed: %%f
    ) else (
        echo ✅ Passed: %%f
    )
)

echo [✅] All tests completed.
endlocal
