#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <regex>
#include "nlohmann/json.hpp"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
using json = nlohmann::json;

#include <ctime>

struct BorrowRecord {
    string bookName;
    string borrowDate; // 借阅日期
    string returnDate; // 归还日期
    string status; // 状态：已借阅、已归还、逾期
};

struct Book {
    string name;
    string author;
    int stock;
};

struct User {
    string username;
    string password;
    vector<BorrowRecord> borrowRecords; // 借阅记录
};

// 输入验证函数
bool isValidInteger(const string& s) {
    regex integerRegex("^[0-9]+$");
    return regex_match(s, integerRegex);
}

// 读取整数输入，带有验证
int readIntegerInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        cin >> input;
        if (isValidInteger(input)) {
            return stoi(input);
        } else {
            cout << "错误：输入必须为整数！请重新输入。" << endl;
        }
    }
}

class BookManager {
private:
    vector<Book> books;
    vector<User> users;
    const string BOOKS_FILE = "books.json";
    const string USERS_FILE = "users.json";
    
    void loadBooks() {
        ifstream file(BOOKS_FILE);
        if (file.is_open()) {
            try {
                json j;
                file >> j;
                
                for (const auto& item : j) {
                    Book book;
                    book.name = item["name"];
                    book.author = item["author"];
                    book.stock = item["stock"];
                    
                    books.push_back(book);
                }
            } catch (json::parse_error& e) {
                cout << "警告：图书数据文件格式错误，将重新创建。" << endl;
                createDefaultBooks();
            }
            file.close();
        } else {
            // 如果文件不存在，创建默认图书
            createDefaultBooks();
        }
    }
    
    void saveBooks() {
        ofstream file(BOOKS_FILE);
        if (file.is_open()) {
            json j;
            for (const Book& book : books) {
                json item;
                item["name"] = book.name;
                item["author"] = book.author;
                item["stock"] = book.stock;
                j.push_back(item);
            }
            file << j.dump(4); // 格式化输出，缩进4个空格
            file.close();
        }
    }
    
    void createDefaultBooks() {
        vector<Book> defaultBooks = {
            {"红楼梦", "曹雪芹", 10},
            {"三国演义", "罗贯中", 15},
            {"水浒传", "施耐庵", 12},
            {"西游记", "吴承恩", 8},
            {"论语", "孔子弟子及再传弟子", 20},
            {"The Great Gatsby", "F. Scott Fitzgerald", 5},
            {"1984", "George Orwell", 8},
            {"Pride and Prejudice", "Jane Austen", 6},
            {"The Catcher in the Rye", "J.D. Salinger", 7}
        };
        books = defaultBooks;
        saveBooks();
    }
    
    // 用户相关方法
    void loadUsers() {
        ifstream file(USERS_FILE);
        if (file.is_open()) {
            try {
                json j;
                file >> j;
                
                for (const auto& item : j) {
                    User user;
                    user.username = item["username"];
                    user.password = item["password"];
                    
                    // 加载借阅记录
                    if (item.contains("borrowRecords")) {
                        for (const auto& recordItem : item["borrowRecords"]) {
                            BorrowRecord record;
                            record.bookName = recordItem["bookName"];
                            record.borrowDate = recordItem["borrowDate"];
                            record.returnDate = recordItem.contains("returnDate") ? recordItem["returnDate"] : "";
                            record.status = recordItem["status"];
                            user.borrowRecords.push_back(record);
                        }
                    }
                    
                    users.push_back(user);
                }
            } catch (json::parse_error& e) {
                cout << "警告：用户数据文件格式错误，将重新创建。" << endl;
                createDefaultUsers();
            }
            file.close();
        } else {
            // 如果文件不存在，创建默认用户
            createDefaultUsers();
        }
    }
    
    void saveUsers() {
        ofstream file(USERS_FILE);
        if (file.is_open()) {
            json j;
            for (const User& user : users) {
                json item;
                item["username"] = user.username;
                item["password"] = user.password;
                
                // 保存借阅记录
                json recordsJson;
                for (const BorrowRecord& record : user.borrowRecords) {
                    json recordJson;
                    recordJson["bookName"] = record.bookName;
                    recordJson["borrowDate"] = record.borrowDate;
                    recordJson["returnDate"] = record.returnDate;
                    recordJson["status"] = record.status;
                    recordsJson.push_back(recordJson);
                }
                item["borrowRecords"] = recordsJson;
                
                j.push_back(item);
            }
            file << j.dump(4); // 格式化输出，缩进4个空格
            file.close();
        }
    }
    
