#pragma once
#include <string>
#include <vector>
#include "Book.h"
#include "json.hpp"

using json = nlohmann::json;

struct BorrowRecord {
    std::string bookName;
    std::string borrowDate;
    std::string returnDate;
    bool isReturned; // 标记是否已归还
    
    BorrowRecord() : isReturned(false) {}
    BorrowRecord(const std::string& book, const std::string& borrow) 
        : bookName(book), borrowDate(borrow), isReturned(false) {}
};

class User {
private:
    std::string username;
    std::string password;
    std::vector<BorrowRecord> borrowRecords;
    
public:
    User() {}
    User(const std::string& user, const std::string& pass) 
        : username(user), password(pass) {}
    
    std::string getUsername() const { return username; }
    std::string getPassword() const { return password; }
    std::vector<BorrowRecord>& getBorrowRecords() { return borrowRecords; }
    
    // 检查用户是否有未归还的图书
    bool hasUnreturnedBook() const;
    
    // 添加借阅记录
    void addBorrowRecord(const std::string& bookName, const std::string& borrowDate);
    
    // 归还图书
    bool returnBook(const std::string& bookName, const std::string& returnDate);
    
    // 获取未归还的图书名称
    std::string getUnreturnedBook() const;
    
    // 序列化和反序列化
    nlohmann::json toJson() const;
    static User fromJson(const nlohmann::json& j);
};
