#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <limits>
#include <ctime>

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
    int borrowedCount; // 已借阅数量

    Book(string n, string a, int s) : name(n), author(a), stock(s), borrowedCount(0) {}
};

// 借阅记录结构体
struct BorrowRecord {
    string bookName; // 图书名称
    time_t borrowTime; // 借阅时间
    time_t returnTime; // 归还时间（0表示未归还）
    bool isReturned; // 是否已归还

    BorrowRecord(string name, time_t borrow) : bookName(name), borrowTime(borrow), returnTime(0), isReturned(false) {}
    BorrowRecord() : bookName(""), borrowTime(-1), returnTime(0), isReturned(true) {}
};

// 用户类
class User {
public:
    string username;
    string password;
    vector<BorrowRecord> borrowedBooks; // 借阅的图书记录，最多2本
    bool isAdmin; // 是否为管理员

    User(string u, string p, bool admin = false) : username(u), password(p), isAdmin(admin) {
        borrowedBooks.reserve(2); // 预留空间，最多借阅2本书
    }
};

// 图书管理系统类
class LibrarySystem {
private:
    vector<Book> books;
    vector<User> users;
    const string BOOKS_FILE = "books.json";
    const string USERS_FILE = "users.json";
    User* currentUser; // 当前登录用户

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
        ifstream file(BOOKS_FILE);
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
        // 跳过UTF-8 BOM
        if (content.size() >= 3 && 
            static_cast<unsigned char>(content[0]) == 0xEF && 
            static_cast<unsigned char>(content[1]) == 0xBB && 
            static_cast<unsigned char>(content[2]) == 0xBF) {
            pos += 3;
        }
        // 跳过开头的[
        if (pos < content.size() && content[pos] == '[') pos++;

        while (pos < content.size()) {
            // 查找{
            if (content[pos] == '{') pos++;
            else if (isspace(content[pos])) pos++;
            else break;

            string name, author;
            int stock = 0;

            // 解析name字段
            size_t namePos = content.find("\"name\":", pos);
            if (namePos == string::npos) break;
            pos = namePos + 7; // 跳过"name":
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            size_t start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            name = content.substr(start, pos - start);
            pos++;

            // 解析author字段
            size_t authorPos = content.find("\"author\":", pos);
            if (authorPos == string::npos) break;
            pos = authorPos + 9; // 跳过"author":
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            author = content.substr(start, pos - start);
            pos++;

            // 解析stock字段
            size_t stockPos = content.find("\"stock\":", pos);
            if (stockPos == string::npos) break;
            pos = stockPos + 8; // 跳过"stock":
            while (pos < content.size() && !isdigit(content[pos])) pos++;
            start = pos;
            while (pos < content.size() && isdigit(content[pos])) pos++;
            if (start < pos) {
                stock = stoi(content.substr(start, pos - start));
            }

            // 解析borrowedCount字段
            int borrowedCount = 0;
            size_t borrowedCountPos = content.find("\"borrowedCount\":", pos);
            if (borrowedCountPos != string::npos) {
                pos = borrowedCountPos + 16; // 跳过"borrowedCount":
                while (pos < content.size() && !isdigit(content[pos])) pos++;
                start = pos;
                while (pos < content.size() && isdigit(content[pos])) pos++;
                if (start < pos) {
                    borrowedCount = stoi(content.substr(start, pos - start));
                }
            }

            books.emplace_back(name, author, stock);
            books.back().borrowedCount = borrowedCount;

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
        ofstream file(BOOKS_FILE, ios::binary);
        if (!file.is_open()) {
            cout << "保存文件失败！" << endl;
            return;
        }
        // 写入UTF-8 BOM
        file << static_cast<char>(0xEF) << static_cast<char>(0xBB) << static_cast<char>(0xBF);

        file << "[\n";
        for (size_t i = 0; i < books.size(); ++i) {
            const auto& book = books[i];
            file << "  {" << endl;
            file << "    \"name\": \"" << book.name << "\"," << endl;
            file << "    \"author\": \"" << book.author << "\"," << endl;
            file << "    \"stock\": " << book.stock << "," << endl;
            file << "    \"borrowedCount\": " << book.borrowedCount << endl;
            file << "  }";
            if (i != books.size() - 1) {
                file << ",";
            }
            file << "\n";
        }
        file << "]" << endl;

        file.close();
    }

