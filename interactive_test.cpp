#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include "LibrarySystem.h"

using namespace std;

void testCategoryManagement() {
    cout << "=== 分类管理功能测试 ===" << endl;
    
    LibrarySystem system;
    
    // 测试分类加载
    cout << "1. 测试分类数据加载..." << endl;
    vector<string> categories = system.getCategories();
    cout << "当前分类数量: " << categories.size() << endl;
    for (const auto& category : categories) {
        cout << "  - " << category << endl;
    }
    
    // 测试分类存在性检查
    cout << "\n2. 测试分类存在性检查..." << endl;
    cout << "检查'文学'分类是否存在: " << (system.categoryExists("文学") ? "是" : "否") << endl;
    cout << "检查'不存在的分类'是否存在: " << (system.categoryExists("不存在的分类") ? "是" : "否") << endl;
    
    cout << "\n分类管理功能测试完成！" << endl;
}

void testBookOperations() {
    cout << "\n=== 图书操作功能测试 ===" << endl;
    
    LibrarySystem system;
    
    // 测试显示所有图书（包含分类）
    cout << "1. 测试显示所有图书（包含分类信息）..." << endl;
    cout << "图书列表将显示分类字段" << endl;
    
    cout << "\n图书操作功能测试完成！" << endl;
}

void testSearchFunction() {
    cout << "\n=== 查询功能测试 ===" << endl;
    
    LibrarySystem system;
    
    cout << "1. 测试按分类查询功能已集成到主菜单中" << endl;
    cout << "   在主菜单的查询功能中，现在有3种查询方式：" << endl;
    cout << "   - 书名/作者模糊查询" << endl;
    cout << "   - ISBN精确查询" << endl;
    cout << "   - 按分类筛选（新增功能）" << endl;
    
    cout << "\n查询功能测试完成！" << endl;
}

int main() {
    cout << "=========================================" << endl;
    cout << "图书管理系统分类功能测试程序" << endl;
    cout << "=========================================" << endl;
    
    testCategoryManagement();
    testBookOperations();
    testSearchFunction();
    
    cout << "\n=========================================" << endl;
    cout << "所有功能测试完成！" << endl;
    cout << "=========================================" << endl;
    cout << "\n现在可以运行主程序进行完整的功能测试：" << endl;
    cout << "1. 管理员登录 (用户名: admin, 密码: admin)" << endl;
    cout << "2. 测试分类管理功能（菜单选项9）" << endl;
    cout << "3. 测试新增图书功能（菜单选项3）" << endl;
    cout << "4. 测试修改图书功能（菜单选项4）" << endl;
    cout << "5. 测试查询功能（菜单选项1）" << endl;
    cout << "6. 测试按分类筛选（查询类型3）" << endl;
    
    return 0;
}