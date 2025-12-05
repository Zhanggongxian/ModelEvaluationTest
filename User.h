#pragma once
#include <string>
#include <vector>
#include "Book.h"
#include "json.hpp"

using json = nlohmann::json;

struct BorrowRecord {
    std::string bookName;
    std::string borrowDate;
    std::string dueDate; // 预计归还日期
    std::string returnDate;
    bool isReturned; // 标记是否已归还
    
    BorrowRecord() : isReturned(false) {}
    BorrowRecord(const std::string& book, const std::string& borrow, const std::string& due) 
        : bookName(book), borrowDate(borrow), dueDate(due), isReturned(false) {}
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
    const std::vector<BorrowRecord>& getBorrowRecords() const { return borrowRecords; }
    
    // 检查用户是否有未归还的图书
    bool hasUnreturnedBook() const;
    
    // 获取未归还图书的数量
    int getUnreturnedBookCount() const;
    
    // 添加借阅记录
    void addBorrowRecord(const std::string& bookName, const std::string& borrowDate, const std::string& dueDate);
    
    // 归还图书
    bool returnBook(const std::string& bookName, const std::string& returnDate);
    
    // 获取所有未归还的图书记录
    std::vector<BorrowRecord> getUnreturnedBooks() const;
    
    // 计算图书到期天数
    static int calculateDaysUntilDue(const std::string& borrowDate);
    
    // 序列化和反序列化
    nlohmann::json toJson() const;
    static User fromJson(const nlohmann::json& j);
};
