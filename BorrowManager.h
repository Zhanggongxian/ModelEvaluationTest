#pragma once
#include <vector>
#include <string>
#include "User.h"
#include "BookManager.h"
#include "ConfigManager.h"

class BorrowManager {
private:
    std::vector<User> users;
    const std::string USER_FILE = "users.json";
    BookManager& bookManager;
    ConfigManager configManager; // 配置管理器
    User* currentUser; // 当前登录的用户
    
    void loadFromFile();
    int findUserIndex(const std::string& username);
    std::string getCurrentDate(); // 获取当前日期
    
public:
    BorrowManager(BookManager& bm);
    ~BorrowManager();
    
    // 用户注册
    bool registerUser(const std::string& username, const std::string& password);
    
    // 用户登录
    bool loginUser(const std::string& username, const std::string& password);
    
    // 用户退出登录
    void logoutUser();
    
    // 获取当前登录用户
    User* getCurrentUser() const;
    
    // 借阅图书
    bool borrowBook(const std::string& bookName);
    
    // 归还图书
    bool returnBook(const std::string& bookName);
    
    // 查看借阅记录
    void viewBorrowRecords() const;
    
    // 保存用户数据到文件
    void saveToFile();
    
    // 初始化默认用户
    void initializeDefaultUser();
    
    // 获取30天内借阅次数Top2的图书
    struct TopBook {
        std::string bookName;
        std::string author;
        int borrowCount;
    };
    std::vector<TopBook> getTop2BorrowedBooks() const;
    
    // 计算预计归还日期
    std::string calculateDueDate(const std::string& borrowDate) const;
    
    // 获取配置管理器
    ConfigManager& getConfigManager();
};
