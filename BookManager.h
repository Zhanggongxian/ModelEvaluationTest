#pragma once
#include <vector>
#include <string>
#include "Book.h"
#include "CategoryManager.h"

class BookManager {
private:
    std::vector<Book> books;
    const std::string DATA_FILE = "books.json";
    CategoryManager categoryManager;
    
    void loadFromFile();
    int findBookIndexByName(const std::string& bookName);
    int findBookIndexByISBN(const std::string& isbn);
    bool isValidISBN(const std::string& isbn);
    void initializeDefaultBooks();
    void updateBooksCategory(const std::string& oldCategory, const std::string& newCategory);
    
public:
    BookManager();
    ~BookManager();
    
    void addBook(const std::string& name, const std::string& author, const std::string& isbn, const std::string& category, int stock);
    bool deleteBook(const std::string& bookName);
    bool updateBook(const std::string& bookName, const std::string& newAuthor, const std::string& newISBN, const std::string& newCategory, int newStock);
    Book* findBookByName(const std::string& bookName);
    Book* findBookByISBN(const std::string& isbn);
    std::vector<Book> searchBooks(const std::string& keyword);
    std::vector<Book> searchBooksByISBN(const std::string& isbn);
    std::vector<Book> searchBooksByCategory(const std::string& category);
    void showAllBooks();
    void saveToFile();
    
    // 设置图书库存预警阈值
    bool setBookAlertThreshold(const std::string& bookName, int threshold);
    
    // 获取需要补货的图书列表
    std::vector<Book> getBooksNeedingRestock();
    
    // 分类管理相关方法
    void addCategory(const std::string& categoryName);
    bool updateCategory(const std::string& oldName, const std::string& newName);
    bool categoryExists(const std::string& categoryName);
    std::vector<std::string> getAllCategories();
    void showAllCategories();
    
    // 获取分类管理器
    CategoryManager& getCategoryManager();
};
