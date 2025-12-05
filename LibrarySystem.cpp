#include "LibrarySystem.h"
#include <iostream>
#include <cctype>
#include <sstream>

using namespace std;

// 验证用户输入是否为整数
bool LibrarySystem::validateIntegerInput(int& input) {
    if (cin.fail()) {
        cin.clear(); // 清除错误状态
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略错误输入
        return false;
    }
    return true;
}

// 验证ISBN格式是否正确（6位纯数字）
bool LibrarySystem::validateISBNFormat(const std::string& isbn) {
    if (isbn.length() != 6) {
        return false;
    }
    for (char c : isbn) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

// 检查ISBN是否已存在
bool LibrarySystem::isISBNExists(const std::string& isbn) {
    for (const auto& book : books) {
        if (book.isbn == isbn) {
            return true;
        }
    }
    return false;
}

// 从文件加载图书数据
void LibrarySystem::loadBooks() {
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

        // 解析ISBN字段
        string isbn = "";
        size_t isbnPos = content.find("\"isbn\":", pos);
        if (isbnPos != string::npos) {
            pos = isbnPos + 7; // 跳过"isbn":
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            isbn = content.substr(start, pos - start);
            pos++;
        }

        // 解析category字段
        string category = "";
        size_t categoryPos = content.find("\"category\":", pos);
        if (categoryPos != string::npos) {
            pos = categoryPos + 11; // 跳过"category":
            while (pos < content.size() && content[pos] != '"') pos++;
            if (pos < content.size()) pos++;
            start = pos;
            while (pos < content.size() && content[pos] != '"') pos++;
            category = content.substr(start, pos - start);
            pos++;
        }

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

        // 解析alertThreshold字段
        int alertThreshold = 5; // 默认值为5
        size_t alertThresholdPos = content.find("\"alertThreshold\":", pos);
        if (alertThresholdPos != string::npos) {
            pos = alertThresholdPos + 18; // 跳过"alertThreshold":
            while (pos < content.size() && !isdigit(content[pos])) pos++;
            start = pos;
            while (pos < content.size() && isdigit(content[pos])) pos++;
            if (start < pos) {
                alertThreshold = stoi(content.substr(start, pos - start));
            }
        }

        books.emplace_back(name, author, isbn, stock, category);
        books.back().borrowedCount = borrowedCount;
        books.back().alertThreshold = alertThreshold;

        // 查找下一个}
        while (pos < content.size() && content[pos] != '}') pos++;
        if (pos < content.size()) pos++;

        // 查找逗号或]
        while (pos < content.size() && content[pos] != ',' && content[pos] != ']') pos++;
        if (pos < content.size() && content[pos] == ',') pos++;
    }
}