    // 从文件加载用户数据
    void loadUsers() {
        ifstream file(USERS_FILE);
        if (!file.is_open()) {
            // 如果文件不存在，创建默认用户
            createDefaultUsers();
            return;
        }

        string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        file.close();

        if (content.empty()) {
            createDefaultUsers();
            return;
        }

        // 解析JSON格式的数据
        size_t pos = 0;
        // 跳过UTF-8 BOM
        if (content.size() >= 3 && 
            static_cast<unsigned char>(content[0]) == 0xEF && 
            static_cast<unsigned char>(content[1]) == 0xBB && 
            static_cast<unsigned char>(content[2]) == 0xBF) {
            pos += 3;
        }
        // 跳过开头的[
        if (pos < content.size() && content[pos] == '[') pos++;

        while (pos < content.size()) {
            // 查找{
            if (content[pos] == '{') pos++;
            else if (isspace(content[pos])) pos++;
            else break;

            string username, password, borrowedBook;
            bool isAdmin = false;

            // 解析username字段
            size_t usernamePos = content.find("\"username\":", pos);
            if (usernamePos == string::npos) break;
            pos = usernamePos + 11; // 跳过"username":
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            size_t start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            username = content.substr(start, pos - start);
            pos++;

            // 解析password字段
            size_t passwordPos = content.find("\"password\":", pos);
            if (passwordPos == string::npos) break;
            pos = passwordPos + 11; // 跳过"password":
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            password = content.substr(start, pos - start);
            pos++;

            // 解析isAdmin字段
            size_t adminPos = content.find("\"isAdmin\":", pos);
            if (adminPos == string::npos) break;
            pos = adminPos + 10; // 跳过"isAdmin":
            while (pos < content.size() && (content[pos] != 't' && content[pos] != 'f')) pos++;
            if (pos < content.size()) {
                isAdmin = (content[pos] == 't');
            }

            // 解析borrowedBooks数组
            vector<BorrowRecord> borrowedBooks;
            size_t borrowedBooksPos = content.find("\"borrowedBooks\": [", pos);
            if (borrowedBooksPos != string::npos) {
                pos = borrowedBooksPos + 17; // 跳过"borrowedBooks": [
                
                // 查找borrowedBooks数组的结束
                size_t borrowedBooksEnd = content.find("]", pos);
                if (borrowedBooksEnd != string::npos) {
                    string borrowedBooksContent = content.substr(pos, borrowedBooksEnd - pos);
                    size_t recordPos = 0;
                    
                    // 解析每个借阅记录
                    while (recordPos < borrowedBooksContent.size()) {
                        size_t recordStart = borrowedBooksContent.find("{", recordPos);
                        if (recordStart == string::npos) break;
                        size_t recordEnd = borrowedBooksContent.find("}", recordStart);
                        if (recordEnd == string::npos) break;
                        
                        string recordContent = borrowedBooksContent.substr(recordStart, recordEnd - recordStart + 1);
                        BorrowRecord record;
                        
                        // 解析bookName
                        size_t bookNamePos = recordContent.find("\"bookName\":");
                        if (bookNamePos != string::npos) {
                            size_t q1 = recordContent.find('"', bookNamePos + 12);
                            size_t q2 = recordContent.find('"', q1 + 1);
                            if (q1 != string::npos && q2 != string::npos) {
                                record.bookName = recordContent.substr(q1 + 1, q2 - q1 - 1);
                            }
                        }
                        
                        // 解析borrowTime
                        size_t borrowTimePos = recordContent.find("\"borrowTime\":");
                        if (borrowTimePos != string::npos) {
                            size_t numStart = borrowTimePos + 13;
                            while (numStart < recordContent.size() && !isdigit(recordContent[numStart])) numStart++;
                            size_t numEnd = numStart;
                            while (numEnd < recordContent.size() && isdigit(recordContent[numEnd])) numEnd++;
                            if (numStart < numEnd) {
                                record.borrowTime = static_cast<time_t>(stoull(recordContent.substr(numStart, numEnd - numStart)));
                            }
                        }
                        
                        // 解析returnTime
                        size_t returnTimePos = recordContent.find("\"returnTime\":");
                        if (returnTimePos != string::npos) {
                            size_t numStart = returnTimePos + 13;
                            while (numStart < recordContent.size() && !isdigit(recordContent[numStart])) numStart++;
                            size_t numEnd = numStart;
                            while (numEnd < recordContent.size() && isdigit(recordContent[numEnd])) numEnd++;
                            if (numStart < numEnd) {
                                record.returnTime = static_cast<time_t>(stoull(recordContent.substr(numStart, numEnd - numStart)));
                            }
                        }
                        
                        // 解析isReturned
                        size_t isReturnedPos = recordContent.find("\"isReturned\":");
                        if (isReturnedPos != string::npos) {
                            size_t boolStart = isReturnedPos + 14;
                            while (boolStart < recordContent.size() && (recordContent[boolStart] == ' ' || recordContent[boolStart] == '\n')) boolStart++;
                            record.isReturned = (recordContent.substr(boolStart, 4) == "true");
                        }
                        
                        borrowedBooks.push_back(record);
                        recordPos = recordEnd + 1;
                    }
                    
                    pos = borrowedBooksEnd + 1;
                }
            }

            users.emplace_back(username, password, isAdmin);
            users.back().borrowedBooks = borrowedBooks;

            // 查找下一个}
            while (pos < content.size() && content[pos] != '}') pos++;
            if (pos < content.size()) pos++;

            // 查找逗号或]
            while (pos < content.size() && content[pos] != ',' && content[pos] != ']') pos++;
            if (pos < content.size() && content[pos] == ',') pos++;
        }
    }

