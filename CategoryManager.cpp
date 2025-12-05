#include "CategoryManager.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

CategoryManager::CategoryManager() {
    loadFromFile();
    // 如果分类文件为空，初始化默认分类
    if (categories.empty()) {
        initializeDefaultCategories();
        saveToFile();
    }
}

CategoryManager::~CategoryManager() {
    saveToFile();
}

void CategoryManager::loadFromFile() {
    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        cout << "分类数据文件不存在，将创建新文件。" << endl;
        return;
    }
    
    try {
        json j;
        file >> j;
        
        categories.clear();
        for (const auto& item : j) {
            categories.push_back(item);
        }
        
        cout << "成功加载 " << categories.size() << " 个分类信息。" << endl;
    } catch (const json::parse_error& e) {
        cerr << "分类JSON解析错误: " << e.what() << endl;
        categories.clear();
    }
    
    file.close();
}

void CategoryManager::saveToFile() {
    ofstream file(DATA_FILE);
    if (!file.is_open()) {
        cerr << "无法打开分类数据文件进行保存！" << endl;
        return;
    }
    
    try {
        json j = json::array();
        for (const auto& category : categories) {
            j.push_back(category);
        }
        
        file << setw(4) << j << endl;
    } catch (const json::exception& e) {
        cerr << "分类JSON序列化错误: " << e.what() << endl;
    }
    
    file.close();
}

int CategoryManager::findCategoryIndex(const std::string& categoryName) {
    for (size_t i = 0; i < categories.size(); ++i) {
        if (categories[i] == categoryName) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void CategoryManager::addCategory(const std::string& categoryName) {
    if (categoryName.empty()) {
        cout << "分类名称不能为空！" << endl;
        return;
    }
    
    if (categoryExists(categoryName)) {
        cout << "分类 \"" << categoryName << "\" 已存在！" << endl;
        return;
    }
    
    categories.push_back(categoryName);
    cout << "成功添加分类 \"" << categoryName << "\"！" << endl;
}

bool CategoryManager::updateCategory(const std::string& oldName, const std::string& newName) {
    if (newName.empty()) {
        cout << "新分类名称不能为空！" << endl;
        return false;
    }
    
    int oldIndex = findCategoryIndex(oldName);
    if (oldIndex == -1) {
        cout << "分类 \"" << oldName << "\" 不存在！" << endl;
        return false;
    }
    
    if (categoryExists(newName)) {
        cout << "新分类名称 \"" << newName << "\" 已存在！" << endl;
        return false;
    }
    
    categories[oldIndex] = newName;
    cout << "成功将分类 \"" << oldName << "\" 修改为 \"" << newName << "\"！" << endl;
    return true;
}

bool CategoryManager::categoryExists(const std::string& categoryName) {
    return findCategoryIndex(categoryName) != -1;
}

std::vector<std::string> CategoryManager::getAllCategories() {
    return categories;
}

void CategoryManager::showAllCategories() {
    if (categories.empty()) {
        cout << "系统中暂无分类信息！" << endl;
        return;
    }
    
    cout << "=============================== 分类列表 ===============================" << endl;
    for (size_t i = 0; i < categories.size(); ++i) {
        cout << setw(3) << right << i + 1 << ". " << categories[i] << endl;
    }
    cout << "=============================== 共 " << categories.size() << " 个分类 ===============================" << endl;
}

void CategoryManager::initializeDefaultCategories() {
    categories.push_back("文学");
    categories.push_back("历史");
    categories.push_back("科学");
    categories.push_back("技术");
    categories.push_back("哲学");
    categories.push_back("艺术");
    categories.push_back("经济");
    categories.push_back("教育");
    
    cout << "已初始化默认分类数据！" << endl;
}
