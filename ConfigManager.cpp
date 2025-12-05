#include "ConfigManager.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>

using json = nlohmann::json;
using namespace std;

ConfigManager::ConfigManager() {
    loadFromFile();
}

void ConfigManager::loadFromFile() {
    ifstream file(CONFIG_FILE);
    
    if (!file.is_open()) {
        // 如果配置文件不存在，创建默认配置
        defaultBorrowDays = 30;
        saveToFile();
        cout << "配置文件不存在，已创建默认配置：默认借阅天数为30天。" << endl;
        return;
    }
    
    try {
        json j;
        file >> j;
        
        if (j.contains("defaultBorrowDays")) {
            defaultBorrowDays = j["defaultBorrowDays"];
        } else {
            // 如果配置文件中没有默认借阅天数，设置为30天
            defaultBorrowDays = 30;
            saveToFile();
        }
        
        cout << "成功加载配置：默认借阅天数为" << defaultBorrowDays << "天。" << endl;
    } catch (const json::parse_error& e) {
        cerr << "配置文件解析错误: " << e.what() << endl;
        // 使用默认值
        defaultBorrowDays = 30;
        saveToFile();
    }
    
    file.close();
}

int ConfigManager::getDefaultBorrowDays() const {
    return defaultBorrowDays;
}

void ConfigManager::setDefaultBorrowDays(int days) {
    if (days > 0) {
        defaultBorrowDays = days;
        saveToFile();
        cout << "默认借阅天数已更新为" << days << "天。" << endl;
    } else {
        cout << "借阅天数必须大于0！" << endl;
    }
}

void ConfigManager::saveToFile() {
    ofstream file(CONFIG_FILE);
    if (!file.is_open()) {
        cerr << "无法打开配置文件进行保存！" << endl;
        return;
    }
    
    try {
        json j;
        j["defaultBorrowDays"] = defaultBorrowDays;
        
        file << setw(4) << j << endl;
    } catch (const json::exception& e) {
        cerr << "配置文件序列化错误: " << e.what() << endl;
    }
    
    file.close();
}
