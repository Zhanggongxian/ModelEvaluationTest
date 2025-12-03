#include <iostream>
#include <string>
#include <windows.h> // 用于设置控制台编码
#include "Admin.h"
#include "BookManager.h"

using namespace std;

// 设置控制台编码为UTF-8
void setConsoleUTF8() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

void showMenu() {
    cout << "\n=== 图书管理系统 ===" << endl;
    cout << "1. 查看所有图书" << endl;
    cout << "2. 新增图书" << endl;
    cout << "3. 删除图书" << endl;
    cout << "4. 修改图书信息" << endl;
    cout << "5. 查询图书" << endl;
    cout << "6. 退出系统" << endl;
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
        cin >> choice;
        
        switch (choice) {
            case 1:
                bookManager.showAllBooks();
                break;
                
            case 2:
                cout << "请输入图书名称: ";
                cin.ignore(); // 忽略之前的换行符
                getline(cin, bookName);
                cout << "请输入作者: ";
                getline(cin, author);
                cout << "请输入库存数量: ";
                cin >> stock;
                bookManager.addBook(bookName, author, stock);
                break;
                
            case 3:
                cout << "请输入要删除的图书名称: ";
                cin.ignore();
                getline(cin, bookName);
                bookManager.deleteBook(bookName);
                break;
                
            case 4:
                cout << "请输入要修改的图书名称: ";
                cin.ignore();
                getline(cin, bookName);
                cout << "请输入新的作者: ";
                getline(cin, author);
                cout << "请输入新的库存数量: ";
                cin >> stock;
                bookManager.updateBook(bookName, author, stock);
                break;
                
            case 5:
                cout << "请输入要查询的图书名称: ";
                cin.ignore();
                getline(cin, bookName);
                {
                    Book* book = bookManager.findBook(bookName);
                    if (book) {
                        cout << "\n=== 图书信息 ===" << endl;
                        cout << "图书名称: " << book->name << endl;
                        cout << "作者: " << book->author << endl;
                        cout << "库存: " << book->stock << endl;
                        cout << "==================" << endl;
                    } else {
                        cout << "未找到图书《" << bookName << "》！" << endl;
                    }
                }
                break;
                
            case 6:
                cout << "正在退出系统..." << endl;
                return 0;
                
            default:
                cout << "无效的选择，请重新输入！" << endl;
                break;
        }
    }
    
    return 0;
}
