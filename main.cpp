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
    
loginScreen:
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
                    
                    // 管理员登录后检查库存预警
                    manager.checkStockAlerts();
                    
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
            cout << "3. 修改图书信息 - 更新图书的作者、库存、ISBN或分类信息" << endl;
            cout << "4. 查询图书 - 根据书名、作者名或分类名模糊查找图书" << endl;
            cout << "5. 按分类查询 - 根据分类名模糊查找图书" << endl;
            cout << "6. ISBN查询 - 根据6位ISBN编号精确查找图书" << endl;
            cout << "7. 显示所有图书 - 列出系统中所有的图书" << endl;
            cout << "8. 分类管理 - 管理图书分类，包括添加和修改分类" << endl;
            cout << "9. 借阅统计 - 查看近30天图书借阅次数 Top2" << endl;
            cout << "10. 设置默认借阅天数 - 设置图书的默认借阅天数" << endl;
            cout << "11. 设置图书库存预警阈值 - 设置指定图书的库存预警阈值" << endl;
            cout << "12. 退出登录 - 返回到登录选择界面" << endl;
            cout << "13. 退出系统 - 关闭图书管理系统" << endl;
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
            mainChoice = readIntegerInput("请选择功能(1-13)：");
        } else {
            mainChoice = readIntegerInput("请选择功能(1-8)：");
        }
        
        cin.ignore(); // 忽略换行符
        
        if (isAdmin) {
            // 管理员功能
            switch (mainChoice) {
                case 1: {
                    // 新增图书
                    string name, author, isbn, category;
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
                    
                    // 输入分类
                    while (true) {
                        cout << "\n=== 选择图书分类 ===" << endl;
                        cout << "现有分类列表：" << endl;
                        vector<string> categories = manager.getAllCategories();
                        for (int i = 0; i < categories.size(); i++) {
                            cout << i + 1 << ". " << categories[i] << endl;
                        }
                        
                        cout << "请输入分类名称：";
                        getline(cin, category);
                        
                        if (category.empty()) {
                            cout << "错误：分类不能为空！请重新输入。" << endl;
                        } else {
                            // 检查分类是否存在
                            bool isExist = false;
                            for (const auto& cat : categories) {
                                if (cat == category) {
                                    isExist = true;
                                    break;
                                }
                            }
                            
                            if (isExist) {
                                break; // 分类存在，退出循环
                            } else {
                                cout << "错误：分类\"" << category << "\"不存在！请重新输入。" << endl;
                            }
                        }
                    }
                    
                    manager.addBook(name, author, stock, isbn, category);
                    break;
                }
                case 2: {
                    // 删除图书
                    string name;
                    cout << "\n=== 删除图书 ===" << endl;
                    cout << "请输入要删除的图书名称：";
                    getline(cin, name);
                    manager.deleteBook(name);
                    break;
                }
                case 3: {
                    // 修改图书信息
                    string name, newAuthor, newISBN, newCategory;
                    int newStock;
                    cout << "\n=== 修改图书信息 ===" << endl;
                    cout << "请输入要修改的图书名称：";
                    getline(cin, name);
                    cout << "请输入新的作者名称：";
                    getline(cin, newAuthor);
                    newStock = readIntegerInput("请输入新的库存数量：");
                    
                    // 输入并验证新的ISBN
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
                    
                    // 输入新的分类
                    while (true) {
                        cout << "\n=== 选择新的图书分类 ===" << endl;
                        cout << "现有分类列表：" << endl;
                        vector<string> categories = manager.getAllCategories();
                        for (int i = 0; i < categories.size(); i++) {
                            cout << i + 1 << ". " << categories[i] << endl;
                        }
                        
                        cout << "请输入新的分类名称：";
                        getline(cin, newCategory);
                        
                        if (newCategory.empty()) {
                            cout << "错误：分类不能为空！请重新输入。" << endl;
                        } else {
                            // 检查分类是否存在
                            bool isExist = false;
                            for (const auto& cat : categories) {
                                if (cat == newCategory) {
                                    isExist = true;
                                    break;
                                }
                            }
                            
                            if (isExist) {
                                break; // 分类存在，退出循环
                            } else {
                                cout << "错误：分类\"" << newCategory << "\"不存在！请重新输入。" << endl;
                            }
                        }
                    }
                    
                    manager.updateBook(name, newAuthor, newStock, newISBN, newCategory);
                    break;
                }
                case 4: {
                    // 查询图书
                    string keyword;
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "请输入查询关键字（书名或作者名）：";
                    getline(cin, keyword);
                    manager.searchBook(keyword);
                    break;
                }
                case 5: {
                    // 按分类查询
                    string category;
                    cout << "\n=== 按分类查询图书 ===" << endl;
                    cout << "请输入分类名称：";
                    getline(cin, category);
                    manager.searchBookByCategory(category);
                    break;
                }
                case 6: {
                    // ISBN查询
                    string isbn;
                    cout << "\n=== ISBN查询图书 ===" << endl;
                    cout << "请输入6位纯数字ISBN编号：";
                    cin >> isbn;
                    cin.ignore(); // 忽略换行符
                    manager.searchBookByISBN(isbn);
                    break;
                }
                case 7: {
                    // 显示所有图书
                    cout << "\n=== 显示所有图书 ===" << endl;
                    manager.showAllBooks();
                    break;
                }
                case 8: {
                    // 分类管理
                    int categoryChoice;
                    cout << "\n=== 分类管理 ===" << endl;
                    cout << "1. 添加新分类" << endl;
                    cout << "2. 修改分类名称" << endl;
                    cout << "3. 返回上一级菜单" << endl;
                    categoryChoice = readIntegerInput("请选择分类管理操作(1-3)：");
                    
                    switch (categoryChoice) {
                        case 1: {
                            string newCategory;
                            cout << "请输入新分类名称：";
                            cin.ignore(); // 忽略换行符
                            getline(cin, newCategory);
                            if (manager.addCategory(newCategory)) {
                                cout << "分类\"" << newCategory << "\"添加成功！" << endl;
                            } else {
                                cout << "分类\"" << newCategory << "\"已存在！添加失败。" << endl;
                            }
                            break;
                        }
                        case 2: {
                            string oldCategory, newCategory;
                            cout << "请输入要修改的分类名称：";
                            cin.ignore(); // 忽略换行符
                            getline(cin, oldCategory);
                            cout << "请输入新的分类名称：";
                            getline(cin, newCategory);
                            if (manager.updateCategory(oldCategory, newCategory)) {
                                cout << "分类\"" << oldCategory << "\"修改为\"" << newCategory << "\"成功！" << endl;
                            } else {
                                cout << "分类\"" << oldCategory << "\"不存在！修改失败。" << endl;
                            }
                            break;
                        }
                        case 3:
                            break;
                        default:
                            cout << "错误：无效的操作选择！请输入1-3之间的整数。" << endl;
                    }
                    break;
                }
                case 9: {
                    // 借阅统计
                    cout << "\n=== 借阅统计 ===" << endl;
                    manager.showBorrowStats();
                    break;
                }
                case 10: {
                    // 设置默认借阅天数
                    int days = readIntegerInput("请输入新的默认借阅天数：");
                    manager.setDefaultBorrowDays(days);
                    cout << "默认借阅天数设置为" << days << "天成功！" << endl;
                    break;
                }
                case 11: {
                    // 设置图书库存预警阈值
                    string bookName;
                    int threshold;
                    cout << "\n=== 设置图书库存预警阈值 ===" << endl;
                    cout << "请输入要设置预警阈值的图书名称：";
                    getline(cin, bookName);
                    threshold = readIntegerInput("请输入新的库存预警阈值（非负整数）：");
                    
                    if (threshold >= 0) {
                        if (manager.setStockAlertThreshold(bookName, threshold)) {
                            cout << "《" << bookName << "》的库存预警阈值设置为" << threshold << "本成功！" << endl;
                        } else {
                            cout << "错误：图书《" << bookName << "》不存在！设置失败。" << endl;
                        }
                    } else {
                        cout << "错误：库存预警阈值必须为非负整数！设置失败。" << endl;
                    }
                    break;
                }
                case 12: {
                    // 退出登录
                    cout << "\n退出登录成功！" << endl;
                    isAdmin = false;
                    goto loginScreen; // 跳转到登录选择界面
                }
                case 13: {
                    // 退出系统
                    cout << "\n感谢使用图书管理系统！" << endl;
                    cout << "系统已退出。" << endl;
                    return 0;
                }
                default:
                    cout << "\n错误：无效的操作选择！请输入1-13之间的整数。" << endl;
            }
        } else {
            // 借阅人功能
            switch (mainChoice) {
                case 1: {
                    // 查询图书
                    string keyword;
                    cout << "\n=== 查询图书 ===" << endl;
                    cout << "请输入查询关键字（书名或作者名）：";
                    getline(cin, keyword);
                    manager.searchBook(keyword);
                    break;
                }
                case 2: {
                    // ISBN查询
                    string isbn;
                    cout << "\n=== ISBN查询图书 ===" << endl;
                    cout << "请输入6位纯数字ISBN编号：";
                    cin >> isbn;
                    cin.ignore(); // 忽略换行符
                    manager.searchBookByISBN(isbn);
                    break;
                }
                case 3: {
                    // 显示所有图书
                    cout << "\n=== 显示所有图书 ===" << endl;
                    manager.showAllBooks();
                    break;
                }
                case 4: {
                    // 借阅图书
                    string bookName;
                    cout << "\n=== 借阅图书 ===" << endl;
                    cout << "请输入要借阅的图书名称：";
                    getline(cin, bookName);
                    
                    if (manager.borrowBook(username, bookName)) {
                        cout << "图书《" << bookName << "》借阅成功！" << endl;
                    } else {
                        cout << "图书《" << bookName << "》借阅失败！" << endl;
                    }
                    break;
                }
                case 5: {
                    // 归还图书
                    string bookName;
                    cout << "\n=== 归还图书 ===" << endl;
                    cout << "请输入要归还的图书名称：";
                    getline(cin, bookName);
                    
                    if (manager.returnBook(username, bookName)) {
                        cout << "图书《" << bookName << "》归还成功！" << endl;
                    } else {
                        cout << "图书《" << bookName << "》归还失败！" << endl;
                    }
                    break;
                }
                case 6: {
                    // 查询借阅信息
                    cout << "\n=== 查询借阅信息 ===" << endl;
                    manager.queryBorrowInfo(username);
                    break;
                }
                case 7: {
                    // 退出登录
                    cout << "\n退出登录成功！" << endl;
                    isAdmin = false;
                    goto loginScreen; // 跳转到登录选择界面
                }
                case 8: {
                    // 退出系统
                    cout << "\n感谢使用图书管理系统！" << endl;
                    cout << "系统已退出。" << endl;
                    return 0;
                }
                default:
                    cout << "\n错误：无效的操作选择！请输入1-8之间的整数。" << endl;
            }
        }
    }
}