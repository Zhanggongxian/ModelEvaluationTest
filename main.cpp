#include <iostream>
#include <string>
#include <windows.h> // 用于设置控制台编码
#include <limits>
#include "Admin.h"
#include "BookManager.h"
#include "BorrowManager.h"

// 声明strptime函数，避免编译错误
time_t strptime(const char* s, const char* format, struct tm* tm);

using namespace std;

// 设置控制台编码为UTF-8
void setConsoleUTF8() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

// 从控制台读取整数，处理非整数输入
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        
        if (cin.fail()) {
            cin.clear(); // 清除错误标志
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略无效输入
            cout << "输入无效！请输入一个整数。" << endl;
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略剩余的换行符
            return value;
        }
    }
}

// 从控制台读取正整数，处理非整数和负数输入
int readPositiveInt(const string& prompt) {
    int value;
    while (true) {
        value = readInt(prompt);
        if (value >= 0) {
            return value;
        } else {
            cout << "输入无效！请输入一个非负整数。" << endl;
        }
    }
}

void showMainMenu() {
    cout << "\n===================================" << endl;
    cout << "          图书管理系统              " << endl;
    cout << "===================================" << endl;
    cout << "1. 管理员登录" << endl;
    cout << "2. 借阅人登录" << endl;
    cout << "3. 借阅人注册" << endl;
    cout << "4. 退出系统" << endl;
    cout << "===================================" << endl;
    cout << "请选择操作(1-4): ";
}

void showAdminMenu() {
    cout << "\n====================================" << endl;
    cout << "        管理员功能菜单              " << endl;
    cout << "====================================" << endl;
    cout << "1. 查看所有图书" << endl;
    cout << "2. 新增图书" << endl;
    cout << "3. 删除图书" << endl;
    cout << "4. 修改图书信息" << endl;
    cout << "5. 查询图书(支持模糊匹配)" << endl;
    cout << "6. 图书分类管理" << endl;
    cout << "7. 借阅统计(30天Top2)" << endl;
    cout << "8. 设置默认借阅天数" << endl;
    cout << "9. 设置图书库存预警阈值" << endl;
    cout << "10. 返回主菜单" << endl;
    cout << "====================================" << endl;
    cout << "请选择操作(1-10): ";
}

void showUserMenu() {
    cout << "\n===================================" << endl;
    cout << "        借阅人功能菜单              " << endl;
    cout << "===================================" << endl;
    cout << "1. 查看所有图书" << endl;
    cout << "2. 查询图书(支持模糊匹配)" << endl;
    cout << "3. 借阅图书" << endl;
    cout << "4. 归还图书" << endl;
    cout << "5. 查看借阅记录" << endl;
    cout << "6. 返回主菜单" << endl;
    cout << "===================================" << endl;
    cout << "请选择操作(1-6): ";
}