    void createDefaultUsers() {
        vector<User> defaultUsers = {
            {"user", "user", {}} // 默认用户
        };
        users = defaultUsers;
        saveUsers();
    }
    
public:
    BookManager() {
        loadBooks();
        loadUsers();
    }
    
    // 用户注册
    bool registerUser(string username, string password) {
        // 检查用户名是否已存在
        for (const User& user : users) {
            if (user.username == username) {
                return false; // 用户名已存在
            }
        }
        
        // 添加新用户
        User newUser;
        newUser.username = username;
        newUser.password = password;
        // 借阅记录初始化为空
        users.push_back(newUser);
        saveUsers();
        return true;
    }
    
    // 用户登录
    bool login(string username, string password) {
        // 检查是否为管理员
        if (username == "admin" && password == "admin") {
            return true;
        }
        
        // 检查是否为普通用户
        for (const User& user : users) {
            if (user.username == username && user.password == password) {
                return true;
            }
        }
        
        return false; // 登录失败
    }
    
    void addBook(string name, string author, int stock) {
        // 检查是否已存在同名图书
        for (const Book& book : books) {
            if (book.name == name) {
                cout << "错误：图书\"" << name << "\"已存在！" << endl;
                return;
            }
        }
        
        books.push_back({name, author, stock});
        saveBooks();
        cout << "图书\"" << name << "\"添加成功！" << endl;
    }
    
    void deleteBook(string name) {
        auto it = remove_if(books.begin(), books.end(), 
                             [&](const Book& book) { return book.name == name; });
        
        if (it != books.end()) {
            books.erase(it, books.end());
            saveBooks();
            cout << "图书\"" << name << "\"删除成功！" << endl;
        } else {
            cout << "错误：未找到图书\"" << name << "\"！" << endl;
        }
    }
    
    void updateBook(string name, string newAuthor, int newStock) {
        for (Book& book : books) {
            if (book.name == name) {
                book.author = newAuthor;
                book.stock = newStock;
                saveBooks();
                cout << "图书\"" << name << "\"更新成功！" << endl;
                return;
            }
        }
        cout << "错误：未找到图书\"" << name << "\"！" << endl;
    }
    
    void searchBook(string keyword) {
        vector<Book> results;
        for (const Book& book : books) {
            // 支持书名或作者名模糊匹配
            if (book.name.find(keyword) != string::npos || 
                book.author.find(keyword) != string::npos) {
                results.push_back(book);
            }
        }
        
        if (results.empty()) {
            cout << "错误：未找到包含\"" << keyword << "\"的图书！" << endl;
        } else {
            cout << "\n=== 搜索结果 (共" << results.size() << "本) ===" << endl;
            for (const Book& book : results) {
                cout << "书名：" << book.name << endl;
                cout << "作者：" << book.author << endl;
                cout << "库存：" << book.stock << endl;
                cout << "---------------------" << endl;
            }
        }
    }
    
    // 获取当前日期字符串
    string getCurrentDate() {
        time_t now = time(0);
        tm* ltm = localtime(&now);
        char buffer[11];
        sprintf(buffer, "%d-%02d-%02d", 
                1900 + ltm->tm_year, 
                1 + ltm->tm_mon, 
                ltm->tm_mday);
        return string(buffer);
    }
    
    // 计算两个日期之间的天数差
    int getDaysDiff(const string& date1, const string& date2) {
        tm tm1 = {0}, tm2 = {0};
        sscanf(date1.c_str(), "%d-%d-%d", &tm1.tm_year, &tm1.tm_mon, &tm1.tm_mday);
        sscanf(date2.c_str(), "%d-%d-%d", &tm2.tm_year, &tm2.tm_mon, &tm2.tm_mday);
        
        tm1.tm_year -= 1900;
        tm1.tm_mon -= 1;
        tm2.tm_year -= 1900;
        tm2.tm_mon -= 1;
        
        time_t t1 = mktime(&tm1);
        time_t t2 = mktime(&tm2);
        
        return (t2 - t1) / (60 * 60 * 24);
    }
    
