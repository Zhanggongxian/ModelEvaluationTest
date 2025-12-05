#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <regex>
#include <ctime>
#include "BookManager.h"
#include "Book.h"
#include "User.h"

using namespace std;

BookManager::BookManager() {
    loadConfig();
    loadCategories();
    loadBooks();
    loadUsers();
}

// 配置文件相关方法实现
void BookManager::loadConfig() {
    ifstream file(CONFIG_FILE);
    if (file.is_open()) {
        try {
            json j;
            file >> j;
            
            if (j.contains("defaultBorrowDays")) {
                defaultBorrowDays = j["defaultBorrowDays"];
            } else {
                defaultBorrowDays = 30; // 默认值
            }
        } catch (json::parse_error& e) {
            cout << "警告：配置文件格式错误，将使用默认配置。" << endl;
            defaultBorrowDays = 30;
        }
        file.close();
    } else {
        // 如果文件不存在，使用默认配置并创建文件
        defaultBorrowDays = 30;
        saveConfig();
    }
}

void BookManager::saveConfig() {
    ofstream file(CONFIG_FILE);
    if (file.is_open()) {
        json j;
        j["defaultBorrowDays"] = defaultBorrowDays;
        file << j.dump(4); // 格式化输出，缩进4个空格
        file.close();
    }
}

// 库存预警相关方法实现
void BookManager::checkStockAlerts() {
    bool hasAlert = false;
    for (const Book& book : books) {
        if (book.stock < book.stockAlertThreshold) {
            if (!hasAlert) {
                cout << "\n" << string(60, '!') << endl;
                cout << "=== 【补货提醒】 ===" << endl;
                hasAlert = true;
            }
            cout << "《" << book.name << "》当前库存" << book.stock << "本，低于预警阈值" << book.stockAlertThreshold << "本，请及时补货" << endl;
        }
    }
    if (hasAlert) {
        cout << string(60, '!') << endl << endl;
    }
}

bool BookManager::setStockAlertThreshold(std::string bookName, int threshold) {
    Book* book = findBook(bookName);
    if (book != nullptr) {
        book->stockAlertThreshold = threshold;
        saveBooks();
        return true;
    }
    return false;
}

// 配置相关方法实现
void BookManager::setDefaultBorrowDays(int days) {
    defaultBorrowDays = days;
    saveConfig();
}

int BookManager::getDefaultBorrowDays() {
    return defaultBorrowDays; 
}


vector<BookManager::BorrowStats> BookManager::getTopBorrowedBooks() {
    vector<BorrowStats> stats;
    string currentDate = getCurrentDate();
    
    // 初始化所有图书的借阅统计
    for (const Book& book : books) {
        stats.emplace_back(book.name, book.author, 0);
    }
    
    // 统计所有用户近30天的借阅记录
    for (const User& user : users) {
        for (const BorrowRecord& record : user.borrowRecords) {
            // 检查借阅日期是否在近30天内
            if (getDaysDiff(record.borrowDate, currentDate) <= 30 && 
                getDaysDiff(record.borrowDate, currentDate) >= 0) {
                
                // 找到对应的图书并增加借阅次数
                for (BorrowStats& stat : stats) {
                    if (stat.bookName == record.bookName) {
                        stat.borrowCount++;
                        break;
                    }
                }
            }
        }
    }
    
    // 排序并取前2名
    sort(stats.begin(), stats.end());
    if (stats.size() > 2) {
        stats.resize(2);
    }
    
    return stats;
}

