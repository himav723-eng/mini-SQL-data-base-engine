@echo off
cd /d "%~dp0"
title Mini SQL Database Engine

if not exist main.c (
    echo ERROR: main.c was not found.
    pause
    exit /b 1
)

if not exist mini_sql.exe (
    echo Building the project for the first time...
    gcc -std=c99 main.c -o mini_sql.exe
    if errorlevel 1 (
        echo.
        echo Compilation failed. Please check that GCC is installed and added to PATH.
        pause
        exit /b 1
    )
)

mini_sql.exe
echo.
pause
