#include "BookManager.h"
#include "json.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>
#include <iomanip>

using json = nlohmann::json;
using namespace std;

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
    ifstream file(DATA_FILE);
    if (!file.is_open()) {
        cout << "数据文件不存在，将创建新文件。" << endl;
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
        
        cout << "成功加载 " << books.size() << " 本图书信息。" << endl;
    } catch (const json::parse_error& e) {
        cerr << "JSON解析错误: " << e.what() << endl;
        books.clear();
    }
    
    file.close();
}

void BookManager::saveToFile() {
    ofstream file(DATA_FILE);
    if (!file.is_open()) {
        cerr << "无法打开数据文件进行保存！" << endl;
        return;
    }
    
    try {
        json j = json::array();
        for (const auto& book : books) {
            json bookJson;
            bookJson["name"] = book.name;
            bookJson["author"] = book.author;
            bookJson["stock"] = book.stock;
            j.push_back(bookJson);
        }
        
        file << setw(4) << j << endl;
    } catch (const json::exception& e) {
        cerr << "JSON序列化错误: " << e.what() << endl;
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

void BookManager::initializeDefaultBooks() {
    // 中文书籍
    books.emplace_back("三体", "刘慈欣", 15);
    books.emplace_back("活着", "余华", 25);
    books.emplace_back("百年孤独", "加西亚·马尔克斯", 12);
    books.emplace_back("围城", "钱钟书", 18);
    
    // 英文书籍
    books.emplace_back("To Kill a Mockingbird", "Harper Lee", 20);
    books.emplace_back("1984", "George Orwell", 30);
    books.emplace_back("Pride and Prejudice", "Jane Austen", 28);
    books.emplace_back("The Great Gatsby", "F. Scott Fitzgerald", 22);
    books.emplace_back("The Catcher in the Rye", "J.D. Salinger", 18);
    
    cout << "已初始化默认图书数据！" << endl;
}

void BookManager::addBook(const std::string& name, const std::string& author, int stock) {
    if (findBookIndex(name) != -1) {
        cout << "图书《" << name << "》已存在！" << endl;
        return;
    }
    
    books.emplace_back(name, author, stock);
    cout << "成功添加图书《" << name << "》！" << endl;
}

bool BookManager::deleteBook(const std::string& bookName) {
    int index = findBookIndex(bookName);
    if (index == -1) {
        cout << "图书《" << bookName << "》不存在！" << endl;
        return false;
    }
    
    books.erase(books.begin() + index);
    cout << "成功删除图书《" << bookName << "》！" << endl;
    return true;
}

bool BookManager::updateBook(const std::string& bookName, const std::string& newAuthor, int newStock) {
    int index = findBookIndex(bookName);
    if (index == -1) {
        cout << "图书《" << bookName << "》不存在！" << endl;
        return false;
    }
    
    books[index].author = newAuthor;
    books[index].stock = newStock;
    cout << "成功更新图书《" << bookName << "》信息！" << endl;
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
    vector<Book> results;
    string lowerKeyword = keyword;
    transform(lowerKeyword.begin(), lowerKeyword.end(), lowerKeyword.begin(),
              [](unsigned char c) { return tolower(c); });
    
    for (const auto& book : books) {
        string lowerName = book.name;
        string lowerAuthor = book.author;
        transform(lowerName.begin(), lowerName.end(), lowerName.begin(),
                  [](unsigned char c) { return tolower(c); });
        transform(lowerAuthor.begin(), lowerAuthor.end(), lowerAuthor.begin(),
                  [](unsigned char c) { return tolower(c); });
        
        // 支持通过书名或作者名模糊查询
        if (lowerName.find(lowerKeyword) != string::npos ||
            lowerAuthor.find(lowerKeyword) != string::npos) {
            results.push_back(book);
        }
    }
    
    return results;
}

void BookManager::showAllBooks() {
    if (books.empty()) {
        cout << "系统中暂无图书信息！" << endl;
        return;
    }
    
    cout << "=============================== 图书列表 ===============================" << endl;
    cout << setw(30) << left << "书名" << setw(20) << left << "作者" << setw(10) << right << "库存" << endl;
    cout << "-----------------------------------------------------------------------" << endl;
    
    for (size_t i = 0; i < books.size(); ++i) {
        cout << setw(30) << left << books[i].name << setw(20) << left << books[i].author << setw(10) << right << books[i].stock << endl;
    }
    
    cout << "=============================== 共 " << books.size() << " 本图书 ===============================" << endl;
}