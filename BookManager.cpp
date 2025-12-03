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

struct Book {
    string name;
    string author;
    int stock;
    string borrower; // 借阅人用户名
    bool isBorrowed; // 是否已借阅
};

struct User {
    string username;
    string password;
    string borrowedBook; // 已借阅的图书名称
    bool hasBorrowed; // 是否有未归还的图书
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
                    
                    // 检查是否存在借阅相关字段，如果没有则设置默认值
                    if (item.contains("borrower")) {
                        book.borrower = item["borrower"];
                    } else {
                        book.borrower = "";
                    }
                    
                    if (item.contains("isBorrowed")) {
                        book.isBorrowed = item["isBorrowed"];
                    } else {
                        book.isBorrowed = false;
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
    
    void saveBooks() {
        ofstream file(BOOKS_FILE);
        if (file.is_open()) {
            json j;
            for (const Book& book : books) {
                json item;
                item["name"] = book.name;
                item["author"] = book.author;
                item["stock"] = book.stock;
                item["borrower"] = book.borrower;
                item["isBorrowed"] = book.isBorrowed;
                j.push_back(item);
            }
            file << j.dump(4); // 格式化输出，缩进4个空格
            file.close();
        }
    }
    
    void createDefaultBooks() {
        vector<Book> defaultBooks = {
            {"红楼梦", "曹雪芹", 10, "", false},
            {"三国演义", "罗贯中", 15, "", false},
            {"水浒传", "施耐庵", 12, "", false},
            {"西游记", "吴承恩", 8, "", false},
            {"论语", "孔子弟子及再传弟子", 20, "", false},
            {"The Great Gatsby", "F. Scott Fitzgerald", 5, "", false},
            {"1984", "George Orwell", 8, "", false},
            {"Pride and Prejudice", "Jane Austen", 6, "", false},
            {"The Catcher in the Rye", "J.D. Salinger", 7, "", false}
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
                    
                    // 检查是否存在借阅相关字段，如果没有则设置默认值
                    if (item.contains("borrowedBook")) {
                        user.borrowedBook = item["borrowedBook"];
                    } else {
                        user.borrowedBook = "";
                    }
                    
                    if (item.contains("hasBorrowed")) {
                        user.hasBorrowed = item["hasBorrowed"];
                    } else {
                        user.hasBorrowed = false;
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
                item["borrowedBook"] = user.borrowedBook;
                item["hasBorrowed"] = user.hasBorrowed;
                j.push_back(item);
            }
            file << j.dump(4); // 格式化输出，缩进4个空格
            file.close();
        }
    }
    
    void createDefaultUsers() {
        vector<User> defaultUsers = {
            {"user", "user", "", false} // 默认用户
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
        users.push_back({username, password, "", false});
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
    
    void searchBook(string name) {
        vector<Book> results;
        for (const Book& book : books) {
            if (book.name.find(name) != string::npos) {
                results.push_back(book);
            }
        }
        
        if (results.empty()) {
            cout << "错误：未找到包含\"" << name << "\"的图书！" << endl;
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
        
        // 检查用户是否已有未归还的图书
        if (user->hasBorrowed) {
            cout << "错误：您已有未归还的图书！请先归还再借阅新图书。" << endl;
            return false;
        }
        
        // 检查图书库存是否为0
        if (book->stock == 0) {
            cout << "错误：图书库存不足！无法借阅。" << endl;
            return false;
        }
        
        // 执行借阅操作
        user->borrowedBook = bookName;
        user->hasBorrowed = true;
        
        // 不再设置图书的全局借阅状态，只减少库存
        book->stock--;
        
        // 保存数据
        saveUsers();
        saveBooks();
        
        cout << "图书借阅成功！" << endl;
        return true;
    }
    
    // 归还图书
    bool returnBook(string username) {
        User* user = findUser(username);
        
        if (user == nullptr) {
            cout << "错误：未找到用户！" << endl;
            return false;
        }
        
        // 检查用户是否有未归还的图书
        if (!user->hasBorrowed) {
            cout << "错误：您没有未归还的图书！" << endl;
            return false;
        }
        
        // 查找用户借阅的图书
        Book* book = findBook(user->borrowedBook);
        
        if (book == nullptr) {
            cout << "错误：未找到用户借阅的图书！" << endl;
            return false;
        }
        
        // 执行归还操作
        user->borrowedBook = "";
        user->hasBorrowed = false;
        
        // 不再设置图书的全局借阅状态，只增加库存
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
            cout << "1. 查询图书 - 根据书名模糊查找图书" << endl;
            cout << "2. 显示所有图书 - 列出系统中所有的图书" << endl;
            cout << "3. 借阅图书 - 借阅一本图书" << endl;
            cout << "4. 归还图书 - 归还已借阅的图书" << endl;
            cout << "5. 退出系统 - 关闭图书管理系统" << endl;
        }
        cout << string(50, '-') << endl;
        
        if (isAdmin) {
            mainChoice = readIntegerInput("请选择功能(1-6)：");
        } else {
            mainChoice = readIntegerInput("请选择功能(1-5)：");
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
                    string name;
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "提示：支持书名模糊匹配，例如输入\"三国\"将找到\"三国演义\"" << endl;
                    cout << "请输入要查询的图书名称：";
                    getline(cin, name);
                    manager.searchBook(name);
                    break;
                }
                case 2:
                    cout << "\n=== 所有图书信息 ===" << endl;
                    manager.showAllBooks();
                    break;
                case 3: {
                    string bookName;
                    cout << "\n=== 借阅图书 ===" << endl;
                    cout << "请输入要借阅的图书名称：";
                    getline(cin, bookName);
                    manager.borrowBook(username, bookName);
                    break;
                }
                case 4: {
                    cout << "\n=== 归还图书 ===" << endl;
                    manager.returnBook(username);
                    break;
                }
                case 5:
                    cout << "\n" << string(50, '-') << endl;
                    cout << "感谢使用图书管理系统！" << endl;
                    cout << "系统已退出。" << endl;
                    cout << string(50, '-') << endl;
                    return 0;
                default:
                    cout << "\n错误：无效的功能选择！请输入1-5之间的整数。" << endl;
            }
        }
    }
    
    return 0;
}