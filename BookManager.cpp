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
    const string DATA_FILE = "books.json";
    
    void loadBooks() {
        ifstream file(DATA_FILE);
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
                cout << "警告：数据文件格式错误，将重新创建。" << endl;
                createDefaultBooks();
            }
            file.close();
        } else {
            // 如果文件不存在，创建默认图书
            createDefaultBooks();
        }
    }
    
    void saveBooks() {
        ofstream file(DATA_FILE);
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
    
public:
    BookManager() {
        loadBooks();
    }
    
    bool login(string username, string password) {
        return username == "admin" && password == "admin";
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
    
    // 管理员登录
    cout << "\n=== 图书管理系统 ===" << endl;
    cout << "欢迎使用图书管理系统！请先登录。" << endl;
    
    while (true) {
        cout << "\n请输入管理员用户名：";
        cin >> username;
        cout << "请输入管理员密码：";
        cin >> password;
        
        if (manager.login(username, password)) {
            cout << "\n登录成功！" << endl;
            break;
        } else {
            cout << "\n登录失败：用户名或密码错误！请重新尝试。" << endl;
        }
    }
    
    // 主菜单
    int choice;
    while (true) {
        cout << "\n" << string(50, '-') << endl;
        cout << "=== 功能菜单 ===" << endl;
        cout << "1. 新增图书 - 添加一本新的图书到系统" << endl;
        cout << "2. 删除图书 - 从系统中删除指定的图书" << endl;
        cout << "3. 修改图书信息 - 更新图书的作者或库存信息" << endl;
        cout << "4. 查询图书 - 根据书名模糊查找图书" << endl;
        cout << "5. 显示所有图书 - 列出系统中所有的图书" << endl;
        cout << "6. 退出系统 - 关闭图书管理系统" << endl;
        cout << string(50, '-') << endl;
        
        choice = readIntegerInput("请选择功能(1-6)：");
        
        cin.ignore(); // 忽略换行符
        
        switch (choice) {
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
    }
    
    return 0;
}