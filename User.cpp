#include "User.h"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <windows.h>

// Windows下strptime函数的实现
time_t strptime(const char* s, const char* format, struct tm* tm) {
    int year, month, day, hour, minute, second;
    if (sscanf(s, "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second) == 6) {
        tm->tm_year = year - 1900;
        tm->tm_mon = month - 1;
        tm->tm_mday = day;
        tm->tm_hour = hour;
        tm->tm_min = minute;
        tm->tm_sec = second;
        tm->tm_isdst = -1; // 让mktime自动判断夏令时
        return mktime(tm);
    }
    return -1;
}

using namespace std;

bool User::hasUnreturnedBook() const {
    for (const auto& record : borrowRecords) {
        if (!record.isReturned) {
            return true;
        }
    }
    return false;
}

int User::getUnreturnedBookCount() const {
    int count = 0;
    for (const auto& record : borrowRecords) {
        if (!record.isReturned) {
            count++;
        }
    }
    return count;
}

void User::addBorrowRecord(const string& bookName, const string& borrowDate) {
    borrowRecords.emplace_back(bookName, borrowDate);
}

bool User::returnBook(const std::string& bookName, const std::string& returnDate) {
    for (auto& record : borrowRecords) {
        if (record.bookName == bookName && !record.isReturned) {
            record.returnDate = returnDate;
            record.isReturned = true;
            return true;
        }
    }
    return false;
}

std::vector<BorrowRecord> User::getUnreturnedBooks() const {
    std::vector<BorrowRecord> unreturned;
    for (const auto& record : borrowRecords) {
        if (!record.isReturned) {
            unreturned.push_back(record);
        }
    }
    return unreturned;
}

int User::calculateDaysUntilDue(const std::string& borrowDate) {
    // 解析借阅日期 (格式: YYYY-MM-DD HH:MM:SS)
    struct tm borrow_tm = {0};
    strptime(borrowDate.c_str(), "%Y-%m-%d %H:%M:%S", &borrow_tm);
    time_t borrow_time = mktime(&borrow_tm);
    
    // 获取当前时间
    time_t now = time(nullptr);
    
    // 计算借阅日期加上30天
    const int BORROW_DURATION_DAYS = 30;
    time_t due_time = borrow_time + BORROW_DURATION_DAYS * 24 * 60 * 60;
    
    // 计算剩余天数
    double diff_seconds = difftime(due_time, now);
    int days_remaining = static_cast<int>(diff_seconds / (24 * 60 * 60));
    
    return days_remaining;
}

json User::toJson() const {
    json j;
    j["username"] = username;
    j["password"] = password;
    
    json records = json::array();
    for (const auto& record : borrowRecords) {
        json r;
        r["bookName"] = record.bookName;
        r["borrowDate"] = record.borrowDate;
        r["returnDate"] = record.returnDate;
        r["isReturned"] = record.isReturned;
        records.push_back(r);
    }
    j["borrowRecords"] = records;
    
    return j;
}

User User::fromJson(const json& j) {
    User user;
    user.username = j["username"];
    user.password = j["password"];
    
    if (j.contains("borrowRecords")) {
        for (const auto& recordJson : j["borrowRecords"]) {
            BorrowRecord record;
            record.bookName = recordJson["bookName"];
            record.borrowDate = recordJson["borrowDate"];
            record.returnDate = recordJson["returnDate"];
            record.isReturned = recordJson["isReturned"];
            user.borrowRecords.push_back(record);
        }
    }
    
    return user;
}
