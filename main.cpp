#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>

// Windows中文编码支持
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// 初始化Windows控制台编码
void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// 图书类
class Book {
public:
    string name;
    string author;
    int stock;

    Book(string n, string a, int s) : name(n), author(a), stock(s) {}
};

// 图书管理系统类
class LibrarySystem {
private:
    vector<Book> books;
    const string DATA_FILE = "books.dat";

    // 从文件加载图书数据
    void loadBooks() {
        ifstream file(DATA_FILE, ios::binary);
        if (!file.is_open()) {
            // 如果文件不存在，创建默认图书
            createDefaultBooks();
            return;
        }

        int count;
        file.read((char*)&count, sizeof(count));

        for (int i = 0; i < count; ++i) {
            int nameLen, authorLen;
            file.read((char*)&nameLen, sizeof(nameLen));
            char* name = new char[nameLen + 1];
            file.read(name, nameLen);
            name[nameLen] = '\0';

            file.read((char*)&authorLen, sizeof(authorLen));
            char* author = new char[authorLen + 1];
            file.read(author, authorLen);
            author[authorLen] = '\0';

            int stock;
            file.read((char*)&stock, sizeof(stock));

            books.emplace_back(name, author, stock);

            delete[] name;
            delete[] author;
        }

        file.close();
    }

    // 保存图书数据到文件
    void saveBooks() {
        ofstream file(DATA_FILE, ios::binary);
        if (!file.is_open()) {
            cout << "保存文件失败！" << endl;
            return;
        }

        int count = books.size();
        file.write((char*)&count, sizeof(count));

        for (const auto& book : books) {
            int nameLen = book.name.length();
            file.write((char*)&nameLen, sizeof(nameLen));
            file.write(book.name.c_str(), nameLen);

            int authorLen = book.author.length();
            file.write((char*)&authorLen, sizeof(authorLen));
            file.write(book.author.c_str(), authorLen);

            file.write((char*)&book.stock, sizeof(book.stock));
        }

        file.close();
    }

    // 创建默认中文图书
    void createDefaultBooks() {
        books.emplace_back("西游记", "吴承恩", 10);
        books.emplace_back("红楼梦", "曹雪芹", 8);
        books.emplace_back("三国演义", "罗贯中", 15);
        books.emplace_back("水浒传", "施耐庵", 12);
        books.emplace_back("儒林外史", "吴敬梓", 5);
        books.emplace_back("聊斋志异", "蒲松龄", 7);
        saveBooks();
    }

public:
    LibrarySystem() {
        loadBooks();
    }

    ~LibrarySystem() {
        saveBooks();
    }

    // 管理员登录
    bool adminLogin() {
        string username, password;
        cout << "请输入管理员用户名: ";
        cin >> username;
        cout << "请输入管理员密码: ";
        cin >> password;

        return username == "admin" && password == "admin";
    }

    // 新增图书
    void addBook() {
        string name, author;
        int stock;

        cout << "请输入图书名称: ";
        cin.ignore();
        getline(cin, name);
        cout << "请输入作者: ";
        getline(cin, author);
        cout << "请输入库存数量: ";
        cin >> stock;

        books.emplace_back(name, author, stock);
        saveBooks();
        cout << "图书添加成功！" << endl;
    }

    // 删除图书
    void deleteBook() {
        string name;
        cout << "请输入要删除的图书名称: ";
        cin.ignore();
        getline(cin, name);

        auto it = find_if(books.begin(), books.end(), [&name](const Book& book) {
            return book.name == name;
        });

        if (it != books.end()) {
            books.erase(it);
            saveBooks();
            cout << "图书删除成功！" << endl;
        } else {
            cout << "未找到该图书！" << endl;
        }
    }

    // 修改图书信息
    void updateBook() {
        string name;
        cout << "请输入要修改的图书名称: ";
        cin.ignore();
        getline(cin, name);

        auto it = find_if(books.begin(), books.end(), [&name](const Book& book) {
            return book.name == name;
        });

        if (it != books.end()) {
            string newName, newAuthor;
            int newStock;

            cout << "当前图书信息: ";
            cout << "名称: " << it->name << ", 作者: " << it->author << ", 库存: " << it->stock << endl;

            cout << "请输入新的图书名称(回车跳过): ";
            getline(cin, newName);
            if (!newName.empty()) {
                it->name = newName;
            }

            cout << "请输入新的作者(回车跳过): ";
            getline(cin, newAuthor);
            if (!newAuthor.empty()) {
                it->author = newAuthor;
            }

            cout << "请输入新的库存数量(-1跳过): ";
            cin >> newStock;
            if (newStock != -1) {
                it->stock = newStock;
            }

            saveBooks();
            cout << "图书信息修改成功！" << endl;
        } else {
            cout << "未找到该图书！" << endl;
        }
    }

    // 查询图书
    void searchBook() {
        string name;
        cout << "请输入要查询的图书名称: ";
        cin.ignore();
        getline(cin, name);

        bool found = false;
        for (const auto& book : books) {
            if (book.name.find(name) != string::npos) {
                cout << "找到图书: 名称: " << book.name << ", 作者: " << book.author << ", 库存: " << book.stock << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "未找到相关图书！" << endl;
        }
    }

    // 显示所有图书
    void showAllBooks() {
        if (books.empty()) {
            cout << "暂无图书信息！" << endl;
            return;
        }

        cout << "图书列表: " << endl;
        for (const auto& book : books) {
            cout << "名称: " << book.name << ", 作者: " << book.author << ", 库存: " << book.stock << endl;
        }
    }
};

int main() {
    initConsole();
    LibrarySystem system;

    // 管理员登录
    cout << "=== 图书管理系统 ===" << endl;
    if (!system.adminLogin()) {
        cout << "登录失败！用户名或密码错误。" << endl;
        return 0;
    }
    cout << "登录成功！欢迎使用图书管理系统。" << endl;

    // 主菜单
    int choice;
    do {
        cout << "\n=== 主菜单 ===" << endl;
        cout << "1. 新增图书" << endl;
        cout << "2. 删除图书" << endl;
        cout << "3. 修改图书信息" << endl;
        cout << "4. 查询图书" << endl;
        cout << "5. 显示所有图书" << endl;
        cout << "0. 退出系统" << endl;
        cout << "请输入操作选项: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.addBook();
                break;
            case 2:
                system.deleteBook();
                break;
            case 3:
                system.updateBook();
                break;
            case 4:
                system.searchBook();
                break;
            case 5:
                system.showAllBooks();
                break;
            case 0:
                cout << "退出系统..." << endl;
                break;
            default:
                cout << "无效选项，请重新输入！" << endl;
        }
    } while (choice != 0);

    return 0;
}
