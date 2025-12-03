#include "BorrowManager.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <ctime>
#include <sstream>
#include <iomanip>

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
    
    // 检查是否有未归还的图书
    if (currentUser->hasUnreturnedBook()) {
        cout << "您还有未归还的图书《" << currentUser->getUnreturnedBook() << "》，无法借阅新图书！" << endl;
        return false;
    }
    
    // 检查图书是否存在
    Book* book = bookManager.findBook(bookName);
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
    
    // 添加借阅记录
    currentUser->addBorrowRecord(bookName, getCurrentDate());
    
    // 保存数据
    bookManager.saveToFile();
    saveToFile();
    
    cout << "成功借阅图书《" << bookName << "》！" << endl;
    return true;
}

bool BorrowManager::returnBook(const string& bookName) {
    if (!currentUser) {
        cout << "请先登录！" << endl;
        return false;
    }
    
    // 检查是否有该图书的未归还记录
    if (currentUser->getUnreturnedBook() != bookName) {
        cout << "您没有借阅过《" << bookName << "》或者该图书已经归还！" << endl;
        return false;
    }
    
    // 增加库存
    Book* book = bookManager.findBook(bookName);
    if (book) {
        book->stock++;
    }
    
    // 更新借阅记录
    currentUser->returnBook(bookName, getCurrentDate());
    
    // 保存数据
    bookManager.saveToFile();
    saveToFile();
    
    cout << "成功归还图书《" << bookName << "》！" << endl;
    return true;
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
