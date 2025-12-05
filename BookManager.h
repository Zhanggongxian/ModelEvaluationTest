#ifndef BOOKMANAGER_H
#define BOOKMANAGER_H

#include <string>
#include <vector>
#include "Book.h"
#include "User.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

class BookManager {
private:
    std::vector<Book> books;
    std::vector<User> users;
    std::vector<std::string> categories; // 图书分类列表
    int defaultBorrowDays; // 默认借阅天数
    const std::string BOOKS_FILE = "books.json";
    const std::string USERS_FILE = "users.json";
    const std::string CATEGORIES_FILE = "categories.json";
    const std::string CONFIG_FILE = "config.json";

    // 配置文件相关方法
    void loadConfig();
    void saveConfig();
    
    // 内部结构体用于借阅统计
    struct BorrowStats {
        std::string bookName;
        std::string author;
        int borrowCount;
        
        // 默认构造函数
        BorrowStats() : bookName(""), author(""), borrowCount(0) {}
        
        // 带参数的构造函数
        BorrowStats(std::string bn, std::string a, int bc) : bookName(bn), author(a), borrowCount(bc) {}
        
        // 用于排序的比较函数
        bool operator<(const BorrowStats& other) const {
            return borrowCount > other.borrowCount;
        }
    };
    
    // 获取30天内借阅次数Top2的图书
    std::vector<BorrowStats> getTopBorrowedBooks();
    
    void loadBooks();
    void saveBooks();
    void createDefaultBooks();
    
    // 分类相关方法
    void loadCategories();
    void saveCategories();
    void createDefaultCategories();
    bool isCategoryExist(const std::string& category);
    
    // 用户相关方法
    void loadUsers();
    void saveUsers();
    void createDefaultUsers();
    
    // 查找用户
    User* findUser(std::string username);
    
    // 查找图书
    Book* findBook(std::string bookName);
    Book* findBookByISBN(std::string isbn);
    
    // ISBN验证
    bool isValidISBN(std::string isbn);
    bool isISBNUnique(std::string isbn);
    
    // 获取当前日期字符串
    std::string getCurrentDate();
    
    // 计算指定日期加上若干天后的日期字符串
    std::string calculateExpectedReturnDate(const std::string& borrowDate, int days);
    
    // 计算两个日期之间的天数差
    int getDaysDiff(const std::string& date1, const std::string& date2);
    
public:
    BookManager();
    
    // 配置相关方法
    void setDefaultBorrowDays(int days);
    int getDefaultBorrowDays();
    
    // 库存预警相关方法
    void checkStockAlerts();
    bool setStockAlertThreshold(std::string bookName, int threshold);
    
    // 分类管理方法
    bool addCategory(const std::string& category);
    bool updateCategory(const std::string& oldCategory, const std::string& newCategory);
    std::vector<std::string> getAllCategories();
    
    // 管理员端显示借阅统计
    void showBorrowStats();
    
    // 借阅人端推荐Top2图书
    void recommendTopBooks();
    
    // 检查用户未归还的图书数量
    int getUnreturnedBooksCount(const std::string& username);
    
    // 用户注册
    bool registerUser(std::string username, std::string password);
    
    // 用户登录
    bool login(std::string username, std::string password);
    
    void addBook(std::string name, std::string author, int stock, std::string isbn, std::string category);
    void deleteBook(std::string name);
    void updateBook(std::string name, std::string newAuthor, int newStock, std::string newISBN, std::string newCategory);
    void searchBook(std::string keyword);
    void searchBookByCategory(std::string category);
    void searchBookByISBN(std::string isbn);
    
    // 检查用户是否有逾期或即将到期的图书
    void checkOverdueBooks(const std::string& username);
    
    // 查询用户借阅信息
    void queryBorrowInfo(const std::string& username);
    
    // 借阅图书
    bool borrowBook(std::string username, std::string bookName);
    
    // 归还图书
    bool returnBook(std::string username, std::string bookName);
    
    void showAllBooks();
};

#endif // BOOKMANAGER_H