    // 检查用户是否有逾期或即将到期的图书
    void checkOverdueBooks(const string& username) {
        User* user = findUser(username);
        if (user == nullptr) return;
        
        string currentDate = getCurrentDate();
        bool hasReminder = false;
        
        cout << "\n=== 借阅提醒 ===" << endl;
        for (BorrowRecord& record : user->borrowRecords) {
            if (record.status == "已借阅") {
                int daysDiff = getDaysDiff(record.borrowDate, currentDate);
                int daysLeft = 30 - daysDiff;
                
                if (daysLeft < 0) {
                    cout << "提醒：图书\"" << record.bookName << "\"已逾期" << abs(daysLeft) << "天！请尽快归还。" << endl;
                    hasReminder = true;
                } else if (daysLeft <= 30) {
                    cout << "提醒：图书\"" << record.bookName << "\"还有" << daysLeft << "天到期，请及时归还。" << endl;
                    hasReminder = true;
                }
            }
        }
        
        if (!hasReminder) {
            cout << "您没有即将到期或已逾期的图书。" << endl;
        }
    }
    
    // 查询用户借阅信息
    void queryBorrowInfo(const string& username) {
        User* user = findUser(username);
        if (user == nullptr) {
            cout << "错误：未找到用户！" << endl;
            return;
        }
        
        if (user->borrowRecords.empty()) {
            cout << "您没有任何借阅记录。" << endl;
            return;
        }
        
        cout << "\n=== 借阅信息查询结果 ===" << endl;
        for (const BorrowRecord& record : user->borrowRecords) {
            cout << "图书名称：" << record.bookName << endl;
            cout << "借阅日期：" << record.borrowDate << endl;
            cout << "归还日期：" << (record.returnDate.empty() ? "未归还" : record.returnDate) << endl;
            cout << "当前状态：" << record.status << endl;
            cout << "---------------------" << endl;
        }
    }
    
    // 查找用户
    User* findUser(string username) {
        for (int i = 0; i < users.size(); i++) {
            if (users[i].username == username) {
                return &users[i];
            }
        }
        return nullptr; // 未找到用户
    }
    
    // 查找图书
    Book* findBook(string bookName) {
        for (int i = 0; i < books.size(); i++) {
            if (books[i].name == bookName) {
                return &books[i];
            }
        }
        return nullptr; // 未找到图书
    }
    
    // 借阅图书
    bool borrowBook(string username, string bookName) {
        User* user = findUser(username);
        Book* book = findBook(bookName);
        
        if (user == nullptr) {
            cout << "错误：未找到用户！" << endl;
            return false;
        }
        
        if (book == nullptr) {
            cout << "错误：未找到图书！" << endl;
            return false;
        }
        
        // 检查用户是否已借阅了2本书
        int borrowedCount = 0;
        for (const BorrowRecord& record : user->borrowRecords) {
            if (record.status == "已借阅") {
                borrowedCount++;
            }
        }
        if (borrowedCount >= 2) {
            cout << "错误：您最多只能同时借阅2本书！请先归还部分图书再借阅新图书。" << endl;
            return false;
        }
        
        // 检查图书库存是否为0
        if (book->stock == 0) {
            cout << "错误：图书库存不足！无法借阅。" << endl;
            return false;
        }
        
        // 创建新的借阅记录
        BorrowRecord newRecord;
        newRecord.bookName = bookName;
        newRecord.borrowDate = getCurrentDate();
        newRecord.returnDate = "";
        newRecord.status = "已借阅";
        user->borrowRecords.push_back(newRecord);
        
        // 减少图书库存
        book->stock--;
        
        // 保存数据
        saveUsers();
        saveBooks();
        
        cout << "图书借阅成功！" << endl;
        return true;
    }
    
