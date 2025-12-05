#ifndef LIBRARYSYSTEM_H
#define LIBRARYSYSTEM_H

#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>
#include <ctime>
#include "Book.h"
#include "User.h"

// 图书管理系统类
class LibrarySystem {
private:
    std::vector<Book> books;
    std::vector<User> users;
    std::vector<std::string> categories; // 图书分类列表
    const std::string BOOKS_FILE = "books.json";
    const std::string USERS_FILE = "users.json";
    const std::string CATEGORIES_FILE = "categories.json";
    const std::string CONFIG_FILE = "config.json";
    User* currentUser; // 当前登录用户
    int defaultBorrowDays; // 默认借阅天数

    // 验证用户输入是否为整数
    bool validateIntegerInput(int& input);

    // 验证ISBN格式是否正确（6位纯数字）
    bool validateISBNFormat(const std::string& isbn);

    // 检查ISBN是否已存在
    bool isISBNExists(const std::string& isbn);

    // 从文件加载图书数据
    void loadBooks();

    // 保存图书数据到文件
    void saveBooks();

    // 从文件加载用户数据
    void loadUsers();

    // 保存用户数据到文件
    void saveUsers();

    // 从文件加载分类数据
    void loadCategories();

    // 保存分类数据到文件
    void saveCategories();

    // 创建默认中英文图书
    void createDefaultBooks();

    // 创建默认用户
    void createDefaultUsers();

    // 创建默认分类
    void createDefaultCategories();

    // 检查用户名是否已存在
    bool usernameExists(const std::string& username);

    // 检查分类是否已存在
    bool categoryExists(const std::string& category);

    // 显示分类列表
    void showCategories();

    // 从文件加载配置
    void loadConfig();

    // 保存配置到文件
    void saveConfig();

    // 创建默认配置
    void createDefaultConfig();

public:
    LibrarySystem();
    ~LibrarySystem();

    // 用户注册
    bool registerUser();

    // 用户登录
    bool login();

    // 用户登出
    void logout();

    // 获取当前登录用户
    User* getCurrentUser();

    // 新增图书（管理员功能）
    void addBook();

    // 删除图书（管理员功能）
    void deleteBook();

    // 修改图书信息（管理员功能）
    void updateBook();

    // 查询图书
    void searchBook();

    // 显示所有图书
    void showAllBooks();

    // 借阅图书
    void borrowBook();

    // 归还图书
    void returnBook();

    // 显示用户借阅信息
    void showUserInfo();

    // 获取30天内借阅次数Top2的图书
    std::vector<std::pair<Book, int>> getTop2BorrowedBooks();

    // 显示借阅统计（管理员功能）
    void showBorrowStatistics();

    // 分类管理（管理员功能）
    void manageCategories();

    // 添加分类（管理员功能）
    void addCategory();

    // 修改分类名称（管理员功能）
    void updateCategory();

    // 获取分类列表
    std::vector<std::string> getCategories();

    // 设置默认借阅天数（管理员功能）
    void setDefaultBorrowDays();

    // 获取默认借阅天数
    int getDefaultBorrowDays();
    
    // 设置图书库存预警阈值（管理员功能）
    void setBookAlertThreshold();
    
    // 检测库存预警
    void checkStockAlerts();
};

#endif // LIBRARYSYSTEM_H
