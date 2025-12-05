#pragma once
#include <string>
#include "BookManager.h"
#include "CategoryManager.h"
#include "BorrowManager.h"
#include "ConfigManager.h"

class Admin {
private:
    std::string username;
    std::string password;
    BookManager& bookManager;
    CategoryManager& categoryManager;
    BorrowManager& borrowManager;
    ConfigManager& configManager; // 配置管理器引用
    
public:
    Admin(BookManager& bm, CategoryManager& cm, BorrowManager& brm, ConfigManager& cfg);
    bool login(const std::string& username, const std::string& password);
    void addBook();
    void removeBook();
    void updateBook();
    void searchBooks() const;
    void viewAllBooks() const;
    void manageCategories();
    void viewTop2BorrowedBooks() const;
    
    // 设置默认借阅天数
    void setDefaultBorrowDays(int days);
    
    // 获取默认借阅天数
    int getDefaultBorrowDays() const;
    
    // 设置图书库存预警阈值
    void setBookAlertThreshold();
    
    // 显示补货提醒
    void showRestockAlert() const;
};

