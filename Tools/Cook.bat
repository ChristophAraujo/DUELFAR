@echo off
rem Runs the Asset Cooker. Arguments are forwarded (e.g. --force, --clean).
setlocal
if not exist "%~dp0.venv\Scripts\python.exe" (
    echo Python environment missing, running Setup.bat first...
    call "%~dp0Setup.bat" || exit /b 1
)
"%~dp0.venv\Scripts\python.exe" "%~dp0AssetCooker.py" %*
