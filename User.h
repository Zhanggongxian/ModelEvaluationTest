#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <ctime>

// 借阅记录结构体
struct BorrowRecord {
    std::string bookName; // 图书名称
    time_t borrowTime; // 借阅时间
    time_t returnTime; // 归还时间（0表示未归还）
    time_t expectedReturnTime; // 预计归还时间
    bool isReturned; // 是否已归还

    BorrowRecord(std::string name, time_t borrow, time_t expected) : bookName(name), borrowTime(borrow), returnTime(0), expectedReturnTime(expected), isReturned(false) {}
    BorrowRecord() : bookName(""), borrowTime(-1), returnTime(0), expectedReturnTime(0), isReturned(true) {}
};

// 用户类
class User {
public:
    std::string username;
    std::string password;
    std::vector<BorrowRecord> borrowedBooks; // 借阅的图书记录，最多2本
    bool isAdmin; // 是否为管理员

    User(std::string u, std::string p, bool admin = false) : username(u), password(p), isAdmin(admin) {
        borrowedBooks.reserve(2); // 预留空间，最多借阅2本书
    }
};

#endif // USER_H
