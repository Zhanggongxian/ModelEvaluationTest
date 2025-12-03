#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct Book {
    string name;
    string author;
    int stock;
};

class BookManager {
private:
    vector<Book> books;
    const string DATA_FILE = "books.txt";
    
    void loadBooks() {
        ifstream file(DATA_FILE);
        if (file.is_open()) {
            Book book;
            while (getline(file, book.name) && 
                   getline(file, book.author) && 
                   file >> book.stock) {
                file.ignore(); // 忽略换行符
                books.push_back(book);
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
            for (const Book& book : books) {
                file << book.name << endl;
                file << book.author << endl;
                file << book.stock << endl;
            }
            file.close();
        }
    }
    
    void createDefaultBooks() {
        vector<Book> defaultBooks = {
            {"红楼梦", "曹雪芹", 10},
            {"三国演义", "罗贯中", 15},
            {"水浒传", "施耐庵", 12},
            {"西游记", "吴承恩", 8},
            {"论语", "孔子弟子及再传弟子", 20}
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
        for (const Book& book : books) {
            if (book.name == name) {
                cout << "\n=== 图书信息 ===" << endl;
                cout << "书名：" << book.name << endl;
                cout << "作者：" << book.author << endl;
                cout << "库存：" << book.stock << endl;
                return;
            }
        }
        cout << "错误：未找到图书\"" << name << "\"！" << endl;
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
    cout << "=== 图书管理系统 ===" << endl;
    cout << "请输入管理员用户名：";
    cin >> username;
    cout << "请输入管理员密码：";
    cin >> password;
    
    if (!manager.login(username, password)) {
        cout << "登录失败：用户名或密码错误！" << endl;
        return 0;
    }
    
    cout << "登录成功！" << endl;
    
    // 主菜单
    int choice;
    while (true) {
        cout << "\n=== 功能菜单 ===" << endl;
        cout << "1. 新增图书" << endl;
        cout << "2. 删除图书" << endl;
        cout << "3. 修改图书信息" << endl;
        cout << "4. 查询图书" << endl;
        cout << "5. 显示所有图书" << endl;
        cout << "6. 退出系统" << endl;
        cout << "请选择功能(1-6)：";
        cin >> choice;
        
        cin.ignore(); // 忽略换行符
        
        switch (choice) {
            case 1: {
                string name, author;
                int stock;
                cout << "请输入图书名称：";
                getline(cin, name);
                cout << "请输入作者名称：";
                getline(cin, author);
                cout << "请输入库存数量：";
                cin >> stock;
                manager.addBook(name, author, stock);
                break;
            }
            case 2: {
                string name;
                cout << "请输入要删除的图书名称：";
                getline(cin, name);
                manager.deleteBook(name);
                break;
            }
            case 3: {
                string name, newAuthor;
                int newStock;
                cout << "请输入要修改的图书名称：";
                getline(cin, name);
                cout << "请输入新的作者名称：";
                getline(cin, newAuthor);
                cout << "请输入新的库存数量：";
                cin >> newStock;
                manager.updateBook(name, newAuthor, newStock);
                break;
            }
            case 4: {
                string name;
                cout << "请输入要查询的图书名称：";
                getline(cin, name);
                manager.searchBook(name);
                break;
            }
            case 5:
                manager.showAllBooks();
                break;
            case 6:
                cout << "退出系统！" << endl;
                return 0;
            default:
                cout << "错误：无效的功能选择！" << endl;
        }
    }
    
    return 0;
}