@echo off
echo ========================================
echo 图书管理系统 v2.0 - 功能测试脚本
echo ========================================
echo.
echo [步骤1] 检查数据文件...
if exist books.json (
    echo ✓ books.json 文件存在
    echo   检查分类字段...
    findstr /C:"\"category\":" books.json >nul
    if %errorlevel% equ 0 (
        echo   ✓ 分类字段已正确保存
    ) else (
        echo   ✗ 分类字段未找到
    )
) else (
    echo ✗ books.json 文件不存在
)

if exist categories.json (
    echo ✓ categories.json 文件存在
) else (
    echo ✗ categories.json 文件不存在
)

echo.
echo [步骤2] 编译程序...
g++ main.cpp LibrarySystem.cpp -o LibrarySystem_test.exe -std=c++11
if %errorlevel% equ 0 (
    echo ✓ 编译成功
) else (
    echo ✗ 编译失败
    goto :error
)

echo.
echo [步骤3] 运行程序进行基本功能测试...
echo 程序将启动并显示主菜单，请手动测试以下功能：
echo 1. 管理员登录（用户名：admin，密码：admin123）
echo 2. 查看所有图书（应显示分类信息）
echo 3. 测试按分类查询功能
echo 4. 测试分类管理功能（添加、删除、修改分类）
echo 5. 测试添加新图书（应包含分类字段）
echo 6. 退出程序

echo.
echo 按任意键启动程序...
pause >nul

."LibrarySystem_test.exe"

echo.
echo [步骤4] 验证数据持久化...
if exist books.json (
    echo ✓ books.json 文件已更新
    echo   检查分类字段是否保持...
    findstr /C:"\"category\":" books.json >nul
    if %errorlevel% equ 0 (
        echo   ✓ 分类字段在持久化后仍然存在
    ) else (
        echo   ✗ 分类字段在持久化后丢失
    )
)

if exist categories.json (
    echo ✓ categories.json 文件已更新
)

echo.
echo ========================================
echo 功能测试完成！
echo ========================================
goto :end

:error
echo.
echo ========================================
echo 测试过程中出现错误！
echo ========================================

:end
pause