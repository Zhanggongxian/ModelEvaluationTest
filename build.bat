@echo off
echo 正在编译图书管理系统...
g++ main.cpp -o LibrarySystem.exe -std=c++11
if %errorlevel% equ 0 (
    echo 编译成功！
    echo 正在启动程序...
    LibrarySystem.exe
) else (
    echo 编译失败，请检查编译器是否正确安装！
)
pause
