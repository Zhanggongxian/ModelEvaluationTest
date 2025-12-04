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
            if (item.contains("isbn")) {
                book.isbn = item["isbn"];
            } else {
                // 为旧数据生成默认ISBN，使用当前循环索引加1，确保长度为6位
                int index = &item - &j[0] + 1;
                char isbn[7];
                sprintf(isbn, "10%04d", index);
                book.isbn = isbn;
            }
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
            bookJson["isbn"] = book.isbn;
            bookJson["stock"] = book.stock;
            j.push_back(bookJson);
        }
        
        file << setw(4) << j << endl;
    } catch (const json::exception& e) {
        cerr << "JSON序列化错误: " << e.what() << endl;
    }
    
    file.close();
}

int BookManager::findBookIndexByName(const std::string& bookName) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].name == bookName) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int BookManager::findBookIndexByISBN(const std::string& isbn) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].isbn == isbn) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool BookManager::isValidISBN(const std::string& isbn) {
    if (isbn.length() != 6) {
        return false;
    }
    for (char c : isbn) {
        if (!isdigit(c)) {
            return false;
        }
    }
    return true;
}

void BookManager::initializeDefaultBooks() {
    // 中文书籍
    books.emplace_back("三体", "刘慈欣", "100001", 15);
    books.emplace_back("活着", "余华", "100002", 25);
    books.emplace_back("百年孤独", "加西亚·马尔克斯", "100003", 12);
    books.emplace_back("围城", "钱钟书", "100004", 18);
    
    // 英文书籍
    books.emplace_back("To Kill a Mockingbird", "Harper Lee", "100005", 20);
    books.emplace_back("1984", "George Orwell", "100006", 30);
    books.emplace_back("Pride and Prejudice", "Jane Austen", "100007", 28);
    books.emplace_back("The Great Gatsby", "F. Scott Fitzgerald", "100008", 22);
    books.emplace_back("The Catcher in the Rye", "J.D. Salinger", "100009", 18);
    
    cout << "已初始化默认图书数据！" << endl;
}

void BookManager::addBook(const std::string& name, const std::string& author, const std::string& isbn, int stock) {
    if (!isValidISBN(isbn)) {
        cout << "ISBN格式错误！ISBN必须是6位纯数字。" << endl;
        return;
    }
    
    if (findBookIndexByISBN(isbn) != -1) {
        cout << "ISBN " << isbn << " 已存在！" << endl;
        return;
    }
    
    books.emplace_back(name, author, isbn, stock);
    cout << "成功添加图书《" << name << "》！" << endl;
}

bool BookManager::deleteBook(const std::string& bookName) {
    int index = findBookIndexByName(bookName);
    if (index == -1) {
        cout << "图书《" << bookName << "》不存在！" << endl;
        return false;
    }
    
    books.erase(books.begin() + index);
    cout << "成功删除图书《" << bookName << "》！" << endl;
    return true;
}

bool BookManager::updateBook(const std::string& bookName, const std::string& newAuthor, const std::string& newISBN, int newStock) {
    int index = findBookIndexByName(bookName);
    if (index == -1) {
        cout << "图书《" << bookName << "》不存在！" << endl;
        return false;
    }
    
    if (!isValidISBN(newISBN)) {
        cout << "ISBN格式错误！ISBN必须是6位纯数字。" << endl;
        return false;
    }
    
    int isbnIndex = findBookIndexByISBN(newISBN);
    if (isbnIndex != -1 && isbnIndex != index) {
        cout << "ISBN " << newISBN << " 已存在！" << endl;
        return false;
    }
    
    books[index].author = newAuthor;
    books[index].isbn = newISBN;
    books[index].stock = newStock;
    cout << "成功更新图书《" << bookName << "》信息！" << endl;
    return true;
}

Book* BookManager::findBookByName(const std::string& bookName) {
    int index = findBookIndexByName(bookName);
    if (index == -1) {
        return nullptr;
    }
    return &books[index];
}

Book* BookManager::findBookByISBN(const std::string& isbn) {
    int index = findBookIndexByISBN(isbn);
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

std::vector<Book> BookManager::searchBooksByISBN(const std::string& isbn) {
    vector<Book> results;
    if (!isValidISBN(isbn)) {
        cout << "ISBN格式错误！ISBN必须是6位纯数字。" << endl;
        return results;
    }
    
    Book* book = findBookByISBN(isbn);
    if (book != nullptr) {
        results.push_back(*book);
    }
    
    return results;
}

void BookManager::showAllBooks() {
    if (books.empty()) {
        cout << "系统中暂无图书信息！" << endl;
        return;
    }
    
    cout << "=============================== 图书列表 ===============================" << endl;
    cout << setw(30) << left << "书名" << setw(20) << left << "作者" << setw(15) << left << "ISBN" << setw(10) << right << "库存" << endl;
    cout << "-----------------------------------------------------------------------" << endl;
    
    for (const auto& book : books) {
        cout << setw(30) << left << book.name << setw(20) << left << book.author << setw(15) << left << book.isbn << setw(10) << right << book.stock << endl;
    }
    
    cout << "=============================== 共 " << books.size() << " 本图书 ===============================" << endl;
}