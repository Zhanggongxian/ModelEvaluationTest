#include "Admin.h"
#include <iostream>
#include <string>
#include <limits>
#include <algorithm>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

Admin::Admin(BookManager& bm, CategoryManager& cm, BorrowManager& brm, ConfigManager& cfg)
    : bookManager(bm), categoryManager(cm), borrowManager(brm), configManager(cfg) {
    // 初始化管理员用户名和密码
    username = "admin";
    password = "admin";
}

bool Admin::login(const std::string& username, const std::string& password) {
    return username == this->username && password == this->password;
}

void Admin::setDefaultBorrowDays(int days) {
    configManager.setDefaultBorrowDays(days);
}

int Admin::getDefaultBorrowDays() const {
    return configManager.getDefaultBorrowDays();
}

// 添加其他必要的方法实现（简化版本）
void Admin::addBook() {
    // 简化实现，实际项目中需要完整的添加图书逻辑
    cout << "添加图书功能" << endl;
}

void Admin::removeBook() {
    // 简化实现，实际项目中需要完整的删除图书逻辑
    cout << "删除图书功能" << endl;
}

void Admin::updateBook() {
    // 简化实现，实际项目中需要完整的更新图书逻辑
    cout << "更新图书功能" << endl;
}

void Admin::searchBooks() const {
    // 简化实现，实际项目中需要完整的搜索图书逻辑
    cout << "搜索图书功能" << endl;
}

void Admin::viewAllBooks() const {
    // 简化实现，实际项目中需要完整的查看所有图书逻辑
    cout << "查看所有图书功能" << endl;
}

void Admin::manageCategories() {
    // 简化实现，实际项目中需要完整的分类管理逻辑
    cout << "分类管理功能" << endl;
}

void Admin::viewTop2BorrowedBooks() const {
    // 简化实现，实际项目中需要完整的查看借阅统计逻辑
    cout << "查看借阅统计功能" << endl;
}

