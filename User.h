#ifndef USER_H
#define USER_H

#include <string>
#include <vector>

struct BorrowRecord {
    std::string bookName;
    std::string borrowDate; // 借阅日期
    std::string returnDate; // 归还日期
    std::string expectedReturnDate; // 预计归还日期
    std::string status; // 状态：已借阅、已归还、逾期
};

struct User {
    std::string username;
    std::string password;
    std::vector<BorrowRecord> borrowRecords; // 借阅记录
};

#endif // USER_H