@echo off
rem Creates Tools\.venv and installs the Asset Cooker dependencies.
setlocal
cd /d "%~dp0"
if not exist ".venv\Scripts\python.exe" (
    python -m venv .venv || goto :error
)
".venv\Scripts\python.exe" -m pip install --upgrade pip || goto :error
".venv\Scripts\python.exe" -m pip install -r requirements.txt || goto :error
echo Tools environment ready.
exit /b 0
:error
echo Setup failed.
exit /b 1
