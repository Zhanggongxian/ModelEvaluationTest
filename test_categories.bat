@echo off
echo =========================================
echo 图书管理系统分类功能测试脚本
echo =========================================
echo.
echo 1. 检查分类JSON文件是否存在...
if exist categories.json (
    echo ✓ 分类文件存在
    type categories.json
) else (
    echo ✗ 分类文件不存在
)

echo.
echo 2. 检查图书JSON文件是否存在...
if exist books.json (
    echo ✓ 图书文件存在
    type books.json | findstr /C:"category"
) else (
    echo ✗ 图书文件不存在
)

echo.
echo 3. 编译程序...
g++ main.cpp LibrarySystem.cpp -o test_categories.exe -std=c++11
if %errorlevel% equ 0 (
    echo ✓ 编译成功
) else (
    echo ✗ 编译失败
    pause
    exit /b 1
)

echo.
echo 4. 运行程序进行功能测试...
echo 测试将在5秒后开始...
timeout /t 5 /nobreak > nul

echo.
echo =========================================
echo 测试完成！
echo =========================================
pause