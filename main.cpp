#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <limits>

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
    const string DATA_FILE = "books.json";

    // 验证用户输入是否为整数
    bool validateIntegerInput(int& input) {
        if (cin.fail()) {
            cin.clear(); // 清除错误状态
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略错误输入
            return false;
        }
        return true;
    }

    // 从文件加载图书数据
    void loadBooks() {
        ifstream file(DATA_FILE);
        if (!file.is_open()) {
            // 如果文件不存在，创建默认图书
            createDefaultBooks();
            return;
        }

        string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        file.close();

        if (content.empty()) {
            createDefaultBooks();
            return;
        }

        // 解析JSON格式的数据
        size_t pos = 0;
        // 跳过开头的[
        if (content[pos] == '[') pos++;

        while (pos < content.size()) {
            // 查找{
            if (content[pos] == '{') pos++;
            else if (isspace(content[pos])) pos++;
            else break;

            string name, author;
            int stock = 0;

            // 解析name字段
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            size_t start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            name = content.substr(start, pos - start);
            pos++;

            // 解析author字段
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            author = content.substr(start, pos - start);
            pos++;

            // 解析stock字段
            while (pos < content.size() && !isdigit(content[pos])) pos++;
            start = pos;
            while (pos < content.size() && isdigit(content[pos])) pos++;
            if (start < pos) {
                stock = stoi(content.substr(start, pos - start));
            }

            books.emplace_back(name, author, stock);

            // 查找下一个}
            while (pos < content.size() && content[pos] != '}') pos++;
            if (pos < content.size()) pos++;

            // 查找逗号或]
            while (pos < content.size() && content[pos] != ',' && content[pos] != ']') pos++;
            if (pos < content.size() && content[pos] == ',') pos++;
        }
    }

    // 保存图书数据到文件
    void saveBooks() {
        ofstream file(DATA_FILE);
        if (!file.is_open()) {
            cout << "保存文件失败！" << endl;
            return;
        }

        file << "[\n";
        for (size_t i = 0; i < books.size(); ++i) {
            const auto& book = books[i];
            file << "  {" << endl;
            file << "    \"name\": \"" << book.name << "\"," << endl;
            file << "    \"author\": \"" << book.author << "\"," << endl;
            file << "    \"stock\": " << book.stock << endl;
            file << "  }";
            if (i != books.size() - 1) {
                file << ",";
            }
            file << "\n";
        }
        file << "]" << endl;

        file.close();
    }

    // 创建默认中英文图书
    void createDefaultBooks() {
        // 中文经典书籍
        books.emplace_back("西游记", "吴承恩", 10);
        books.emplace_back("红楼梦", "曹雪芹", 8);
        books.emplace_back("三国演义", "罗贯中", 15);
        books.emplace_back("水浒传", "施耐庵", 12);
        books.emplace_back("儒林外史", "吴敬梓", 5);
        books.emplace_back("聊斋志异", "蒲松龄", 7);
        books.emplace_back("论语", "孔子及其弟子", 20);
        books.emplace_back("道德经", "老子", 18);
        books.emplace_back("唐诗三百首", "蘅塘退士", 12);
        books.emplace_back("宋词选", "胡云翼", 10);
        
        // 英文经典书籍
        books.emplace_back("Pride and Prejudice", "Jane Austen", 15);
        books.emplace_back("To Kill a Mockingbird", "Harper Lee", 12);
        books.emplace_back("1984", "George Orwell", 18);
        books.emplace_back("The Great Gatsby", "F. Scott Fitzgerald", 10);
        books.emplace_back("The Catcher in the Rye", "J.D. Salinger", 14);
        books.emplace_back("Harry Potter and the Philosopher's Stone", "J.K. Rowling", 25);
        books.emplace_back("The Lord of the Rings", "J.R.R. Tolkien", 18);
        books.emplace_back("The Hobbit", "J.R.R. Tolkien", 15);
        books.emplace_back("Wuthering Heights", "Emily Brontë", 12);
        books.emplace_back("Jane Eyre", "Charlotte Brontë", 14);
        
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

        // 检查书名是否唯一
        auto it = find_if(books.begin(), books.end(), [&name](const Book& book) {
            return book.name == name;
        });

        if (it != books.end()) {
            cout << "错误：已存在同名图书！" << endl;
            return;
        }

        cout << "请输入作者: ";
        getline(cin, author);
        cout << "请输入库存数量: ";
        while (!(cin >> stock) || !validateIntegerInput(stock) || stock < 0) {
            cout << "错误：库存数量必须为非负整数，请重新输入: ";
        }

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
                // 检查新书名是否唯一（排除当前图书）
                auto nameIt = find_if(books.begin(), books.end(), [&newName, &it](const Book& book) {
                    return book.name == newName && &book != &(*it);
                });

                if (nameIt != books.end()) {
                    cout << "错误：已存在同名图书！" << endl;
                    return;
                }

                it->name = newName;
            }

            cout << "请输入新的作者(回车跳过): ";
            getline(cin, newAuthor);
            if (!newAuthor.empty()) {
                it->author = newAuthor;
            }

            cout << "请输入新的库存数量(-1跳过): ";
            while (!(cin >> newStock) || !validateIntegerInput(newStock) || (newStock != -1 && newStock < 0)) {
                cout << "错误：库存数量必须为非负整数(-1表示跳过)，请重新输入: ";
            }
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
    cout << "=========================================" << endl;
    cout << "          图书管理系统 v1.0              " << endl;
    cout << "=========================================" << endl;
    
    if (!system.adminLogin()) {
        cout << "\n登录失败！用户名或密码错误。" << endl;
        return 0;
    }
    cout << "\n登录成功！欢迎使用图书管理系统。" << endl;

    // 主菜单
    int choice;
    do {
        cout << "\n=========================================" << endl;
        cout << "                主菜单                   " << endl;
        cout << "=========================================" << endl;
        cout << "1. 新增图书" << endl;
        cout << "2. 删除图书" << endl;
        cout << "3. 修改图书信息" << endl;
        cout << "4. 查询图书" << endl;
        cout << "5. 显示所有图书" << endl;
        cout << "0. 退出系统" << endl;
        cout << "=========================================" << endl;
        cout << "请输入操作选项 (0-5): ";
        
        // 验证用户输入是否为整数
        while (!(cin >> choice) || choice < 0 || choice > 5) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "错误：请输入有效的选项 (0-5): ";
        }

        switch (choice) {
            case 1:
                cout << "\n--- 新增图书 ---" << endl;
                system.addBook();
                break;
            case 2:
                cout << "\n--- 删除图书 ---" << endl;
                system.deleteBook();
                break;
            case 3:
                cout << "\n--- 修改图书信息 ---" << endl;
                system.updateBook();
                break;
            case 4:
                cout << "\n--- 查询图书 ---" << endl;
                system.searchBook();
                break;
            case 5:
                cout << "\n--- 显示所有图书 ---" << endl;
                system.showAllBooks();
                break;
            case 0:
                cout << "\n退出系统..." << endl;
                cout << "感谢使用图书管理系统！" << endl;
                break;
            default:
                cout << "\n错误：无效选项，请重新输入！" << endl;
        }
        
        // 如果不是退出操作，等待用户按任意键继续
        if (choice != 0) {
            cout << "\n按任意键继续..." << endl;
            cin.ignore();
            cin.get();
        }
    } while (choice != 0);

    return 0;
}
