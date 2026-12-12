@echo off
g++ main.cpp -o VBank.exe
if %errorlevel% equ 0 (
    echo Bien dich thanh cong! Dang mo VBank.exe...
    VBank.exe
) else (
    echo Loi bien dich! Kiem tra lai g++ trong PATH.
    pause
)
