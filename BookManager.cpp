#include "BookManager.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

using json = nlohmann::json;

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
    std::ifstream file(DATA_FILE);
    if (!file.is_open()) {
        std::cout << "数据文件不存在，将创建新文件。" << std::endl;
        return;
    }
    
    try {
        json j;
        file >> j;
        
        books.clear();
        for (const auto& item : j) {
            Book book;
            book.name = item["name"];
            book.author = item["author"];
            book.stock = item["stock"];
            books.push_back(book);
        }
        
        std::cout << "成功加载 " << books.size() << " 本图书信息。" << std::endl;
    } catch (const json::parse_error& e) {
        std::cerr << "JSON解析错误: " << e.what() << std::endl;
        books.clear();
    }
    
    file.close();
}

void BookManager::saveToFile() {
    std::ofstream file(DATA_FILE);
    if (!file.is_open()) {
        std::cerr << "无法打开数据文件进行保存！" << std::endl;
        return;
    }
    
    try {
        json j = json::array();
        for (const auto& book : books) {
            json item = {
                {"name", book.name},
                {"author", book.author},
                {"stock", book.stock}
            };
            j.push_back(item);
        }
        
        file << std::setw(4) << j << std::endl;
    } catch (const json::exception& e) {
        std::cerr << "JSON序列化错误: " << e.what() << std::endl;
    }
    
    file.close();
}

int BookManager::findBookIndex(const std::string& bookName) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].name == bookName) {
            return static_cast<int>(i);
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

std::vector<Book> BookManager::searchBooks(const std::string& keyword) {
    std::vector<Book> results;
    std::string lowerKeyword = keyword;
    
    // 转换为小写，实现不区分大小写的模糊匹配
    std::transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    for (const auto& book : books) {
        std::string lowerName = book.name;
        std::string lowerAuthor = book.author;
        std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        std::transform(lowerAuthor.begin(), lowerAuthor.end(), lowerAuthor.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        
        // 支持通过书名或作者名模糊查询
        if (lowerName.find(lowerKeyword) != std::string::npos || 
            lowerAuthor.find(lowerKeyword) != std::string::npos) {
            results.push_back(book);
        }
    }
    
    return results;
}

void BookManager::showAllBooks() {
    if (books.empty()) {
        std::cout << "暂无图书信息！" << std::endl;
        return;
    }
    
    std::cout << "\n=== 图书列表 ===" << std::endl;
    std::cout << "编号 | 图书名称 | 作者 | 库存" << std::endl;
    std::cout << "-------------------------------" << std::endl;
    
    for (size_t i = 0; i < books.size(); ++i) {
        std::cout << i + 1 << " | " 
                  << books[i].name << " | " 
                  << books[i].author << " | " 
                  << books[i].stock << std::endl;
    }
    std::cout << "===============================" << std::endl;
}

void BookManager::initializeDefaultBooks() {
    // 中文书籍
    books.emplace_back("三体", "刘慈欣", 50);
    books.emplace_back("活着", "余华", 30);
    books.emplace_back("百年孤独", "加西亚·马尔克斯", 25);
    books.emplace_back("围城", "钱钟书", 40);
    books.emplace_back("平凡的世界", "路遥", 35);
    books.emplace_back("红楼梦", "曹雪芹", 45);
    books.emplace_back("西游记", "吴承恩", 42);
    
    // 英文书籍
    books.emplace_back("To Kill a Mockingbird", "Harper Lee", 20);
    books.emplace_back("1984", "George Orwell", 30);
    books.emplace_back("Pride and Prejudice", "Jane Austen", 28);
    books.emplace_back("The Great Gatsby", "F. Scott Fitzgerald", 22);
    books.emplace_back("The Catcher in the Rye", "J.D. Salinger", 18);
    
    std::cout << "已初始化默认图书数据！" << std::endl;
}