// 保存图书数据到文件
void LibrarySystem::saveBooks() {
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
        file << "    \"isbn\": \"" << book.isbn << "\"," << endl;
        file << "    \"category\": \"" << book.category << "\"," << endl;
        file << "    \"stock\": " << book.stock << "," << endl;
        file << "    \"borrowedCount\": " << book.borrowedCount << "," << endl;
        file << "    \"alertThreshold\": " << book.alertThreshold << endl;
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
void LibrarySystem::loadUsers() {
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
void LibrarySystem::saveUsers() {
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
void LibrarySystem::createDefaultBooks() {
    // 中文经典书籍
    books.emplace_back("西游记", "吴承恩", "100001", 10, "古典文学");
    books.emplace_back("红楼梦", "曹雪芹", "100002", 8, "古典文学");
    books.emplace_back("三国演义", "罗贯中", "100003", 15, "历史小说");
    books.emplace_back("水浒传", "施耐庵", "100004", 12, "历史小说");
    books.emplace_back("儒林外史", "吴敬梓", "100005", 5, "讽刺小说");
    books.emplace_back("聊斋志异", "蒲松龄", "100006", 7, "志怪小说");
    books.emplace_back("论语", "孔子及其弟子", "100007", 20, "哲学");
    books.emplace_back("道德经", "老子", "100008", 18, "哲学");
    books.emplace_back("唐诗三百首", "蘅塘退士", "100009", 12, "诗歌");
    books.emplace_back("宋词选", "胡云翼", "100010", 10, "诗歌");
    
    // 英文经典书籍
    books.emplace_back("Pride and Prejudice", "Jane Austen", "200001", 15, "爱情小说");
    books.emplace_back("To Kill a Mockingbird", "Harper Lee", "200002", 12, "社会小说");
    books.emplace_back("1984", "George Orwell", "200003", 18, "科幻小说");
    books.emplace_back("The Great Gatsby", "F. Scott Fitzgerald", "200004", 10, "美国文学");
    books.emplace_back("The Catcher in the Rye", "J.D. Salinger", "200005", 14, "成长小说");
    books.emplace_back("Harry Potter and the Philosopher's Stone", "J.K. Rowling", "200006", 25, "奇幻小说");
    books.emplace_back("The Lord of the Rings", "J.R.R. Tolkien", "200007", 18, "奇幻小说");
    books.emplace_back("The Hobbit", "J.R.R. Tolkien", "200008", 15, "奇幻小说");
    books.emplace_back("Wuthering Heights", "Emily Brontë", "200009", 12, "哥特小说");
    books.emplace_back("Jane Eyre", "Charlotte Brontë", "200010", 14, "爱情小说");
    
    saveBooks();
}

// 创建默认用户
void LibrarySystem::createDefaultUsers() {
    // 管理员用户
    users.emplace_back("admin", "admin", true);
    // 默认测试用户
    users.emplace_back("user", "user", false);
    
    saveUsers();
}

// 检查用户名是否已存在
bool LibrarySystem::usernameExists(const string& username) {
    for (const auto& user : users) {
        if (user.username == username) {
            return true;
        }
    }
    return false;
}

LibrarySystem::LibrarySystem() : currentUser(nullptr), defaultBorrowDays(30) {
    loadConfig();
    loadCategories();
    loadBooks();
    loadUsers();
}

LibrarySystem::~LibrarySystem() {
    saveBooks();
    saveUsers();
}

// 用户注册
bool LibrarySystem::registerUser() {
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
bool LibrarySystem::login() {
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
            const int SECONDS_PER_DAY = 24 * 60 * 60;

            cout << "\n--- 借阅提醒 ---" << endl;
            for (const auto& record : user.borrowedBooks) {
                if (!record.isReturned) {
                    double daysBorrowed = difftime(now, record.borrowTime) / SECONDS_PER_DAY;
                    int daysRemaining = getDefaultBorrowDays() - static_cast<int>(daysBorrowed);

                    if (daysRemaining <= 0) {
                        cout << "⚠️ 图书《" << record.bookName << "》已逾期 " << -daysRemaining << " 天，请尽快归还！" << endl;
                        hasOverdue = true;
                    } else if (daysRemaining <= getDefaultBorrowDays()) {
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
void LibrarySystem::logout() {
    currentUser = nullptr;
    cout << "已登出系统。" << endl;
}

// 获取当前登录用户
User* LibrarySystem::getCurrentUser() {
    return currentUser;
}

// 新增图书（管理员功能）
void LibrarySystem::addBook() {
    if (!currentUser || !currentUser->isAdmin) {
        cout << "错误：只有管理员才能执行此操作！" << endl;
        return;
    }

    string name, author, isbn, category;
    int stock;

    cout << "请输入图书名称: ";
    cin.ignore();
    getline(cin, name);

    cout << "请输入作者: ";
    getline(cin, author);

    // 输入并验证ISBN
    while (true) {
        cout << "请输入ISBN编号（6位纯数字）: ";
        cin >> isbn;
        if (!validateISBNFormat(isbn)) {
            cout << "错误：ISBN必须是6位纯数字，请重新输入！" << endl;
        } else if (isISBNExists(isbn)) {
            cout << "错误：该ISBN已存在，请重新输入！" << endl;
        } else {
            break;
        }
    }

    // 输入分类
    while (true) {
        cout << "\n当前分类列表：" << endl;
        showCategories();
        cout << "\n请选择分类（输入分类名称或编号）: ";
        getline(cin, category);
        
        // 验证分类不能为空
        if (category.empty()) {
            cout << "错误：分类不能为空，请重新输入！" << endl;
            continue;
        }
        
        // 检查是否是数字（编号选择）
        if (all_of(category.begin(), category.end(), ::isdigit)) {
            int choice = stoi(category);
            if (choice >= 1 && choice <= static_cast<int>(categories.size())) {
                category = categories[choice - 1];
                break;
            } else {
                cout << "错误：无效的分类编号，请重新输入！" << endl;
                continue;
            }
        }
        
        // 检查分类是否存在
        if (categoryExists(category)) {
            break;
        } else {
            cout << "错误：该分类不存在，请重新输入！" << endl;
        }
    }

    cout << "请输入库存数量: ";
    while (!(cin >> stock) || !validateIntegerInput(stock) || stock < 0) {
        cout << "错误：库存数量必须为非负整数，请重新输入: ";
    }

    books.emplace_back(name, author, isbn, stock, category);
    saveBooks();
    cout << "图书添加成功！" << endl;
}

// 删除图书（管理员功能）
void LibrarySystem::deleteBook() {
    if (!currentUser || !currentUser->isAdmin) {
        cout << "错误：只有管理员才能执行此操作！" << endl;
        return;
    }

    string isbn;
    cout << "请输入要删除的图书ISBN编号（6位纯数字）: ";
    cin.ignore();
    getline(cin, isbn);

    if (!validateISBNFormat(isbn)) {
        cout << "错误：ISBN必须是6位纯数字！" << endl;
        return;
    }

    auto it = find_if(books.begin(), books.end(), [&isbn](const Book& book) {
        return book.isbn == isbn;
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
void LibrarySystem::updateBook() {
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
        string newName, newAuthor, newISBN, newCategory;
        int newStock;

        cout << "当前图书信息: ";
        cout << "名称: " << it->name << ", 作者: " << it->author << ", ISBN: " << it->isbn << ", 分类: " << it->category << ", 库存: " << it->stock << endl;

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

        // 输入并验证新的ISBN
        cout << "请输入新的ISBN编号（6位纯数字，回车跳过）: ";
        getline(cin, newISBN);
        if (!newISBN.empty()) {
            if (!validateISBNFormat(newISBN)) {
                cout << "错误：ISBN必须是6位纯数字，修改失败！" << endl;
                return;
            }
            // 检查新ISBN是否已存在（排除当前图书）
            auto isbnIt = find_if(books.begin(), books.end(), [&newISBN, &it](const Book& book) {
                return book.isbn == newISBN && &book != &(*it);
            });
            if (isbnIt != books.end()) {
                cout << "错误：该ISBN已存在，修改失败！" << endl;
                return;
            }
            it->isbn = newISBN;
        }

        // 修改分类
        cout << "请输入新的分类（回车跳过）: ";
        getline(cin, newCategory);
        if (!newCategory.empty()) {
            // 检查是否是数字（编号选择）
            if (all_of(newCategory.begin(), newCategory.end(), ::isdigit)) {
                int choice = stoi(newCategory);
                if (choice >= 1 && choice <= static_cast<int>(categories.size())) {
                    it->category = categories[choice - 1];
                } else {
                    cout << "错误：无效的分类编号，修改失败！" << endl;
                    return;
                }
            } else {
                // 检查分类是否存在
                if (categoryExists(newCategory)) {
                    it->category = newCategory;
                } else {
                    cout << "错误：该分类不存在，修改失败！" << endl;
                    return;
                }
            }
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
void LibrarySystem::searchBook() {
    if (!currentUser) {
        cout << "错误：请先登录！" << endl;
        return;
    }

    int searchType;
    cout << "请选择查询类型: " << endl;
    cout << "1. 书名/作者模糊查询" << endl;
    cout << "2. ISBN精确查询" << endl;
    cout << "3. 按分类筛选" << endl;
    cout << "请输入选项 (1-3): ";
    while (!(cin >> searchType) || searchType < 1 || searchType > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "错误：请输入有效的选项 (1-3): ";
    }

    bool found = false;
    if (searchType == 1) {
        string keyword;
        cout << "请输入要查询的关键词（书名或作者）: ";
        cin.ignore();
        getline(cin, keyword);

        for (const auto& book : books) {
            // 模糊查询：书名或作者包含关键词
            if (book.name.find(keyword) != string::npos || book.author.find(keyword) != string::npos) {
                cout << "找到图书: 名称: " << book.name << ", 作者: " << book.author << ", ISBN: " << book.isbn << ", 分类: " << book.category << ", 库存: " << book.stock << endl;
                found = true;
            }
        }
    } else if (searchType == 2) {
        string isbn;
        cout << "请输入要查询的ISBN编号（6位纯数字）: ";
        cin.ignore();
        getline(cin, isbn);

        if (!validateISBNFormat(isbn)) {
            cout << "错误：ISBN必须是6位纯数字！" << endl;
            return;
        }

        for (const auto& book : books) {
            // 精确查询：ISBN完全匹配
            if (book.isbn == isbn) {
                cout << "找到图书: 名称: " << book.name << ", 作者: " << book.author << ", ISBN: " << book.isbn << ", 分类: " << book.category << ", 库存: " << book.stock << endl;
                found = true;
                break; // ISBN唯一，找到后可退出循环
            }
        }
    } else if (searchType == 3) {
        // 按分类筛选
        cout << "\n当前可用分类列表:" << endl;
        showCategories();
        
        string category;
        cout << "\n请输入要查询的分类名称（支持模糊匹配）: ";
        cin.ignore();
        getline(cin, category);

        if (category.empty()) {
            cout << "错误：分类名称不能为空！" << endl;
            return;
        }

        for (const auto& book : books) {
            // 模糊匹配分类名称
            if (book.category.find(category) != string::npos) {
                cout << "找到图书: 名称: " << book.name << ", 作者: " << book.author << ", ISBN: " << book.isbn << ", 分类: " << book.category << ", 库存: " << book.stock << endl;
                found = true;
            }
        }
    }

    if (!found) {
        cout << "未找到相关图书！" << endl;
    }
}

// 显示所有图书
void LibrarySystem::showAllBooks() {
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
        cout << "名称: " << book.name << ", 作者: " << book.author << ", ISBN: " << book.isbn << ", 分类: " << book.category << ", 库存: " << book.stock << ", 预警阈值: " << book.alertThreshold << endl;
    }
}

// 借阅图书
void LibrarySystem::borrowBook() {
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

    string isbn;
    cout << "请输入要借阅的图书ISBN编号（6位纯数字）: ";
    cin.ignore();
    getline(cin, isbn);

    if (!validateISBNFormat(isbn)) {
        cout << "错误：ISBN必须是6位纯数字！" << endl;
        return;
    }

    auto it = find_if(books.begin(), books.end(), [&isbn](const Book& book) {
        return book.isbn == isbn;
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
        time_t expectedReturnTime = now + getDefaultBorrowDays() * 24 * 60 * 60; // 计算预计归还日期
        currentUser->borrowedBooks.emplace_back(it->name, now, expectedReturnTime);
        
        saveBooks();
        saveUsers();
        cout << "借阅成功！您已借阅图书：" << it->name << endl;
        cout << "借阅期限为" << getDefaultBorrowDays() << "天，请按时归还。" << endl;
        
        // 显示预计归还日期
        struct tm* expectedTm = localtime(&expectedReturnTime);
        char expectedDate[20];
        strftime(expectedDate, sizeof(expectedDate), "%Y-%m-%d %H:%M:%S", expectedTm);
        cout << "预计归还日期：" << expectedDate << endl;
    } else {
        cout << "未找到该图书！" << endl;
    }
}

// 归还图书
void LibrarySystem::returnBook() {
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
    // 先根据书名查找图书（因为借阅记录中存储的是书名）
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
void LibrarySystem::showUserInfo() {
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
                time_t now = time(nullptr);
                const int SECONDS_PER_DAY = 24 * 60 * 60;
                
                for (size_t i = 0; i < currentUser->borrowedBooks.size(); ++i) {
                    const auto& record = currentUser->borrowedBooks[i];
                    cout << i + 1 << ". 图书名称: " << record.bookName << endl;
                    
                    // 借阅日期
                    tm borrowTm;
                    localtime_s(&borrowTm, &record.borrowTime);
                    cout << "   借阅日期: " << borrowTm.tm_year + 1900 << "-" 
                         << borrowTm.tm_mon + 1 << "-" << borrowTm.tm_mday << endl;
                    
                    // 预计归还日期
                    tm expectedTm;
                    localtime_s(&expectedTm, &record.expectedReturnTime);
                    cout << "   预计归还日期: " << expectedTm.tm_year + 1900 << "-" 
                         << expectedTm.tm_mon + 1 << "-" << expectedTm.tm_mday << endl;
                    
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
                        
                        // 计算剩余天数或逾期天数
                        double daysRemaining = difftime(record.expectedReturnTime, now) / SECONDS_PER_DAY;
                        if (daysRemaining <= 0) {
                            cout << "   到期情况: 已逾期 " << static_cast<int>(-daysRemaining) << " 天" << endl;
                        } else {
                            cout << "   到期情况: 剩余 " << static_cast<int>(daysRemaining) << " 天" << endl;
                        }
                    }
                }
            }
}

// 获取30天内借阅次数Top2的图书
vector<pair<Book, int>> LibrarySystem::getTop2BorrowedBooks() {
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
void LibrarySystem::showBorrowStatistics() {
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

// 从文件加载分类数据
void LibrarySystem::loadCategories() {
    ifstream file(CATEGORIES_FILE);
    if (!file.is_open()) {
        // 如果文件不存在，创建默认分类
        createDefaultCategories();
        return;
    }

    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    if (content.empty()) {
        createDefaultCategories();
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

        string category;

        // 解析category字段
        size_t categoryPos = content.find("\"category\":", pos);
        if (categoryPos == string::npos) break;
        pos = categoryPos + 11; // 跳过"category":
        while (pos < content.size() && content[pos] != '"') pos++;
        if (pos < content.size()) pos++;
        size_t start = pos;
        while (pos < content.size() && content[pos] != '"') pos++;
        category = content.substr(start, pos - start);
        pos++;

        categories.push_back(category);

        // 查找下一个}
        while (pos < content.size() && content[pos] != '}') pos++;
        if (pos < content.size()) pos++;

        // 查找逗号或]
        while (pos < content.size() && content[pos] != ',' && content[pos] != ']') pos++;
        if (pos < content.size() && content[pos] == ',') pos++;
    }
}

// 保存分类数据到文件
void LibrarySystem::saveCategories() {
    ofstream file(CATEGORIES_FILE, ios::binary);
    if (!file.is_open()) {
        cout << "保存分类文件失败！" << endl;
        return;
    }
    // 写入UTF-8 BOM
    file << static_cast<char>(0xEF) << static_cast<char>(0xBB) << static_cast<char>(0xBF);

    file << "[\n";
    for (size_t i = 0; i < categories.size(); ++i) {
        const auto& category = categories[i];
        file << "  {" << endl;
        file << "    \"category\": \"" << category << "\"" << endl;
        file << "  }";
        if (i != categories.size() - 1) {
            file << ",";
        }
        file << "\n";
    }
    file << "]" << endl;

    file.close();
}

// 创建默认分类
void LibrarySystem::createDefaultCategories() {
    categories = {
        "文学", "历史", "科学", "技术", "艺术", "哲学", "教育", "经济", "法律", "医学"
    };
    saveCategories();
}

// 检查分类是否已存在
bool LibrarySystem::categoryExists(const std::string& category) {
    return find(categories.begin(), categories.end(), category) != categories.end();
}

// 从文件加载配置
void LibrarySystem::loadConfig() {
    ifstream file(CONFIG_FILE);
    if (!file.is_open()) {
        // 如果文件不存在，创建默认配置
        createDefaultConfig();
        return;
    }

    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    if (content.empty()) {
        createDefaultConfig();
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
    // 跳过开头的{
    if (pos < content.size() && content[pos] == '{') pos++;

    // 解析defaultBorrowDays字段
    size_t borrowDaysPos = content.find("\"defaultBorrowDays\"", pos);
    if (borrowDaysPos != string::npos) {
        pos = borrowDaysPos + 19; // 跳过"defaultBorrowDays":
        while (pos < content.size() && !isdigit(content[pos])) pos++;
        size_t start = pos;
        while (pos < content.size() && isdigit(content[pos])) pos++;
        if (start < pos) {
            defaultBorrowDays = stoi(content.substr(start, pos - start));
        }
    }
}

// 保存配置到文件
void LibrarySystem::saveConfig() {
    ofstream file(CONFIG_FILE, ios::binary);
    if (!file.is_open()) {
        cout << "保存配置文件失败！" << endl;
        return;
    }
    // 写入UTF-8 BOM
    file << static_cast<char>(0xEF) << static_cast<char>(0xBB) << static_cast<char>(0xBF);

    file << "{" << endl;
    file << "  \"defaultBorrowDays\": " << defaultBorrowDays << endl;
    file << "}" << endl;

    file.close();
}

// 创建默认配置
void LibrarySystem::createDefaultConfig() {
    defaultBorrowDays = 30;
    saveConfig();
}

// 设置默认借阅天数（管理员功能）
void LibrarySystem::setDefaultBorrowDays() {
    if (!currentUser || !currentUser->isAdmin) {
        cout << "错误：只有管理员才能执行此操作！" << endl;
        return;
    }

    int days;
    cout << "请输入新的默认借阅天数(1-365): ";
    while (!(cin >> days) || !validateIntegerInput(days) || days < 1 || days > 365) {
        cout << "错误：借阅天数必须为1-365之间的整数，请重新输入: ";
    }

    defaultBorrowDays = days;
    saveConfig();
    cout << "默认借阅天数设置成功！新的借阅天数为" << days << "天。" << endl;
}

// 获取默认借阅天数
int LibrarySystem::getDefaultBorrowDays() {
    return defaultBorrowDays;
}

// 设置图书库存预警阈值（管理员功能）
void LibrarySystem::setBookAlertThreshold() {
    if (books.empty()) {
        cout << "暂无图书数据！" << endl;
        return;
    }

    // 显示所有图书列表
    cout << "=== 图书列表 ===" << endl;
    for (size_t i = 0; i < books.size(); ++i) {
        cout << i + 1 << ". " << books[i].name << " (ISBN: " << books[i].isbn << ") - 当前库存: " << books[i].stock << "本, 预警阈值: " << books[i].alertThreshold << "本" << endl;
    }

    // 选择要设置阈值的图书
    int choice;
    cout << "请输入要设置预警阈值的图书编号 (0返回): ";
    while (!(cin >> choice) || choice < 0 || choice > static_cast<int>(books.size())) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "错误：请输入有效的图书编号: ";
    }

    if (choice == 0) {
        return;
    }

    Book& selectedBook = books[choice - 1];
    cout << "当前选择: " << selectedBook.name << " (ISBN: " << selectedBook.isbn << ")" << endl;
    cout << "当前预警阈值: " << selectedBook.alertThreshold << "本" << endl;

    // 输入新的预警阈值
    int newThreshold;
    cout << "请输入新的预警阈值 (非负整数): ";
    while (!(cin >> newThreshold) || newThreshold < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "错误：请输入有效的非负整数: ";
    }

    selectedBook.alertThreshold = newThreshold;
    saveBooks();
    cout << "预警阈值设置成功！新阈值: " << newThreshold << "本" << endl;
}

// 检测库存预警
void LibrarySystem::checkStockAlerts() {
    bool hasAlert = false;
    cout << "\n=========================================" << endl;
    cout << "               【补货提醒】               " << endl;
    cout << "=========================================" << endl;

    for (const auto& book : books) {
        if (book.stock < book.alertThreshold) {
            hasAlert = true;
            cout << "《" << book.name << "》当前库存" << book.stock << "本，低于预警阈值" << book.alertThreshold << "本，请及时补货" << endl;
        }
    }

    if (!hasAlert) {
        cout << "所有图书库存均在预警阈值以上，无需补货" << endl;
    }

    cout << "=========================================" << endl;
}

// 显示分类列表
void LibrarySystem::showCategories() {
    if (categories.empty()) {
        cout << "暂无分类信息" << endl;
        return;
    }

    cout << "\n当前分类列表：" << endl;
    for (size_t i = 0; i < categories.size(); ++i) {
        cout << i + 1 << ". " << categories[i] << endl;
    }
}

// 分类管理（管理员功能）
void LibrarySystem::manageCategories() {
    if (!currentUser || !currentUser->isAdmin) {
        cout << "错误：只有管理员才能执行此操作！" << endl;
        return;
    }

    bool managing = true;
    while (managing) {
        int choice;
        cout << "\n=========================================" << endl;
        cout << "                分类管理                " << endl;
        cout << "=========================================" << endl;
        cout << "1. 查看分类列表" << endl;
        cout << "2. 添加分类" << endl;
        cout << "3. 修改分类名称" << endl;
        cout << "0. 返回上级菜单" << endl;
        cout << "=========================================" << endl;
        cout << "请输入操作选项: ";
        
        while (!(cin >> choice) || choice < 0 || choice > 3) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "错误：请输入有效的选项: ";
        }

        switch (choice) {
            case 1:
                showCategories();
                break;
            case 2:
                addCategory();
                break;
            case 3:
                updateCategory();
                break;
            case 0:
                managing = false;
                cout << "返回上级菜单..." << endl;
                break;
            default:
                cout << "错误：无效选项，请重新输入！" << endl;
        }
        
        if (choice != 0) {
            cout << "\n按任意键继续..." << endl;
            cin.ignore();
            cin.get();
        }
    }
}

// 添加分类（管理员功能）
void LibrarySystem::addCategory() {
    string category;
    cout << "请输入新分类名称: ";
    cin.ignore();
    getline(cin, category);

    // 验证分类名称不能为空
    if (category.empty()) {
        cout << "错误：分类不能为空！" << endl;
        return;
    }

    // 检查分类是否已存在
    if (categoryExists(category)) {
        cout << "错误：该分类已存在！" << endl;
        return;
    }

    categories.push_back(category);
    saveCategories();
    cout << "分类添加成功！" << endl;
}

// 修改分类名称（管理员功能）
void LibrarySystem::updateCategory() {
    if (categories.empty()) {
        cout << "暂无分类信息，请先添加分类！" << endl;
        return;
    }

    showCategories();
    
    int choice;
    cout << "\n请选择要修改的分类编号: ";
    while (!(cin >> choice) || choice < 1 || choice > static_cast<int>(categories.size())) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "错误：请输入有效的分类编号: ";
    }

    string newCategory;
    cout << "请输入新的分类名称: ";
    cin.ignore();
    getline(cin, newCategory);

    // 验证分类名称不能为空
    if (newCategory.empty()) {
        cout << "错误：分类不能为空！" << endl;
        return;
    }

    // 检查新分类名称是否已存在（排除当前分类）
    for (size_t i = 0; i < categories.size(); ++i) {
        if (static_cast<int>(i) != choice - 1 && categories[i] == newCategory) {
            cout << "错误：该分类名称已存在！" << endl;
            return;
        }
    }

    categories[choice - 1] = newCategory;
    saveCategories();
    cout << "分类名称修改成功！" << endl;
}

// 获取分类列表
vector<string> LibrarySystem::getCategories() {
    return categories;
}