void BookManager::loadBooks() {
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
                
                // 检查是否包含库存预警阈值字段，如果没有则设置为默认值5
                if (item.contains("stockAlertThreshold")) {
                    book.stockAlertThreshold = item["stockAlertThreshold"];
                } else {
                    book.stockAlertThreshold = 5;
                }
                
                // 检查是否包含ISBN字段
                if (item.contains("isbn")) {
                    book.isbn = item["isbn"];
                } else {
                    // 如果没有ISBN字段，使用默认值（000000）
                    book.isbn = "000000";
                }
                
                // 检查是否包含分类字段，如果没有则设置为默认值"其他"
                if (item.contains("category")) {
                    book.category = item["category"];
                } else {
                    book.category = "其他";
                }
                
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

// 分类相关方法实现
void BookManager::loadCategories() {
    ifstream file(CATEGORIES_FILE);
    if (file.is_open()) {
        try {
            json j;
            file >> j;
            
            for (const auto& item : j) {
                categories.push_back(item);
            }
        } catch (json::parse_error& e) {
            cout << "警告：分类数据文件格式错误，将重新创建。" << endl;
            createDefaultCategories();
        }
        file.close();
    } else {
        // 如果文件不存在，创建默认分类
        createDefaultCategories();
    }
}

void BookManager::saveCategories() {
    ofstream file(CATEGORIES_FILE);
    if (file.is_open()) {
        json j = categories;
        file << j.dump(4); // 格式化输出，缩进4个空格
        file.close();
    }
}

void BookManager::createDefaultCategories() {
    categories = {
        "文学",
        "历史",
        "哲学",
        "科学",
        "艺术",
        "其他"
    };
    saveCategories();
}

bool BookManager::isCategoryExist(const std::string& category) {
    for (const auto& cat : categories) {
        if (cat == category) {
            return true;
        }
    }
    return false;
}

// 分类管理公共方法实现
bool BookManager::addCategory(const std::string& category) {
    if (isCategoryExist(category)) {
        return false; // 分类已存在
    }
    
    categories.push_back(category);
    saveCategories();
    return true;
}

bool BookManager::updateCategory(const std::string& oldCategory, const std::string& newCategory) {
    if (!isCategoryExist(oldCategory)) {
        return false; // 原分类不存在
    }
    
    if (isCategoryExist(newCategory)) {
        return false; // 新分类已存在
    }
    
    // 查找并更新分类
    for (auto& cat : categories) {
        if (cat == oldCategory) {
            cat = newCategory;
            break;
        }
    }
    
    // 更新所有使用该分类的图书
    for (auto& book : books) {
        if (book.category == oldCategory) {
            book.category = newCategory;
        }
    }
    
    saveCategories();
    saveBooks();
    return true;
}

std::vector<std::string> BookManager::getAllCategories() {
    return categories;
}

// 图书相关方法修改
void BookManager::saveBooks() {
    ofstream file(BOOKS_FILE);
    if (file.is_open()) {
        json j;
        for (const Book& book : books) {
            json item;
            item["name"] = book.name;
            item["author"] = book.author;
            item["stock"] = book.stock;
            item["stockAlertThreshold"] = book.stockAlertThreshold;
            item["isbn"] = book.isbn;
            item["category"] = book.category;
            j.push_back(item);
        }
        file << j.dump(4); // 格式化输出，缩进4个空格
        file.close();
    }
}

void BookManager::createDefaultBooks() {
    vector<Book> defaultBooks = {
        {"红楼梦", "曹雪芹", 10, 5, "100001", "文学"},
        {"三国演义", "罗贯中", 15, 5, "100002", "历史"},
        {"水浒传", "施耐庵", 12, 5, "100003", "文学"},
        {"西游记", "吴承恩", 8, 5, "100004", "文学"},
        {"论语", "孔子弟子及再传弟子", 20, 5, "100005", "哲学"},
        {"The Great Gatsby", "F. Scott Fitzgerald", 5, 5, "200001", "文学"},
        {"1984", "George Orwell", 8, 5, "200002", "文学"},
        {"Pride and Prejudice", "Jane Austen", 6, 5, "200003", "文学"},
        {"The Catcher in the Rye", "J.D. Salinger", 7, 5, "200004", "文学"}
    };
    books = defaultBooks;
    saveBooks();
}

void BookManager::loadUsers() {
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
                        record.expectedReturnDate = recordItem.contains("expectedReturnDate") ? recordItem["expectedReturnDate"] : "";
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

void BookManager::saveUsers() {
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
                recordJson["expectedReturnDate"] = record.expectedReturnDate;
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

void BookManager::createDefaultUsers() {
    vector<User> defaultUsers = {
        {"user", "user", {}} // 默认用户
    };
    users = defaultUsers;
    saveUsers();
}

User* BookManager::findUser(string username) {
    for (int i = 0; i < users.size(); i++) {
        if (users[i].username == username) {
            return &users[i];
        }
    }
    return nullptr; // 未找到用户
}

Book* BookManager::findBook(string bookName) {
    for (int i = 0; i < books.size(); i++) {
        if (books[i].name == bookName) {
            return &books[i];
        }
    }
    return nullptr; // 未找到图书
}

Book* BookManager::findBookByISBN(string isbn) {
    for (int i = 0; i < books.size(); i++) {
        if (books[i].isbn == isbn) {
            return &books[i];
        }
    }
    return nullptr; // 未找到图书
}

bool BookManager::isValidISBN(string isbn) {
    // 检查是否为6位纯数字
    if (isbn.size() != 6) {
        return false;
    }
    
    for (char c : isbn) {
        if (!isdigit(c)) {
            return false;
        }
    }
    
    return true;
}

bool BookManager::isISBNUnique(string isbn) {
    return findBookByISBN(isbn) == nullptr;
}

string BookManager::getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[11];
    sprintf(buffer, "%d-%02d-%02d", 
            1900 + ltm->tm_year, 
            1 + ltm->tm_mon, 
            ltm->tm_mday);
    return string(buffer);
}

// 计算指定日期加上若干天后的日期字符串
string BookManager::calculateExpectedReturnDate(const string& borrowDate, int days) {
    tm tm_borrow = {0};
    sscanf(borrowDate.c_str(), "%d-%d-%d", &tm_borrow.tm_year, &tm_borrow.tm_mon, &tm_borrow.tm_mday);
    
    tm_borrow.tm_year -= 1900;
    tm_borrow.tm_mon -= 1;
    
    time_t t_borrow = mktime(&tm_borrow);
    time_t t_expected = t_borrow + (days * 24 * 60 * 60);
    
    tm* tm_expected = localtime(&t_expected);
    char buffer[11];
    sprintf(buffer, "%d-%02d-%02d", 
            1900 + tm_expected->tm_year, 
            1 + tm_expected->tm_mon, 
            tm_expected->tm_mday);
    return string(buffer);
}

int BookManager::getDaysDiff(const string& date1, const string& date2) {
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

void BookManager::showBorrowStats() {
    vector<BorrowStats> topBooks = getTopBorrowedBooks();
    
    cout << "\n" << string(60, '-') << endl;
    cout << "=== 近30天图书借阅次数 Top2 ===" << endl;
    cout << string(60, '-') << endl;
    
    // 打印表头
    cout << "| 排名 | 图书名称 | 作者 | 借阅次数 |" << endl;
    cout << string(60, '-') << endl;
    
    if (topBooks.empty() || topBooks[0].borrowCount == 0) {
        cout << "|      | 暂无借阅记录 | | |" << endl;
    } else {
        for (int i = 0; i < topBooks.size(); i++) {
            if (topBooks[i].borrowCount == 0) break;
            
            // 格式化输出，确保表格对齐
            cout << "| 第" << (i + 1) << "名 | " << topBooks[i].bookName << " | ";
            cout << topBooks[i].author << " | " << topBooks[i].borrowCount << "次 |" << endl;
        }
    }
    
    cout << string(60, '-') << endl;
}

void BookManager::recommendTopBooks() {
    vector<BorrowStats> topBooks = getTopBorrowedBooks();
    
    if (topBooks.empty() || topBooks[0].borrowCount == 0) {
        cout << "\n📚 暂无热门借阅图书推荐" << endl;
    } else {
        cout << "\n🌟 近30天最受欢迎的图书 Top2 🌟" << endl;
        cout << "=========================================" << endl;
        
        for (int i = 0; i < topBooks.size(); i++) {
            if (topBooks[i].borrowCount == 0) break;
            
            cout << i + 1 << ". 《" << topBooks[i].bookName << "》" << endl;
            cout << "   作者：" << topBooks[i].author << endl;
            cout << "   近30天借阅次数：" << topBooks[i].borrowCount << "次" << endl;
            cout << "=========================================" << endl;
        }
        
        cout << "✨ 这些书非常受欢迎，值得一看！✨" << endl;
    }
}

int BookManager::getUnreturnedBooksCount(const string& username) {
    User* user = findUser(username);
    if (user == nullptr) return 0;
    
    int count = 0;
    for (const BorrowRecord& record : user->borrowRecords) {
        if (record.status == "已借阅") {
            count++;
        }
    }
    
    return count;
}

bool BookManager::registerUser(string username, string password) {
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

bool BookManager::login(string username, string password) {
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

void BookManager::addBook(string name, string author, int stock, string isbn, string category) {
    // 检查ISBN格式是否正确
    if (!isValidISBN(isbn)) {
        cout << "错误：ISBN格式不正确！ISBN必须是6位纯数字。" << endl;
        return;
    }
    
    // 检查ISBN是否唯一
    if (!isISBNUnique(isbn)) {
        cout << "错误：ISBN\"" << isbn << "\"已存在！" << endl;
        return;
    }
    
    // 检查分类是否存在
    if (!isCategoryExist(category)) {
        cout << "错误：分类\"" << category << "\"不存在！" << endl;
        return;
    }
    
    // 检查是否已存在同名图书（保持原有检查，可选）
    for (const Book& book : books) {
        if (book.name == name) {
            cout << "警告：已存在同名图书\"" << name << "\"！" << endl;
            // 这里不再阻止添加，因为ISBN是唯一标识
        }
    }
    
    books.push_back({name, author, stock, 5, isbn, category});
    saveBooks();
    cout << "图书\"" << name << "\"添加成功！" << endl;
}

void BookManager::deleteBook(string name) {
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

void BookManager::updateBook(string name, string newAuthor, int newStock, string newISBN, string newCategory) {
    for (Book& book : books) {
        if (book.name == name) {
            // 检查新ISBN格式是否正确
            if (!isValidISBN(newISBN)) {
                cout << "错误：ISBN格式不正确！ISBN必须是6位纯数字。" << endl;
                return;
            }
            
            // 检查新ISBN是否唯一（如果与原ISBN不同）
            if (newISBN != book.isbn && !isISBNUnique(newISBN)) {
                cout << "错误：ISBN\"" << newISBN << "\"已存在！" << endl;
                return;
            }
            
            // 检查新分类是否存在
            if (!isCategoryExist(newCategory)) {
                cout << "错误：分类\"" << newCategory << "\"不存在！" << endl;
                return;
            }
            
            book.author = newAuthor;
            book.stock = newStock;
            book.isbn = newISBN;
            book.category = newCategory;
            saveBooks();
            cout << "图书\"" << name << "\"更新成功！" << endl;
            return;
        }
    }
    cout << "错误：未找到图书\"" << name << "\"！" << endl;
}

void BookManager::searchBook(string keyword) {
    vector<Book> results;
    for (const Book& book : books) {
        // 支持书名、作者名或分类名模糊匹配
        if (book.name.find(keyword) != string::npos || 
            book.author.find(keyword) != string::npos || 
            book.category.find(keyword) != string::npos) {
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
            cout << "分类：" << book.category << endl;
            cout << "ISBN：" << book.isbn << endl;
            cout << "库存：" << book.stock << endl;
            cout << "---------------------" << endl;
        }
    }
}

void BookManager::searchBookByCategory(string category) {
    vector<Book> results;
    for (const Book& book : books) {
        // 支持分类名模糊匹配
        if (book.category.find(category) != string::npos) {
            results.push_back(book);
        }
    }
    
    if (results.empty()) {
        cout << "错误：未找到分类包含\"" << category << "\"的图书！" << endl;
    } else {
        cout << "\n=== 搜索结果 (共" << results.size() << "本) ===" << endl;
        for (const Book& book : results) {
            cout << "书名：" << book.name << endl;
            cout << "作者：" << book.author << endl;
            cout << "分类：" << book.category << endl;
            cout << "ISBN：" << book.isbn << endl;
            cout << "库存：" << book.stock << endl;
            cout << "---------------------" << endl;
        }
    }
}

void BookManager::searchBookByISBN(string isbn) {
    // 检查ISBN格式是否正确
    if (!isValidISBN(isbn)) {
        cout << "错误：ISBN格式不正确！ISBN必须是6位纯数字。" << endl;
        return;
    }
    
    Book* book = findBookByISBN(isbn);
    
    if (book == nullptr) {
        cout << "错误：未找到ISBN为\"" << isbn << "\"的图书！" << endl;
    } else {
        cout << "\n=== 搜索结果 ===" << endl;
        cout << "书名：" << book->name << endl;
        cout << "作者：" << book->author << endl;
        cout << "ISBN：" << book->isbn << endl;
        cout << "库存：" << book->stock << endl;
    }
}

void BookManager::checkOverdueBooks(const string& username) {
    User* user = findUser(username);
    if (user == nullptr) return;
    
    string currentDate = getCurrentDate();
    bool hasReminder = false;
    
    cout << "\n=== 借阅提醒 ===" << endl;
    for (BorrowRecord& record : user->borrowRecords) {
        if (record.status == "已借阅") {
            int daysDiff = getDaysDiff(record.borrowDate, currentDate);
            int daysLeft = defaultBorrowDays - daysDiff;
            
            if (daysLeft < 0) {
                cout << "提醒：图书\"" << record.bookName << "\"已逾期" << abs(daysLeft) << "天！请尽快归还。" << endl;
                hasReminder = true;
            } else if (daysLeft <= defaultBorrowDays) {
                cout << "提醒：图书\"" << record.bookName << "\"还有" << daysLeft << "天到期，请及时归还。" << endl;
                hasReminder = true;
            }
        }
    }
    
    if (!hasReminder) {
        cout << "您没有即将到期或已逾期的图书。" << endl;
    }
}

void BookManager::queryBorrowInfo(const string& username) {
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
    string currentDate = getCurrentDate();
    for (const BorrowRecord& record : user->borrowRecords) {
        cout << "图书名称：" << record.bookName << endl;
        cout << "借阅日期：" << record.borrowDate << endl;
        cout << "预计归还日期：" << (record.expectedReturnDate.empty() ? "未设置" : record.expectedReturnDate) << endl;
        cout << "归还日期：" << (record.returnDate.empty() ? "未归还" : record.returnDate) << endl;
        cout << "当前状态：" << record.status << endl;
        
        // 显示到期情况
        if (record.status == "已借阅") {
            int daysDiff = getDaysDiff(record.borrowDate, currentDate);
            int daysLeft = defaultBorrowDays - daysDiff;
            
            if (daysLeft < 0) {
                cout << "到期情况：已逾期" << abs(daysLeft) << "天" << endl;
            } else {
                cout << "到期情况：还有" << daysLeft << "天到期" << endl;
            }
        }
        
        cout << "---------------------" << endl;
    }
}

bool BookManager::borrowBook(string username, string bookName) {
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
    newRecord.expectedReturnDate = calculateExpectedReturnDate(newRecord.borrowDate, defaultBorrowDays);
    newRecord.status = "已借阅";
    user->borrowRecords.push_back(newRecord);
    
    // 减少图书库存
    book->stock--;
    
    // 保存数据
    saveUsers();
    saveBooks();
    
    cout << "图书借阅成功！" << endl;
    cout << "预计归还日期：" << newRecord.expectedReturnDate << endl;
    return true;
}

bool BookManager::returnBook(string username, string bookName) {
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
    
    // 执行归还操作
    recordToReturn->returnDate = getCurrentDate();
    
    // 检查是否逾期
    int daysDiff = getDaysDiff(recordToReturn->borrowDate, recordToReturn->returnDate);
    if (daysDiff > defaultBorrowDays) {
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

void BookManager::showAllBooks() {
    if (books.empty()) {
        cout << "暂无图书信息！" << endl;
        return;
    }
    
    cout << "\n=== 所有图书信息 ===" << endl;
    for (const Book& book : books) {
        cout << "书名：" << book.name << endl;
        cout << "作者：" << book.author << endl;
        cout << "分类：" << book.category << endl;
        cout << "ISBN：" << book.isbn << endl;
        cout << "库存：" << book.stock << endl;
        if (book.stock > 0) {
            cout << "状态：可借阅" << endl;
        } else {
            cout << "状态：库存不足" << endl;
        }
        cout << "---------------------" << endl;
    }
}