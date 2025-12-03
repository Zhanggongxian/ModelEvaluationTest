#include "BookManager.h"
#include <fstream>
#include <iostream>
#include <algorithm>

BookManager::BookManager() {
    loadFromFile();
    // 如果数据文件为空，初始化默认图书
    if (books.empty()) {
        initializeDefaultBooks();
        saveToFile();
    }
}

BookManager::~BookManager() {
    saveToFile();
}

void BookManager::loadFromFile() {
    std::ifstream file(DATA_FILE, std::ios::binary);
    if (!file.is_open()) {
        std::cout << "数据文件不存在，将创建新文件。" << std::endl;
        return;
    }
    
    books.clear();
    Book book;
    while (file.read(reinterpret_cast<char*>(&book), sizeof(Book))) {
        books.push_back(book);
    }
    
    file.close();
    std::cout << "成功加载 " << books.size() << " 本图书信息。" << std::endl;
}

void BookManager::saveToFile() {
    std::ofstream file(DATA_FILE, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "无法打开数据文件进行保存！" << std::endl;
        return;
    }
    
    for (const auto& book : books) {
        file.write(reinterpret_cast<const char*>(&book), sizeof(Book));
    }
    
    file.close();
}

int BookManager::findBookIndex(const std::string& bookName) {
    for (int i = 0; i < books.size(); ++i) {
        if (books[i].name == bookName) {
            return i;
        }
    }
    return -1;
}

void BookManager::addBook(const std::string& name, const std::string& author, int stock) {
    if (findBookIndex(name) != -1) {
        std::cout << "图书《" << name << "》已存在！" << std::endl;
        return;
    }
    
    books.emplace_back(name, author, stock);
    std::cout << "成功添加图书《" << name << "》！" << std::endl;
}

bool BookManager::deleteBook(const std::string& bookName) {
    int index = findBookIndex(bookName);
    if (index == -1) {
        std::cout << "图书《" << bookName << "》不存在！" << std::endl;
        return false;
    }
    
    books.erase(books.begin() + index);
    std::cout << "成功删除图书《" << bookName << "》！" << std::endl;
    return true;
}

bool BookManager::updateBook(const std::string& bookName, const std::string& newAuthor, int newStock) {
    int index = findBookIndex(bookName);
    if (index == -1) {
        std::cout << "图书《" << bookName << "》不存在！" << std::endl;
        return false;
    }
    
    books[index].author = newAuthor;
    books[index].stock = newStock;
    std::cout << "成功更新图书《" << bookName << "》信息！" << std::endl;
    return true;
}

Book* BookManager::findBook(const std::string& bookName) {
    int index = findBookIndex(bookName);
    if (index == -1) {
        return nullptr;
    }
    return &books[index];
}

void BookManager::showAllBooks() {
    if (books.empty()) {
        std::cout << "暂无图书信息！" << std::endl;
        return;
    }
    
    std::cout << "\n=== 图书列表 ===" << std::endl;
    std::cout << "编号 | 图书名称 | 作者 | 库存" << std::endl;
    std::cout << "-------------------------------" << std::endl;
    
    for (int i = 0; i < books.size(); ++i) {
        std::cout << i + 1 << " | " 
                  << books[i].name << " | " 
                  << books[i].author << " | " 
                  << books[i].stock << std::endl;
    }
    std::cout << "===============================" << std::endl;
}

void BookManager::initializeDefaultBooks() {
    books.emplace_back("三体", "刘慈欣", 50);
    books.emplace_back("活着", "余华", 30);
    books.emplace_back("百年孤独", "加西亚·马尔克斯", 25);
    books.emplace_back("围城", "钱钟书", 40);
    books.emplace_back("平凡的世界", "路遥", 35);
    std::cout << "已初始化默认图书数据！" << std::endl;
}