    // 归还图书
    bool returnBook(string username, string bookName) {
        User* user = findUser(username);
        
        if (user == nullptr) {
            cout << "错误：未找到用户！" << endl;
            return false;
        }
        
        // 查找用户借阅的图书记录
        BorrowRecord* recordToReturn = nullptr;
        for (BorrowRecord& record : user->borrowRecords) {
            if (record.bookName == bookName && record.status == "已借阅") {
                recordToReturn = &record;
                break;
            }
        }
        
        if (recordToReturn == nullptr) {
            cout << "错误：您没有借阅这本图书或已归还！" << endl;
            return false;
        }
        
        // 查找图书
        Book* book = findBook(bookName);
        if (book == nullptr) {
            cout << "错误：未找到图书！" << endl;
            return false;
        }
        
        // 执行归还操作
        recordToReturn->returnDate = getCurrentDate();
        
        // 检查是否逾期
        int daysDiff = getDaysDiff(recordToReturn->borrowDate, recordToReturn->returnDate);
        if (daysDiff > 30) {
            recordToReturn->status = "逾期";
        } else {
            recordToReturn->status = "已归还";
        }
        
        // 增加图书库存
        book->stock++;
        
        // 保存数据
        saveUsers();
        saveBooks();
        
        cout << "图书归还成功！" << endl;
        return true;
    }
    
    void showAllBooks() {
        if (books.empty()) {
            cout << "暂无图书信息！" << endl;
            return;
        }
        
        cout << "\n=== 所有图书信息 ===" << endl;
        for (const Book& book : books) {
            cout << "书名：" << book.name << endl;
            cout << "作者：" << book.author << endl;
            cout << "库存：" << book.stock << endl;
            if (book.stock > 0) {
                cout << "状态：可借阅" << endl;
            } else {
                cout << "状态：库存不足" << endl;
            }
            cout << "---------------------" << endl;
        }
    }
};