int main() {
    setConsoleUTF8(); // 设置控制台编码为UTF-8
    
    BookManager bookManager;
    BorrowManager borrowManager(bookManager);
    ConfigManager configManager;
    Admin admin(bookManager, bookManager.getCategoryManager(), borrowManager, configManager);
    string username, password, bookName, author;
    int choice, stock;
    bool isAdminLoggedIn = false;
    
    // 主菜单循环
    while (true) {
        showMainMenu();
        
        // 处理菜单选择输入
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效！请输入1-4之间的数字: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略剩余的换行符
        
        switch (choice) {
            case 1: // 管理员登录
                {
                    cout << "\n=== 管理员登录 ===" << endl;
                    for (int i = 0; i < 3; ++i) {
                        cout << "用户名: ";
                        cin >> username;
                        cout << "密码: ";
                        cin >> password;
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        
                        if (admin.login(username, password)) {
                            isAdminLoggedIn = true;
                            cout << "登录成功！" << endl;
                            break;
                        } else {
                            cout << "用户名或密码错误！还有 " << 2 - i << " 次尝试机会。" << endl;
                        }
                    }
                    
                    if (isAdminLoggedIn) {
                        // 管理员菜单循环
                        while (true) {
                            // 显示补货提醒
                            admin.showRestockAlert();
                            
                            showAdminMenu();
                            
                            while (!(cin >> choice)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "输入无效！请输入1-10之间的数字: ";
                            }
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            
                            switch (choice) {
                                case 1:
                                    bookManager.showAllBooks();
                                    break;
                                    
                                case 2:
                                    {
                                        cout << "\n=== 新增图书 ===" << endl;
                                        cout << "请输入图书名称: ";
                                        getline(cin, bookName);
                                        
                                        cout << "请输入作者: ";
                                        getline(cin, author);
                                        
                                        string isbn;
                                        while (true) {
                                            cout << "请输入ISBN(6位纯数字): ";
                                            getline(cin, isbn);
                                            
                                            // 验证ISBN格式
                                            bool valid = true;
                                            if (isbn.length() != 6) {
                                                valid = false;
                                            } else {
                                                for (char c : isbn) {
                                                    if (!isdigit(c)) {
                                                        valid = false;
                                                        break;
                                                    }
                                                }
                                            }
                                            
                                            if (!valid) {
                                                cout << "ISBN格式错误！ISBN必须是6位纯数字。请重新输入。" << endl;
                                            } else if (bookManager.findBookByISBN(isbn) != nullptr) {
                                                cout << "ISBN " << isbn << " 已存在！请重新输入。" << endl;
                                            } else {
                                                break;
                                            }
                                        }
                                        
                                        // 选择分类
                                        string category;
                                        while (true) {
                                            cout << "\n现有分类列表: " << endl;
                                            bookManager.showAllCategories();
                                            cout << "请输入图书分类: ";
                                            getline(cin, category);
                                            
                                            if (category.empty()) {
                                                cout << "分类不能为空！请重新输入。" << endl;
                                            } else if (!bookManager.categoryExists(category)) {
                                                cout << "分类 \"" << category << "\" 不存在！请先添加该分类或选择现有分类。" << endl;
                                            } else {
                                                break;
                                            }
                                        }
                                        
                                        // 读取库存数量（必须为非负整数）
                                        stock = readPositiveInt("请输入库存数量: ");
                                        
                                        bookManager.addBook(bookName, author, isbn, category, stock);
                                        bookManager.saveToFile(); // 自动保存
                                        break;
                                    }
                                    
                                case 4:
                                    {
                                        cout << "\n=== 修改图书信息 ===" << endl;
                                        cout << "请输入要修改的图书名称: ";
                                        getline(cin, bookName);
                                        
                                        // 检查图书是否存在
                                        Book* book = bookManager.findBookByName(bookName);
                                        if (book == nullptr) {
                                            cout << "错误：图书《" << bookName << "》不存在！" << endl;
                                            break;
                                        }
                                        
                                        cout << "请输入新的作者: ";
                                        getline(cin, author);
                                        
                                        string newISBN;
                                        while (true) {
                                            cout << "请输入新的ISBN(6位纯数字，当前ISBN: " << book->isbn << "): ";
                                            getline(cin, newISBN);
                                            
                                            // 验证ISBN格式
                                            bool valid = true;
                                            if (newISBN.length() != 6) {
                                                valid = false;
                                            } else {
                                                for (char c : newISBN) {
                                                    if (!isdigit(c)) {
                                                        valid = false;
                                                        break;
                                                    }
                                                }
                                            }
                                            
                                            if (!valid) {
                                                cout << "ISBN格式错误！ISBN必须是6位纯数字。请重新输入。" << endl;
                                            } else {
                                                Book* existingBook = bookManager.findBookByISBN(newISBN);
                                                if (existingBook != nullptr && existingBook != book) {
                                                    cout << "ISBN " << newISBN << " 已存在！请重新输入。" << endl;
                                                } else {
                                                    break;
                                                }
                                            }
                                        }
                                        
                                        // 选择新分类
                                        string newCategory;
                                        while (true) {
                                            cout << "\n现有分类列表: " << endl;
                                            bookManager.showAllCategories();
                                            cout << "请输入新的分类(当前分类: " << book->category << "): ";
                                            getline(cin, newCategory);
                                            
                                            if (newCategory.empty()) {
                                                cout << "分类不能为空！请重新输入。" << endl;
                                            } else if (!bookManager.categoryExists(newCategory)) {
                                                cout << "分类 \"" << newCategory << "\" 不存在！请先添加该分类或选择现有分类。" << endl;
                                            } else {
                                                break;
                                            }
                                        }
                                        
                                        // 读取库存数量（必须为非负整数）
                                        stock = readPositiveInt("请输入新的库存数量: ");
                                        
                                        if (bookManager.updateBook(bookName, author, newISBN, newCategory, stock)) {
                                            bookManager.saveToFile(); // 自动保存
                                        }
                                        break;
                                    }
                                    
                                case 5:
                                    {
                                        cout << "\n=== 查询图书 ===" << endl;
                                        cout << "请选择查询方式: " << endl;
                                        cout << "1. 按书名/作者/分类模糊查询" << endl;
                                        cout << "2. 按ISBN精确查询" << endl;
                                        cout << "3. 按分类筛选(支持模糊匹配)" << endl;
                                        cout << "请选择(1-3): ";
                                        
                                        int searchChoice;
                                        while (!(cin >> searchChoice) || searchChoice < 1 || searchChoice > 3) {
                                            cin.clear();
                                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                            cout << "输入无效！请输入1-3之间的数字: ";
                                        }
                                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                        
                                        vector<Book> results;
                                        if (searchChoice == 1) {
                                            cout << "请输入查询关键词: ";
                                            getline(cin, bookName);
                                            results = bookManager.searchBooks(bookName);
                                        } else if (searchChoice == 2) {
                                            string isbn;
                                            while (true) {
                                                cout << "请输入ISBN(6位纯数字): ";
                                                getline(cin, isbn);
                                                
                                                // 验证ISBN格式
                                                bool valid = true;
                                                if (isbn.length() != 6) {
                                                    valid = false;
                                                } else {
                                                    for (char c : isbn) {
                                                        if (!isdigit(c)) {
                                                            valid = false;
                                                            break;
                                                        }
                                                    }
                                                }
                                                
                                                if (!valid) {
                                                    cout << "ISBN格式错误！ISBN必须是6位纯数字。请重新输入。" << endl;
                                                } else {
                                                    results = bookManager.searchBooksByISBN(isbn);
                                                    break;
                                                }
                                            }
                                        } else {
                                            cout << "请输入分类关键词: ";
                                            getline(cin, bookName);
                                            results = bookManager.searchBooksByCategory(bookName);
                                        }
                                        
                                        if (results.empty()) {
                                            cout << "未找到符合条件的图书！" << endl;
                                        } else {
                                            cout << "\n=== 查询结果 ===" << endl;
                                            cout << "编号 | 图书名称 | 作者 | ISBN | 分类 | 库存" << endl;
                                            cout << "---------------------------------------------" << endl;
                                            for (size_t i = 0; i < results.size(); ++i) {
                                                cout << i + 1 << " | " 
                                                      << results[i].name << " | " 
                                                      << results[i].author << " | " 
                                                      << results[i].isbn << " | " 
                                                      << results[i].category << " | " 
                                                      << results[i].stock << endl;
                                            }
                                            cout << "===============================================" << endl;
                                        }
                                    }
                                    break;
                                    
                                case 6:
                                    {
                                        cout << "\n=== 图书分类管理 ===" << endl;
                                        cout << "1. 查看所有分类" << endl;
                                        cout << "2. 添加新分类" << endl;
                                        cout << "3. 修改分类名称" << endl;
                                        cout << "4. 返回上一级菜单" << endl;
                                        cout << "请选择操作(1-4): ";
                                        
                                        int categoryChoice;
                                        while (!(cin >> categoryChoice) || categoryChoice < 1 || categoryChoice > 4) {
                                            cin.clear();
                                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                            cout << "输入无效！请输入1-4之间的数字: ";
                                        }
                                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                        
                                        switch (categoryChoice) {
                                            case 1:
                                                bookManager.showAllCategories();
                                                break;
                                            case 2:
                                                {
                                                    string newCategory;
                                                    while (true) {
                                                        cout << "请输入新分类名称: ";
                                                        getline(cin, newCategory);
                                                        
                                                        if (newCategory.empty()) {
                                                            cout << "分类名称不能为空！请重新输入。" << endl;
                                                        } else if (bookManager.categoryExists(newCategory)) {
                                                            cout << "分类 \"" << newCategory << "\" 已存在！请重新输入。" << endl;
                                                        } else {
                                                            bookManager.addCategory(newCategory);
                                                            bookManager.saveToFile();
                                                            break;
                                                        }
                                                    }
                                                }
                                                break;
                                            case 3:
                                                {
                                                    if (bookManager.getAllCategories().empty()) {
                                                        cout << "系统中暂无分类信息！" << endl;
                                                        break;
                                                    }
                                                    
                                                    bookManager.showAllCategories();
                                                    string oldCategory, newCategory;
                                                    
                                                    while (true) {
                                                        cout << "请输入要修改的分类名称: ";
                                                        getline(cin, oldCategory);
                                                        
                                                        if (oldCategory.empty()) {
                                                            cout << "分类名称不能为空！请重新输入。" << endl;
                                                        } else if (!bookManager.categoryExists(oldCategory)) {
                                                            cout << "分类 \"" << oldCategory << "\" 不存在！请重新输入。" << endl;
                                                        } else {
                                                            break;
                                                        }
                                                    }
                                                    
                                                    while (true) {
                                                        cout << "请输入新的分类名称: ";
                                                        getline(cin, newCategory);
                                                        
                                                        if (newCategory.empty()) {
                                                            cout << "新分类名称不能为空！请重新输入。" << endl;
                                                        } else if (bookManager.categoryExists(newCategory)) {
                                                            cout << "新分类名称 \"" << newCategory << "\" 已存在！请重新输入。" << endl;
                                                        } else {
                                                            if (bookManager.updateCategory(oldCategory, newCategory)) {
                                                                bookManager.saveToFile();
                                                            }
                                                            break;
                                                        }
                                                    }
                                                }
                                                break;
                                            case 4:
                                                break;
                                            default:
                                                cout << "无效的选择！" << endl;
                                        }
                                    }
                                    break;
                                case 7:
                                    {
                                        cout << "\n=== 30天内借阅次数Top2 ===" << endl;
                                        vector<BorrowManager::TopBook> topBooks = borrowManager.getTop2BorrowedBooks();
                                        
                                        if (topBooks.empty()) {
                                            cout << "最近30天内暂无借阅记录！" << endl;
                                        } else {
                                            cout << "\n排名 | 图书名称 | 作者 | 借阅次数" << endl;
                                            cout << "-----------------------------------" << endl;
                                            for (size_t i = 0; i < topBooks.size(); ++i) {
                                                cout << i + 1 << " | " 
                                                      << topBooks[i].bookName << " | " 
                                                      << topBooks[i].author << " | " 
                                                      << topBooks[i].borrowCount << endl;
                                            }
                                            cout << "===================================" << endl;
                                        }
                                    }
                                    break;
                                    
                                case 8:
                                    { 
                                        cout << "\n=== 设置默认借阅天数 ===" << endl;
                                        cout << "当前默认借阅天数: " << admin.getDefaultBorrowDays() << "天" << endl;
                                        int newDays = readPositiveInt("请输入新的默认借阅天数: ");
                                        if (newDays > 0) {
                                            admin.setDefaultBorrowDays(newDays);
                                            cout << "默认借阅天数设置成功！" << endl;
                                        } else {
                                            cout << "借阅天数必须大于0！" << endl;
                                        }
                                    }
                                    break;
                                    
                                case 9:
                                    admin.setBookAlertThreshold();
                                    break;
                                    
                                case 10:
                                    isAdminLoggedIn = false;
                                    cout << "已退出管理员登录！" << endl;
                                    break;
                                    
                                default:
                                    cout << "\n无效的选择！请输入1-10之间的数字。" << endl;
                                    break;
                            }
                            
                            if (!isAdminLoggedIn) break;
                            
                            // 操作完成后暂停，让用户查看结果
                            cout << "\n按回车键继续...";
                            cin.get();
                        }
                    } else {
                        cout << "登录失败，返回主菜单。" << endl;
                    }
                }
                break;
                
            case 2: // 借阅人登录
                {
                    cout << "\n=== 借阅人登录 ===" << endl;
                    cout << "用户名: ";
                    cin >> username;
                    cout << "密码: ";
                    cin >> password;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    
                    if (borrowManager.loginUser(username, password)) {
                        // 借阅人菜单循环
                        while (true) {
                            showUserMenu();
                            
                            while (!(cin >> choice)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "输入无效！请输入1-6之间的数字: ";
                            }
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            
                            switch (choice) {
                                case 1:
                                    bookManager.showAllBooks();
                                    break;
                                    
                                case 2:
                                    {
                                        cout << "\n=== 查询图书 ===" << endl;
                                        cout << "请选择查询方式: " << endl;
                                        cout << "1. 按书名/作者/分类模糊查询" << endl;
                                        cout << "2. 按ISBN精确查询" << endl;
                                        cout << "3. 按分类筛选(支持模糊匹配)" << endl;
                                        cout << "请选择(1-3): ";
                                        
                                        int searchChoice;
                                        while (!(cin >> searchChoice) || searchChoice < 1 || searchChoice > 3) {
                                            cin.clear();
                                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                            cout << "输入无效！请输入1-3之间的数字: ";
                                        }
                                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                        
                                        vector<Book> results;
                                        if (searchChoice == 1) {
                                            cout << "请输入查询关键词: ";
                                            getline(cin, bookName);
                                            results = bookManager.searchBooks(bookName);
                                        } else if (searchChoice == 2) {
                                            string isbn;
                                            while (true) {
                                                cout << "请输入ISBN(6位纯数字): ";
                                                getline(cin, isbn);
                                                
                                                // 验证ISBN格式
                                                bool valid = true;
                                                if (isbn.length() != 6) {
                                                    valid = false;
                                                } else {
                                                    for (char c : isbn) {
                                                        if (!isdigit(c)) {
                                                            valid = false;
                                                            break;
                                                        }
                                                    }
                                                }
                                                
                                                if (!valid) {
                                                    cout << "ISBN格式错误！ISBN必须是6位纯数字。请重新输入。" << endl;
                                                } else {
                                                    results = bookManager.searchBooksByISBN(isbn);
                                                    break;
                                                }
                                            }
                                        } else {
                                            cout << "请输入分类关键词: ";
                                            getline(cin, bookName);
                                            results = bookManager.searchBooksByCategory(bookName);
                                        }
                                        
                                        if (results.empty()) {
                                            cout << "未找到符合条件的图书！" << endl;
                                        } else {
                                            cout << "\n=== 查询结果 ===" << endl;
                                            cout << "编号 | 图书名称 | 作者 | ISBN | 库存" << endl;
                                            cout << "---------------------------------------" << endl;
                                            for (size_t i = 0; i < results.size(); ++i) {
                                                cout << i + 1 << " | " 
                                                      << results[i].name << " | " 
                                                      << results[i].author << " | " 
                                                      << results[i].isbn << " | " 
                                                      << results[i].stock << endl;
                                            }
                                            cout << "=======================================" << endl;
                                        }
                                    }
                                    break;
                                    
                                case 3:
                                    {
                                        cout << "\n=== 借阅图书 ===" << endl;
                                        
                                        // 检查未归还图书数量
                                        int unreturnedCount = borrowManager.getCurrentUser()->getUnreturnedBookCount();
                                        if (unreturnedCount >= 2) {
                                            cout << "您已经借阅了 " << unreturnedCount << " 本书，最多只能借阅2本！" << endl;
                                            cout << "请先归还部分图书后再借阅新的图书。" << endl;
                                            break;
                                        }
                                        
                                        // 推荐30天内Top2图书
                                        if (unreturnedCount < 2) {
                                            vector<BorrowManager::TopBook> topBooks = borrowManager.getTop2BorrowedBooks();
                                            if (!topBooks.empty()) {
                                                cout << "\n📚  热门推荐！最近30天最受欢迎的图书Top2 📚" << endl;
                                                cout << "---------------------------------------------" << endl;
                                                for (size_t i = 0; i < topBooks.size(); ++i) {
                                                    cout << i + 1 << ". 《" << topBooks[i].bookName << "》" << endl;
                                                    cout << "   作者：" << topBooks[i].author << endl;
                                                    cout << "   借阅次数：" << topBooks[i].borrowCount << "次" << endl;
                                                    cout << "---------------------------------------------" << endl;
                                                }
                                                cout << "🌟  这些图书非常受欢迎，值得一读！🌟" << endl;
                                                cout << "\n按回车键继续借阅流程...";
                                                cin.get();
                                            }
                                        }
                                        
                                        // 继续借阅流程
                                        cout << "请输入要借阅的图书名称: ";
                                        getline(cin, bookName);
                                        borrowManager.borrowBook(bookName);
                                    }
                                    break;
                                    
                                case 4:
                                    cout << "\n=== 归还图书 ===" << endl;
                                    cout << "请输入要归还的图书名称: ";
                                    getline(cin, bookName);
                                    borrowManager.returnBook(bookName);
                                    break;
                                    
                                case 5:
                                    borrowManager.viewBorrowRecords();
                                    break;
                                    
                                case 6:
                                    borrowManager.logoutUser();
                                    break;
                                    
                                default:
                                    cout << "\n无效的选择！请输入1-6之间的数字。" << endl;
                                    break;
                            }
                            
                            if (!borrowManager.getCurrentUser()) break;
                            
                            // 操作完成后暂停，让用户查看结果
                            cout << "\n按回车键继续...";
                            cin.get();
                        }
                    }
                }
                break;
                
            case 3: // 借阅人注册
                {
                    cout << "\n=== 借阅人注册 ===" << endl;
                    cout << "请输入用户名: ";
                    cin >> username;
                    cout << "请输入密码: ";
                    cin >> password;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    
                    if (borrowManager.registerUser(username, password)) {
                        borrowManager.saveToFile();
                    }
                }
                break;
                
            case 4: // 退出系统
                cout << "\n正在退出系统..." << endl;
                cout << "感谢使用图书管理系统！" << endl;
                return 0;
                
            default:
                cout << "\n无效的选择！请输入1-4之间的数字。" << endl;
                break;
        }
        
        // 操作完成后暂停，让用户查看结果
        cout << "\n按回车键继续...";
        cin.get();
    }
    
    return 0;
}
