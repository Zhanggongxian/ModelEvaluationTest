#pragma once
#include <vector>
#include <string>
#include "Book.h"

class BookManager {
private:
    std::vector<Book> books;
    const std::string DATA_FILE = "books.json";
    
    void loadFromFile();
    int findBookIndexByName(const std::string& bookName);
    int findBookIndexByISBN(const std::string& isbn);
    bool isValidISBN(const std::string& isbn);
    void initializeDefaultBooks();
    
public:
    BookManager();
    ~BookManager();
    
    void addBook(const std::string& name, const std::string& author, const std::string& isbn, int stock);
    bool deleteBook(const std::string& bookName);
    bool updateBook(const std::string& bookName, const std::string& newAuthor, const std::string& newISBN, int newStock);
    Book* findBookByName(const std::string& bookName);
    Book* findBookByISBN(const std::string& isbn);
    std::vector<Book> searchBooks(const std::string& keyword);
    std::vector<Book> searchBooksByISBN(const std::string& isbn);
    void showAllBooks();
    void saveToFile();
};
