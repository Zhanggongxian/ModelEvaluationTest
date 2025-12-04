#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <regex>
#include <ctime>
#include "BookManager.h"
#include "Book.h"
#include "User.h"

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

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
        cout << "\n=== 登录选择 ===" << endl;
        cout << "1. 管理员登录" << endl;
        cout << "2. 借阅人登录" << endl;
        cout << "3. 注册新用户" << endl;
        cout << "4. 退出系统" << endl;
        
        int choice = readIntegerInput("请选择操作(1-4)：");
        
        switch (choice) {
            case 1: {
                // 管理员登录
                cout << "\n=== 管理员登录 ===" << endl;
                cout << "请输入管理员用户名：";
                cin >> username;
                cout << "请输入管理员密码：";
                cin >> password;
                
                if (username == "admin" && password == "admin") {
                    cout << "\n管理员登录成功！" << endl;
                    isAdmin = true;
                    goto mainMenu; // 登录成功后跳转到主菜单
                } else {
                    cout << "\n登录失败：管理员用户名或密码错误！请重新尝试。" << endl;
                }
                break;
            }
            case 2: {
                // 借阅人登录
                cout << "\n=== 借阅人登录 ===" << endl;
                cout << "请输入用户名：";
                cin >> username;
                cout << "请输入密码：";
                cin >> password;
                
                // 检查是否为普通用户（不是管理员）
                if (manager.login(username, password) && !(username == "admin" && password == "admin")) {
                    cout << "\n借阅人登录成功！" << endl;
                    isAdmin = false;
                    // 普通用户登录后检查逾期提醒
                    manager.checkOverdueBooks(username);
                    goto mainMenu; // 登录成功后跳转到主菜单
                } else {
                    cout << "\n登录失败：用户名或密码错误！请重新尝试。" << endl;
                }
                break;
            }
            case 3: {
                // 用户注册
                cout << "\n=== 注册新用户 ===" << endl;
                cout << "请输入用户名：";
                cin >> username;
                cout << "请输入密码：";
                cin >> password;
                
                if (manager.registerUser(username, password)) {
                    cout << "\n注册成功！请以借阅人身份登录系统。" << endl;
                } else {
                    cout << "\n注册失败：用户名已存在！请重新尝试。" << endl;
                }
                break;
            }
            case 4:
                cout << "\n感谢使用图书管理系统！" << endl;
                cout << "系统已退出。" << endl;
                return 0;
            default:
                cout << "\n错误：无效的操作选择！请输入1-4之间的整数。" << endl;
        }
    }
    
    mainMenu:
    // 主菜单
    int mainChoice;
    while (true) {
        cout << "\n" << string(60, '-') << endl;
        if (isAdmin) {
            cout << "=== 管理员功能菜单 ===" << endl;
            cout << "1. 新增图书 - 添加一本新的图书到系统" << endl;
            cout << "2. 删除图书 - 从系统中删除指定的图书" << endl;
            cout << "3. 修改图书信息 - 更新图书的作者、库存或ISBN信息" << endl;
            cout << "4. 查询图书 - 根据书名或作者名模糊查找图书" << endl;
            cout << "5. ISBN查询 - 根据6位ISBN编号精确查找图书" << endl;
            cout << "6. 显示所有图书 - 列出系统中所有的图书" << endl;
            cout << "7. 借阅统计 - 查看近30天图书借阅次数 Top2" << endl;
            cout << "8. 退出登录 - 返回到登录选择界面" << endl;
            cout << "9. 退出系统 - 关闭图书管理系统" << endl;
        } else {
            cout << "=== 借阅人功能菜单 ===" << endl;
            cout << "1. 查询图书 - 支持书名或作者名模糊查找" << endl;
            cout << "2. ISBN查询 - 根据6位ISBN编号精确查找图书" << endl;
            cout << "3. 显示所有图书 - 列出系统中所有的图书" << endl;
            cout << "4. 借阅图书 - 借阅一本图书（最多同时借阅2本）" << endl;
            cout << "5. 归还图书 - 归还已借阅的图书" << endl;
            cout << "6. 查询借阅信息 - 查看个人借阅记录" << endl;
            cout << "7. 退出登录 - 返回到登录选择界面" << endl;
            cout << "8. 退出系统 - 关闭图书管理系统" << endl;
        }
        cout << string(60, '-') << endl;
        
        if (isAdmin) {
            mainChoice = readIntegerInput("请选择功能(1-9)：");
        } else {
            mainChoice = readIntegerInput("请选择功能(1-8)：");
        }
        
        cin.ignore(); // 忽略换行符
        
        if (isAdmin) {
            // 管理员功能
            switch (mainChoice) {
                case 1: {
                    string name, author, isbn;
                    int stock;
                    cout << "\n=== 新增图书 ===" << endl;
                    cout << "请输入图书名称：";
                    getline(cin, name);
                    cout << "请输入作者名称：";
                    getline(cin, author);
                    stock = readIntegerInput("请输入库存数量：");
                    
                    // 输入并验证ISBN
                    while (true) {
                        cout << "请输入6位纯数字ISBN编号：";
                        cin >> isbn;
                        cin.ignore(); // 忽略换行符
                        
                        // 验证ISBN格式
                        bool isValid = true;
                        if (isbn.size() != 6) {
                            isValid = false;
                        } else {
                            for (char c : isbn) {
                                if (!isdigit(c)) {
                                    isValid = false;
                                    break;
                                }
                            }
                        }
                        
                        if (isValid) {
                            break; // ISBN格式正确，退出循环
                        } else {
                            cout << "错误：ISBN格式不正确！请输入6位纯数字。" << endl;
                        }
                    }
                    
                    manager.addBook(name, author, stock, isbn);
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
                    string name, newAuthor, newISBN;
                    int newStock;
                    cout << "\n=== 修改图书信息 ===" << endl;
                    cout << "请输入要修改的图书名称：";
                    getline(cin, name);
                    cout << "请输入新的作者名称：";
                    getline(cin, newAuthor);
                    newStock = readIntegerInput("请输入新的库存数量：");
                    
                    // 输入并验证新ISBN
                    while (true) {
                        cout << "请输入新的6位纯数字ISBN编号：";
                        cin >> newISBN;
                        cin.ignore(); // 忽略换行符
                        
                        // 验证ISBN格式
                        bool isValid = true;
                        if (newISBN.size() != 6) {
                            isValid = false;
                        } else {
                            for (char c : newISBN) {
                                if (!isdigit(c)) {
                                    isValid = false;
                                    break;
                                }
                            }
                        }
                        
                        if (isValid) {
                            break; // ISBN格式正确，退出循环
                        } else {
                            cout << "错误：ISBN格式不正确！请输入6位纯数字。" << endl;
                        }
                    }
                    
                    manager.updateBook(name, newAuthor, newStock, newISBN);
                    break;
                }
                case 4: {
                    string keyword;
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "提示：支持书名或作者名模糊匹配，例如输入\"三国\"将找到\"三国演义\"，输入\"曹雪芹\"将找到\"红楼梦\"" << endl;
                    cout << "请输入查询关键词：";
                    getline(cin, keyword);
                    manager.searchBook(keyword);
                    break;
                }
                case 5: {
                    string isbn;
                    cout << "\n=== ISBN查询 ===" << endl;
                    cout << "提示：支持6位ISBN编号精确查询，例如输入\"100001\"将找到\"红楼梦\"" << endl;
                    
                    // 输入并验证ISBN
                    while (true) {
                        cout << "请输入6位纯数字ISBN编号：";
                        cin >> isbn;
                        cin.ignore(); // 忽略换行符
                        
                        // 验证ISBN格式
                        bool isValid = true;
                        if (isbn.size() != 6) {
                            isValid = false;
                        } else {
                            for (char c : isbn) {
                                if (!isdigit(c)) {
                                    isValid = false;
                                    break;
                                }
                            }
                        }
                        
                        if (isValid) {
                            break; // ISBN格式正确，退出循环
                        } else {
                            cout << "错误：ISBN格式不正确！请输入6位纯数字。" << endl;
                        }
                    }
                    
                    manager.searchBookByISBN(isbn);
                    break;
                }
                case 6:
                    cout << "\n=== 所有图书信息 ===" << endl;
                    manager.showAllBooks();
                    break;
                case 7:
                    manager.showBorrowStats();
                    break;
                case 8:
                    cout << "\n已退出登录，返回到登录选择界面。" << endl;
                    // 重置登录状态
                    isAdmin = false;
                    username = "";
                    password = "";
                    goto loopStart; // 跳回登录选择界面
                case 9:
                    cout << "\n" << string(60, '-') << endl;
                    cout << "感谢使用图书管理系统！" << endl;
                    cout << "系统已退出。" << endl;
                    cout << string(60, '-') << endl;
                    return 0;
                default:
                    cout << "\n错误：无效的功能选择！请输入1-8之间的整数。" << endl;
            }
        } else {
            // 借阅人功能
            switch (mainChoice) {
                case 1: {
                    string keyword;
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "提示：支持书名或作者名模糊匹配，例如输入\"三国\"将找到\"三国演义\"，输入\"曹雪芹\"将找到\"红楼梦\"" << endl;
                    cout << "请输入查询关键词：";
                    getline(cin, keyword);
                    manager.searchBook(keyword);
                    break;
                }
                case 2: {
                    string isbn;
                    cout << "\n=== ISBN查询 ===" << endl;
                    cout << "提示：支持6位ISBN编号精确查询，例如输入\"100001\"将找到\"红楼梦\"" << endl;
                    
                    // 输入并验证ISBN
                    while (true) {
                        cout << "请输入6位纯数字ISBN编号：";
                        cin >> isbn;
                        cin.ignore(); // 忽略换行符
                        
                        // 验证ISBN格式
                        bool isValid = true;
                        if (isbn.size() != 6) {
                            isValid = false;
                        } else {
                            for (char c : isbn) {
                                if (!isdigit(c)) {
                                    isValid = false;
                                    break;
                                }
                            }
                        }
                        
                        if (isValid) {
                            break; // ISBN格式正确，退出循环
                        } else {
                            cout << "错误：ISBN格式不正确！请输入6位纯数字。" << endl;
                        }
                    }
                    
                    manager.searchBookByISBN(isbn);
                    break;
                }
                case 3:
                    cout << "\n=== 所有图书信息 ===" << endl;
                    manager.showAllBooks();
                    break;
                case 4: {
                    // 检查用户未归还的图书数量
                    int unreturnedCount = manager.getUnreturnedBooksCount(username);
                    
                    if (unreturnedCount >= 2) {
                        cout << "\n⚠️  借阅限制：您最多只能同时借阅2本书！" << endl;
                        cout << "   请先归还部分图书，然后再借阅新图书。" << endl;
                        break;
                    } else {
                        // 推荐Top2图书
                        manager.recommendTopBooks();
                        
                        // 继续借阅流程
                        string bookName;
                        cout << "\n=== 借阅图书 ===" << endl;
                        cout << "提示：每位用户最多同时借阅2本书，每本书借阅期限为30天" << endl;
                        cout << "请输入要借阅的图书名称：";
                        getline(cin, bookName);
                        manager.borrowBook(username, bookName);
                        break;
                    }
                }
                case 5: {
                    string bookName;
                    cout << "\n=== 归还图书 ===" << endl;
                    cout << "请输入要归还的图书名称：";
                    getline(cin, bookName);
                    manager.returnBook(username, bookName);
                    break;
                }
                case 6:
                    cout << "\n=== 查询借阅信息 ===" << endl;
                    manager.queryBorrowInfo(username);
                    break;
                case 7:
                    cout << "\n已退出登录，返回到登录选择界面。" << endl;
                    // 重置登录状态
                    isAdmin = false;
                    username = "";
                    password = "";
                    goto loopStart; // 跳回登录选择界面
                case 8:
                    cout << "\n" << string(60, '-') << endl;
                    cout << "感谢使用图书管理系统！" << endl;
                    cout << "系统已退出。" << endl;
                    cout << string(60, '-') << endl;
                    return 0;
                default:
                    cout << "\n错误：无效的功能选择！请输入1-7之间的整数。" << endl;
            }
        }
    }
    
    loopStart:
    // 跳回登录选择界面
    return main();
}