int main() {
    // 设置控制台编码为UTF-8
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif
    
    BookManager manager;
    string username, password;
    bool isAdmin = false;
    
    // 系统欢迎界面
    cout << "\n=== 图书管理系统 ===" << endl;
    cout << "欢迎使用图书管理系统！" << endl;
    
    while (true) {
        cout << "\n1. 登录系统" << endl;
        cout << "2. 注册新用户" << endl;
        cout << "3. 退出系统" << endl;
        
        int choice = readIntegerInput("请选择操作(1-3)：");
        
        switch (choice) {
            case 1: {
                // 用户登录
                cout << "\n=== 登录系统 ===" << endl;
                cout << "请输入用户名：";
                cin >> username;
                cout << "请输入密码：";
                cin >> password;
                
                if (manager.login(username, password)) {
                    cout << "\n登录成功！" << endl;
                    
                    // 检查是否为管理员
                    if (username == "admin" && password == "admin") {
                        isAdmin = true;
                    } else {
                        isAdmin = false;
                        // 普通用户登录后检查逾期提醒
                        manager.checkOverdueBooks(username);
                    }
                    
                    goto mainMenu; // 登录成功后跳转到主菜单
                } else {
                    cout << "\n登录失败：用户名或密码错误！请重新尝试。" << endl;
                }
                break;
            }
            case 2: {
                // 用户注册
                cout << "\n=== 注册新用户 ===" << endl;
                cout << "请输入用户名：";
                cin >> username;
                cout << "请输入密码：";
                cin >> password;
                
                if (manager.registerUser(username, password)) {
                    cout << "\n注册成功！请登录系统。" << endl;
                } else {
                    cout << "\n注册失败：用户名已存在！请重新尝试。" << endl;
                }
                break;
            }
            case 3:
                cout << "\n感谢使用图书管理系统！" << endl;
                cout << "系统已退出。" << endl;
                return 0;
            default:
                cout << "\n错误：无效的操作选择！请输入1-3之间的整数。" << endl;
        }
    }
    
    mainMenu:
    // 主菜单
    int mainChoice;
    while (true) {
        cout << "\n" << string(50, '-') << endl;
        if (isAdmin) {
            cout << "=== 管理员功能菜单 ===" << endl;
            cout << "1. 新增图书 - 添加一本新的图书到系统" << endl;
            cout << "2. 删除图书 - 从系统中删除指定的图书" << endl;
            cout << "3. 修改图书信息 - 更新图书的作者或库存信息" << endl;
            cout << "4. 查询图书 - 根据书名模糊查找图书" << endl;
            cout << "5. 显示所有图书 - 列出系统中所有的图书" << endl;
            cout << "6. 退出系统 - 关闭图书管理系统" << endl;
        } else {
            cout << "=== 用户功能菜单 ===" << endl;
            cout << "1. 查询图书 - 支持书名或作者名模糊查找" << endl;
            cout << "2. 显示所有图书 - 列出系统中所有的图书" << endl;
            cout << "3. 借阅图书 - 借阅一本图书（最多同时借阅2本）" << endl;
            cout << "4. 归还图书 - 归还已借阅的图书" << endl;
            cout << "5. 查询借阅信息 - 查看个人借阅记录" << endl;
            cout << "6. 退出系统 - 关闭图书管理系统" << endl;
        }
        cout << string(50, '-') << endl;
        
        if (isAdmin) {
            mainChoice = readIntegerInput("请选择功能(1-6)：");
        } else {
            mainChoice = readIntegerInput("请选择功能(1-6)：");
        }
        
        cin.ignore(); // 忽略换行符
        
        if (isAdmin) {
            // 管理员功能
            switch (mainChoice) {
                case 1: {
                    string name, author;
                    int stock;
                    cout << "\n=== 新增图书 ===" << endl;
                    cout << "请输入图书名称：";
                    getline(cin, name);
                    cout << "请输入作者名称：";
                    getline(cin, author);
                    stock = readIntegerInput("请输入库存数量：");
                    manager.addBook(name, author, stock);
                    break;
                }
                case 2: {
                    string name;
                    cout << "\n=== 删除图书 ===" << endl;
                    cout << "请输入要删除的图书名称：";
                    getline(cin, name);
                    manager.deleteBook(name);
                    break;
                }
                case 3: {
                    string name, newAuthor;
                    int newStock;
                    cout << "\n=== 修改图书信息 ===" << endl;
                    cout << "请输入要修改的图书名称：";
                    getline(cin, name);
                    cout << "请输入新的作者名称：";
                    getline(cin, newAuthor);
                    newStock = readIntegerInput("请输入新的库存数量：");
                    manager.updateBook(name, newAuthor, newStock);
                    break;
                }
                case 4: {
                    string name;
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "提示：支持书名模糊匹配，例如输入\"三国\"将找到\"三国演义\"" << endl;
                    cout << "请输入要查询的图书名称：";
                    getline(cin, name);
                    manager.searchBook(name);
                    break;
                }
                case 5:
                    cout << "\n=== 所有图书信息 ===" << endl;
                    manager.showAllBooks();
                    break;
                case 6:
                    cout << "\n" << string(50, '-') << endl;
                    cout << "感谢使用图书管理系统！" << endl;
                    cout << "系统已退出。" << endl;
                    cout << string(50, '-') << endl;
                    return 0;
                default:
                    cout << "\n错误：无效的功能选择！请输入1-6之间的整数。" << endl;
            }
        } else {
            // 用户功能
            switch (mainChoice) {
                case 1: {
                    string keyword;
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "提示：支持书名或作者名模糊匹配，例如输入\"三国\"将找到\"三国演义\"，输入\"曹雪芹\"将找到\"红楼梦\"" << endl;
                    cout << "请输入查询关键词：";
                    getline(cin, keyword);
                    manager.searchBook(keyword);
                    break;
                }
                case 2:
                    cout << "\n=== 所有图书信息 ===" << endl;
                    manager.showAllBooks();
                    break;
                case 3: {
                    string bookName;
                    cout << "\n=== 借阅图书 ===" << endl;
                    cout << "提示：每位用户最多同时借阅2本书，每本书借阅期限为30天" << endl;
                    cout << "请输入要借阅的图书名称：";
                    getline(cin, bookName);
                    manager.borrowBook(username, bookName);
                    break;
                }
                case 4: {
                    string bookName;
                    cout << "\n=== 归还图书 ===" << endl;
                    cout << "请输入要归还的图书名称：";
                    getline(cin, bookName);
                    manager.returnBook(username, bookName);
                    break;
                }
                case 5:
                    cout << "\n=== 查询借阅信息 ===" << endl;
                    manager.queryBorrowInfo(username);
                    break;
                case 6:
                    cout << "\n" << string(50, '-') << endl;
                    cout << "感谢使用图书管理系统！" << endl;
                    cout << "系统已退出。" << endl;
                    cout << string(50, '-') << endl;
                    return 0;
                default:
                    cout << "\n错误：无效的功能选择！请输入1-6之间的整数。" << endl;
            }
        }
    }
    
    return 0;
}