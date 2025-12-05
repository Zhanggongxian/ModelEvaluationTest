#include "BorrowManager.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <map>
#include <algorithm>

// 声明strptime函数，避免编译错误
time_t strptime(const char* s, const char* format, struct tm* tm);

using json = nlohmann::json;
using namespace std;

BorrowManager::BorrowManager(BookManager& bm) : bookManager(bm), currentUser(nullptr) {
    loadFromFile();
    // 如果用户文件为空，初始化默认用户
    if (users.empty()) {
        initializeDefaultUser();
        saveToFile();
    }
}

BorrowManager::~BorrowManager() {
    saveToFile();
}

void BorrowManager::loadFromFile() {
    ifstream file(USER_FILE);
    if (!file.is_open()) {
        cout << "用户数据文件不存在，将创建新文件。" << endl;
        return;
    }
    
    try {
        json j;
        file >> j;
        
        users.clear();
        for (const auto& item : j) {
            User user = User::fromJson(item);
            users.push_back(user);
        }
        
        cout << "成功加载 " << users.size() << " 个用户信息。" << endl;
    } catch (const json::parse_error& e) {
        cerr << "JSON解析错误: " << e.what() << endl;
        users.clear();
    }
    
    file.close();
}

int BorrowManager::findUserIndex(const string& username) {
    for (size_t i = 0; i < users.size(); ++i) {
        if (users[i].getUsername() == username) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

string BorrowManager::getCurrentDate() {
    time_t now = time(nullptr);
    tm localTime;
    localtime_s(&localTime, &now);
    
    ostringstream oss;
    oss << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

bool BorrowManager::registerUser(const string& username, const string& password) {
    if (findUserIndex(username) != -1) {
        cout << "用户名已存在！" << endl;
        return false;
    }
    
    users.emplace_back(username, password);
    cout << "注册成功！" << endl;
    return true;
}

bool BorrowManager::loginUser(const string& username, const string& password) {
    int index = findUserIndex(username);
    if (index == -1) {
        cout << "用户名不存在！" << endl;
        return false;
    }
    
    if (users[index].getPassword() != password) {
        cout << "密码错误！" << endl;
        return false;
    }
    
    currentUser = &users[index];
    cout << "登录成功！欢迎，" << username << "！" << endl;
    
    // 检查是否有未归还的图书
    vector<BorrowRecord> unreturnedBooks = currentUser->getUnreturnedBooks();
    if (!unreturnedBooks.empty()) {
        cout << "\n=== 借阅提醒 ===" << endl;
        for (const auto& record : unreturnedBooks) {
            int daysRemaining = User::calculateDaysUntilDue(record.dueDate);
            if (daysRemaining == -9999) {
                cout << "⚠️  图书《" << record.bookName << "》日期信息无效，请联系管理员！" << endl;
            } else if (daysRemaining < 0) {
                cout << "⚠️  图书《" << record.bookName << "》已逾期 " << -daysRemaining << " 天，请尽快归还！" << endl;
            } else if (daysRemaining <= 3) {
                cout << "⚠️  图书《" << record.bookName << "》即将到期，还有 " << daysRemaining << " 天！" << endl;
            } else {
                cout << "📚  图书《" << record.bookName << "》还有 " << daysRemaining << " 天到期" << endl;
            }
        }
    }
    
    return true;
}

void BorrowManager::logoutUser() {
    currentUser = nullptr;
    cout << "已退出登录！" << endl;
}

User* BorrowManager::getCurrentUser() const {
    return currentUser;
}

bool BorrowManager::borrowBook(const string& bookName) {
    if (!currentUser) {
        cout << "请先登录！" << endl;
        return false;
    }
    
    // 检查是否已经借阅了2本书
    int unreturnedCount = currentUser->getUnreturnedBookCount();
    if (unreturnedCount >= 2) {
        cout << "您已经借阅了 " << unreturnedCount << " 本书，最多只能借阅2本！" << endl;
        return false;
    }
    
    // 检查图书是否存在
    Book* book = bookManager.findBookByName(bookName);
    if (!book) {
        cout << "图书《" << bookName << "》不存在！" << endl;
        return false;
    }
    
    // 检查库存
    if (book->stock <= 0) {
        cout << "图书《" << bookName << "》库存不足，无法借阅！" << endl;
        return false;
    }
    
    // 减少库存
    book->stock--;
    
    // 获取当前日期
    string borrowDate = getCurrentDate();
    // 计算预计归还日期
    string dueDate = calculateDueDate(borrowDate);
    
    // 添加借阅记录
    currentUser->addBorrowRecord(bookName, borrowDate, dueDate);
    
    // 保存数据
    bookManager.saveToFile();
    saveToFile();
    
    cout << "成功借阅图书《" << bookName << "》！" << endl;
    cout << "预计归还日期：" << dueDate << endl;
    cout << "您当前共借阅了 " << (unreturnedCount + 1) << " 本书，还可以借阅 " << (2 - (unreturnedCount + 1)) << " 本。" << endl;
    return true;
}

bool BorrowManager::returnBook(const string& bookName) {
    if (!currentUser) {
        cout << "请先登录！" << endl;
        return false;
    }
    
    // 检查是否有该图书的未归还记录
    vector<BorrowRecord> unreturnedBooks = currentUser->getUnreturnedBooks();
    bool hasRecord = false;
    for (const auto& record : unreturnedBooks) {
        if (record.bookName == bookName) {
            hasRecord = true;
            break;
        }
    }
    
    if (!hasRecord) {
        cout << "您没有借阅过《" << bookName << "》或者该图书已经归还！" << endl;
        return false;
    }
    
    // 增加库存
    Book* book = bookManager.findBookByName(bookName);
    if (book) {
        book->stock++;
    }
    
    // 更新借阅记录
    currentUser->returnBook(bookName, getCurrentDate());
    
    // 保存数据
    bookManager.saveToFile();
    saveToFile();
    
    cout << "成功归还图书《" << bookName << "》！" << endl;
    cout << "您当前还借阅了 " << (unreturnedBooks.size() - 1) << " 本书。" << endl;
    return true;
}

void BorrowManager::viewBorrowRecords() const {
    if (!currentUser) {
        cout << "请先登录！" << endl;
        return;
    }
    
    const vector<BorrowRecord>& records = currentUser->getBorrowRecords();
    
    if (records.empty()) {
        cout << "您暂无借阅记录！" << endl;
        return;
    }
    
    cout << "\n=== 我的借阅记录 ===" << endl;
    cout << "编号 | 图书名称 | 借阅日期 | 预计归还日期 | 归还日期 | 当前状态 | 到期情况" << endl;
    cout << "-----------------------------------------------------------------------------" << endl;
    
    for (size_t i = 0; i < records.size(); ++i) {
        const BorrowRecord& record = records[i];
        string status = record.isReturned ? "已归还" : "未归还";
        string dueInfo = "";
        
        if (!record.isReturned) {
            int daysRemaining = User::calculateDaysUntilDue(record.dueDate);
            if (daysRemaining == -9999) {
                dueInfo = "日期无效";
            } else if (daysRemaining < 0) {
                dueInfo = "已逾期 " + to_string(-daysRemaining) + " 天";
            } else {
                dueInfo = "还有 " + to_string(daysRemaining) + " 天到期";
            }
        }
        
        cout << i + 1 << " | " 
             << record.bookName << " | " 
             << record.borrowDate << " | " 
             << record.dueDate << " | " 
             << (record.isReturned ? record.returnDate : "-") << " | " 
             << status << " | " 
             << dueInfo << endl;
    }
    cout << "=============================================================" << endl;
}

void BorrowManager::saveToFile() {
    ofstream file(USER_FILE);
    if (!file.is_open()) {
        cerr << "无法打开用户数据文件进行保存！" << endl;
        return;
    }
    
    try {
        json j = json::array();
        for (const auto& user : users) {
            j.push_back(user.toJson());
        }
        
        file << setw(4) << j << endl;
    } catch (const json::exception& e) {
        cerr << "JSON序列化错误: " << e.what() << endl;
    }
    
    file.close();
}

void BorrowManager::initializeDefaultUser() {
    users.emplace_back("user", "user");
    cout << "已初始化默认用户：用户名 user，密码 user" << endl;
}

vector<BorrowManager::TopBook> BorrowManager::getTop2BorrowedBooks() const {
    // 统计所有用户30天内的借阅记录
    map<string, int> bookBorrowCount;
    time_t now = time(nullptr);
    const int THIRTY_DAYS_SECONDS = 30 * 24 * 60 * 60;
    
    // 遍历所有用户
    for (const auto& user : users) {
        const vector<BorrowRecord>& records = user.getBorrowRecords();
        
        // 遍历用户的所有借阅记录
        for (const auto& record : records) {
            // 解析借阅日期
            struct tm borrow_tm = {0};
            strptime(record.borrowDate.c_str(), "%Y-%m-%d %H:%M:%S", &borrow_tm);
            time_t borrow_time = mktime(&borrow_tm);
            
            // 检查是否在30天内
            if (now - borrow_time <= THIRTY_DAYS_SECONDS) {
                // 增加借阅计数
                bookBorrowCount[record.bookName]++;
            }
        }
    }
    
    // 将map转换为vector以便排序
    vector<pair<string, int>> countVector(bookBorrowCount.begin(), bookBorrowCount.end());
    
    // 按借阅次数降序排序
    sort(countVector.begin(), countVector.end(), 
         [](const pair<string, int>& a, const pair<string, int>& b) {
             return a.second > b.second;
         });
    
    // 取前2名
    vector<TopBook> topBooks;
    for (int i = 0; i < min(2, static_cast<int>(countVector.size())); ++i) {
        const string& bookName = countVector[i].first;
        Book* book = bookManager.findBookByName(bookName);
            
            if (book) {
                TopBook topBook;
                topBook.bookName = bookName;
                topBook.author = book->author;
                topBook.borrowCount = countVector[i].second;
                topBooks.push_back(topBook);
            }
    }
    
    return topBooks;
}

std::string BorrowManager::calculateDueDate(const std::string& borrowDate) const {
    // 解析借阅日期 (格式: YYYY-MM-DD HH:MM:SS)
    struct tm borrow_tm = {0};
    strptime(borrowDate.c_str(), "%Y-%m-%d %H:%M:%S", &borrow_tm);
    time_t borrow_time = mktime(&borrow_tm);
    
    // 获取默认借阅天数
    int borrowDays = configManager.getDefaultBorrowDays();
    
    // 计算预计归还日期
    time_t due_time = borrow_time + borrowDays * 24 * 60 * 60;
    
    // 转换为字符串格式
    tm localTime;
    localtime_s(&localTime, &due_time);
    
    ostringstream oss;
    oss << put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

ConfigManager& BorrowManager::getConfigManager() {
    return configManager;
}