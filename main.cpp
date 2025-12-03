#include <iostream>
#include <string>
#include <windows.h> // 用于设置控制台编码
#include <limits>
#include "Admin.h"
#include "BookManager.h"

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

void showMenu() {
    cout << "\n===================================" << endl;
    cout << "          图书管理系统              " << endl;
    cout << "===================================" << endl;
    cout << "1. 查看所有图书" << endl;
    cout << "2. 新增图书" << endl;
    cout << "3. 删除图书" << endl;
    cout << "4. 修改图书信息" << endl;
    cout << "5. 查询图书(支持模糊匹配)" << endl;
    cout << "6. 退出系统" << endl;
    cout << "===================================" << endl;
    cout << "请选择操作(1-6): ";
}

int main() {
    setConsoleUTF8(); // 设置控制台编码为UTF-8
    
    Admin admin;
    string username, password;
    bool isLoggedIn = false;
    
    // 管理员登录
    cout << "=== 管理员登录 ===" << endl;
    for (int i = 0; i < 3; ++i) {
        cout << "用户名: ";
        cin >> username;
        cout << "密码: ";
        cin >> password;
        
        if (admin.login(username, password)) {
            isLoggedIn = true;
            cout << "登录成功！" << endl;
            break;
        } else {
            cout << "用户名或密码错误！还有 " << 2 - i << " 次尝试机会。" << endl;
        }
    }
    
    if (!isLoggedIn) {
        cout << "登录失败，程序将退出。" << endl;
        return 0;
    }
    
    BookManager bookManager;
    int choice;
    string bookName, author;
    int stock;
    
    // 主菜单循环
    while (true) {
        showMenu();
        
        // 处理菜单选择输入
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效！请输入1-6之间的数字: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // 忽略剩余的换行符
        
        switch (choice) {
            case 1:
                bookManager.showAllBooks();
                break;
                
            case 2:
                cout << "\n=== 新增图书 ===" << endl;
                cout << "请输入图书名称: ";
                getline(cin, bookName);
                
                // 检查图书是否已存在
                if (bookManager.findBook(bookName) != nullptr) {
                    cout << "错误：图书《" << bookName << "》已存在！" << endl;
                    break;
                }
                
                cout << "请输入作者: ";
                getline(cin, author);
                
                // 读取库存数量（必须为非负整数）
                stock = readPositiveInt("请输入库存数量: ");
                
                bookManager.addBook(bookName, author, stock);
                bookManager.saveToFile(); // 自动保存
                break;
                
            case 3:
                cout << "\n=== 删除图书 ===" << endl;
                cout << "请输入要删除的图书名称: ";
                getline(cin, bookName);
                
                // 检查图书是否存在
                if (bookManager.findBook(bookName) == nullptr) {
                    cout << "错误：图书《" << bookName << "》不存在！" << endl;
                    break;
                }
                
                if (bookManager.deleteBook(bookName)) {
                    bookManager.saveToFile(); // 自动保存
                }
                break;
                
            case 4:
                cout << "\n=== 修改图书信息 ===" << endl;
                cout << "请输入要修改的图书名称: ";
                getline(cin, bookName);
                
                // 检查图书是否存在
                if (bookManager.findBook(bookName) == nullptr) {
                    cout << "错误：图书《" << bookName << "》不存在！" << endl;
                    break;
                }
                
                cout << "请输入新的作者: ";
                getline(cin, author);
                
                // 读取库存数量（必须为非负整数）
                stock = readPositiveInt("请输入新的库存数量: ");
                
                if (bookManager.updateBook(bookName, author, stock)) {
                    bookManager.saveToFile(); // 自动保存
                }
                break;
                
            case 5:
                {
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "请输入查询关键词: ";
                    getline(cin, bookName);
                    
                    vector<Book> results = bookManager.searchBooks(bookName);
                    if (results.empty()) {
                        cout << "未找到包含关键词\"" << bookName << "\"的图书！" << endl;
                    } else {
                        cout << "\n=== 查询结果 ===" << endl;
                        cout << "编号 | 图书名称 | 作者 | 库存" << endl;
                        cout << "-------------------------------" << endl;
                        for (size_t i = 0; i < results.size(); ++i) {
                            cout << i + 1 << " | " 
                                  << results[i].name << " | " 
                                  << results[i].author << " | " 
                                  << results[i].stock << endl;
                        }
                        cout << "===============================" << endl;
                    }
                }
                break;
                
            case 6:
                cout << "\n正在退出系统..." << endl;
                cout << "感谢使用图书管理系统！" << endl;
                return 0;
                
            default:
                cout << "\n无效的选择！请输入1-6之间的数字。" << endl;
                break;
        }
        
        // 操作完成后暂停，让用户查看结果
        cout << "\n按回车键继续...";
        cin.get();
    }
    
    return 0;
}