    // 保存用户数据到文件
    void saveUsers() {
        ofstream file(USERS_FILE, ios::binary);
        if (!file.is_open()) {
            cout << "保存文件失败！" << endl;
            return;
        }
        // 写入UTF-8 BOM
        file << static_cast<char>(0xEF) << static_cast<char>(0xBB) << static_cast<char>(0xBF);

        file << "[\n";
        for (size_t i = 0; i < users.size(); ++i) {
            const auto& user = users[i];
            file << "  {" << endl;
            file << "    \"username\": \"" << user.username << "\"," << endl;
            file << "    \"password\": \"" << user.password << "\"," << endl;
            file << "    \"isAdmin\": " << (user.isAdmin ? "true" : "false") << "," << endl;
            file << "    \"borrowedBooks\": [" << endl;
            
            for (size_t j = 0; j < user.borrowedBooks.size(); ++j) {
                const auto& record = user.borrowedBooks[j];
                file << "      {" << endl;
                file << "        \"bookName\": \"" << record.bookName << "\"," << endl;
                file << "        \"borrowTime\": " << static_cast<long long>(record.borrowTime) << "," << endl;
                file << "        \"returnTime\": " << static_cast<long long>(record.returnTime) << "," << endl;
                file << "        \"isReturned\": " << (record.isReturned ? "true" : "false") << endl;
                file << "      }";
                if (j != user.borrowedBooks.size() - 1) {
                    file << ",";
                }
                file << "\n";
            }
            
            file << "    ]" << endl;
            file << "  }";
            if (i != users.size() - 1) {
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

    // 创建默认用户
    void createDefaultUsers() {
        // 管理员用户
        users.emplace_back("admin", "admin", true);
        // 默认测试用户
        users.emplace_back("user", "user", false);
        
        saveUsers();
    }

    // 检查用户名是否已存在
    bool usernameExists(const string& username) {
        for (const auto& user : users) {
            if (user.username == username) {
                return true;
            }
        }
        return false;
    }

public:
    LibrarySystem() : currentUser(nullptr) {
        loadBooks();
        loadUsers();
    }

    ~LibrarySystem() {
        saveBooks();
        saveUsers();
    }

    // 用户注册
    bool registerUser() {
        string username, password;
        cout << "请输入用户名: ";
        cin >> username;

        // 检查用户名是否唯一
        if (usernameExists(username)) {
            cout << "错误：用户名已存在！" << endl;
            return false;
        }

        cout << "请输入密码: ";
        cin >> password;

        users.emplace_back(username, password, false);
        saveUsers();
        cout << "注册成功！" << endl;
        return true;
    }

    // 用户登录
    bool login() {
        string username, password;
        cout << "请输入用户名: ";
        cin >> username;
        cout << "请输入密码: ";
        cin >> password;

        for (auto& user : users) {
            if (user.username == username && user.password == password) {
                currentUser = &user;
                cout << "\n登录成功！欢迎 " << username << " 使用图书管理系统。" << endl;

                // 检查是否有即将到期或已逾期的图书
                bool hasOverdue = false;
                time_t now = time(nullptr);
                const int BORROW_DAYS = 30;
                const int SECONDS_PER_DAY = 24 * 60 * 60;

                cout << "\n--- 借阅提醒 ---" << endl;
                for (const auto& record : user.borrowedBooks) {
                    if (!record.isReturned) {
                        double daysBorrowed = difftime(now, record.borrowTime) / SECONDS_PER_DAY;
                        int daysRemaining = BORROW_DAYS - static_cast<int>(daysBorrowed);

                        if (daysRemaining <= 0) {
                            cout << "⚠️ 图书《" << record.bookName << "》已逾期 " << -daysRemaining << " 天，请尽快归还！" << endl;
                            hasOverdue = true;
                        } else if (daysRemaining <= 30) {
                            cout << "⚠️ 图书《" << record.bookName << "》即将到期，还有 " << daysRemaining << " 天到期，请按时归还！" << endl;
                            hasOverdue = true;
                        }
                    }
                }

                if (!hasOverdue) {
                    cout << "您没有即将到期或已逾期的图书。" << endl;
                }

                return true;
            }
        }

        cout << "\n登录失败！用户名或密码错误。" << endl;
        return false;
    }

    // 用户登出
    void logout() {
        currentUser = nullptr;
        cout << "已登出系统。" << endl;
    }

    // 获取当前登录用户
    User* getCurrentUser() {
        return currentUser;
    }

    // 新增图书（管理员功能）
    void addBook() {
        if (!currentUser || !currentUser->isAdmin) {
            cout << "错误：只有管理员才能执行此操作！" << endl;
            return;
        }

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

    // 删除图书（管理员功能）
    void deleteBook() {
        if (!currentUser || !currentUser->isAdmin) {
            cout << "错误：只有管理员才能执行此操作！" << endl;
            return;
        }

        string name;
        cout << "请输入要删除的图书名称: ";
        cin.ignore();
        getline(cin, name);

        auto it = find_if(books.begin(), books.end(), [&name](const Book& book) {
            return book.name == name;
        });

        if (it != books.end()) {
            // 检查图书是否有库存
            if (it->stock > 0) {
                cout << "错误：该图书还有库存，无法删除！" << endl;
                return;
            }

            books.erase(it);
            saveBooks();
            cout << "图书删除成功！" << endl;
        } else {
            cout << "未找到该图书！" << endl;
        }
    }

    // 修改图书信息（管理员功能）
    void updateBook() {
        if (!currentUser || !currentUser->isAdmin) {
            cout << "错误：只有管理员才能执行此操作！" << endl;
            return;
        }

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
        if (!currentUser) {
            cout << "错误：请先登录！" << endl;
            return;
        }

        string keyword;
        cout << "请输入要查询的关键词（书名或作者）: ";
        cin.ignore();
        getline(cin, keyword);

        bool found = false;
        for (const auto& book : books) {
            // 模糊查询：书名或作者包含关键词
            if (book.name.find(keyword) != string::npos || book.author.find(keyword) != string::npos) {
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
        if (!currentUser) {
            cout << "错误：请先登录！" << endl;
            return;
        }

        if (books.empty()) {
            cout << "暂无图书信息！" << endl;
            return;
        }

        cout << "图书列表: " << endl;
        for (const auto& book : books) {
            cout << "名称: " << book.name << ", 作者: " << book.author << ", 库存: " << book.stock << endl;
        }
    }

    // 借阅图书
    void borrowBook() {
        if (!currentUser || currentUser->isAdmin) {
            cout << "错误：只有普通用户才能借阅图书！" << endl;
            return;
        }

        // 检查是否已经借阅了2本书
        int borrowedCount = 0;
        for (const auto& record : currentUser->borrowedBooks) {
            if (!record.isReturned) {
                borrowedCount++;
            }
        }

        if (borrowedCount >= 2) {
            cout << "错误：您最多只能借阅2本书，当前已借阅" << borrowedCount << "本，请先归还部分图书后再借阅！" << endl;
            return;
        }

        // 如果未归还的图书不到2本，推荐30天内借阅次数Top2的图书
        if (borrowedCount < 2) {
            cout << "\n📚 热门推荐：30天内最受欢迎的图书！" << endl;
            cout << "-----------------------------------" << endl;
            
            vector<pair<Book, int>> top2 = getTop2BorrowedBooks();
            
            if (top2.empty()) {
                cout << "   暂无热门图书推荐" << endl;
            } else {
                for (size_t i = 0; i < top2.size(); ++i) {
                    const auto& book = top2[i].first;
                    int count = top2[i].second;
                    cout << "  " << i + 1 << ". 《" << book.name << "》 - " << book.author << " (" << count << "人借阅)" << endl;
                    cout << "     🔥 大家都在看的好书，不容错过！" << endl;
                }
            }
            cout << "-----------------------------------" << endl;
        }

        string name;
        cout << "请输入要借阅的图书名称: ";
        cin.ignore();
        getline(cin, name);

        auto it = find_if(books.begin(), books.end(), [&name](const Book& book) {
            return book.name == name;
        });

        if (it != books.end()) {
            // 检查库存
            if (it->stock <= 0) {
                cout << "错误：该图书库存为0，无法借阅！" << endl;
                return;
            }

            // 执行借阅操作
            it->stock--;
            it->borrowedCount++;
            time_t now = time(nullptr);
            currentUser->borrowedBooks.emplace_back(it->name, now);
            
            saveBooks();
            saveUsers();
            cout << "借阅成功！您已借阅图书：" << it->name << endl;
            cout << "借阅期限为30天，请按时归还。" << endl;
        } else {
            cout << "未找到该图书！" << endl;
        }
    }

    // 归还图书
    void returnBook() {
        if (!currentUser || currentUser->isAdmin) {
            cout << "错误：只有普通用户才能归还图书！" << endl;
            return;
        }

        // 检查是否有未归还的图书
        bool hasBorrowed = false;
        for (const auto& record : currentUser->borrowedBooks) {
            if (!record.isReturned) {
                hasBorrowed = true;
                break;
            }
        }

        if (!hasBorrowed) {
            cout << "错误：您没有未归还的图书！" << endl;
            return;
        }

        // 显示当前未归还的图书
        cout << "您当前未归还的图书有：" << endl;
        for (size_t i = 0; i < currentUser->borrowedBooks.size(); ++i) {
            if (!currentUser->borrowedBooks[i].isReturned) {
                cout << i + 1 << ". " << currentUser->borrowedBooks[i].bookName << endl;
            }
        }

        int choice;
        cout << "请输入要归还的图书编号: ";
        while (!(cin >> choice) || choice < 1 || choice > static_cast<int>(currentUser->borrowedBooks.size())) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "错误：请输入有效的图书编号: ";
        }

        // 调整索引为0-based
        size_t index = choice - 1;
        if (currentUser->borrowedBooks[index].isReturned) {
            cout << "错误：该图书已经归还！" << endl;
            return;
        }

        string name = currentUser->borrowedBooks[index].bookName;
        auto it = find_if(books.begin(), books.end(), [&name](const Book& book) {
            return book.name == name;
        });

        if (it != books.end()) {
            // 执行归还操作
            it->stock++;
            it->borrowedCount--;
            time_t now = time(nullptr);
            currentUser->borrowedBooks[index].returnTime = now;
            currentUser->borrowedBooks[index].isReturned = true;
            
            saveBooks();
            saveUsers();
            cout << "归还成功！您已归还图书：" << it->name << endl;
        } else {
            cout << "错误：未找到您借阅的图书！" << endl;
        }
    }

    // 显示用户借阅信息
    void showUserInfo() {
        if (!currentUser) {
            cout << "错误：请先登录！" << endl;
            return;
        }

        cout << "用户信息: " << endl;
        cout << "用户名: " << currentUser->username << endl;
        cout << "身份: " << (currentUser->isAdmin ? "管理员" : "普通用户") << endl;

        // 显示借阅记录
        cout << "借阅记录: " << endl;
        if (currentUser->borrowedBooks.empty()) {
            cout << "  无借阅记录" << endl;
        } else {
            for (size_t i = 0; i < currentUser->borrowedBooks.size(); ++i) {
                const auto& record = currentUser->borrowedBooks[i];
                cout << i + 1 << ". 图书名称: " << record.bookName << endl;
                
                // 借阅日期
                tm borrowTm;
                localtime_s(&borrowTm, &record.borrowTime);
                cout << "   借阅日期: " << borrowTm.tm_year + 1900 << "-" 
                     << borrowTm.tm_mon + 1 << "-" << borrowTm.tm_mday << endl;
                
                // 归还日期
                if (record.isReturned) {
                    tm returnTm;
                    localtime_s(&returnTm, &record.returnTime);
                    cout << "   归还日期: " << returnTm.tm_year + 1900 << "-" 
                         << returnTm.tm_mon + 1 << "-" << returnTm.tm_mday << endl;
                    cout << "   当前状态: 已归还" << endl;
                } else {
                    cout << "   归还日期: 未归还" << endl;
                    cout << "   当前状态: 借阅中" << endl;
                }
            }
        }
    }

    // 获取30天内借阅次数Top2的图书
    vector<pair<Book, int>> getTop2BorrowedBooks() {
        // 创建一个临时结构来存储图书和30天内的借阅次数
        struct BookBorrowCount {
            Book book;
            int count;
        };

        vector<BookBorrowCount> bookCounts;
        time_t now = time(nullptr);
        const int SECONDS_PER_DAY = 24 * 60 * 60;
        const int DAYS_TO_CHECK = 30;
        time_t thirtyDaysAgo = now - (DAYS_TO_CHECK * SECONDS_PER_DAY);

        // 遍历所有图书，计算30天内的借阅次数
        for (const auto& book : books) {
            int count = 0;
            // 遍历所有用户的借阅记录
            for (const auto& user : users) {
                for (const auto& record : user.borrowedBooks) {
                    if (record.bookName == book.name && record.borrowTime >= thirtyDaysAgo) {
                        count++;
                    }
                }
            }
            if (count > 0) {
                bookCounts.push_back({book, count});
            }
        }

        // 按借阅次数降序排序
        sort(bookCounts.begin(), bookCounts.end(), [](const BookBorrowCount& a, const BookBorrowCount& b) {
            return a.count > b.count;
        });

        // 转换为pair格式并取前2名
        vector<pair<Book, int>> top2;
        for (size_t i = 0; i < bookCounts.size() && i < 2; ++i) {
            top2.emplace_back(bookCounts[i].book, bookCounts[i].count);
        }

        return top2;
    }

    // 显示借阅统计（管理员功能）
    void showBorrowStatistics() {
        if (!currentUser || !currentUser->isAdmin) {
            cout << "错误：只有管理员才能执行此操作！" << endl;
            return;
        }

        cout << "\n=========================================" << endl;
        cout << "          30天内图书借阅次数Top2          " << endl;
        cout << "=========================================" << endl;

        vector<pair<Book, int>> top2 = getTop2BorrowedBooks();

        if (top2.empty()) {
            cout << "   暂无借阅记录" << endl;
        } else {
            // 打印表格头
            cout << "  排名 | 图书名称 | 作者 | 借阅次数" << endl;
            cout << "  -----------------------------------" << endl;
            
            for (size_t i = 0; i < top2.size(); ++i) {
                const auto& book = top2[i].first;
                int count = top2[i].second;
                cout << "  " << i + 1 << "  |  " << book.name << " |  " << book.author << " |  " << count << endl;
            }
        }

        cout << "=========================================" << endl;
    }
};

int main() {
    initConsole();
    LibrarySystem system;

    while (true) {
        // 登录菜单
        int loginChoice;
        cout << "=========================================" << endl;
        cout << "          图书管理系统 v2.0              " << endl;
        cout << "=========================================" << endl;
        cout << "1. 管理员登录" << endl;
        cout << "2. 借阅人登录" << endl;
        cout << "3. 用户注册" << endl;
        cout << "0. 退出系统" << endl;
        cout << "=========================================" << endl;
        cout << "请输入操作选项 (0-3): ";
        
        // 验证用户输入是否为整数
        while (!(cin >> loginChoice) || loginChoice < 0 || loginChoice > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "错误：请输入有效的选项 (0-3): ";
        }

        switch (loginChoice) {
            case 1:
                // 管理员登录
                cout << "\n--- 管理员登录 ---" << endl;
                if (system.login()) {
                    // 检查是否为管理员
                    if (system.getCurrentUser()->isAdmin) {
                        // 登录成功，进入管理员菜单
                        bool loggedIn = true;
                        while (loggedIn) {
                            int choice;
                            cout << "\n=========================================" << endl;
                            cout << "                管理员菜单                " << endl;
                            cout << "=========================================" << endl;
                            cout << "1. 查询图书" << endl;
                            cout << "2. 显示所有图书" << endl;
                            cout << "3. 新增图书" << endl;
                            cout << "4. 删除图书" << endl;
                            cout << "5. 修改图书信息" << endl;
                            cout << "6. 查看用户信息" << endl;
                            cout << "7. 查询借阅信息" << endl;
                            cout << "8. 借阅统计" << endl;
                            cout << "0. 退出登录" << endl;
                            cout << "=========================================" << endl;
                            cout << "请输入操作选项: ";
                            
                            // 验证用户输入是否为整数
                            while (!(cin >> choice) || choice < 0 || choice > 8) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "错误：请输入有效的选项: ";
                            }

                            switch (choice) {
                                case 1:
                                    cout << "\n--- 查询图书 ---" << endl;
                                    system.searchBook();
                                    break;
                                case 2:
                                    cout << "\n--- 显示所有图书 ---" << endl;
                                    system.showAllBooks();
                                    break;
                                case 3:
                                    cout << "\n--- 新增图书 ---" << endl;
                                    system.addBook();
                                    break;
                                case 4:
                                    cout << "\n--- 删除图书 ---" << endl;
                                    system.deleteBook();
                                    break;
                                case 5:
                                    cout << "\n--- 修改图书信息 ---" << endl;
                                    system.updateBook();
                                    break;
                                case 6:
                                    cout << "\n--- 查看用户信息 ---" << endl;
                                    system.showUserInfo();
                                    break;
                                case 7:
                                    cout << "\n--- 查询借阅信息 ---" << endl;
                                    system.showUserInfo();
                                    break;
                                case 8:
                                    cout << "\n--- 借阅统计 ---" << endl;
                                    system.showBorrowStatistics();
                                    break;
                                case 0:
                                    system.logout();
                                    cout << "\n退出登录..." << endl;
                                    loggedIn = false; // 退出登录，返回登录菜单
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
                        }
                    } else {
                        // 普通用户尝试管理员登录
                        system.logout();
                        cout << "\n错误：您不是管理员，无法登录管理员界面！" << endl;
                    }
                }
                break;
            case 2:
                // 借阅人登录
                cout << "\n--- 借阅人登录 ---" << endl;
                if (system.login()) {
                    // 检查是否为普通用户
                    if (!system.getCurrentUser()->isAdmin) {
                        // 登录成功，进入借阅人菜单
                        bool loggedIn = true;
                        while (loggedIn) {
                            int choice;
                            cout << "\n=========================================" << endl;
                            cout << "                借阅人菜单                " << endl;
                            cout << "=========================================" << endl;
                            cout << "1. 查询图书" << endl;
                            cout << "2. 显示所有图书" << endl;
                            cout << "3. 借阅图书" << endl;
                            cout << "4. 归还图书" << endl;
                            cout << "5. 查看用户信息" << endl;
                            cout << "6. 查询借阅信息" << endl;
                            cout << "0. 退出登录" << endl;
                            cout << "=========================================" << endl;
                            cout << "请输入操作选项: ";
                            
                            // 验证用户输入是否为整数
                            while (!(cin >> choice) || choice < 0 || choice > 6) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "错误：请输入有效的选项: ";
                            }

                            switch (choice) {
                                case 1:
                                    cout << "\n--- 查询图书 ---" << endl;
                                    system.searchBook();
                                    break;
                                case 2:
                                    cout << "\n--- 显示所有图书 ---" << endl;
                                    system.showAllBooks();
                                    break;
                                case 3:
                                    cout << "\n--- 借阅图书 ---" << endl;
                                    system.borrowBook();
                                    break;
                                case 4:
                                    cout << "\n--- 归还图书 ---" << endl;
                                    system.returnBook();
                                    break;
                                case 5:
                                    cout << "\n--- 查看用户信息 ---" << endl;
                                    system.showUserInfo();
                                    break;
                                case 6:
                                    cout << "\n--- 查询借阅信息 ---" << endl;
                                    system.showUserInfo();
                                    break;
                                case 0:
                                    system.logout();
                                    cout << "\n退出登录..." << endl;
                                    loggedIn = false; // 退出登录，返回登录菜单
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
                        }
                    } else {
                        // 管理员尝试借阅人登录
                        system.logout();
                        cout << "\n错误：您是管理员，请使用管理员登录！" << endl;
                    }
                }
                break;
            case 3:
                system.registerUser();
                break;
            case 0:
                cout << "\n退出系统..." << endl;
                cout << "感谢使用图书管理系统！" << endl;
                return 0;
            default:
                cout << "\n错误：无效选项，请重新输入！" << endl;
        }
        
        // 等待用户按任意键继续
        cout << "\n按任意键继续..." << endl;
        cin.ignore();
        cin.get();
    }

    return 0;
}