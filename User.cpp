#include "User.h"
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace std;

bool User::hasUnreturnedBook() const {
    for (const auto& record : borrowRecords) {
        if (!record.isReturned) {
            return true;
        }
    }
    return false;
}

void User::addBorrowRecord(const string& bookName, const string& borrowDate) {
    borrowRecords.emplace_back(bookName, borrowDate);
}

bool User::returnBook(const string& bookName, const string& returnDate) {
    for (auto& record : borrowRecords) {
        if (record.bookName == bookName && !record.isReturned) {
            record.returnDate = returnDate;
            record.isReturned = true;
            return true;
        }
    }
    return false;
}

string User::getUnreturnedBook() const {
    for (const auto& record : borrowRecords) {
        if (!record.isReturned) {
            return record.bookName;
        }
    }
    return "";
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
