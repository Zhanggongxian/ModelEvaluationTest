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

#include "Book.h"
#include "User.h"
#include "LibrarySystem.h"

using namespace std;

// 初始化Windows控制台编码
void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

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
                        // 管理员登录后自动检测库存预警
                        system.checkStockAlerts();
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
                            cout << "6. 图书分类管理" << endl;
                            cout << "7. 查看用户信息" << endl;
                            cout << "8. 查询借阅信息" << endl;
                            cout << "9. 借阅统计" << endl;
                            cout << "10. 设置默认借阅天数" << endl;
                            cout << "11. 设置图书库存预警阈值" << endl;
                            cout << "0. 退出登录" << endl;
                            cout << "=========================================" << endl;
                            cout << "请输入操作选项: ";
                            
                            // 验证用户输入是否为整数
                            while (!(cin >> choice) || choice < 0 || choice > 11) {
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
                                    cout << "\n--- 图书分类管理 ---" << endl;
                                    system.manageCategories();
                                    break;
                                case 7:
                                    cout << "\n--- 查看用户信息 ---" << endl;
                                    system.showUserInfo();
                                    break;
                                case 8:
                                    cout << "\n--- 查询借阅信息 ---" << endl;
                                    system.showUserInfo();
                                    break;
                                case 9:
                                    cout << "\n--- 借阅统计 ---" << endl;
                                    system.showBorrowStatistics();
                                    break;
                                case 10:
                                    cout << "\n--- 设置默认借阅天数 ---" << endl;
                                    system.setDefaultBorrowDays();
                                    break;
                                case 11:
                                    cout << "\n--- 设置图书库存预警阈值 ---" << endl;
                                    system.setBookAlertThreshold();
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
